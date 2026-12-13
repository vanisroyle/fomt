#include "g1_map_resources.hh"
#include "sprite_rendering.hh"
#include <string.h>

struct PACKED CalendarDate
{
    u8 season : 2;
    u8 day : 5; // stored zero-based

    u32 GetDay() const { return day + 1; }
};

struct CalendarMarker
{
    u8 type;
    u8 day;
    u8 kind : 4;
    u8 column : 4;
    u8 row : 4;
};

enum
{
    CALENDAR_WEEKS = 6,
    CALENDAR_WEEKDAYS = 7,
    CALENDAR_DAYS_PER_SEASON = 30,
    CALENDAR_MARKERS = 10,
    CALENDAR_HOLIDAYS = 17,
    CALENDAR_MARKER_DATE = CALENDAR_HOLIDAYS,
    CALENDAR_MARKER_DATE_OTHER_YEAR,
};

struct CalendarSpriteDrawOptions : SpriteFrameDrawOptions
{
    CalendarSpriteDrawOptions()
    {
        offset_x = 0;
        offset_y = 0;
        palette_base = 0;
        tile_base = 0;
        priority = 0;
        object_mode = 0;
        flip = 0;
        affine_index = 0;
        affine_mode = 0;
        mosaic = 0;
    }
};

struct G1CalendarPage
{
    STRUCT_PAD(0x000, 0x0B0);
    SpriteAnimator digit_animator;
    CalendarSpriteDrawOptions digit_render;
    SpriteAnimator marker_animator;
    CalendarSpriteDrawOptions marker_render;
    SpriteAnimator cursor_animator;
    CalendarSpriteDrawOptions cursor_render;
    u16 digit_tiles[22];
    u16 marker_tiles[4];
    G1MapTileOwner digit_owner;
    G1MapTileOwner digit_palettes[3];
    G1MapTileOwner marker_owner;
    G1MapTileOwner marker_palette;
    G1MapTileOwner cursor_owner;
    G1MapTileOwner cursor_palette;
    u8 days[CALENDAR_WEEKS][CALENDAR_WEEKDAYS];
    CalendarDate today;
    i16 year;
    i16 season;
    u8 today_column;
    u8 today_row;
    i16 marked_year;
    i16 marked_season;
    i16 marked_day;
    CalendarMarker markers[CALENDAR_MARKERS]; // slot 0 stays unused
};

struct CalendarSpriteFrame : SpriteFrameView
{
    SpriteFrameObject const * GetObjects() const { return objects.data; }
    u32 GetCount() const { return objects.data ? objects.length : 0; }
    CalendarSpriteFrame() {}
    CalendarSpriteFrame(CalendarSpriteFrame const & other)
    {
        memcpy(this, &other, sizeof(*this));
    }
};

struct CalendarSpriteFrameSource : SpriteAnimationSource
{
    virtual CalendarSpriteFrame GetFrame(u32) const;
};

EC u32 TileHandle_GetTileIndex(G1MapTileOwner *, u32);
EC u32 ResourceHandle_GetIndex(G1MapTileOwner *, u32);
EC SpriteOamBuffer * HardwareContext_GetOamBuffer(G1CalendarPage *);
EC void DrawCalendarNumber(G1CalendarPage *, int x, int y, int number, int digits, int color);
EC void DrawCalendarGlyph(G1CalendarPage *, int x, int y, int glyph, int color);

static inline SpriteKeyframe const & GetCalendarKeyframe(SpriteAnimationClip const & clip, u32 index)
{
    return clip.keyframes[index];
}

static inline CalendarSpriteFrame GetCalendarSpriteFrame(SpriteAnimator const & owner, SpriteAnimator const & animator)
{
    CalendarSpriteFrameSource const * source = reinterpret_cast<CalendarSpriteFrameSource const *>(animator.source);
    return source->GetFrame(GetCalendarKeyframe(owner.clip, animator.keyframe).frame);
}

static inline u32 CalendarResourceHandle(G1MapTileOwner owner)
{
    return owner.handle;
}

static inline int CalendarWeekdayColor(int weekday)
{
    int color = 0;
    if (weekday == 0)
        color = 1;
    else if (weekday == 6)
        color = 2;
    return color;
}

// {season, day} of each fixed festival.
EC u8 const gUnk_08104957[CALENDAR_HOLIDAYS][2];

// Lays out the 30 days of the shown season on the week grid and collects its festival and marked-date markers.
EC SECTION(".text.g1_080A303C") void func_080A303C(G1CalendarPage * self) // 0x080A303C
{
    int i, j;
    for (u32 week = 0; (int)week < CALENDAR_WEEKS; week++)
        for (j = 0; j < CALENDAR_WEEKDAYS; j++)
            self->days[week][j] = 0;
    for (i = 0; i < CALENDAR_MARKERS; i++)
        self->markers[i].type |= 0xFF;
    int column = self->year * 4 + self->season;
    column = column * 2 % CALENDAR_WEEKDAYS;
    int row = 0;
    int count = 1;
    for (u8 day = 1; day <= CALENDAR_DAYS_PER_SEASON; day++)
    {
        self->days[row][column] = day;
        if (self->today.GetDay() == day)
        {
            self->today_column = column;
            self->today_row = row;
        }
        for (int holiday = 0; holiday < CALENDAR_HOLIDAYS; holiday++)
        {
            if (gUnk_08104957[holiday][0] == self->season && gUnk_08104957[holiday][1] == day)
            {
                self->markers[count].type = holiday;
                self->markers[count].day = day;
                self->markers[count].kind = 1;
                self->markers[count].column = column;
                self->markers[count].row = row;
                count++;
            }
        }
        if (self->year != -1 && self->season == self->marked_season && day == self->marked_day)
        {
            if (self->year == self->marked_year)
            {
                self->markers[count].type = CALENDAR_MARKER_DATE;
                self->markers[count].kind = 2;
            }
            else
            {
                self->markers[count].type = CALENDAR_MARKER_DATE_OTHER_YEAR;
                self->markers[count].kind = 3;
            }
            self->markers[count].day = day;
            self->markers[count].column = column;
            self->markers[count].row = row;
            count++;
        }
        column++;
        if (column >= CALENDAR_WEEKDAYS)
        {
            column = 0;
            row++;
        }
    }
}

// Draws the today cursor, the festival markers, the year/season header, weekday names and day numbers.
EC SECTION(".text.g1_080A32A4") void func_080A32A4(G1CalendarPage * self) // 0x080A32A4
{
    CalendarSpriteDrawOptions render;
    CalendarSpriteFrame frame;
    int i;

    AdvanceSpriteAnimator(&self->cursor_animator);
    frame = GetCalendarSpriteFrame(self->cursor_animator, self->cursor_animator);
    render = self->cursor_render;
    render.offset_x = self->today_column * 34 + 16;
    render.offset_y = self->today_row * 20 + 48;
    render.tile_base = TileHandle_GetTileIndex(&self->cursor_owner, CalendarResourceHandle(self->cursor_owner));
    render.palette_base = ResourceHandle_GetIndex(&self->cursor_palette, CalendarResourceHandle(self->cursor_palette));
    render.priority = 1;
    render.mosaic = true;
    DrawSpriteFrameObjects(HardwareContext_GetOamBuffer(self), reinterpret_cast<SpriteAttributes const *>(frame.GetObjects()),
        frame.GetCount(), &render);

    for (i = 0; i < CALENDAR_MARKERS; i++)
    {
        if ((i8)self->markers[i].type != -1)
        {
            SetSpriteAnimatorClip(&self->marker_animator, self->markers[i].kind);
            frame = GetCalendarSpriteFrame(self->marker_animator, self->marker_animator);
            render = self->marker_render;
            render.offset_x = self->markers[i].column * 34 + 10;
            render.offset_y = self->markers[i].row * 20 + 42;
            render.tile_base = TileHandle_GetTileIndex(&self->marker_owner, CalendarResourceHandle(self->marker_owner)) + self->marker_tiles[self->markers[i].kind];
            render.palette_base = ResourceHandle_GetIndex(&self->marker_palette, CalendarResourceHandle(self->marker_palette));
            render.priority = 1;
            render.mosaic = true;
            DrawSpriteFrameObjects(HardwareContext_GetOamBuffer(self), reinterpret_cast<SpriteAttributes const *>(frame.GetObjects()),
                frame.GetCount(), &render);
        }
    }

    i16 year = self->year + 1;
    if (year > 200)
        year = 200;
    DrawCalendarNumber(self, 17, 1, year, 3, 0);
    DrawCalendarGlyph(self, 65, 2, 10, 0);
    DrawCalendarGlyph(self, 128, 2, self->season + 11, 0);
    for (int weekday = 0; weekday < CALENDAR_WEEKDAYS; weekday++)
        DrawCalendarGlyph(self, weekday * 34 + 6, 21, weekday + 15, CalendarWeekdayColor(weekday));
    for (u32 week = 0; (int)week < CALENDAR_WEEKS; week++)
    {
        for (int weekday = 0; weekday < CALENDAR_WEEKDAYS; weekday++)
        {
            if (self->days[week][weekday] != 0)
                DrawCalendarNumber(self, weekday * 34 + 2, week * 20 + 42, self->days[week][weekday], 2, CalendarWeekdayColor(weekday));
        }
    }
}

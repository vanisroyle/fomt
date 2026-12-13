// Map-scene routines from asm/code_809E804.s (0x080A6660-0x080B4FFF).
#include "prelude.h"

struct Wave3Colors
{
    u16 colors[16];
};

struct Wave3Blend
{
    u32 first : 5;
    u32 second : 5;

    Wave3Blend(u32 firstWeight, u32 secondWeight)
    {
        first = firstWeight;
        second = secondWeight;
    }
};

typedef void (*Wave3BlendFunction)(Wave3Colors *, Wave3Colors const *, Wave3Colors const *, Wave3Blend);

#if defined(NONMATCHING) && NONMATCHING != 0
EC void func_03000C2C(Wave3Colors *, Wave3Colors const *, Wave3Colors const *, Wave3Blend);
#define WAVE3_BLEND_COLORS func_03000C2C
#else
// The original calls the IWRAM blend routine through its absolute address.
#define WAVE3_BLEND_COLORS (reinterpret_cast<Wave3BlendFunction>(0x03000C2C))
#endif

struct Wave3MapData
{
    u8 pad_00[0x20];
    u16 width;
    u8 pad_22[2];
    u8 indoor;
};

EC u32 func_0800E324(void const * calendar);
EC Wave3MapData * GetMapData(void * map);

enum Wave3MapId
{
    WAVE3_MAP_CLEAR_FIRST = 0x2c,
    WAVE3_MAP_CLEAR_LAST = 0x2d,
    WAVE3_MAP_WEATHER_1 = 0x2e,
    WAVE3_MAP_WEATHER_2 = 0x2f,
    WAVE3_MAP_FORCE_INT = 0x7fffffff
};

enum Wave3Phase
{
    WAVE3_PHASE_0,
    WAVE3_PHASE_1,
    WAVE3_PHASE_2,
    WAVE3_PHASE_FORCE_INT = 0x7fffffff
};

struct Wave3Clock
{
    u8 pad_00[8];
    u32 weather;
    u8 pad_0c[4];
    u8 calendar[4];
};

struct Wave3MapScene
{
    Wave3MapId id;
    void * map;
    u8 pad_08[0x14];
    Wave3Colors * palettes[30];
    Wave3Clock * clock;

    u32 IsOutdoor() { return GetMapData(map)->indoor ^ 1; }
};

template <class Iterator, class T> inline void Wave3Fill(Iterator first, Iterator last, T const & value)
{
    for (; first != last; ++first)
        *first = value;
}

static inline u32 Wave3PaletteCount()
{
    return 15;
}

// Some maps override the weather recorded in the clock.
static inline u32 Wave3MapWeather(Wave3MapId id, u32 * weather)
{
    switch (id)
    {
    case WAVE3_MAP_CLEAR_FIRST:
    case WAVE3_MAP_CLEAR_LAST:
        return 0;
    case WAVE3_MAP_WEATHER_1:
        return 1;
    case WAVE3_MAP_WEATHER_2:
        return 2;
    default:
        return *weather;
    }
}

// Blends each of the 15 palettes toward one solid color.
static inline void Wave3TintPalettes(Wave3Colors * palette, Wave3Blend const & weight, int color)
{
    Wave3Colors wash;
    Wave3Fill(wash.colors, wash.colors + 16, color);
    u32 i = 0;
    Wave3Colors * current = palette;
    while (i < Wave3PaletteCount())
    {
        WAVE3_BLEND_COLORS(current, &wash, current, weight);
        current++;
        i++;
    }
}

EC SECTION(".text.080AA270") void func_080AA270(Wave3MapScene * self, Wave3Phase daylight, i32 index) // 0x080AA270
{
    Wave3Phase season = static_cast<Wave3Phase>(func_0800E324(self->clock->calendar));
    u32 weather = Wave3MapWeather(self->id, &self->clock->weather);
    u32 tintDaylight = self->IsOutdoor();
    u32 tintSeason = self->IsOutdoor();
    bool badWeather = false;
    if (GetMapData(self->map)->indoor == 0 && (weather == 1 || weather == 2))
        badWeather = true;
    if (badWeather)
    {
        Wave3TintPalettes(self->palettes[index], Wave3Blend(10, 20), 0x31ae);
        return;
    }
    if (tintDaylight)
    {
        switch (daylight)
        {
        case WAVE3_PHASE_0:
            Wave3TintPalettes(self->palettes[index], Wave3Blend(9, 21), 0x2c3);
            break;
        case WAVE3_PHASE_1:
            break;
        case WAVE3_PHASE_2:
            Wave3TintPalettes(self->palettes[index], Wave3Blend(3, 27), 0x1f);
            break;
        }
    }
    if (tintSeason)
    {
        switch (season)
        {
        case WAVE3_PHASE_0:
            Wave3TintPalettes(self->palettes[index], Wave3Blend(4, 26), 0x3df);
            break;
        case WAVE3_PHASE_1:
            break;
        case WAVE3_PHASE_2:
            Wave3TintPalettes(self->palettes[index], Wave3Blend(4, 26), 0x559f);
            break;
        }
    }
}

struct Wave3TileEntry
{
    u16 firstTile;
    u8 palette;

    Wave3TileEntry()
    {
        firstTile = 0xffff;
        palette = 0xff;
    }
};
struct Wave3TileCache;
EC Wave3TileEntry GetOrAllocateMapTileCacheEntry(Wave3TileCache & cache, int key);

struct Wave3TileFlags
{
    u8 dirty : 1;
    u16 fixed : 1 __attribute__((aligned(2)));
    u16 attribute : 15;
};

struct Wave3TileUpdate
{
    u32 kind;
    u32 mapId;
    i16 x;
    i16 y;
};

struct Wave3TilePos
{
    i16 x;
    i16 y;

    Wave3TilePos(i32 tileX, i32 tileY)
    {
        x = tileX;
        y = tileY;
    }
};

static inline u16 const * Wave3Row(u16 const * tiles, u32 offset)
{
    return &tiles[offset];
}

struct Wave3TileMap
{
    u32 id;
    i32 map;
    u8 pad_08[0xc];
    u16 * tiles;
    u8 pad_18[0x11];
    u8 tilesDirty;
    u8 pad_2a[2];
    Wave3TileFlags * flags;
    u8 pad_30[0x6c];
    u8 cache[4];
    u16 & Tile(i32 index) { return tiles[index]; }
};

EC u16 const gUnk_086DCC88[], gUnk_086DDDEC[], gUnk_086DC57C[], gUnk_086DD6E0[], gUnk_086EACDC[], gUnk_086EAD84[];
EC u16 const gUnk_086DD690[], gUnk_086DE7F4[], gUnk_086EAD64[], gUnk_086EAD8C[], gUnk_086DC54C[], gUnk_086DD6B0[];

// Stamps a field/object graphic into the map tile buffer and marks the touched tiles dirty.
EC SECTION(".text.080AA9C8") void func_080AA9C8(Wave3TileMap * self, Wave3TileUpdate * update)
{
    if (update->mapId != self->id)
        return;
    Wave3TileEntry entry;
    bool fixed = false;
    u16 const * source = 0;
    u32 width = 0;
    u32 height = 0;
    u32 attribute = 0;
    switch (update->kind)
    {
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8:
    case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17:
        entry = GetOrAllocateMapTileCacheEntry(*(Wave3TileCache *)self->cache, update->kind);
        break;
    case 19:
        fixed = true;
        switch (self->map)
        {
        case 14: source = gUnk_086DCC88; break;
        case 15: source = gUnk_086DDDEC; break;
        default: return;
        }
        width = 4;
        height = 4;
        attribute = 0x3cb;
        break;
    case 18:
        fixed = true;
        switch (self->map)
        {
        case 14: source = gUnk_086DC57C; break;
        case 15: source = gUnk_086DD6E0; break;
        case 12: source = gUnk_086EACDC; break;
        case 13: source = gUnk_086EAD84; break;
        default: return;
        }
        width = 2;
        height = 2;
        break;
    case 21:
        fixed = true;
        switch (self->map)
        {
        case 14: source = gUnk_086DD690; break;
        case 15: source = gUnk_086DE7F4; break;
        case 12: source = gUnk_086EAD64; break;
        case 13: source = gUnk_086EAD8C; break;
        default: return;
        }
        width = 4;
        height = 4;
        attribute = 0x3cc;
        break;
    case 20:
        fixed = true;
        switch (self->map)
        {
        case 14: source = gUnk_086DC54C; break;
        case 15: source = gUnk_086DD6B0; break;
        default: return;
        }
        width = 6;
        height = 4;
        attribute = 0x3c9;
        break;
    }
    u32 stride = GetMapData(reinterpret_cast<void *>(self->map))->width;
    Wave3TilePos pos(update->x / 8, update->y / 8);
    if (fixed)
    {
        if (source != 0)
        {
            for (u32 row = 0; row < height; row++)
            {
                for (u32 col = 0; col < width; col++)
                {
                    i32 index = pos.x + col + (pos.y + row) * stride;
                    self->Tile(index) = Wave3Row(source, width * row)[col];
                    self->flags[index].dirty = 1;
                    self->flags[index].attribute = attribute;
                }
            }
        }
    }
    else
    {
        for (u32 row = 0; row < 2; row++)
        {
            for (u32 col = 0; col < 2; col++)
            {
                i32 index = pos.x + col + (pos.y + row) * stride;
                self->Tile(index) = (entry.firstTile + col + row * 2) | ((entry.palette + 1) << 12);
                self->flags[index].dirty = 1;
                self->flags[index].attribute = attribute;
            }
        }
    }
    self->tilesDirty = 1;
}

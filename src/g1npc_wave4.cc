#include "prelude.h"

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

struct G1CalendarPage
{
    STRUCT_PAD(0x000, 0x1B4);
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

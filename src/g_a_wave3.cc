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
    u8 pad_00[0x24];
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

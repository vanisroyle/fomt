#include "prelude.h"
#include <new>
#include <stdlib.h>
#include "sprite_animation.hh"
#include "sprite_rendering.hh"
#include "rucksack.hh"
#include "dma_queue.hh"
#include "scene.hh"
#if defined(NONMATCHING) && NONMATCHING != 0
#include "animal.hh"
#include "farm.hh"
#endif

typedef SmartPtr<AScene> FestivalRunResult;

struct AnimalFestivalScore
{
    u8 entryId;
    u16 score;
};

struct FestivalSceneVtable
{
    u32 unknown_00[2];
    void (*destroy)(void *, u32);
};

struct FestivalScene
{
    FestivalSceneVtable * vtable;
};

struct FestivalResultsScreen
{
    u32 unknown_00;
    FestivalSceneVtable * vtable;
};

struct FestivalResultsController
{
    void * vtable;
    FestivalResultsScreen * screen;
    FestivalScene * continuation;
};

EC u8 vtable_unk_080E7934[];
EC FestivalResultsScreen * InitializeFestivalResultsScreen(void *, void *);
EC FestivalRunResult RunFestivalResultsScreen(FestivalResultsScreen *);
EC void Scene_DestroyBase(void *, u32);
EC u8 vtable_unk_080E7960[];
EC FestivalResultsScreen * InitializeFrisbeeScreen(void *, void *, u8);
EC void RunFrisbeeScreen(FestivalScene **, FestivalResultsScreen *);
EC const u16 gUnk_080FA174[][10];

struct FestivalResultsAnimatedSprite
{
    SpriteAnimator animator;
    SpriteFrameDrawOptions options;
    u32 unknown_30;
};

struct FestivalResultsResource
{
    u32 owner;
    u32 handle;
};

struct FestivalResultsInitializationState
{
    u32 unknown_00;
    FestivalSceneVtable * vtable;
    void * game;
    u32 audioPlayer;
    u8 animationData[0x30];
    FestivalResultsAnimatedSprite sprites[2];
    FestivalResultsResource tiles;
    FestivalResultsResource palettes;
    u16 tilemap[32][32];
    u16 phase;
};

struct FestivalResultsKeyRepeat
{
    u16 delay, interval;
    FestivalResultsKeyRepeat(u16 delay, u16 interval) : delay(delay), interval(interval) {}
};

EC void * HardwareContext_InitializeWithKeyRepeat(void *, const FestivalResultsKeyRepeat *);
EC void * AudioPlayer_Initialize(void *, u32);
EC SpriteAnimationData * InitSpriteAnimationData(SpriteAnimationData *, const void *);
EC void * TileHeapOwner_Initialize(void *);
EC u32 TileHandle_Allocate(void *, u32);
EC void * ResourceHandles_Initialize(void *);
EC u32 ResourceHandle_Allocate(void *);
EC u8 vtable_unk_080E7928[];
EC const u8 gUnk_08527094[];

inline void InitializeFestivalResultsDrawOptions(SpriteFrameDrawOptions * options)
{
    options->offset_x = 0;
    options->offset_y = 0;
    options->palette_base = 0;
    options->tile_base = 0;
    options->priority = 0;
    options->object_mode = 0;
    options->flip = 0;
    options->affine_index = 0;
    options->affine_mode = 0;
    options->mosaic = 0;
}

EC SECTION(".text.festival_results.0805143C") FestivalResultsScreen * InitializeFestivalResultsScreen(void * memory, void * game)
{
    typedef char FestivalResultsInitializationLayout[
        sizeof(FestivalResultsAnimatedSprite) == 0x34 &&
        offsetof(FestivalResultsInitializationState, animationData) == 0x10 &&
        offsetof(FestivalResultsInitializationState, sprites) == 0x40 &&
        offsetof(FestivalResultsInitializationState, tiles) == 0xa8 &&
        offsetof(FestivalResultsInitializationState, palettes) == 0xb0 &&
        offsetof(FestivalResultsInitializationState, tilemap) == 0xb8 &&
        offsetof(FestivalResultsInitializationState, phase) == 0x8b8 ? 1 : -1];
    FestivalResultsInitializationState * screen = (FestivalResultsInitializationState *) memory;
    FestivalResultsKeyRepeat repeat(30, 1);
    HardwareContext_InitializeWithKeyRepeat(screen, &repeat);
    screen->vtable = (FestivalSceneVtable *) vtable_unk_080E7928;
    screen->game = game;
    AudioPlayer_Initialize(&screen->audioPlayer, 2);
    SpriteAnimationData * data = (SpriteAnimationData *) screen->animationData;
    InitSpriteAnimationData(data, gUnk_08527094);
    {
        register SpriteAnimator * destination asm("r0") = &screen->sprites[0].animator;
        register SpriteAnimationSource * animationSource asm("r1") = (SpriteAnimationSource *) data;
        register u32 animationClip asm("r2") = 0;
        asm ("" : "+r" (destination), "+r" (animationSource), "+r" (animationClip));
        register u32 speed asm("r3") = 256;
        asm ("" : "+r" (speed));
        InitSpriteAnimator(destination, animationSource, animationClip, speed);
    }
    InitializeFestivalResultsDrawOptions(&screen->sprites[0].options);
    {
        register SpriteAnimator * destination asm("r0") = &screen->sprites[1].animator;
        register SpriteAnimationSource * animationSource asm("r1") = (SpriteAnimationSource *) data;
        register u32 animationClip asm("r2") = 1;
        asm ("" : "+r" (destination), "+r" (animationSource), "+r" (animationClip));
        register u32 speed asm("r3") = 256;
        asm ("" : "+r" (speed));
        InitSpriteAnimator(destination, animationSource, animationClip, speed);
    }
    InitializeFestivalResultsDrawOptions(&screen->sprites[1].options);
    FestivalResultsResource * tiles = &screen->tiles;
    TileHeapOwner_Initialize(&tiles->owner);
    tiles->handle = TileHandle_Allocate(&tiles->owner, 4);
    FestivalResultsResource * palettes = &screen->palettes;
    ResourceHandles_Initialize(&palettes->owner);
    palettes->handle = ResourceHandle_Allocate(&palettes->owner);
    screen->phase = 0;
    return (FestivalResultsScreen *) screen;
}

EC SECTION(".text.festival_results.0805218C") FestivalResultsController * InitializeFestivalResultsController(FestivalResultsController * controller, FestivalScene ** continuation, void * game) // 0x0805218C
{
    controller->vtable = vtable_unk_080E7934;
    controller->screen = InitializeFestivalResultsScreen(operator new(0x8c0), game);
    FestivalScene * next = *continuation;
    *continuation = nullptr;
    controller->continuation = next;
    return controller;
}

EC SECTION(".text.festival_results.080521BC") void DestroyFestivalResultsController(FestivalResultsController * controller, u32 flags) // 0x080521BC
{
    controller->vtable = vtable_unk_080E7934;
    FestivalScene * next = controller->continuation;
    if (next != nullptr)
        next->vtable->destroy(next, 3);
    FestivalResultsScreen * screen = controller->screen;
    if (screen != nullptr)
        screen->vtable->destroy(screen, 3);
    Scene_DestroyBase(controller, flags);
}

EC SECTION(".text.festival_results.080521FC") FestivalScene ** RunFestivalResultsController(FestivalScene ** result, FestivalResultsController * controller) // 0x080521FC
{
    RunFestivalResultsScreen(controller->screen);
    FestivalScene * next = controller->continuation;
    controller->continuation = nullptr;
    *result = next;
    return result;
}

EC SECTION(".text.festival_results.080522D8") void GetAnimalFestivalScore(const AnimalFestivalScore * scores, AnimalFestivalScore * result, u32 index) // 0x080522D8
{
    scores += index;
    result->entryId = scores->entryId;
    result->score = scores->score;
}

EC SECTION(".text.festival_results.080522E8") void SetAnimalFestivalScore(AnimalFestivalScore * scores, const AnimalFestivalScore * value, u32 index) // 0x080522E8
{
    scores += index;
    scores->entryId = value->entryId;
    scores->score = value->score;
}

struct AnimalFestivalScoreTable
{
    AnimalFestivalScore entries[10];
};

struct HorseRaceLineup
{
    u8 entrants[12];
    struct Racer
    {
        u8 speed;
        u8 stamina;
        u8 profile;
        u8 unknown_03;
        u16 paceDelay;
        u16 unknown_06;
    } racers[4];
    u8 heat : 2;
    u8 unused_2c : 6;
    u8 unknown_2d;
    u8 unused_2e : 5;
    u8 specialRace : 1;
    u8 unused_2e_high : 2;
};

EC void PrepareHorseRaceHeat(HorseRaceLineup *, u32);

EC SECTION(".text.horse_race.08057E90") void InitializeHorseRaceLineup(HorseRaceLineup * lineup, u8 specialRace, u32 kind)
{
    lineup->heat = 0;
    lineup->specialRace = specialRace;
    for (i32 index = 0; index <= 11; ++index) lineup->entrants[index] = 255;
    for (i32 index = 0; index <= 11; ++index)
    {
        bool duplicate;
        do
        {
            lineup->entrants[index] = (rand() >> 8) % 40;
            duplicate = false;
            for (i32 other = 0; other <= 11; ++other)
                if (index != other && lineup->entrants[other] == lineup->entrants[index]) duplicate = true;
        } while (duplicate);
    }
    PrepareHorseRaceHeat(lineup, kind);
}

EC SECTION(".text.horse_race.08057F24") void AdvanceHorseRaceHeat(HorseRaceLineup * lineup, u32 kind)
{
    lineup->heat++;
    PrepareHorseRaceHeat(lineup, kind);
}

EC SECTION(".text.horse_race.08057F4C") bool AreHorseRaceHeatsFinished(HorseRaceLineup * lineup)
{
    return lineup->heat == 3;
}

struct HorseRaceStatRange
{
    i32 lowSpeed, highSpeed;
    i32 lowStamina, highStamina;
};

EC const HorseRaceStatRange gUnk_080FA71C[];

EC SECTION(".text.horse_race.08057F64") void PrepareHorseRaceHeat(HorseRaceLineup * lineup, u32 kind)
{
    typedef char HorseRaceRacerLayout[sizeof(HorseRaceLineup::Racer) == 8 ? 1 : -1];
    register u32 special asm("r1");
    if (lineup->heat == 2)
    {
        register u32 raceFlags asm("r0") = ((const u8 *) lineup)[0x2e];
        asm ("" : "+r" (raceFlags));
        special = raceFlags >> 5;
        asm ("" : "+r" (special));
        special &= 1;
    }
    else special = 0;
    asm ("" : "+r" (special));
    u32 useSpecialPresets = special;
    HorseRaceLineup::Racer * racer = lineup->racers;
    for (i32 index = 0; index <= 3; ++index, ++racer)
    {
        i32 preset;
        if (!useSpecialPresets) preset = index;
        else
        {
            switch (kind)
            {
            case 1:
            case 3: preset = index; break;
            case 2: preset = 4; break;
            case 4: preset = 5; break;
            default: preset = 6; break;
            }
        }
        i32 low = gUnk_080FA71C[preset].lowSpeed;
        i32 high = gUnk_080FA71C[preset].highSpeed;
        racer->speed = rand() % (high - low) + low;
        low = gUnk_080FA71C[preset].lowStamina;
        high = gUnk_080FA71C[preset].highStamina;
        racer->stamina = rand() % (high - low) + low;
        racer->profile = lineup->entrants[lineup->heat * 4 + index];
        i32 difference = 250 - racer->speed;
        i32 delay = difference * difference / 1000;
        racer->paceDelay = delay + ((rand() & 3) + 1);
    }
}

struct FestivalResultsDigitSurface
{
    u8 padding00[0xb8];
    u16 tilemap[32][32];
};

EC SECTION(".text.festival_results.08051D30") void DrawFestivalResultsDigit(FestivalResultsDigitSurface * screen, u32 column, u32 row, u32 digit)
{
    u32 topTile = digit * 2 + 0x20c0;
    i32 index = 0;
    register u32 rowOffset asm("r4") = row * 64;
    asm ("" : "+r" (rowOffset));
    u32 bottomTile = digit * 2 + 0x20c1;
    u32 columnOffset = column * 2;
    rowOffset += offsetof(FestivalResultsDigitSurface, tilemap) + 64;
    rowOffset = columnOffset + rowOffset;
    rowOffset += (u32) screen;
    u16 * bottom = (u16 *) rowOffset;
    asm ("" : "+r" (row));
    register u32 topOffset asm("r2") = row * 64;
    asm ("" : "+r" (topOffset));
    topOffset += offsetof(FestivalResultsDigitSurface, tilemap);
    register u32 topAddress asm("r1") = columnOffset + topOffset;
    topAddress += (u32) screen;
    u16 * top = (u16 *) topAddress;
    do
    {
        *top = topTile + index;
        *bottom = bottomTile;
        ++bottomTile;
        ++bottom;
        ++top;
        ++index;
    } while (index <= 0);
}

EC SECTION(".text.festival_results.08052230") void GenerateAnimalFestivalScores(AnimalFestivalScoreTable * table, u32 affection)
{
    u32 level = affection != 0 ? (affection - 1) / 25 : 0;
    for (i32 index = 0; index <= 9; ++index)
    {
        bool unique;
        do
        {
            table->entries[index].entryId = (rand() >> 8) % 30 + 1;
            unique = true;
            for (i32 other = 0; other <= 9; ++other)
                if (index != other && table->entries[index].entryId == table->entries[other].entryId)
                    unique = false;
        } while (!unique);
        i32 roll = rand();
        table->entries[index].score = gUnk_080FA174[level][index] + (roll >> 8) % 10;
    }
}

struct FrisbeeDisplayRegisters
{
    u16 control;
    u8 padding02[6];
    u16 backgroundControl[4];
    u16 scroll[4][2];
};

EC FrisbeeDisplayRegisters * HardwareContext_GetDisplayRegisters(void *);
EC void Dma3_Fill(u32, void *, u32);
EC void Dma3_Copy(const void *, void *, u32);
EC void Unpack(const void *, void *);
EC const u8 gUnk_08738AD8[];
EC const u8 gUnk_08738CC8[];
EC const u8 gUnk_08738CF0[];
EC const u8 gUnk_08738D1C[];
EC const u8 gUnk_087399C4[];
EC const u8 gUnk_08739A64[];

#define WRITE_FRISBEE_REGISTER(field, value, reg) { \
    FrisbeeDisplayRegisters * display = HardwareContext_GetDisplayRegisters(screen); \
    volatile u16 * scratch = &settingScratch; \
    register u32 setting asm("r3") = value; \
    asm ("" : : "r" (setting)); \
    register u32 output asm(reg) = setting; \
    *scratch = output; \
    display->field = output; \
}
#define CLEAR_FRISBEE_SCROLL(index) { \
    FrisbeeDisplayRegisters * display = HardwareContext_GetDisplayRegisters(screen); \
    volatile u16 * scratch = &settingScratch; \
    *scratch = zero; \
    display->scroll[index][0] = zero; \
}

EC SECTION(".text.frisbee.08054F40") void LoadFrisbeeBackground(void * screen)
{
    volatile u16 settingScratch;
    Dma3_Fill(0, (void *) 0x06007fe0, 32);
    Dma3_Fill(~0u, (void *) 0x0600e000, 0x800);
    register void * mapInput asm("r1") = (void *) 0x0600e800;
    asm ("" : "+r" (mapInput));
    void * secondMap = mapInput;
    Dma3_Fill(~0u, secondMap, 0x800);
    Dma3_Fill(~0u, (void *) 0x0600f000, 0x800);
    register const u8 * pattern asm("r0") = gUnk_08738AD8;
    asm ("" : : "r" (pattern));
    register u32 tilemapOffset asm("r2") = 0x1d5a;
    asm ("" : : "r" (pattern), "r" (tilemapOffset));
    u8 * tilemap = (u8 *) screen + tilemapOffset;
    Unpack(pattern, tilemap);
    Dma3_Copy(tilemap, (void *) 0x0600e000, 0x500);
    Dma3_Copy(tilemap, secondMap, 0xc0);
    Unpack(gUnk_08738CC8, tilemap);
    Unpack(gUnk_08738CF0, tilemap);
    Unpack(gUnk_08738D1C, (void *) 0x06000000);
    Dma3_Copy(gUnk_087399C4, (void *) 0x05000000, 0x200);
    register const u8 * animationPattern asm("r0") = gUnk_08739A64;
    asm ("" : : "r" (animationPattern));
    register u32 patternOffset asm("r3") = 0x558;
    asm ("" : : "r" (animationPattern), "r" (patternOffset));
    Unpack(animationPattern, (u8 *) screen + patternOffset);
    WRITE_FRISBEE_REGISTER(control, 0x1e40, "r2");
    u32 zero = 0;
    WRITE_FRISBEE_REGISTER(backgroundControl[3], 0x1c43, "r1");
    WRITE_FRISBEE_REGISTER(backgroundControl[2], 0x1d42, "r1");
    WRITE_FRISBEE_REGISTER(backgroundControl[1], 0x1e41, "r1");
    CLEAR_FRISBEE_SCROLL(1);
    {
        FrisbeeDisplayRegisters * display = HardwareContext_GetDisplayRegisters(screen);
        settingScratch = zero;
        display->scroll[1][1] = zero;
    }
    CLEAR_FRISBEE_SCROLL(2);
    {
        FrisbeeDisplayRegisters * display = HardwareContext_GetDisplayRegisters(screen);
        settingScratch = zero;
        display->scroll[2][1] = zero;
    }
    CLEAR_FRISBEE_SCROLL(3);
    {
        FrisbeeDisplayRegisters * display = HardwareContext_GetDisplayRegisters(screen);
        settingScratch = zero;
        display->scroll[3][1] = zero;
    }
}

#undef WRITE_FRISBEE_REGISTER
#undef CLEAR_FRISBEE_SCROLL

enum FrisbeeDialoguePhase
{
    FrisbeeDialogueStart,
    FrisbeeDialogueClosing,
    FrisbeeDialogueComplete,
    FrisbeeDialogueReady,
    FrisbeeDialogueChoosing,
    FrisbeeDialogueFinish
};

struct FrisbeeDialogueState
{
    u8 padding00[0x10];
    void * message;
    u8 messageState[1];
    u8 padding15[0x2328 - 0x15];
    i16 page;
    u8 padding232a[2];
    i16 phase;
    i16 exitRequested;
    u8 padding2330[0x70];
    u32 substitutions[1];
};

EC void * HardwareContext_GetState(void *);
EC void * HardwareContext_GetOamBuffer(void *);
EC void * HardwareContext_GetFrameTasks(void *);
EC void * HardwareContext_GetVBlankTasks(void *);
EC u32 UpdateMessageWindow(void *, void *, void *, void *, void *, void *, void *);
EC void OpenMessageWindow(void *);
EC void CloseMessageWindow(void *);
EC i32 GetMessageWindowSelection(void *);
EC void SetMessageWindowText(void *, const char *);
EC void SetMessageWindowTextSubstitutions(void *, const char *, void *);
EC void ConfigureMessageWindowPromptChoices(void *, const char *, const char *, const char *, u32, u32, void *);
EC const char gUnk_080FA39C[], gUnk_080FA3B8[], gUnk_080FA3BC[], gUnk_080FA3C0[];
EC const char gUnk_080FA458[], gUnk_080FA49C[], gUnk_080FA510[], gUnk_080FA614[];
EC const char gUnk_080FA660[], gUnk_080FA670[], gUnk_080FA684[], gUnk_080FA6A0[];
EC const char gUnk_080FA6AC[], gUnk_080FA6E0[], gUnk_080FA6F4[];

EC SECTION(".text.frisbee.08053634") void UpdateFrisbeeDialogue(FrisbeeDialogueState * state)
{
    typedef char FrisbeeDialogueLayout[
        offsetof(FrisbeeDialogueState, messageState) == 0x14 &&
        offsetof(FrisbeeDialogueState, page) == 0x2328 &&
        offsetof(FrisbeeDialogueState, phase) == 0x232c &&
        offsetof(FrisbeeDialogueState, exitRequested) == 0x232e &&
        offsetof(FrisbeeDialogueState, substitutions) == 0x23a0 ? 1 : -1];
    void * message = state->message;
    void * input = HardwareContext_GetState(state);
    void * oam = HardwareContext_GetOamBuffer(state);
    void * display = HardwareContext_GetDisplayRegisters(state);
    void * frames = HardwareContext_GetFrameTasks(state);
    void * vblank = HardwareContext_GetVBlankTasks(state);
    register void * messageState asm("r1") = state->messageState;
    asm ("" : "+r" (messageState) : "r" (frames), "r" (vblank));
    switch (UpdateMessageWindow(message, input, oam, display, frames, vblank, messageState))
    {
    case 0:
        if (state->phase == FrisbeeDialogueStart)
        {
            OpenMessageWindow(state->message);
            state->phase = FrisbeeDialogueReady;
        }
        else state->phase = FrisbeeDialogueComplete;
        break;
    case 3:
        if (state->phase == FrisbeeDialogueFinish)
        {
            CloseMessageWindow(state->message);
            state->phase = FrisbeeDialogueClosing;
        }
        else if (state->phase == FrisbeeDialogueChoosing)
        {
            i32 choice = GetMessageWindowSelection(state->message);
            state->phase = FrisbeeDialogueReady;
            switch (state->page)
            {
            case 2:
                if (choice == 1)
                {
                    state->exitRequested = 0;
                    state->page = 3;
                }
                else if (choice == 2)
                {
                    state->exitRequested = 1;
                    state->phase = FrisbeeDialogueFinish;
                }
                break;
            case 9:
                if (choice == 1) state->exitRequested = 0;
                else if (choice == 2) state->exitRequested = 1;
                state->phase = FrisbeeDialogueFinish;
                break;
            case 23:
                if (choice == 1) state->exitRequested = 0;
                else if (choice == 2) state->exitRequested = 1;
                state->phase = FrisbeeDialogueFinish;
                break;
            }
        }
        else if (state->phase == FrisbeeDialogueReady)
        {
            state->phase = FrisbeeDialogueFinish;
            switch ((u32) (i16) (state->page - 2))
            {
            case 0:
                ConfigureMessageWindowPromptChoices(state->message, gUnk_080FA39C, gUnk_080FA3B8, gUnk_080FA3BC, 0, 0, nullptr);
                state->phase = FrisbeeDialogueChoosing;
                break;
            case 1:
                SetMessageWindowText(state->message, gUnk_080FA3C0);
                break;
            case 3:
                SetMessageWindowText(state->message, gUnk_080FA458);
                break;
            case 4:
                SetMessageWindowText(state->message, gUnk_080FA49C);
                break;
            case 5:
                SetMessageWindowText(state->message, gUnk_080FA510);
                state->page = 9;
                state->phase = FrisbeeDialogueReady;
                break;
            case 6:
                SetMessageWindowText(state->message, gUnk_080FA614);
                state->page = 9;
                state->phase = FrisbeeDialogueReady;
                break;
            case 7:
                ConfigureMessageWindowPromptChoices(state->message, gUnk_080FA660, gUnk_080FA3BC, gUnk_080FA3B8, 0, 0, nullptr);
                state->phase = FrisbeeDialogueChoosing;
                break;
            case 22:
                SetMessageWindowText(state->message, gUnk_080FA670);
                break;
            case 23:
                SetMessageWindowText(state->message, gUnk_080FA684);
                break;
            case 21:
                ConfigureMessageWindowPromptChoices(state->message, gUnk_080FA6A0, gUnk_080FA3B8, gUnk_080FA3BC, 0, 0, nullptr);
                state->phase = FrisbeeDialogueChoosing;
                break;
            case 24:
                SetMessageWindowText(state->message, gUnk_080FA6AC);
                break;
            case 18:
                SetMessageWindowTextSubstitutions(state->message, gUnk_080FA6E0, state->substitutions);
                break;
            case 19:
                SetMessageWindowText(state->message, gUnk_080FA6F4);
                break;
            }
        }
        break;
    case 1:
    case 2:
    case 4:
    case 5:
    case 6:
        break;
    }
}

EC void DrawFrisbeeSymbol(void *, i32, i32, i32);

struct FrisbeeScoreboardState
{
    u8 padding0000[0x22c4];
    i16 distance;
    i16 recordDistance;
    i16 firstThrowDistance;
    i16 secondThrowDistance;
    u8 visibleScores;
    u8 flashingScores;
    u8 flashTimer;
    u8 padding22cf[0x55];
    u8 scoreDisplayMode;
};
EC void DrawFrisbeeNumber(void *, i32, i32, i32, u32);
EC SECTION(".text.frisbee.08057B84") void DrawFrisbeeScoreboard(void * screen)
{
    FrisbeeScoreboardState * state = (FrisbeeScoreboardState *) screen;
    DrawFrisbeeNumber(screen, 8, 12, state->distance, 0);
    DrawFrisbeeSymbol(screen, 64, 20, 11);
    if (state->scoreDisplayMode == 0)
    {
        if (state->visibleScores & 1)
        {
            DrawFrisbeeSymbol(screen, 160, 16, 26);
            DrawFrisbeeNumber(screen, 192, 16, state->recordDistance, 1);
            DrawFrisbeeSymbol(screen, 224, 16, 23);
        }
    }
    else
    {
        if (state->visibleScores & 2)
        {
            DrawFrisbeeSymbol(screen, 160, 8, 24);
            DrawFrisbeeNumber(screen, 192, 8, state->firstThrowDistance, 1);
            DrawFrisbeeSymbol(screen, 224, 8, 23);
        }
        if (state->visibleScores & 4)
        {
            DrawFrisbeeSymbol(screen, 160, 24, 25);
            DrawFrisbeeNumber(screen, 192, 22, state->secondThrowDistance, 1);
            DrawFrisbeeSymbol(screen, 224, 22, 23);
        }
    }
    ++state->flashTimer;
    if (!(state->flashTimer & 15)) state->visibleScores ^= state->flashingScores;
}

EC SECTION(".text.frisbee.08057CB0") void DrawFrisbeeNumber(void * volatile screen, i32 x, i32 inputY, i32 inputValue, u32 small)
{
    register i32 y asm("r10") = inputY;
    register i32 value asm("r9") = inputValue;
    register u32 mode asm("r1") = small;
    asm ("" : "+r" (mode));
    i32 divisor = 100;
    register i32 symbol asm("r3") = 0;
    if (mode)
    {
        symbol = 12;
    }
    i32 initialSpacing = 8;
    if (!mode)
    {
        initialSpacing = 16;
    }
    register i32 firstSymbol asm("r8") = symbol;
    asm ("" : "+r" (initialSpacing));
    i32 spacing = initialSpacing;
    do
    {
        i32 digit = value / divisor;
        register i32 base asm("r0") = firstSymbol;
        asm ("" : "+r" (base));
        DrawFrisbeeSymbol(screen, x, y, digit + base);
        x += spacing;
        value -= digit * divisor;
        divisor /= 10;
        if (divisor == 1)
        {
            void * markerScreen = screen;
            register i32 markerX asm("r1") = x;
            register i32 markerY asm("r3") = y;
            asm ("" : "+r" (markerX), "+r" (markerY));
            DrawFrisbeeSymbol(markerScreen, markerX, markerY + spacing, firstSymbol + 10);
            x += 8;
        }
    } while (divisor > 0);
}

struct FrisbeeSymbolGraphics
{
    u8 padding[0x2334];
    u32 tileOffsets[29];
};
struct FrisbeeSpritePlacement
{
    u16 x, y, palette, tile, priority;
    u32 objectMode;
    u8 flip, affineIndex;
    u32 affineMode;
    u8 mosaic;
    FrisbeeSpritePlacement() : x(0), y(0), palette(0), tile(0), priority(0), objectMode(0), flip(0), affineIndex(0), affineMode(0), mosaic(0) {}
};
struct FrisbeeSymbolFrame
{
    const void * objects;
    u16 count;
    u16 padding;
    u32 remaining[6];
};
EC void func_0805E790(FrisbeeSymbolFrame *, void *, u32);
struct ResourceHandleOwner;
struct TileHeapOwner;
EC u32 ResourceHandle_GetIndex(ResourceHandleOwner *, u32);
EC u32 TileHandle_GetTileIndex(TileHeapOwner *, u32);
EC void func_0805E99C(void *, const void *, u32, const FrisbeeSpritePlacement *);
EC SECTION(".text.frisbee.08057D34") void DrawFrisbeeSymbol(void * screen, i32 x, i32 y, i32 symbol)
{
    FrisbeeSpritePlacement placement;
    FrisbeeSymbolFrame frame;
    func_0805E790(&frame, (u8 *) screen + 0x50, symbol);
    placement.x = x;
    placement.y = y;
    ResourceHandleOwner * paletteOwner = (ResourceHandleOwner *) ((u8 *) screen + 0x480);
    placement.palette = ResourceHandle_GetIndex(paletteOwner, *((u32 *) paletteOwner + 1));
    TileHeapOwner * tileOwner = (TileHeapOwner *) ((u8 *) screen + 0x478);
    u32 tileBase = TileHandle_GetTileIndex(tileOwner, *((u32 *) tileOwner + 1));
    placement.tile = ((FrisbeeSymbolGraphics *) screen)->tileOffsets[symbol] + tileBase;
    placement.priority = 1;
    placement.mosaic = true;
    void * oam = HardwareContext_GetOamBuffer(screen);
    register const void * rawObjects asm("r0") = frame.objects;
    asm ("" : "+r" (rawObjects));
    register const void * objects asm("r1") = rawObjects;
    asm ("" : "+r" (objects));
    u32 count = objects != nullptr ? frame.count : 0;
    func_0805E99C(oam, objects, count, &placement);
}

struct FrisbeePaletteAllocation
{
    u32 allocatorContext;
    u32 handle;
};

EC SECTION(".text.frisbee.080579B4") void DrawFrisbeeSpriteList(
    void * hardware, SpriteAttributes const * objects, u32 count,
    SpriteFrameDrawOptions const * options, FrisbeePaletteAllocation * sprite_allocations)
{
    // Preserve the original register allocation and OAM bit packing.
    struct
    {
        SpriteAttributes object;
        void * hardware_context;
        SpriteAttributes const * end;
    } work;
    enum { SHAPE_SQUARE = 0, SHAPE_WIDE = 1, SCREEN_WIDTH = 240, SCREEN_HEIGHT = 160 };
    work.hardware_context = hardware;
    register SpriteFrameDrawOptions const * config asm("r8") = options;
    SpriteAttributes const * cursor = objects;
    SpriteAttributes const * limit = cursor + count;
    work.end = limit;
    if (cursor == limit)
        return;
    do
    {
        SpriteAttributes const * object = cursor;
        work.object = *object;
        u32 position_bits = work.object.words[0];
        register u32 x_shifted asm("r0") = position_bits << 7;
        asm ("" : "+r" (x_shifted));
        register int x asm("r3") = static_cast<i32>(x_shifted) >> 23;
        asm ("" : "+r" (x));
        SpriteAttributes * sprite_address = &work.object;
        int y = sprite_address->bits.y;
        register u32 shape_bits asm("r0") = (position_bits << 16) >> 30;
        asm ("" : "+r" (shape_bits));
        u32 shape = shape_bits;
        u32 size = position_bits >> 30;
        int width;
        int height;
        if (shape == SHAPE_SQUARE)
        {
            height = 8 << size;
            width = height;
        }
        else
        {
            u32 long_side = 8 << (((size + 1) >> 1) + 1);
            u32 short_side = 8;
            if (size != 1)
                short_side = long_side >> 1;
            if (shape != SHAPE_WIDE)
            {
                height = long_side;
                width = short_side;
            }
            else
            {
                height = short_side;
                width = long_side;
            }
        }

        u32 flip = config->flip;
        register u32 one_low asm("r1") = 1;
        asm ("" : "+r" (one_low));
        register u32 flip_bit asm("r10") = one_low;
        register u32 horizontal asm("r0") = flip_bit;
        asm ("" : "+r" (horizontal));
        horizontal &= flip;
        if (horizontal)
        {
            register int right asm("r0") = x + width;
            asm ("" : "+r" (right));
            x = -right;
            u32 packed_flip = work.object.words[0];
            u32 toggled = (packed_flip << 3) >> 31;
            u32 one = flip_bit;
            toggled ^= one;
            asm ("" : "+r" (toggled));
            toggled &= one;
            toggled <<= 28;
            u32 preserved = ~(1u << 28);
            preserved &= packed_flip;
            preserved |= toggled;
            work.object.words[0] = preserved;
        }
        u32 vertical = 2;
        vertical &= flip;
        if (vertical)
        {
            int bottom = y + height;
            y = -bottom;
            u32 packed_flip = work.object.words[0];
            u32 toggled = (packed_flip << 2) >> 31;
            u32 one = flip_bit;
            toggled ^= one;
            asm ("" : "+r" (toggled));
            toggled &= one;
            toggled <<= 29;
            u32 preserved = ~(1u << 29);
            preserved &= packed_flip;
            preserved |= toggled;
            work.object.words[0] = preserved;
        }

        SpriteFrameDrawOptions const * position = config;
        register int offset_x asm("r0");
        offset_x = position->offset_x;
        x += offset_x;
        register int offset_y asm("r0");
        offset_y = position->offset_y;
        y += offset_y;
        int right_edge = x + width;
        if (right_edge > 0 && x < SCREEN_WIDTH)
        {
            int bottom_edge = y + height;
            if (bottom_edge <= 0 || y >= SCREEN_HEIGHT)
                goto next_object;
            register u32 coordinate_mask asm("r0") = 0x1ff;
            x &= coordinate_mask;
            register u32 shifted_x asm("r2") = static_cast<u32>(x) << 16;
            asm ("" : "+r" (shifted_x));
            u32 x_mask = ~(0x1ffu << 16);
            register u32 x_preserve asm("r1") = x_mask;
            register u32 packed asm("r0") = work.object.words[0];
            packed = (packed & x_preserve) | shifted_x;
            u32 y_field = static_cast<u8>(y);
            register u32 y_mask asm("r1") = ~0xffu;
            packed = (packed & y_mask) | y_field;
            work.object.words[0] = packed;

            SpriteAttributes * source = &work.object;
            u32 tile_attrs = work.object.words[1];
            u32 palette_offset = ((tile_attrs << 16) >> 28) * sizeof(*sprite_allocations);
            register FrisbeePaletteAllocation * base asm("r3");
            base = sprite_allocations;
            asm ("" : "+r" (base));
            palette_offset += reinterpret_cast<uintptr_t>(base);
            // The first allocation belongs to the tiles; frame palette indices start after it.
            const unsigned first_palette_allocation = 1;
            FrisbeePaletteAllocation * allocation =
                reinterpret_cast<FrisbeePaletteAllocation *>(palette_offset) + first_palette_allocation;
            u32 palette = static_cast<u16>(ResourceHandle_GetIndex((ResourceHandleOwner *) allocation, allocation->handle));
            register u32 palette_bits asm("r1") = 15;
            palette &= palette_bits;
            palette <<= 12;
            register u32 palette_mask asm("r1") = ~(15u << 12);
            u32 final_tile_attrs = work.object.words[1];
            final_tile_attrs = (final_tile_attrs & palette_mask) | palette;
            register u32 tile asm("r0") = (final_tile_attrs << 22) >> 22;
            register SpriteFrameDrawOptions const * tile_config asm("r1") = config;
            register u32 tile_base asm("r1") = tile_config->tile_base;
            tile = ((tile + tile_base) << 22) >> 22;
            u32 tiles_and_priority = ~0x3ffu;
            tiles_and_priority &= final_tile_attrs;
            tiles_and_priority |= tile;
            register SpriteFrameDrawOptions const * priority_config asm("r2") = config;
            register u32 priority asm("r0") = priority_config->priority;
            register u32 priority_bits asm("r3") = 3;
            asm ("" : "+r" (priority_bits));
            priority &= priority_bits;
            priority <<= 10;
            u32 priority_mask = ~(3u << 10);
            tiles_and_priority = (tiles_and_priority & priority_mask) | priority;
            work.object.words[1] = tiles_and_priority;

            register SpriteFrameDrawOptions const * mode_config asm("r1") = config;
            u32 object_mode = mode_config->object_mode;
            object_mode &= priority_bits;
            object_mode <<= 10;
            u32 position_and_flags = work.object.words[0];
            position_and_flags &= priority_mask;
            position_and_flags |= object_mode;
            SpriteFrameDrawOptions const * flags_config = config;
            register u32 affine_mode asm("r2") = flags_config->affine_mode;
            register u32 affine_bits asm("r0") = 3;
            affine_mode &= affine_bits;
            affine_mode <<= 8;
            register u32 affine_mode_mask asm("r0") = ~(3u << 8);
            position_and_flags = (position_and_flags & affine_mode_mask) | affine_mode;
            register u32 mosaic asm("r2") = flags_config->mosaic;
            register u32 mosaic_bit asm("r3") = flip_bit;
            asm ("" : "+r" (mosaic_bit) : "r" (mosaic));
            mosaic &= mosaic_bit;
            mosaic <<= 12;
            register u32 mosaic_mask asm("r0") = ~(1u << 12);
            position_and_flags = (position_and_flags & mosaic_mask) | mosaic;
            work.object.words[0] = position_and_flags;

            SpriteOamBuffer * oam = static_cast<SpriteOamBuffer *>(HardwareContext_GetOamBuffer(work.hardware_context));
            u32 index = oam->sprite_count;
            if (index < 128)
            {
                SpriteAttributes * dest = oam->sprites + index;
                dest->words[0] = work.object.words[0];
                // The fourth halfword belongs to the affine matrix.
                reinterpret_cast<u16 *>(dest)[2] = reinterpret_cast<u16 const *>(source)[2];
                oam->sprite_count = index + 1;
            }
        }
    next_object:
        register u32 step asm("r0") = sizeof(*cursor);
        asm ("" : "+r" (step));
        cursor = reinterpret_cast<SpriteAttributes const *>(reinterpret_cast<u8 const *>(cursor) + step);
        register SpriteAttributes const * end asm("r1") = work.end;
        if (cursor == end)
            break;
    } while (true);
}

EC SECTION(".text.frisbee.08057DD8") FestivalResultsController * InitializeFrisbeeController(FestivalResultsController * controller, FestivalScene ** continuation, void * game, u8 kind)
{
    controller->vtable = vtable_unk_080E7960;
    controller->screen = InitializeFrisbeeScreen(operator new(0x23a8), game, kind);
    FestivalScene * next = *continuation;
    *continuation = nullptr;
    controller->continuation = next;
    return controller;
}

EC SECTION(".text.frisbee.08057E1C") void DestroyFrisbeeController(FestivalResultsController * controller, u32 flags)
{
    controller->vtable = vtable_unk_080E7960;
    FestivalScene * next = controller->continuation;
    if (next != nullptr) next->vtable->destroy(next, 3);
    FestivalResultsScreen * screen = controller->screen;
    if (screen != nullptr) screen->vtable->destroy(screen, 3);
    Scene_DestroyBase(controller, flags);
}

EC SECTION(".text.frisbee.08057E5C") FestivalScene ** RunFrisbeeController(FestivalScene ** result, FestivalResultsController * controller)
{
    FestivalScene * completed;
    RunFrisbeeScreen(&completed, controller->screen);
    if (completed != nullptr) completed->vtable->destroy(completed, 3);
    FestivalScene * next = controller->continuation;
    controller->continuation = nullptr;
    *result = next;
    return result;
}

struct __attribute__((packed, aligned(2))) HorseRaceBet
{
    i16 tickets;
    u8 padding02[0x2c - 2];
};

struct HorseRaceBettingState
{
    u8 padding00[0x140a];
    i16 selectedHorse;
    u8 padding140c[4];
    u32 funds;
    u32 remainingFunds;
    u8 padding1418[8];
    i16 totalTickets;
    u8 padding1422[0x1456 - 0x1422];
    HorseRaceBet bets[4];
};

inline u16 GetSelectedHorseTickets(HorseRaceBettingState * state)
{
    u32 offset = state->selectedHorse * sizeof(HorseRaceBet);
    asm ("" : "+r" (offset));
    u8 * base = (u8 *) state + offset;
    asm ("" : "+r" (base));
    return *(i16 *) (base + offsetof(HorseRaceBettingState, bets));
}

EC SECTION(".text.horse_race.08059780") i32 AdjustHorseRaceBet(HorseRaceBettingState * state, i32 change)
{
    typedef char HorseRaceBettingLayout[
        sizeof(HorseRaceBet) == 0x2c &&
        offsetof(HorseRaceBettingState, selectedHorse) == 0x140a &&
        offsetof(HorseRaceBettingState, funds) == 0x1410 &&
        offsetof(HorseRaceBettingState, remainingFunds) == 0x1414 &&
        offsetof(HorseRaceBettingState, totalTickets) == 0x1420 &&
        offsetof(HorseRaceBettingState, bets) == 0x1456 ? 1 : -1];
    state->totalTickets = 0;
    i32 horse = 0;
    register u32 selectedField asm("r2") = offsetof(HorseRaceBettingState, selectedHorse);
    asm ("" : : "r" (selectedField));
    register const i16 * selectedHorse asm("r4") = (const i16 *) ((u8 *) state + selectedField);
    asm ("" : "+r" (selectedHorse));
    for (; horse <= 3; ++horse)
    {
        if (horse != *selectedHorse)
            state->totalTickets += state->bets[horse].tickets;
    }
    register i32 maximum asm("r2") = (state->funds - 50 * state->totalTickets) / 50;
    asm ("" : "+r" (maximum));
    if (maximum > 99) maximum = 99;
    u16 tickets = GetSelectedHorseTickets(state);
    if ((i16) tickets == maximum && change > 0) tickets = 0;
    else if (tickets == 0 && change < 0) tickets = maximum;
    else
    {
        register i32 signedTickets asm("r0") = (i16) tickets;
        asm ("" : "+r" (signedTickets));
        tickets = signedTickets + change;
        if ((i16) tickets > maximum) tickets = maximum;
        if ((i16) tickets < 0) tickets = 0;
    }
    asm ("" : : "r" (maximum));
    register u16 finalTickets asm("r3") = tickets;
    asm ("" : : "r" (finalTickets));
    tickets = finalTickets;
    {
        register u32 selectedOffset asm("r2") = offsetof(HorseRaceBettingState, selectedHorse);
        asm ("" : "+r" (selectedOffset));
        register const i16 * selected asm("r0") = (i16 *) ((u8 *) state + selectedOffset);
        asm ("" : : "r" (selected));
        i32 selectedIndex = *selected;
        asm ("" : : "r" (selectedIndex), "m" (*selected), "r" (selectedOffset), "r" (selectedHorse), "r" (change));
        u32 offset = selectedIndex * sizeof(HorseRaceBet);
        asm ("" : "+r" (offset));
        u8 * base = (u8 *) state + offset;
        asm ("" : "+r" (base));
        register u32 ticketOffset asm("r1") = offsetof(HorseRaceBettingState, bets);
        asm ("" : "+r" (ticketOffset));
        *(i16 *) (base + ticketOffset) = tickets;
    }
    register u32 totalOffset asm("r7") = offsetof(HorseRaceBettingState, totalTickets);
    register i16 * total asm("r2") = (i16 *) ((u8 *) state + totalOffset);
    asm ("" : "+r" (total));
    u32 previousTickets = *(u16 *) total;
    register i32 selectedTickets asm("r0") = (i16) tickets;
    asm ("" : "+r" (selectedTickets) : "r" (previousTickets));
    *total = previousTickets + selectedTickets;
    register u32 * remaining asm("r4") = &state->remainingFunds;
    asm ("" : "+r" (remaining));
    totalOffset -= offsetof(HorseRaceBettingState, totalTickets) - offsetof(HorseRaceBettingState, funds);
    register u32 * funds asm("r3") = (u32 *) ((u8 *) state + totalOffset);
    asm ("" : "+r" (funds));
    *remaining = *funds - 50 * *total;
    return selectedTickets;
}

enum HorseRaceDialoguePhase
{
    HorseRaceDialogueStart,
    HorseRaceDialogueClosing,
    HorseRaceDialogueComplete,
    HorseRaceDialogueReady,
    HorseRaceDialogueChoosing,
    HorseRaceDialogueFinish
};

struct HorseRaceDialogueState
{
    u8 padding00[0x10];
    void * message;
    u8 messageState[0x140e - 0x14];
    u8 playerIsRacing;
    u8 padding140f[0x1424 - 0x140f];
    i16 page;
    u8 padding1426[3];
    u8 phase;
    u8 exitRequested;
    u8 padding142b[0x149e - 0x142b];
    i16 timer;
    u8 padding14a0[0x40];
    u32 substitutions[1];
};

EC const char gUnk_080FAA40[], gUnk_080FAA5C[], gUnk_080FAA60[], gUnk_080FAA64[], gUnk_080FAA74[], gUnk_080FAA88[], gUnk_080FAAA4[], gUnk_080FAACC[], gUnk_080FAAE0[], gUnk_080FAAFC[], gUnk_080FAB94[], gUnk_080FABE0[], gUnk_080FAC24[], gUnk_080FAC8C[], gUnk_080FAD08[], gUnk_080FAD20[], gUnk_080FAD28[], gUnk_080FAD34[], gUnk_080FAD50[], gUnk_080FAD94[], gUnk_080FADDC[], gUnk_080FAE00[];

EC SECTION(".text.horse_race.08059878") void UpdateHorseRaceDialogue(HorseRaceDialogueState * state)
{
    typedef char HorseRaceDialogueLayout[
        offsetof(HorseRaceDialogueState, messageState) == 0x14 &&
        offsetof(HorseRaceDialogueState, page) == 0x1424 &&
        offsetof(HorseRaceDialogueState, phase) == 0x1429 &&
        offsetof(HorseRaceDialogueState, exitRequested) == 0x142a &&
        offsetof(HorseRaceDialogueState, timer) == 0x149e &&
        offsetof(HorseRaceDialogueState, substitutions) == 0x14e0 ? 1 : -1];
    void * message = state->message;
    void * input = HardwareContext_GetState(state);
    void * oam = HardwareContext_GetOamBuffer(state);
    void * display = HardwareContext_GetDisplayRegisters(state);
    void * frames = HardwareContext_GetFrameTasks(state);
    void * vblank = HardwareContext_GetVBlankTasks(state);
    register void * messageState asm("r1") = state->messageState;
    asm ("" : "+r" (messageState) : "r" (frames), "r" (vblank));
    switch (UpdateMessageWindow(message, input, oam, display, frames, vblank, messageState))
    {
    case 0:
        if (state->phase == HorseRaceDialogueStart)
        {
            OpenMessageWindow(state->message);
            state->phase = HorseRaceDialogueReady;
        }
        else state->phase = HorseRaceDialogueComplete;
        break;
    case 3:
        if (state->phase == HorseRaceDialogueFinish)
        {
            CloseMessageWindow(state->message);
            state->phase = HorseRaceDialogueClosing;
        }
        else if (state->phase == HorseRaceDialogueChoosing)
        {
            i32 choice = GetMessageWindowSelection(state->message);
            state->phase = HorseRaceDialogueReady;
            switch (state->page)
            {
            case 2:
                if (choice == 1) { state->exitRequested = 0; state->page = 3; }
                else if (choice == 2) { state->exitRequested = 1; state->page = 4; }
                break;
            case 7:
                if (choice == 1) { state->exitRequested = 0; state->page = 8; }
                else if (choice == 2) { state->exitRequested = 1; state->page = 9; }
                break;
            case 14:
                if (choice == 1) state->page = 15;
                else if (choice == 2) state->page = 21;
                break;
            case 20:
                if (choice == 1) state->page = 21;
                else if (choice == 2) state->page = 15;
                break;
            }
        }
        else if (state->phase == HorseRaceDialogueReady)
        {
            register u8 * dialoguePhase asm("r4") = &state->phase;
            *dialoguePhase = HorseRaceDialogueFinish;
            register void * window asm("r0");
            register const char * text asm("r1");
            register const char * firstChoice asm("r2");
            register const char * secondChoice asm("r3");
            switch ((u32) (i16) (state->page - 2))
            {
            case 0:
                window = state->message; text = gUnk_080FAA40;
                firstChoice = gUnk_080FAA5C; secondChoice = gUnk_080FAA60;
                asm ("" : "+r" (window), "+r" (text), "+r" (firstChoice), "+r" (secondChoice));
                goto showChoices;
            case 1:
                window = state->message; text = gUnk_080FAA64;
                goto showTextWithTemporaryOffset;
            case 2:
                window = state->message; text = gUnk_080FAA74;
                goto showTextWithSavedOffset;
            case 5:
                window = state->message; text = gUnk_080FAA88;
                firstChoice = gUnk_080FAA5C; secondChoice = gUnk_080FAA60;
                asm ("" : "+r" (window), "+r" (text), "+r" (firstChoice), "+r" (secondChoice));
                goto showChoices;
            case 6:
            {
                u32 playerFlag = state->playerIsRacing;
                asm ("" : : "r" (playerFlag), "r" (dialoguePhase));
                if (playerFlag == 0)
                {
                    window = state->message; text = gUnk_080FAAA4;
                    goto showTextWithTemporaryOffset;
                }
                else
                {
                    window = state->message; text = gUnk_080FAAA4;
                    goto showTextWithSavedOffset;
                }
                break;
            }
            case 7:
                window = state->message; text = gUnk_080FAACC;
                goto showTextWithTemporaryOffset;
            case 12:
                window = state->message; text = gUnk_080FAAE0;
                firstChoice = gUnk_080FAA5C; secondChoice = gUnk_080FAA60;
                asm ("" : "+r" (window), "+r" (text), "+r" (firstChoice), "+r" (secondChoice));
                goto showChoices;
            case 13:
                SetMessageWindowTextSubstitutions(state->message, gUnk_080FAAFC, state->substitutions);
                state->page = 16; state->phase = HorseRaceDialogueReady;
                break;
            case 14:
                SetMessageWindowTextSubstitutions(state->message, gUnk_080FAB94, state->substitutions);
                state->page = 17; state->phase = HorseRaceDialogueReady;
                break;
            case 15:
                SetMessageWindowTextSubstitutions(state->message, gUnk_080FABE0, state->substitutions);
                state->timer = 120; state->page = 18; state->phase = HorseRaceDialogueReady;
                break;
            case 16:
                SetMessageWindowTextSubstitutions(state->message, gUnk_080FAC24, state->substitutions);
                state->timer = 60; state->page = 19; state->phase = HorseRaceDialogueReady;
                break;
            case 17:
                SetMessageWindowTextSubstitutions(state->message, gUnk_080FAC8C, state->substitutions);
                state->timer = 255; state->page = 20; state->phase = HorseRaceDialogueReady;
                break;
            case 18:
                window = state->message; text = gUnk_080FAD08;
                firstChoice = gUnk_080FAD20; secondChoice = gUnk_080FAD28;
            showChoices:
                asm ("" : "+r" (window), "+r" (text), "+r" (firstChoice), "+r" (secondChoice));
                {
                    register u32 substitutionOffset asm("r4") = offsetof(HorseRaceDialogueState, substitutions);
                    asm ("" : "+r" (substitutionOffset));
                    register void * substitutions asm("r5") = (u8 *) state + substitutionOffset;
                    asm ("" : "+r" (substitutions));
                    ConfigureMessageWindowPromptChoices(window, text, firstChoice, secondChoice, 0, 0, substitutions);
                }
                {
                    register u32 phaseOffset asm("r0") = offsetof(HorseRaceDialogueState, phase);
                    asm ("" : "+r" (phaseOffset));
                    register u8 * phaseAddress asm("r1") = (u8 *) state + phaseOffset;
                    asm ("" : "+r" (phaseAddress));
                    *phaseAddress = HorseRaceDialogueChoosing;
                }
                break;
            case 19:
                window = state->message; text = gUnk_080FAD34;
                goto showTextWithTemporaryOffset;
            case 20:
                window = state->message; text = gUnk_080FAD50;
                goto showTextWithSavedOffset;
            case 24:
                window = state->message; text = gUnk_080FAD94;
            showTextWithTemporaryOffset:
            {
                register u32 offset asm("r3") = offsetof(HorseRaceDialogueState, substitutions);
                asm ("" : "+r" (offset));
                SetMessageWindowTextSubstitutions(window, text, (u8 *) state + offset);
                break;
            }
            case 28:
                window = state->message; text = gUnk_080FADDC;
            showTextWithSavedOffset:
            {
                register u32 offset asm("r4") = offsetof(HorseRaceDialogueState, substitutions);
                asm ("" : "+r" (offset));
                SetMessageWindowTextSubstitutions(window, text, (u8 *) state + offset);
                break;
            }
            case 31:
            {
                window = state->message; text = gUnk_080FAE00;
                asm ("" : "+r" (window), "+r" (text));
                register u32 offset asm("r3") = offsetof(HorseRaceDialogueState, substitutions);
                asm ("" : "+r" (offset));
                SetMessageWindowTextSubstitutions(window, text, (u8 *) state + offset);
                break;
            }
            }
        }
        break;
    case 1: case 2: case 4: case 5: case 6:
        break;
    }
}

struct FrisbeeDogActionState
{
    u8 padding00[8];
    void * game;
    u8 padding0c[0x2264 - 0xc];
    i16 gaugeLimit;
    i16 affection;
    u8 padding2268[8];
    i32 throwDistance;
    u8 padding2274[0x22d8 - 0x2274];
    i16 gaugeY;
    u8 padding22da[2];
    u8 gaugeLimitY;
    u8 padding22dd[0x2324 - 0x22dd];
    u8 scoreDisplayMode;
    u8 padding2325;
    u8 distraction;
};

EC const u8 gUnk_080FA246[], gUnk_080FA264[], gUnk_080FA2E8[];

inline u32 FindFrisbeeRewardSlot(void * game)
{
    return ((Rucksack *) ((u8 *) game + 0x1c38))->GetFirstFreeItemSlot();
}

EC SECTION(".text.frisbee.08054D34") u32 ChooseFrisbeeDogAction(FrisbeeDogActionState * state)
{
    typedef char CheckFrisbeeDogActionLayout[
        offsetof(FrisbeeDogActionState, game) == 8 &&
        offsetof(FrisbeeDogActionState, gaugeLimit) == 0x2264 &&
        offsetof(FrisbeeDogActionState, affection) == 0x2266 &&
        offsetof(FrisbeeDogActionState, throwDistance) == 0x2270 &&
        offsetof(FrisbeeDogActionState, gaugeY) == 0x22d8 &&
        offsetof(FrisbeeDogActionState, gaugeLimitY) == 0x22dc &&
        offsetof(FrisbeeDogActionState, scoreDisplayMode) == 0x2324 &&
        offsetof(FrisbeeDogActionState, distraction) == 0x2326 ? 1 : -1];
    u32 action = 0;
    i16 signedAffectionLevel;
    if (state->scoreDisplayMode == 0)
    {
        u16 affectionLevel = state->affection ? (state->affection - 1) / 50 : 0;
        signedAffectionLevel = (i16) affectionLevel;
        asm volatile("" : : : "r0", "r1", "r2", "r3", "r4", "r5");
        u8 distractionValue = state->distraction;
        u8 distraction = 5;
        if (distractionValue <= 5) distraction = distractionValue;
        u8 chance = gUnk_080FA246[distraction + signedAffectionLevel * 6];
        if (chance > rand() % 100)
        {
            state->distraction = 5;
            return 6;
        }
    }
    if (state->gaugeY == 143) return 7;
    register i32 chance asm("r4");
    if (state->gaugeY > state->gaugeLimitY) chance = 100;
    else if (state->gaugeY > state->gaugeLimitY - 8) chance = 70;
    else
    {
        register i32 lowerLimit asm("r0") = state->gaugeLimitY - 16;
        asm("" : "+r"(lowerLimit));
        chance = 0;
        if (state->gaugeY > lowerLimit) chance = 30;
    }
    asm("" : "+r"(chance));
    u16 gaugeBand = (state->gaugeY - 48) / 8;
    u16 trainingLevel = state->gaugeLimit ? (state->gaugeLimit - 1) / 25 + 1 : 0;
    if (chance > rand() % 100)
    {
        switch (gUnk_080FA2E8[(i16) trainingLevel + 11 * (i16) gaugeBand])
        {
        case 1: action = 1; break;
        case 2: action = 2; break;
        case 3:
        {
            i32 roll = rand() % 100;
            action = 2;
            if (roll <= 69) action = 1;
            break;
        }
        }
        if (state->scoreDisplayMode == 0 && FindFrisbeeRewardSlot(state->game) != (u32) -1 && state->throwDistance > 299 && state->gaugeLimit > 100 && rand() % 100 <= 4)
            action = 8;
    }
    else
    {
        switch (gUnk_080FA264[(i16) trainingLevel + 11 * (i16) gaugeBand])
        {
        case 1: action = 3; break;
        case 2: action = 5; break;
        case 3:
        {
            i32 roll = rand() % 100;
            action = 4;
            if (roll <= 69) action = 3;
            break;
        }
        }
    }
    return action;
}

EC DmaTransferQueue * HardwareContext_GetDmaQueue(void *);
EC void * func_080D3BC0(u32);

inline const u32 * SelectFrisbeeQueueGrowthSize(u32 size, u32 count, const u32 * sizeAddress, const u32 * countAddress)
{
    return size < count ? countAddress : sizeAddress;
}

inline void InsertFrisbeeDmaCommands(DmaTransferQueue * queue, DmaCommand * insertionPoint, const DmaCommand * command)
{
    u32 size, count;
    DmaCommand * savedAllocation;
    asm("" : "=m"(size), "=m"(count), "=m"(savedAllocation));
    register DmaCommand * position asm("r10") = insertionPoint;
    asm("" : "+r"(position) : : "memory");
    count = 1;
    register DmaCommand * begin asm("r1") = queue->begin;
    asm("" : "+r"(begin));
    register DmaCommand * previousEnd asm("r7") = position;
    asm("" : "+r"(previousEnd));
    register i32 difference asm("r0") = (u8 *) previousEnd - (u8 *) begin;
    asm("" : "+r"(difference));
    register u32 cachedSize asm("r4") = difference >> 4;
    asm("" : "+r"(cachedSize));
    size = cachedSize;
    register const u32 * increment asm("r2") = &count;
    asm("" : "+r"(increment));
    register const u32 * growth asm("r0") = &size;
    asm("" : "+r"(growth));
    growth = SelectFrisbeeQueueGrowthSize(cachedSize, 1, growth, increment);
    asm("" : "+r"(growth));
    register u32 capacity asm("r0") = cachedSize + *growth;
    asm("" : "+r"(capacity));
    register u32 bytes asm("r8");
    DmaCommand * allocation;
    if (capacity)
    {
        register u32 allocationBytes asm("r4") = capacity * sizeof(DmaCommand);
        asm("" : "+r"(allocationBytes));
        allocation = (DmaCommand *) malloc(allocationBytes);
        bytes = allocationBytes;
        asm("" : "+r"(bytes));
        if (!allocation) allocation = (DmaCommand *) func_080D3BC0(bytes);
        begin = queue->begin;
    }
    else
    {
        allocation = 0;
        bytes = 0;
        asm("" : "+r"(bytes));
    }
    register DmaCommand * allocated asm("r4") = allocation;
    asm("" : "+r"(allocated));
    savedAllocation = allocated;
    asm("" : "+m"(savedAllocation));
    register DmaCommand * input asm("r2") = begin;
    asm("" : "+r"(input));
    DmaCommand * cursor;
    {
        register DmaCommand * cursorRegister asm("r3") = allocated;
        asm("" : "=r"(cursor) : "0"(cursorRegister));
    }
    asm volatile("" : : : "r4");
    while (input != position)
    {
        asm("" : "+r"(cursor), "+r"(input));
        if (cursor) *cursor = *input;
        asm("" : "+r"(cursor), "+r"(input));
        ++input;
        ++cursor;
    }
    register DmaCommand * output asm("r4") = cursor;
    asm("" : "+r"(output));
    register u32 insertCount asm("r0") = count;
    asm("" : "+r"(insertCount));
    if (insertCount == 1)
    {
        if (output)
        {
            register DmaCommand * destination asm("r0") = output;
            asm("" : "+r"(destination));
            register const DmaCommand * source asm("r1") = command;
            asm("" : "+r"(source));
            asm volatile("" : : : "r5", "r7");
            *destination = *source;

        }
        ++output;
    }
    else
    {
        u32 remaining;
        {
            register u32 remainingRegister asm("r3") = insertCount;
            asm("" : "=r"(remaining) : "0"(remainingRegister));
        }
        DmaCommand * cursor;
        {
            register DmaCommand * cursorRegister asm("r2") = output;
            asm("" : "=r"(cursor) : "0"(cursorRegister));
        }
        asm volatile("" : : : "r0", "r1", "r4", "r5", "r7");
        while (remaining)
        {
            asm("" : "+r"(remaining), "+r"(cursor));
            if (cursor) *cursor = *command;
            asm("" : "+r"(remaining), "+r"(cursor));
            --remaining;
            ++cursor;
        }
        output = cursor;
    }
    register DmaCommand * oldEnd asm("r2") = queue->end;
    asm("" : "+r"(oldEnd));
    DmaCommand * oldBegin;
    {
        register DmaCommand * oldBeginRegister asm("r1") = queue->begin;
        asm("" : "=r"(oldBegin) : "0"(oldBeginRegister));
    }
    register DmaCommand * item asm("r0") = oldBegin;
    if (oldBegin != oldEnd) do
    {
        item->~DmaCommand();
        ++item;
    } while (item != oldEnd);
    asm("" : "+r"(oldBegin));
    if (oldBegin) free(oldBegin);
    register u8 * capacityAddress asm("r0") = (u8 *) savedAllocation;
    asm("" : "+r"(capacityAddress));
    capacityAddress += bytes;
    asm("" : "+r"(capacityAddress));
    register DmaCommand * newBegin asm("r7") = savedAllocation;
    asm("" : "+r"(newBegin));
    queue->begin = newBegin;
    queue->end = output;
    queue->capacity_end = (DmaCommand *) capacityAddress;
}

inline void AppendFrisbeeDmaCommand(DmaTransferQueue * queue, const DmaCommand * command)
{
    DmaCommand * position;
    {
        register DmaCommand * positionRegister asm("r1") = queue->end;
        asm("" : "=r"(position) : "0"(positionRegister));
    }
    if (position != queue->capacity_end)
    {
        if (position)
        {
            DmaCommand * destination;
            {
                register DmaCommand * destinationRegister asm("r0") = position;
                asm("" : "=r"(destination) : "0"(destinationRegister));
            }
            const DmaCommand * source;
            {
                register const DmaCommand * sourceRegister asm("r1") = command;
                asm("" : "=r"(source) : "0"(sourceRegister));
            }
            register u32 argumentRegisterReserve asm("r2");
            asm volatile("" : "=r"(argumentRegisterReserve));
            *destination = *source;
            asm volatile("" : : "r"(argumentRegisterReserve));
        }
        ++queue->end;
    }
    else InsertFrisbeeDmaCommands(queue, position, command);
}

EC SECTION(".text.frisbee.080550AC") void UploadFrisbeeBackground(void * inputScreen, i32 gaugeLimit)
{
    register void * screen asm("r5") = inputScreen;
    asm("" : "+r"(screen));
    register i32 row asm("r4") = 17;
    asm("" : "+r"(row));
    if (gaugeLimit > 0)
    {
        register u32 topLeft asm("r3") = 0x3046;
        asm("" : "+r"(topLeft));
        register u32 topRight asm("r2") = 0x3047;
        asm("" : "+r"(topRight));
        register u32 topOffset asm("r6") = 0x219e;
        asm("" : "+r"(topOffset));
        register u16 * column asm("r0") = (u16 *) ((u8 *) screen + topOffset);
        asm("" : "+r"(column));
        do
        {
            column[0] = topLeft;
            column[1] = topRight;
            gaugeLimit -= 25;
            column -= 32;
            --row;
        } while (gaugeLimit > 0);
    }
    register u32 cursorY asm("r0") = row * 8 + 8;
    asm("" : "+r"(cursorY));
    register u32 cursorOffset asm("r7") = 0x22dc;
    asm("" : "+r"(cursorOffset));
    register u8 * cursorField asm("r1") = (u8 *) screen + cursorOffset;
    asm("" : "+r"(cursorField));
    *cursorField = cursorY;
    register u32 rowOffset asm("r1") = row * 64;
    asm("" : "+r"(rowOffset));
    register u32 mapOffset asm("r6") = 0x1d5e;
    asm("" : "+r"(mapOffset));
    register u16 * left asm("r3") = (u16 *) ((u8 *) screen + mapOffset);
    asm("" : "+r"(left));
    {
        register u16 * destination asm("r2") = (u16 *) ((u8 *) left + rowOffset);
        asm("" : "+r"(destination));
        register u32 tile asm("r0") = 0x304a;
        asm("" : "+r"(tile));
        *destination = tile;
    }
    register u32 rightOffset asm("r0") = 0x1d60;
    asm("" : "+r"(rightOffset));
    register u16 * right asm("r2") = (u16 *) ((u8 *) screen + rightOffset);
    asm("" : "+r"(right));
    register u16 * rightDestination asm("r1") = (u16 *) ((u8 *) right + rowOffset);
    asm("" : "+r"(rightDestination));
    register u32 borderTile asm("r0") = 0x304b;
    asm("" : "+r"(borderTile));
    *rightDestination = borderTile;
    --row;
    register u32 lowerOffset asm("r1") = row * 64;
    asm("" : "+r"(lowerOffset));
    left = (u16 *) ((u8 *) left + lowerOffset);
    borderTile -= 3;
    asm("" : "+r"(borderTile));
    *left = borderTile;
    right = (u16 *) ((u8 *) right + lowerOffset);
    ++borderTile;
    asm("" : "+r"(borderTile));
    *right = borderTile;
    --row;
    if (row > 5)
    {
        register u32 stemLeft asm("r2") = 0x3044;
        asm("" : "+r"(stemLeft));
        register u32 stemRight asm("r1") = 0x3045;
        asm("" : "+r"(stemRight));
        register u32 offset asm("r0") = row * 64;
        asm("" : "+r"(offset));
        offset += mapOffset;
        asm("" : "+r"(offset));
        register u16 * column asm("r0") = (u16 *) (offset + (u32) screen);
        asm("" : "+r"(column));
        do
        {
            column[0] = stemLeft;
            column[1] = stemRight;
            column -= 32;
            --row;
        } while (row > 5);
    }
    register DmaTransferQueue * queue asm("r6") = HardwareContext_GetDmaQueue(screen);
    asm("" : "+r"(queue));
    DmaCommand command;
    register u32 sourceOffset asm("r2") = 0x1d5a;
    asm("" : "+r"(sourceOffset));
    register u8 * source asm("r1") = (u8 *) screen + sourceOffset;
    asm("" : "+r"(source));
    register DmaCommand * destination asm("r0") = &command;
    asm("" : "+r"(destination));
    register void * vram asm("r2") = (void *) 0x0600f000;
    asm("" : "+r"(vram));
    DmaCommand_InitializeCopy(destination, source, vram, 0x500);
    AppendFrisbeeDmaCommand(queue, &command);
}

struct FestivalResultsRunState
{
    u8 padding0000[0x8b8];
    u16 scrollY;
    u16 padding08ba;
    i32 phase;
};

struct FestivalResultsDisplayState
{
    u8 padding00[0x16];
    u16 background1ScrollY;
    u8 padding18[0x50 - 0x18];
    u16 blendControl;
};

struct FestivalFadeTask;
struct FestivalFadeTaskVtable
{
    u32 header[2];
    bool (*run)(FestivalFadeTask *);
    void (*destroy)(FestivalFadeTask *, u32);
    void (*append)(void *, FestivalFadeTask *);
};

EC FestivalFadeTaskVtable gDisplayFadeTaskVtable;
EC void DisplayFade_Initialize(void *, void *);
EC void DisplayFade_StartIn(void *, u32, u32, u32);
EC void DisplayFade_StartOut(void *, u32, u32, u32);
struct FrisbeeDisplayRegisters;
EC FrisbeeDisplayRegisters * HardwareContext_GetDisplayRegisters(void *);
EC void * HardwareContext_GetFrameTasks(void *);
EC void HardwareContext_ForceBlank(void *);
EC void HardwareContext_CommitFrame(void *);
EC void HardwareContext_UpdateKeys(void *);
EC u32 HardwareContext_GetHeldKeys(void *);
EC u32 HardwareContext_GetPressedKeys(void *);
EC void AudioPlayer_StartSong(void *, u32);
EC void LoadFestivalResultsGraphics(void *);
EC void DrawFestivalResultsFrame(void *);

struct FestivalFadeTask
{
    void * previous;
    void * next;
    FestivalFadeTaskVtable * vtable;
    void * fade;

    FestivalFadeTask(void * registers, u32 & initialPhase)
    {
        u32 initialValue = 0;
        asm("" : "+r"(initialValue));
        initialPhase = initialValue;
        previous = (void *) initialValue;
        next = (void *) initialValue;
        vtable = &gDisplayFadeTaskVtable;
        DisplayFade_Initialize(&fade, registers);
    }
};

struct FestivalFadeOwner
{
    FestivalFadeTask * volatile task;
    FestivalFadeOwner(FestivalFadeTask * task) : task(task) {}
    ~FestivalFadeOwner()
    {
        FestivalFadeTask * owned = task;
        if (owned) owned->vtable->destroy(owned, 3);
    }
};

inline FestivalFadeTask * CreateFestivalFade(void * screen, u32 & initialPhase)
{
    return new FestivalFadeTask(HardwareContext_GetDisplayRegisters(screen), initialPhase);
}

inline bool IsFestivalFadeScheduled(FestivalFadeTask * task)
{
    return task->previous != 0;
}

inline void AppendFestivalFade(void * tasks, const FestivalFadeOwner & fade)
{
    FestivalFadeTask * node = (FestivalFadeTask *) tasks;
    register FestivalFadeTaskVtable * table asm("r2") = node->vtable;
    asm("" : "+r"(table));
    table->append(tasks, fade.task);
}

inline u32 ReadFestivalHeld(void * state, u32 mask)
{
    register u32 keys asm("r0") = HardwareContext_GetHeldKeys(state);
    asm("" : "+r"(keys));
    register u32 bit asm("r1") = mask;
    asm("" : "+r"(bit));
    keys &= bit;
    asm("" : "+r"(keys));
    return keys;
}
inline u32 ReadFestivalPressed(void * state, u32 mask)
{
    register u32 keys asm("r0") = HardwareContext_GetPressedKeys(state);
    asm("" : "+r"(keys));
    register u32 bit asm("r1") = mask;
    asm("" : "+r"(bit));
    keys &= bit;
    asm("" : "+r"(keys));
    return keys;
}

EC SECTION(".text.festival_results.08051504") FestivalRunResult RunFestivalResultsScreen(FestivalResultsScreen * inputScreen)
{
    asm volatile("" : : : "r8", "r10");
    FestivalResultsRunState * state = (FestivalResultsRunState *) inputScreen;
    volatile u16 settingScratch;
    HardwareContext_ForceBlank(state);
    register FestivalResultsDisplayState * display asm("r0") = (FestivalResultsDisplayState *) HardwareContext_GetDisplayRegisters(state);
    asm("" : "+r"(display));
    {
        register volatile u16 * scratch asm("r1") = &settingScratch;
        asm("" : "+r"(scratch));
        register u32 value asm("r2") = 0x3f;
        asm("" : "+r"(value));
        *scratch = value;
        display->blendControl = value;
    }
    u32 initialPhase;
    FestivalFadeOwner fade = CreateFestivalFade(state, initialPhase);
    LoadFestivalResultsGraphics(state);
    {
        register FestivalFadeTask * task asm("r0") = fade.task;
        asm("" : "+r"(task));
        register u32 mask asm("r1") = 0x889;
        asm("" : "+r"(mask));
        DisplayFade_StartIn(&task->fade, mask, 1, 1);
    }
    AppendFestivalFade(HardwareContext_GetFrameTasks(state), fade);
    state->phase = initialPhase;
    bool done = false;
    do
    {
        HardwareContext_CommitFrame(state);
        HardwareContext_UpdateKeys(state);
        switch (state->phase)
        {
        case 0:
            if (!IsFestivalFadeScheduled(fade.task)) state->phase = 1;
            break;
        case 1:
        {
            u8 down = HardwareContext_GetHeldKeys(state) & 0x80;
            if (down)
            {
                state->scrollY += 4;
                if ((i16) state->scrollY > 32) state->scrollY = 32;
            }
            else if (ReadFestivalHeld(state, 0x40))
            {
                state->scrollY -= 4;
                if ((i16) state->scrollY < 0) state->scrollY = down;
            }
            bool close = false;
            if (ReadFestivalPressed(state, 2) || ReadFestivalPressed(state, 8)) close = true;
            if (close)
            {
                AudioPlayer_StartSong((u8 *) state + 0xc, 0xc6);
                state->phase = 2;
            }
            display = (FestivalResultsDisplayState *) HardwareContext_GetDisplayRegisters(state);
            settingScratch = state->scrollY;
            display->background1ScrollY = state->scrollY;
            break;
        }
        case 2:
            DisplayFade_StartOut(&fade.task->fade, 0x889, 1, 1);
            AppendFestivalFade(HardwareContext_GetFrameTasks(state), fade);
            state->phase = 3;
            break;
        case 3:
            if (!IsFestivalFadeScheduled(fade.task)) done = true;
            break;
        }
        DrawFestivalResultsFrame(state);
    } while (!done);
    return FestivalRunResult();
}

#if defined(NONMATCHING) && NONMATCHING != 0

struct FestivalResultsTextSize
{
    u16 width;
    u16 height;

    FestivalResultsTextSize(u16 width, u16 height) : width(width), height(height) {}
};

template <unsigned Size> struct FestivalResultsTextBuffer
{
    u32 fontPalette;
    u8 pixels[Size];
};

struct FestivalResultsAnimationVtable
{
    u32 inheritedEntries[4];
    void (*getFrame)(SpriteFrameView *, const SpriteAnimationSource *, u32);
};

EC u32 DrawMessageGlyphWithColors(FestivalResultsTextSize, void *, u32, u32, u32, u32, u32);
EC void DrawMessageTileStringWithColors(FestivalResultsTextSize, void *, u32, u32, const char *, u32, u32);
EC void FillMessageTiles(FestivalResultsTextSize, void *, u32);
EC void DrawMessageFrame(u16 *, u32, u32, u32, u32, u32, u32);
EC void * HardwareContext_GetOamBuffer(void *);
EC const void * gUnk_080F9F70;
EC u32 gUnk_080F9F74;
EC const void * gUnk_080F9F78;
EC const char gUnk_080F9F7C[][14];
EC const u16 gUnk_080FA12E[];
EC const char gUnk_080FA158[];

inline SpriteFrameView GetFestivalResultsAnimationFrame(const SpriteAnimator * animator)
{
    SpriteFrameView frame;
    const SpriteAnimationSource * source = animator->source;
    const FestivalResultsAnimationVtable * vtable = *(const FestivalResultsAnimationVtable * const *) source;
    vtable->getFrame(&frame, source, animator->clip.keyframes[animator->keyframe].frame);
    return frame;
}

EC SECTION(".text.festival_results.080516F0") void LoadFestivalResultsGraphics(void * memory)
{
    FestivalResultsInitializationState * screen = (FestivalResultsInitializationState *) memory;
    for (u32 layer = 0; layer < 4; ++layer)
    {
        HardwareContext_GetDisplayRegisters(screen)->scroll[layer][0] = 0;
        HardwareContext_GetDisplayRegisters(screen)->scroll[layer][1] = layer == 0 ? 4 : 0;
    }
    Dma3_Fill(0, (void *) 0x06007fe0, 0x20);
    for (u32 background = 0; background < 4; ++background)
        Dma3_Fill(~0u, (void *) (0x0600e000 + background * 0x800), 0x800);
    HardwareContext_GetDisplayRegisters(screen)->control = 0x1f40;
    HardwareContext_GetDisplayRegisters(screen)->backgroundControl[3] = 0x1c43;
    HardwareContext_GetDisplayRegisters(screen)->backgroundControl[2] = 0x1d41;
    HardwareContext_GetDisplayRegisters(screen)->backgroundControl[1] = 0x1e42;
    HardwareContext_GetDisplayRegisters(screen)->backgroundControl[0] = 0x1f40;
    Dma3_Copy(gUnk_080F9F70, (void *) 0x06000000, gUnk_080F9F74);
    Dma3_Fill(0x00030003, (void *) 0x0600e000, 0x800);
    DrawMessageFrame((u16 *) 0x0600e800, 0, 0, 32, 3, 0, 0);
    Dma3_Copy(gUnk_080F9F78, (void *) 0x05000000, 32);
    volatile u16 * textPalette = (volatile u16 *) 0x05000040;
    textPalette[0] = 0x03e0;
    textPalette[1] = 0;
    textPalette[2] = 0x4218;

    FestivalResultsTextBuffer<64> glyph;
    FestivalResultsTextBuffer<768> name;
    FestivalResultsTextBuffer<1728> footer;
    for (u32 symbol = 0; symbol < 13; ++symbol)
    {
        DrawMessageGlyphWithColors(FestivalResultsTextSize(1, 2), glyph.pixels, 0, 0, gUnk_080FA12E[symbol], 0, 1);
        Dma3_Copy(glyph.pixels, (void *) (0x06001800 + symbol * 64), 64);
    }
    Dma3_Fill(0x03ff03ff, screen->tilemap, 0x800);
    AnimalFestivalScore score;
    score.entryId = 0;
    score.score = 0;
    i32 rank = 0;
    i32 previousScore = 1000;
    for (u32 entry = 0; entry < 10; ++entry)
    {
        GetAnimalFestivalScore((const AnimalFestivalScore *) ((u8 *) screen->game + 0x2c4c), &score, entry);
        FillMessageTiles(FestivalResultsTextSize(12, 2), name.pixels, 0);
        const char * entryName = score.entryId == 0
            ? ((Animal *) ((u8 *) screen->game + 0x1c70))->GetName()
            : gUnk_080F9F7C[score.entryId];
        DrawMessageTileStringWithColors(FestivalResultsTextSize(12, 2), name.pixels, 0, 0, entryName, 0, 1);
        Dma3_Copy(name.pixels, (void *) (0x06002800 + entry * 0x300), 0x300);
        u32 row = entry * 2 + 4;
        u32 firstTile = 0x2140 + entry * 24;
        for (u32 column = 0; column < 12; ++column)
        {
            screen->tilemap[row][column + 7] = firstTile + column;
            screen->tilemap[row + 1][column + 7] = firstTile + column + 12;
        }
        // Equal scores share a rank; the next distinct score keeps its entry position.
        if (entry == 0 || (i16) score.score != previousScore)
        {
            rank = entry;
            previousScore = (i16) score.score;
        }
        FestivalResultsDigitSurface * digits = (FestivalResultsDigitSurface *) screen;
        if (rank == 9) DrawFestivalResultsDigit(digits, 2, row, 1);
        DrawFestivalResultsDigit(digits, 4, row, (rank + 1) % 10);
        DrawFestivalResultsDigit(digits, 1, row, 12);
        i16 totalScore = (i16) score.score;
        i16 hundreds = totalScore / 100;
        if (hundreds != 0) DrawFestivalResultsDigit(digits, 20, row, hundreds);
        i16 remainder = totalScore - hundreds * 100;
        i16 tens = remainder / 10;
        DrawFestivalResultsDigit(digits, 22, row, tens);
        DrawFestivalResultsDigit(digits, 24, row, 10);
        DrawFestivalResultsDigit(digits, 25, row, (i16) (remainder - tens * 10));
        DrawFestivalResultsDigit(digits, 27, row, 11);
    }
    Dma3_Copy(screen->tilemap, (void *) 0x0600f000, 0x800);
    Dma3_Fill(0x03ff03ff, screen->tilemap, 0x800);
    FillMessageTiles(FestivalResultsTextSize(27, 2), footer.pixels, 0);
    DrawMessageTileStringWithColors(FestivalResultsTextSize(27, 2), footer.pixels, 0, 0, gUnk_080FA158, 0, 1);
    Dma3_Copy(footer.pixels, (void *) 0x06002000, 0x6c0);
    for (u32 column = 0; column < 27; ++column)
    {
        screen->tilemap[1][column + 2] = 0x2100 + column;
        screen->tilemap[2][column + 2] = 0x211b + column;
    }
    Dma3_Copy(screen->tilemap, (void *) 0x0600f800, 0x800);
    SpriteFrameView frame = GetFestivalResultsAnimationFrame(&screen->sprites[0].animator);
    u32 palette = ResourceHandle_GetIndex((ResourceHandleOwner *) &screen->palettes, screen->palettes.handle);
    Dma3_Copy(frame.palette_bytes.data, (void *) (0x05000200 + palette * 32),
        frame.palette_bytes.data ? frame.palette_bytes.length : 0);
}

inline void DrawFestivalResultsSprite(FestivalResultsInitializationState * screen, u32 sprite, i16 y, u32 tileOffset)
{
    FestivalResultsAnimatedSprite * animatedSprite = &screen->sprites[sprite];
    AdvanceSpriteAnimator(&animatedSprite->animator);
    SpriteFrameView frame = GetFestivalResultsAnimationFrame(&animatedSprite->animator);
    SpriteFrameDrawOptions options = animatedSprite->options;
    options.offset_x = 232;
    options.offset_y = y;
    options.tile_base = TileHandle_GetTileIndex((TileHeapOwner *) &screen->tiles, screen->tiles.handle) + tileOffset;
    options.palette_base = ResourceHandle_GetIndex((ResourceHandleOwner *) &screen->palettes, screen->palettes.handle);
    options.priority = 1;
    options.mosaic = 1;
    DmaTransferQueue * queue = HardwareContext_GetDmaQueue(screen);
    u32 tile = TileHandle_GetTileIndex((TileHeapOwner *) &screen->tiles, screen->tiles.handle);
    DmaCommand command;
    DmaCommand_InitializeCopy(&command, frame.tile_bytes.data, (void *) (0x06010000 + (tile + tileOffset) * 32),
        frame.tile_bytes.data ? frame.tile_bytes.length : 0);
    AppendFrisbeeDmaCommand(queue, &command);
    SpriteOamBuffer * oam = (SpriteOamBuffer *) HardwareContext_GetOamBuffer(screen);
    DrawSpriteFrameObjects(oam, (const SpriteAttributes *) frame.objects.data,
        frame.objects.data ? frame.objects.length : 0, &options);
}

EC SECTION(".text.festival_results.08051D70") void DrawFestivalResultsFrame(void * memory)
{
    FestivalResultsInitializationState * screen = (FestivalResultsInitializationState *) memory;
    FestivalResultsRunState * state = (FestivalResultsRunState *) memory;
    if ((i16) state->scrollY > 0) DrawFestivalResultsSprite(screen, 0, 26, 0);
    if ((i16) state->scrollY <= 31) DrawFestivalResultsSprite(screen, 1, 152, 4);
}

#else

EC NAKED SECTION(".text.festival_results.080516F0") void LoadFestivalResultsGraphics(void *)
{
    asm_unified(
        "	push {r4, r5, r6, r7, lr}\n"
        "	mov r7, sl\n"
        "	mov r6, sb\n"
        "	mov r5, r8\n"
        "	push {r5, r6, r7}\n"
        "	ldr r4, .L080519B8 @ =0xFFFFF58C\n"
        "	add sp, r4\n"
        "	mov sl, r0\n"
        "	bl HardwareContext_GetDisplayRegisters\n"
        "	add r1, sp, #0xc\n"
        "	movs r4, #0\n"
        "	strh r4, [r1]\n"
        "	strh r4, [r0, #0x10]\n"
        "	mov r0, sl\n"
        "	bl HardwareContext_GetDisplayRegisters\n"
        "	add r2, sp, #0xc\n"
        "	movs r1, #4\n"
        "	strh r1, [r2]\n"
        "	strh r1, [r0, #0x12]\n"
        "	mov r0, sl\n"
        "	bl HardwareContext_GetDisplayRegisters\n"
        "	add r1, sp, #0xc\n"
        "	strh r4, [r1]\n"
        "	strh r4, [r0, #0x14]\n"
        "	mov r0, sl\n"
        "	bl HardwareContext_GetDisplayRegisters\n"
        "	add r1, sp, #0xc\n"
        "	strh r4, [r1]\n"
        "	strh r4, [r0, #0x16]\n"
        "	mov r0, sl\n"
        "	bl HardwareContext_GetDisplayRegisters\n"
        "	add r1, sp, #0xc\n"
        "	strh r4, [r1]\n"
        "	strh r4, [r0, #0x18]\n"
        "	mov r0, sl\n"
        "	bl HardwareContext_GetDisplayRegisters\n"
        "	add r1, sp, #0xc\n"
        "	strh r4, [r1]\n"
        "	strh r4, [r0, #0x1a]\n"
        "	mov r0, sl\n"
        "	bl HardwareContext_GetDisplayRegisters\n"
        "	add r1, sp, #0xc\n"
        "	strh r4, [r1]\n"
        "	strh r4, [r0, #0x1c]\n"
        "	mov r0, sl\n"
        "	bl HardwareContext_GetDisplayRegisters\n"
        "	add r1, sp, #0xc\n"
        "	strh r4, [r1]\n"
        "	strh r4, [r0, #0x1e]\n"
        "	ldr r1, .L080519BC @ =0x06007FE0\n"
        "	movs r0, #0\n"
        "	movs r2, #0x20\n"
        "	bl Dma3_Fill\n"
        "	movs r4, #1\n"
        "	rsbs r4, r4, #0\n"
        "	ldr r0, .L080519C0 @ =0x0600E000\n"
        "	mov r8, r0\n"
        "	movs r5, #0x80\n"
        "	lsls r5, r5, #4\n"
        "	adds r0, r4, #0\n"
        "	mov r1, r8\n"
        "	adds r2, r5, #0\n"
        "	bl Dma3_Fill\n"
        "	ldr r1, .L080519C4 @ =0x0600E800\n"
        "	mov sb, r1\n"
        "	adds r0, r4, #0\n"
        "	adds r2, r5, #0\n"
        "	bl Dma3_Fill\n"
        "	ldr r1, .L080519C8 @ =0x0600F000\n"
        "	adds r0, r4, #0\n"
        "	adds r2, r5, #0\n"
        "	bl Dma3_Fill\n"
        "	ldr r1, .L080519CC @ =0x0600F800\n"
        "	adds r0, r4, #0\n"
        "	adds r2, r5, #0\n"
        "	bl Dma3_Fill\n"
        "	mov r0, sl\n"
        "	bl HardwareContext_GetDisplayRegisters\n"
        "	add r1, sp, #0xc\n"
        "	movs r2, #0xfa\n"
        "	lsls r2, r2, #5\n"
        "	adds r4, r2, #0\n"
        "	strh r4, [r1]\n"
        "	movs r6, #0\n"
        "	strh r4, [r0]\n"
        "	mov r0, sl\n"
        "	bl HardwareContext_GetDisplayRegisters\n"
        "	add r2, sp, #0xc\n"
        "	ldr r3, .L080519D0 @ =0x00001C43\n"
        "	adds r1, r3, #0\n"
        "	strh r1, [r2]\n"
        "	strh r1, [r0, #0xe]\n"
        "	mov r0, sl\n"
        "	bl HardwareContext_GetDisplayRegisters\n"
        "	add r2, sp, #0xc\n"
        "	ldr r3, .L080519D4 @ =0x00001D41\n"
        "	adds r1, r3, #0\n"
        "	strh r1, [r2]\n"
        "	strh r1, [r0, #0xc]\n"
        "	mov r0, sl\n"
        "	bl HardwareContext_GetDisplayRegisters\n"
        "	add r2, sp, #0xc\n"
        "	ldr r3, .L080519D8 @ =0x00001E42\n"
        "	adds r1, r3, #0\n"
        "	strh r1, [r2]\n"
        "	strh r1, [r0, #0xa]\n"
        "	mov r0, sl\n"
        "	bl HardwareContext_GetDisplayRegisters\n"
        "	add r1, sp, #0xc\n"
        "	strh r4, [r1]\n"
        "	strh r4, [r0, #8]\n"
        "	ldr r0, .L080519DC @ =gUnk_080F9F70\n"
        "	ldr r0, [r0]\n"
        "	movs r1, #0xc0\n"
        "	lsls r1, r1, #0x13\n"
        "	ldr r2, .L080519E0 @ =gUnk_080F9F74\n"
        "	ldr r2, [r2]\n"
        "	bl Dma3_Copy\n"
        "	ldr r0, .L080519E4 @ =0x00030003\n"
        "	mov r1, r8\n"
        "	adds r2, r5, #0\n"
        "	bl Dma3_Fill\n"
        "	movs r0, #3\n"
        "	str r0, [sp]\n"
        "	str r6, [sp, #4]\n"
        "	str r6, [sp, #8]\n"
        "	mov r0, sb\n"
        "	movs r1, #0\n"
        "	movs r2, #0\n"
        "	movs r3, #0x20\n"
        "	bl DrawMessageFrame\n"
        "	ldr r0, .L080519E8 @ =gUnk_080F9F78\n"
        "	ldr r0, [r0]\n"
        "	movs r1, #0xa0\n"
        "	lsls r1, r1, #0x13\n"
        "	movs r2, #0x20\n"
        "	bl Dma3_Copy\n"
        "	ldr r1, .L080519EC @ =0x05000040\n"
        "	movs r4, #0xf8\n"
        "	lsls r4, r4, #2\n"
        "	adds r0, r4, #0\n"
        "	strh r0, [r1]\n"
        "	ldr r0, .L080519F0 @ =0x05000042\n"
        "	strh r6, [r0]\n"
        "	adds r1, #4\n"
        "	ldr r2, .L080519F4 @ =0x00004218\n"
        "	adds r0, r2, #0\n"
        "	strh r0, [r1]\n"
        "	movs r3, #0\n"
        "	mov sb, r3\n"
        "	ldr r7, .L080519F8 @ =0x00000A1C\n"
        "	add r7, sp\n"
        "	mov r4, sp\n"
        "	adds r4, #0x14\n"
        "	ldr r0, .L080519FC @ =0x00000A4C\n"
        "	add r0, sp\n"
        "	str r4, [r0]\n"
        "	movs r1, #0xa2\n"
        "	lsls r1, r1, #4\n"
        "	add r1, sp\n"
        "	ldr r2, .L08051A00 @ =0x00000A64\n"
        "	add r2, sp\n"
        "	str r1, [r2]\n"
        "	ldr r3, .L08051A04 @ =0x00000A24\n"
        "	add r3, sp\n"
        "	ldr r4, .L08051A08 @ =0x00000A68\n"
        "	add r4, sp\n"
        "	str r3, [r4]\n"
        "	mov r0, sp\n"
        "	adds r0, #0x58\n"
        "	ldr r1, .L08051A0C @ =0x00000A5C\n"
        "	add r1, sp\n"
        "	str r0, [r1]\n"
        "	movs r2, #0xa3\n"
        "	lsls r2, r2, #4\n"
        "	add r2, sp\n"
        "	ldr r3, .L08051A10 @ =0x00000A6C\n"
        "	add r3, sp\n"
        "	str r2, [r3]\n"
        "	ldr r4, .L08051A14 @ =0x00000A34\n"
        "	add r4, sp\n"
        "	movs r0, #0xa7\n"
        "	lsls r0, r0, #4\n"
        "	add r0, sp\n"
        "	str r4, [r0]\n"
        "	movs r1, #0xd7\n"
        "	lsls r1, r1, #2\n"
        "	add r1, sp\n"
        "	ldr r2, .L08051A18 @ =0x00000A54\n"
        "	add r2, sp\n"
        "	str r1, [r2]\n"
        "	mov r3, sp\n"
        "	adds r3, #0x1c\n"
        "	movs r4, #0xa5\n"
        "	lsls r4, r4, #4\n"
        "	add r4, sp\n"
        "	str r3, [r4]\n"
        "	movs r0, #1\n"
        "	mov r8, r0\n"
        "	ldr r5, .L08051A1C @ =0x06001800\n"
        "	adds r6, r7, #0\n"
        "	ldr r4, .L08051A20 @ =gUnk_080FA12E\n"
        ".L080518B0:\n"
        "	ldrh r1, [r4]\n"
        "	mov r2, r8\n"
        "	strh r2, [r6]\n"
        "	movs r3, #2\n"
        "	strh r3, [r7, #2]\n"
        "	ldr r0, [r6]\n"
        "	str r1, [sp]\n"
        "	movs r1, #0\n"
        "	str r1, [sp, #4]\n"
        "	mov r2, r8\n"
        "	str r2, [sp, #8]\n"
        "	add r1, sp, #0x14\n"
        "	movs r2, #0\n"
        "	movs r3, #0\n"
        "	bl DrawMessageGlyphWithColors\n"
        "	ldr r3, .L080519FC @ =0x00000A4C\n"
        "	add r3, sp\n"
        "	ldr r0, [r3]\n"
        "	adds r1, r5, #0\n"
        "	movs r2, #0x40\n"
        "	bl Dma3_Copy\n"
        "	adds r5, #0x40\n"
        "	adds r4, #2\n"
        "	movs r0, #1\n"
        "	add sb, r0\n"
        "	mov r1, sb\n"
        "	cmp r1, #0xc\n"
        "	ble .L080518B0\n"
        "	ldr r0, .L08051A24 @ =0x03FF03FF\n"
        "	mov r4, sl\n"
        "	adds r4, #0xb8\n"
        "	movs r2, #0x80\n"
        "	lsls r2, r2, #4\n"
        "	adds r1, r4, #0\n"
        "	bl Dma3_Fill\n"
        "	movs r1, #0\n"
        "	movs r0, #0xa2\n"
        "	lsls r0, r0, #4\n"
        "	add r0, sp\n"
        "	strb r1, [r0]\n"
        "	ldr r2, .L08051A00 @ =0x00000A64\n"
        "	add r2, sp\n"
        "	ldr r2, [r2]\n"
        "	strh r1, [r2, #2]\n"
        "	ldr r3, .L08051A28 @ =0x00000A38\n"
        "	add r3, sp\n"
        "	str r1, [r3]\n"
        "	movs r0, #0xfa\n"
        "	lsls r0, r0, #2\n"
        "	ldr r1, .L08051A2C @ =0x00000A3C\n"
        "	add r1, sp\n"
        "	str r0, [r1]\n"
        "	movs r2, #0\n"
        "	mov r8, r2\n"
        "	ldr r3, .L08051A30 @ =0x00000A44\n"
        "	add r3, sp\n"
        "	str r4, [r3]\n"
        "	adds r4, #0x40\n"
        "	ldr r0, .L08051A34 @ =0x00000A48\n"
        "	add r0, sp\n"
        "	str r4, [r0]\n"
        "	mov r1, sl\n"
        "	adds r1, #0x40\n"
        "	movs r2, #0xa6\n"
        "	lsls r2, r2, #4\n"
        "	add r2, sp\n"
        "	str r1, [r2]\n"
        "	mov r3, sl\n"
        "	adds r3, #0xb0\n"
        "	movs r4, #0xa4\n"
        "	lsls r4, r4, #4\n"
        "	add r4, sp\n"
        "	str r3, [r4]\n"
        "	ldr r0, .L08051A38 @ =0x00000A28\n"
        "	add r0, sp\n"
        "	mov sb, r0\n"
        ".L0805194E:\n"
        "	mov r1, sl\n"
        "	ldr r0, [r1, #8]\n"
        "	ldr r2, .L08051A3C @ =0x00002C4C\n"
        "	adds r0, r0, r2\n"
        "	ldr r3, .L08051A00 @ =0x00000A64\n"
        "	add r3, sp\n"
        "	ldr r1, [r3]\n"
        "	mov r2, r8\n"
        "	bl GetAnimalFestivalScore\n"
        "	ldr r0, .L08051A04 @ =0x00000A24\n"
        "	add r0, sp\n"
        "	movs r4, #0xc\n"
        "	strh r4, [r0]\n"
        "	movs r2, #2\n"
        "	ldr r1, .L08051A08 @ =0x00000A68\n"
        "	add r1, sp\n"
        "	ldr r1, [r1]\n"
        "	strh r2, [r1, #2]\n"
        "	ldr r0, [r0]\n"
        "	add r1, sp, #0x58\n"
        "	movs r2, #0\n"
        "	bl FillMessageTiles\n"
        "	movs r0, #0xa2\n"
        "	lsls r0, r0, #4\n"
        "	add r0, sp\n"
        "	ldrb r4, [r0]\n"
        "	cmp r4, #0\n"
        "	bne .L08051A44\n"
        "	mov r2, sl\n"
        "	ldr r0, [r2, #8]\n"
        "	ldr r3, .L08051A40 @ =0x00001C70\n"
        "	adds r0, r0, r3\n"
        "	bl GetName__C6Animal\n"
        "	movs r2, #0xc\n"
        "	mov r1, sb\n"
        "	strh r2, [r1]\n"
        "	movs r3, #2\n"
        "	strh r3, [r1, #2]\n"
        "	ldr r1, [r1]\n"
        "	str r0, [sp]\n"
        "	str r4, [sp, #4]\n"
        "	movs r4, #1\n"
        "	str r4, [sp, #8]\n"
        "	adds r0, r1, #0\n"
        "	add r1, sp, #0x58\n"
        "	movs r2, #0\n"
        "	movs r3, #0\n"
        "	bl DrawMessageTileStringWithColors\n"
        "	b .L08051A72\n"
        "	.align 2, 0\n"
        ".L080519B8: .4byte 0xFFFFF58C\n"
        ".L080519BC: .4byte 0x06007FE0\n"
        ".L080519C0: .4byte 0x0600E000\n"
        ".L080519C4: .4byte 0x0600E800\n"
        ".L080519C8: .4byte 0x0600F000\n"
        ".L080519CC: .4byte 0x0600F800\n"
        ".L080519D0: .4byte 0x00001C43\n"
        ".L080519D4: .4byte 0x00001D41\n"
        ".L080519D8: .4byte 0x00001E42\n"
        ".L080519DC: .4byte gUnk_080F9F70\n"
        ".L080519E0: .4byte gUnk_080F9F74\n"
        ".L080519E4: .4byte 0x00030003\n"
        ".L080519E8: .4byte gUnk_080F9F78\n"
        ".L080519EC: .4byte 0x05000040\n"
        ".L080519F0: .4byte 0x05000042\n"
        ".L080519F4: .4byte 0x00004218\n"
        ".L080519F8: .4byte 0x00000A1C\n"
        ".L080519FC: .4byte 0x00000A4C\n"
        ".L08051A00: .4byte 0x00000A64\n"
        ".L08051A04: .4byte 0x00000A24\n"
        ".L08051A08: .4byte 0x00000A68\n"
        ".L08051A0C: .4byte 0x00000A5C\n"
        ".L08051A10: .4byte 0x00000A6C\n"
        ".L08051A14: .4byte 0x00000A34\n"
        ".L08051A18: .4byte 0x00000A54\n"
        ".L08051A1C: .4byte 0x06001800\n"
        ".L08051A20: .4byte gUnk_080FA12E\n"
        ".L08051A24: .4byte 0x03FF03FF\n"
        ".L08051A28: .4byte 0x00000A38\n"
        ".L08051A2C: .4byte 0x00000A3C\n"
        ".L08051A30: .4byte 0x00000A44\n"
        ".L08051A34: .4byte 0x00000A48\n"
        ".L08051A38: .4byte 0x00000A28\n"
        ".L08051A3C: .4byte 0x00002C4C\n"
        ".L08051A40: .4byte 0x00001C70\n"
        ".L08051A44:\n"
        "	ldrb r0, [r0]\n"
        "	lsls r1, r0, #3\n"
        "	subs r1, r1, r0\n"
        "	lsls r1, r1, #1\n"
        "	ldr r0, .L08051CE0 @ =gUnk_080F9F7C\n"
        "	adds r1, r1, r0\n"
        "	ldr r0, .L08051CE4 @ =0x00000A2C\n"
        "	add r0, sp\n"
        "	movs r2, #0xc\n"
        "	strh r2, [r0]\n"
        "	movs r3, #2\n"
        "	strh r3, [r0, #2]\n"
        "	ldr r0, [r0]\n"
        "	str r1, [sp]\n"
        "	movs r4, #0\n"
        "	str r4, [sp, #4]\n"
        "	movs r1, #1\n"
        "	str r1, [sp, #8]\n"
        "	add r1, sp, #0x58\n"
        "	movs r2, #0\n"
        "	movs r3, #0\n"
        "	bl DrawMessageTileStringWithColors\n"
        ".L08051A72:\n"
        "	mov r2, r8\n"
        "	lsls r5, r2, #1\n"
        "	adds r4, r5, r2\n"
        "	lsls r1, r4, #8\n"
        "	ldr r3, .L08051CE8 @ =0x06002800\n"
        "	adds r1, r1, r3\n"
        "	ldr r2, .L08051CEC @ =0x00000A5C\n"
        "	add r2, sp\n"
        "	ldr r0, [r2]\n"
        "	movs r2, #0xc0\n"
        "	lsls r2, r2, #2\n"
        "	bl Dma3_Copy\n"
        "	lsls r4, r4, #0x13\n"
        "	movs r3, #0x85\n"
        "	lsls r3, r3, #0x16\n"
        "	adds r4, r4, r3\n"
        "	lsrs r7, r4, #0x10\n"
        "	movs r4, #0\n"
        "	mov r0, r8\n"
        "	adds r0, #1\n"
        "	ldr r1, .L08051CF0 @ =0x00000A58\n"
        "	add r1, sp\n"
        "	str r0, [r1]\n"
        "	adds r2, r5, #4\n"
        "	lsls r2, r2, #6\n"
        "	adds r0, r5, #5\n"
        "	lsls r0, r0, #6\n"
        "	adds r6, r7, #0\n"
        "	adds r6, #0xc\n"
        "	ldr r3, .L08051CF4 @ =0x00000A44\n"
        "	add r3, sp\n"
        "	ldr r1, [r3]\n"
        "	adds r1, #0xe\n"
        "	adds r3, r0, r1\n"
        "	adds r2, r2, r1\n"
        ".L08051ABA:\n"
        "	adds r0, r7, r4\n"
        "	strh r0, [r2]\n"
        "	strh r6, [r3]\n"
        "	adds r6, #1\n"
        "	adds r3, #2\n"
        "	adds r2, #2\n"
        "	adds r4, #1\n"
        "	cmp r4, #0xb\n"
        "	ble .L08051ABA\n"
        "	mov r4, r8\n"
        "	cmp r4, #0\n"
        "	beq .L08051AE6\n"
        "	ldr r1, .L08051CF8 @ =0x00000A64\n"
        "	add r1, sp\n"
        "	ldr r1, [r1]\n"
        "	movs r2, #2\n"
        "	ldrsh r0, [r1, r2]\n"
        "	ldr r2, .L08051CFC @ =0x00000A3C\n"
        "	add r2, sp\n"
        "	ldr r2, [r2]\n"
        "	cmp r0, r2\n"
        "	beq .L08051AFE\n"
        ".L08051AE6:\n"
        "	mov r3, r8\n"
        "	ldr r4, .L08051D00 @ =0x00000A38\n"
        "	add r4, sp\n"
        "	str r3, [r4]\n"
        "	ldr r0, .L08051CF8 @ =0x00000A64\n"
        "	add r0, sp\n"
        "	ldr r0, [r0]\n"
        "	movs r1, #2\n"
        "	ldrsh r0, [r0, r1]\n"
        "	ldr r1, .L08051CFC @ =0x00000A3C\n"
        "	add r1, sp\n"
        "	str r0, [r1]\n"
        ".L08051AFE:\n"
        "	ldr r1, .L08051D00 @ =0x00000A38\n"
        "	add r1, sp\n"
        "	ldr r1, [r1]\n"
        "	cmp r1, #9\n"
        "	bne .L08051B14\n"
        "	adds r2, r5, #4\n"
        "	mov r0, sl\n"
        "	movs r1, #2\n"
        "	movs r3, #1\n"
        "	bl DrawFestivalResultsDigit\n"
        ".L08051B14:\n"
        "	adds r6, r5, #4\n"
        "	ldr r2, .L08051D00 @ =0x00000A38\n"
        "	add r2, sp\n"
        "	ldr r0, [r2]\n"
        "	adds r0, #1\n"
        "	movs r1, #0xa\n"
        "	bl __modsi3\n"
        "	adds r3, r0, #0\n"
        "	mov r0, sl\n"
        "	movs r1, #4\n"
        "	adds r2, r6, #0\n"
        "	bl DrawFestivalResultsDigit\n"
        "	mov r0, sl\n"
        "	movs r1, #1\n"
        "	adds r2, r6, #0\n"
        "	movs r3, #0xc\n"
        "	bl DrawFestivalResultsDigit\n"
        "	ldr r3, .L08051CF8 @ =0x00000A64\n"
        "	add r3, sp\n"
        "	ldr r3, [r3]\n"
        "	ldrh r0, [r3, #2]\n"
        "	lsls r0, r0, #0x10\n"
        "	asrs r7, r0, #0x10\n"
        "	movs r5, #0x64\n"
        "	adds r0, r7, #0\n"
        "	movs r1, #0x64\n"
        "	bl __divsi3\n"
        "	lsls r4, r0, #0x10\n"
        "	asrs r3, r4, #0x10\n"
        "	cmp r3, #0\n"
        "	beq .L08051B64\n"
        "	mov r0, sl\n"
        "	movs r1, #0x14\n"
        "	adds r2, r6, #0\n"
        "	bl DrawFestivalResultsDigit\n"
        ".L08051B64:\n"
        "	asrs r0, r4, #0x10\n"
        "	muls r5, r0, r5\n"
        "	subs r5, r7, r5\n"
        "	lsls r5, r5, #0x10\n"
        "	asrs r5, r5, #0x10\n"
        "	adds r0, r5, #0\n"
        "	movs r1, #0xa\n"
        "	bl __divsi3\n"
        "	adds r4, r0, #0\n"
        "	lsls r4, r4, #0x10\n"
        "	asrs r3, r4, #0x10\n"
        "	mov r0, sl\n"
        "	movs r1, #0x16\n"
        "	adds r2, r6, #0\n"
        "	bl DrawFestivalResultsDigit\n"
        "	mov r0, sl\n"
        "	movs r1, #0x18\n"
        "	adds r2, r6, #0\n"
        "	movs r3, #0xa\n"
        "	bl DrawFestivalResultsDigit\n"
        "	asrs r4, r4, #0x10\n"
        "	lsls r0, r4, #2\n"
        "	adds r0, r0, r4\n"
        "	lsls r0, r0, #1\n"
        "	subs r5, r5, r0\n"
        "	lsls r5, r5, #0x10\n"
        "	asrs r5, r5, #0x10\n"
        "	mov r0, sl\n"
        "	movs r1, #0x19\n"
        "	adds r2, r6, #0\n"
        "	adds r3, r5, #0\n"
        "	bl DrawFestivalResultsDigit\n"
        "	mov r0, sl\n"
        "	movs r1, #0x1b\n"
        "	adds r2, r6, #0\n"
        "	movs r3, #0xb\n"
        "	bl DrawFestivalResultsDigit\n"
        "	ldr r4, .L08051CF0 @ =0x00000A58\n"
        "	add r4, sp\n"
        "	ldr r4, [r4]\n"
        "	mov r8, r4\n"
        "	cmp r4, #9\n"
        "	bgt .L08051BC6\n"
        "	b .L0805194E\n"
        ".L08051BC6:\n"
        "	ldr r1, .L08051D04 @ =0x0600F000\n"
        "	movs r4, #0x80\n"
        "	lsls r4, r4, #4\n"
        "	ldr r2, .L08051CF4 @ =0x00000A44\n"
        "	add r2, sp\n"
        "	ldr r0, [r2]\n"
        "	adds r2, r4, #0\n"
        "	bl Dma3_Copy\n"
        "	ldr r0, .L08051D08 @ =0x03FF03FF\n"
        "	ldr r3, .L08051CF4 @ =0x00000A44\n"
        "	add r3, sp\n"
        "	ldr r1, [r3]\n"
        "	adds r2, r4, #0\n"
        "	bl Dma3_Fill\n"
        "	movs r4, #0x1b\n"
        "	movs r5, #2\n"
        "	movs r6, #0\n"
        "	movs r0, #0xa3\n"
        "	lsls r0, r0, #4\n"
        "	add r0, sp\n"
        "	strh r4, [r0]\n"
        "	ldr r1, .L08051D0C @ =0x00000A6C\n"
        "	add r1, sp\n"
        "	ldr r1, [r1]\n"
        "	strh r5, [r1, #2]\n"
        "	ldr r0, [r0]\n"
        "	add r1, sp, #0x35c\n"
        "	movs r2, #0\n"
        "	bl FillMessageTiles\n"
        "	ldr r1, .L08051D10 @ =gUnk_080FA158\n"
        "	movs r2, #1\n"
        "	ldr r0, .L08051D14 @ =0x00000A34\n"
        "	add r0, sp\n"
        "	strh r4, [r0]\n"
        "	movs r3, #0xa7\n"
        "	lsls r3, r3, #4\n"
        "	add r3, sp\n"
        "	ldr r3, [r3]\n"
        "	strh r5, [r3, #2]\n"
        "	ldr r0, [r0]\n"
        "	str r1, [sp]\n"
        "	str r6, [sp, #4]\n"
        "	str r2, [sp, #8]\n"
        "	add r1, sp, #0x35c\n"
        "	movs r2, #0\n"
        "	movs r3, #0\n"
        "	bl DrawMessageTileStringWithColors\n"
        "	ldr r1, .L08051D18 @ =0x06002000\n"
        "	movs r2, #0xd8\n"
        "	lsls r2, r2, #3\n"
        "	ldr r4, .L08051D1C @ =0x00000A54\n"
        "	add r4, sp\n"
        "	ldr r0, [r4]\n"
        "	bl Dma3_Copy\n"
        "	movs r5, #0x84\n"
        "	lsls r5, r5, #6\n"
        "	movs r3, #0\n"
        "	adds r4, r5, #0\n"
        "	adds r4, #0x1b\n"
        "	movs r2, #0x9e\n"
        "	lsls r2, r2, #1\n"
        "	add r2, sl\n"
        "	ldr r0, .L08051D20 @ =0x00000A48\n"
        "	add r0, sp\n"
        "	ldr r1, [r0]\n"
        "	adds r1, #4\n"
        ".L08051C54:\n"
        "	adds r0, r5, r3\n"
        "	strh r0, [r1]\n"
        "	strh r4, [r2]\n"
        "	adds r4, #1\n"
        "	adds r2, #2\n"
        "	adds r1, #2\n"
        "	adds r3, #1\n"
        "	cmp r3, #0x1a\n"
        "	ble .L08051C54\n"
        "	ldr r1, .L08051D24 @ =0x0600F800\n"
        "	movs r2, #0x80\n"
        "	lsls r2, r2, #4\n"
        "	ldr r3, .L08051CF4 @ =0x00000A44\n"
        "	add r3, sp\n"
        "	ldr r0, [r3]\n"
        "	bl Dma3_Copy\n"
        "	mov r4, sl\n"
        "	ldr r1, [r4, #0x40]\n"
        "	ldr r3, [r1]\n"
        "	movs r0, #0xa6\n"
        "	lsls r0, r0, #4\n"
        "	add r0, sp\n"
        "	ldr r0, [r0]\n"
        "	ldrh r2, [r0, #0xc]\n"
        "	lsls r2, r2, #2\n"
        "	ldr r0, [r4, #0x44]\n"
        "	adds r0, r0, r2\n"
        "	ldrh r2, [r0]\n"
        "	add r0, sp, #0xc\n"
        "	ldr r3, [r3, #0x10]\n"
        "	bl _call_via_r3\n"
        "	ldr r4, [sp, #0x1c]\n"
        "	movs r2, #0xa4\n"
        "	lsls r2, r2, #4\n"
        "	add r2, sp\n"
        "	ldr r2, [r2]\n"
        "	ldr r1, [r2, #4]\n"
        "	movs r3, #0xa4\n"
        "	lsls r3, r3, #4\n"
        "	add r3, sp\n"
        "	ldr r0, [r3]\n"
        "	bl ResourceHandle_GetIndex\n"
        "	lsls r0, r0, #5\n"
        "	ldr r2, .L08051D28 @ =0x05000200\n"
        "	adds r1, r0, r2\n"
        "	ldr r0, [sp, #0x1c]\n"
        "	movs r2, #0\n"
        "	cmp r0, #0\n"
        "	beq .L08051CC6\n"
        "	movs r3, #0xa5\n"
        "	lsls r3, r3, #4\n"
        "	add r3, sp\n"
        "	ldr r3, [r3]\n"
        "	ldrh r2, [r3, #4]\n"
        ".L08051CC6:\n"
        "	adds r0, r4, #0\n"
        "	bl Dma3_Copy\n"
        "	ldr r3, .L08051D2C @ =0x00000A74\n"
        "	add sp, r3\n"
        "	pop {r3, r4, r5}\n"
        "	mov r8, r3\n"
        "	mov sb, r4\n"
        "	mov sl, r5\n"
        "	pop {r4, r5, r6, r7}\n"
        "	pop {r0}\n"
        "	bx r0\n"
        "	.align 2, 0\n"
        ".L08051CE0: .4byte gUnk_080F9F7C\n"
        ".L08051CE4: .4byte 0x00000A2C\n"
        ".L08051CE8: .4byte 0x06002800\n"
        ".L08051CEC: .4byte 0x00000A5C\n"
        ".L08051CF0: .4byte 0x00000A58\n"
        ".L08051CF4: .4byte 0x00000A44\n"
        ".L08051CF8: .4byte 0x00000A64\n"
        ".L08051CFC: .4byte 0x00000A3C\n"
        ".L08051D00: .4byte 0x00000A38\n"
        ".L08051D04: .4byte 0x0600F000\n"
        ".L08051D08: .4byte 0x03FF03FF\n"
        ".L08051D0C: .4byte 0x00000A6C\n"
        ".L08051D10: .4byte gUnk_080FA158\n"
        ".L08051D14: .4byte 0x00000A34\n"
        ".L08051D18: .4byte 0x06002000\n"
        ".L08051D1C: .4byte 0x00000A54\n"
        ".L08051D20: .4byte 0x00000A48\n"
        ".L08051D24: .4byte 0x0600F800\n"
        ".L08051D28: .4byte 0x05000200\n"
        ".L08051D2C: .4byte 0x00000A74\n"
    );
}

EC NAKED SECTION(".text.festival_results.08051D70") void DrawFestivalResultsFrame(void *)
{
    asm_unified(
        "	push {r4, r5, r6, r7, lr}\n"
        "	mov r7, sl\n"
        "	mov r6, sb\n"
        "	mov r5, r8\n"
        "	push {r5, r6, r7}\n"
        "	sub sp, #0x74\n"
        "	adds r7, r0, #0\n"
        "	mov r1, sp\n"
        "	movs r2, #0\n"
        "	movs r0, #0\n"
        "	strh r0, [r1]\n"
        "	strh r0, [r1, #2]\n"
        "	strh r0, [r1, #4]\n"
        "	strh r0, [r1, #6]\n"
        "	strh r0, [r1, #8]\n"
        "	str r0, [sp, #0xc]\n"
        "	strb r2, [r1, #0x10]\n"
        "	strb r2, [r1, #0x11]\n"
        "	str r0, [sp, #0x14]\n"
        "	strb r2, [r1, #0x18]\n"
        "	add r3, sp, #0x1c\n"
        "	str r0, [sp, #0x1c]\n"
        "	strh r0, [r3, #4]\n"
        "	add r2, sp, #0x24\n"
        "	str r0, [sp, #0x24]\n"
        "	strh r0, [r2, #4]\n"
        "	add r1, sp, #0x2c\n"
        "	str r0, [sp, #0x2c]\n"
        "	strh r0, [r1, #4]\n"
        "	add r1, sp, #0x34\n"
        "	str r0, [sp, #0x34]\n"
        "	strh r0, [r1, #4]\n"
        "	ldr r1, .L08051E98 @ =0x000008B8\n"
        "	adds r0, r7, r1\n"
        "	movs r4, #0\n"
        "	ldrsh r0, [r0, r4]\n"
        "	cmp r0, #0\n"
        "	bgt .L08051DBE\n"
        "	b .L08051F92\n"
        ".L08051DBE:\n"
        "	adds r4, r7, #0\n"
        "	adds r4, #0x40\n"
        "	adds r0, r4, #0\n"
        "	bl func_0805E8F0\n"
        "	ldr r1, [r7, #0x40]\n"
        "	ldr r3, [r1]\n"
        "	ldrh r2, [r4, #0xc]\n"
        "	lsls r2, r2, #2\n"
        "	ldr r0, [r7, #0x44]\n"
        "	adds r0, r0, r2\n"
        "	ldrh r2, [r0]\n"
        "	add r0, sp, #0x3c\n"
        "	ldr r3, [r3, #0x10]\n"
        "	bl _call_via_r3\n"
        "	add r6, sp, #0x3c\n"
        "	adds r0, r6, #0\n"
        "	adds r1, r6, #0\n"
        "	movs r2, #0x20\n"
        "	bl memcpy\n"
        "	add r1, sp, #0x1c\n"
        "	adds r0, r6, #0\n"
        "	ldm r0!, {r2, r3, r5}\n"
        "	stm r1!, {r2, r3, r5}\n"
        "	ldm r0!, {r2, r4, r5}\n"
        "	stm r1!, {r2, r4, r5}\n"
        "	ldm r0!, {r3, r4}\n"
        "	stm r1!, {r3, r4}\n"
        "	mov r1, sp\n"
        "	adds r0, r7, #0\n"
        "	adds r0, #0x54\n"
        "	ldm r0!, {r2, r3, r5}\n"
        "	stm r1!, {r2, r3, r5}\n"
        "	ldm r0!, {r2, r4, r5}\n"
        "	stm r1!, {r2, r4, r5}\n"
        "	ldr r0, [r0]\n"
        "	str r0, [r1]\n"
        "	mov r1, sp\n"
        "	movs r0, #0xe8\n"
        "	strh r0, [r1]\n"
        "	movs r0, #0x1a\n"
        "	strh r0, [r1, #2]\n"
        "	adds r4, r7, #0\n"
        "	adds r4, #0xa8\n"
        "	ldr r1, [r4, #4]\n"
        "	adds r0, r4, #0\n"
        "	bl TileHandle_GetTileIndex\n"
        "	mov r1, sp\n"
        "	strh r0, [r1, #6]\n"
        "	adds r0, r7, #0\n"
        "	adds r0, #0xb0\n"
        "	ldr r1, [r0, #4]\n"
        "	bl ResourceHandle_GetIndex\n"
        "	mov r1, sp\n"
        "	strh r0, [r1, #4]\n"
        "	mov r0, sp\n"
        "	movs r1, #1\n"
        "	movs r3, #1\n"
        "	mov sb, r3\n"
        "	mov r5, sb\n"
        "	strh r5, [r0, #8]\n"
        "	strb r1, [r0, #0x18]\n"
        "	adds r0, r7, #0\n"
        "	bl HardwareContext_GetDmaQueue\n"
        "	adds r5, r0, #0\n"
        "	ldr r0, [sp, #0x24]\n"
        "	mov r8, r0\n"
        "	ldr r1, [r4, #4]\n"
        "	adds r0, r4, #0\n"
        "	bl TileHandle_GetTileIndex\n"
        "	adds r2, r0, #0\n"
        "	ldr r0, [sp, #0x24]\n"
        "	movs r3, #0\n"
        "	cmp r0, #0\n"
        "	beq .L08051E64\n"
        "	mov r1, sp\n"
        "	ldrh r3, [r1, #0x28]\n"
        ".L08051E64:\n"
        "	str r5, [sp, #0x6c]\n"
        "	lsls r2, r2, #5\n"
        "	ldr r4, .L08051E9C @ =0x06010000\n"
        "	adds r2, r2, r4\n"
        "	adds r0, r6, #0\n"
        "	mov r1, r8\n"
        "	bl DmaCommand_InitializeCopy\n"
        "	mov sl, r6\n"
        "	ldr r1, [r5, #4]\n"
        "	ldr r0, [r5, #0xc]\n"
        "	cmp r1, r0\n"
        "	beq .L08051EA0\n"
        "	cmp r1, #0\n"
        "	beq .L08051E8E\n"
        "	adds r0, r1, #0\n"
        "	mov r1, sl\n"
        "	ldm r1!, {r2, r5, r6}\n"
        "	stm r0!, {r2, r5, r6}\n"
        "	ldr r1, [r1]\n"
        "	str r1, [r0]\n"
        ".L08051E8E:\n"
        "	ldr r3, [sp, #0x6c]\n"
        "	ldr r0, [r3, #4]\n"
        "	adds r0, #0x10\n"
        "	str r0, [r3, #4]\n"
        "	b .L08051F74\n"
        "	.align 2, 0\n"
        ".L08051E98: .4byte 0x000008B8\n"
        ".L08051E9C: .4byte 0x06010000\n"
        ".L08051EA0:\n"
        "	str r1, [sp, #0x70]\n"
        "	mov r4, sb\n"
        "	str r4, [sp, #0x60]\n"
        "	ldr r5, [sp, #0x6c]\n"
        "	ldr r0, [r5]\n"
        "	adds r6, r1, #0\n"
        "	subs r0, r6, r0\n"
        "	asrs r4, r0, #4\n"
        "	str r4, [sp, #0x5c]\n"
        "	add r1, sp, #0x60\n"
        "	add r0, sp, #0x5c\n"
        "	cmp r4, #1\n"
        "	bhs .L08051EBC\n"
        "	adds r0, r1, #0\n"
        ".L08051EBC:\n"
        "	ldr r0, [r0]\n"
        "	adds r0, r4, r0\n"
        "	cmp r0, #0\n"
        "	beq .L08051EDA\n"
        "	lsls r4, r0, #4\n"
        "	adds r0, r4, #0\n"
        "	bl malloc\n"
        "	mov sb, r4\n"
        "	cmp r0, #0\n"
        "	bne .L08051EDE\n"
        "	mov r0, sb\n"
        "	bl func_080D3BC0\n"
        "	b .L08051EDE\n"
        ".L08051EDA:\n"
        "	movs r0, #0\n"
        "	mov sb, r0\n"
        ".L08051EDE:\n"
        "	adds r4, r0, #0\n"
        "	mov r8, r4\n"
        "	ldr r0, [sp, #0x6c]\n"
        "	ldr r2, [r0]\n"
        "	mov r3, r8\n"
        "	ldr r1, [sp, #0x70]\n"
        "	cmp r2, r1\n"
        "	beq .L08051F08\n"
        ".L08051EEE:\n"
        "	cmp r3, #0\n"
        "	beq .L08051EFE\n"
        "	adds r0, r3, #0\n"
        "	adds r1, r2, #0\n"
        "	ldm r1!, {r4, r5, r6}\n"
        "	stm r0!, {r4, r5, r6}\n"
        "	ldr r1, [r1]\n"
        "	str r1, [r0]\n"
        ".L08051EFE:\n"
        "	adds r2, #0x10\n"
        "	adds r3, #0x10\n"
        "	ldr r0, [sp, #0x70]\n"
        "	cmp r2, r0\n"
        "	bne .L08051EEE\n"
        ".L08051F08:\n"
        "	adds r4, r3, #0\n"
        "	ldr r0, [sp, #0x60]\n"
        "	cmp r0, #1\n"
        "	bne .L08051F24\n"
        "	cmp r4, #0\n"
        "	beq .L08051F20\n"
        "	adds r0, r4, #0\n"
        "	mov r1, sl\n"
        "	ldm r1!, {r2, r3, r5}\n"
        "	stm r0!, {r2, r3, r5}\n"
        "	ldr r1, [r1]\n"
        "	str r1, [r0]\n"
        ".L08051F20:\n"
        "	adds r4, #0x10\n"
        "	b .L08051F4C\n"
        ".L08051F24:\n"
        "	mov ip, r0\n"
        "	adds r2, r4, #0\n"
        "	cmp r0, #0\n"
        "	beq .L08051F4A\n"
        ".L08051F2C:\n"
        "	cmp r2, #0\n"
        "	beq .L08051F3C\n"
        "	adds r0, r2, #0\n"
        "	mov r1, sl\n"
        "	ldm r1!, {r3, r4, r6}\n"
        "	stm r0!, {r3, r4, r6}\n"
        "	ldr r1, [r1]\n"
        "	str r1, [r0]\n"
        ".L08051F3C:\n"
        "	movs r5, #1\n"
        "	rsbs r5, r5, #0\n"
        "	add ip, r5\n"
        "	adds r2, #0x10\n"
        "	mov r6, ip\n"
        "	cmp r6, #0\n"
        "	bne .L08051F2C\n"
        ".L08051F4A:\n"
        "	adds r4, r2, #0\n"
        ".L08051F4C:\n"
        "	ldr r0, [sp, #0x6c]\n"
        "	ldr r2, [r0, #4]\n"
        "	ldr r0, [r0]\n"
        "	adds r1, r0, #0\n"
        "	cmp r0, r2\n"
        "	beq .L08051F5E\n"
        ".L08051F58:\n"
        "	adds r1, #0x10\n"
        "	cmp r1, r2\n"
        "	bne .L08051F58\n"
        ".L08051F5E:\n"
        "	cmp r0, #0\n"
        "	beq .L08051F66\n"
        "	bl free\n"
        ".L08051F66:\n"
        "	mov r0, sb\n"
        "	add r0, r8\n"
        "	mov r1, r8\n"
        "	ldr r2, [sp, #0x6c]\n"
        "	str r1, [r2]\n"
        "	str r4, [r2, #4]\n"
        "	str r0, [r2, #0xc]\n"
        ".L08051F74:\n"
        "	adds r0, r7, #0\n"
        "	bl HardwareContext_GetOamBuffer\n"
        "	adds r3, r0, #0\n"
        "	ldr r0, [sp, #0x1c]\n"
        "	adds r1, r0, #0\n"
        "	movs r2, #0\n"
        "	cmp r1, #0\n"
        "	beq .L08051F8A\n"
        "	mov r4, sp\n"
        "	ldrh r2, [r4, #0x20]\n"
        ".L08051F8A:\n"
        "	adds r0, r3, #0\n"
        "	mov r3, sp\n"
        "	bl func_0805E99C\n"
        ".L08051F92:\n"
        "	ldr r5, .L08052080 @ =0x000008B8\n"
        "	adds r0, r7, r5\n"
        "	movs r6, #0\n"
        "	ldrsh r0, [r0, r6]\n"
        "	cmp r0, #0x1f\n"
        "	ble .L08051FA0\n"
        "	b .L0805217A\n"
        ".L08051FA0:\n"
        "	adds r4, r7, #0\n"
        "	adds r4, #0x74\n"
        "	adds r0, r4, #0\n"
        "	bl func_0805E8F0\n"
        "	ldr r1, [r7, #0x74]\n"
        "	ldr r3, [r1]\n"
        "	ldrh r2, [r4, #0xc]\n"
        "	lsls r2, r2, #2\n"
        "	ldr r0, [r7, #0x78]\n"
        "	adds r0, r0, r2\n"
        "	ldrh r2, [r0]\n"
        "	add r0, sp, #0x3c\n"
        "	ldr r3, [r3, #0x10]\n"
        "	bl _call_via_r3\n"
        "	add r6, sp, #0x3c\n"
        "	adds r0, r6, #0\n"
        "	adds r1, r6, #0\n"
        "	movs r2, #0x20\n"
        "	bl memcpy\n"
        "	add r1, sp, #0x1c\n"
        "	adds r0, r6, #0\n"
        "	ldm r0!, {r2, r3, r4}\n"
        "	stm r1!, {r2, r3, r4}\n"
        "	ldm r0!, {r2, r3, r5}\n"
        "	stm r1!, {r2, r3, r5}\n"
        "	ldm r0!, {r4, r5}\n"
        "	stm r1!, {r4, r5}\n"
        "	mov r1, sp\n"
        "	adds r0, r7, #0\n"
        "	adds r0, #0x88\n"
        "	ldm r0!, {r2, r3, r4}\n"
        "	stm r1!, {r2, r3, r4}\n"
        "	ldm r0!, {r2, r3, r5}\n"
        "	stm r1!, {r2, r3, r5}\n"
        "	ldr r0, [r0]\n"
        "	str r0, [r1]\n"
        "	mov r1, sp\n"
        "	movs r0, #0xe8\n"
        "	strh r0, [r1]\n"
        "	movs r0, #0x98\n"
        "	strh r0, [r1, #2]\n"
        "	adds r4, r7, #0\n"
        "	adds r4, #0xa8\n"
        "	ldr r1, [r4, #4]\n"
        "	adds r0, r4, #0\n"
        "	bl TileHandle_GetTileIndex\n"
        "	mov r1, sp\n"
        "	adds r0, #4\n"
        "	strh r0, [r1, #6]\n"
        "	adds r0, r7, #0\n"
        "	adds r0, #0xb0\n"
        "	ldr r1, [r0, #4]\n"
        "	bl ResourceHandle_GetIndex\n"
        "	mov r1, sp\n"
        "	strh r0, [r1, #4]\n"
        "	mov r0, sp\n"
        "	movs r1, #1\n"
        "	movs r5, #1\n"
        "	mov sb, r5\n"
        "	mov r2, sb\n"
        "	strh r2, [r0, #8]\n"
        "	strb r1, [r0, #0x18]\n"
        "	adds r0, r7, #0\n"
        "	bl HardwareContext_GetDmaQueue\n"
        "	adds r5, r0, #0\n"
        "	ldr r3, [sp, #0x24]\n"
        "	mov r8, r3\n"
        "	ldr r1, [r4, #4]\n"
        "	adds r0, r4, #0\n"
        "	bl TileHandle_GetTileIndex\n"
        "	adds r2, r0, #0\n"
        "	ldr r0, [sp, #0x24]\n"
        "	movs r3, #0\n"
        "	cmp r0, #0\n"
        "	beq .L08052048\n"
        "	mov r4, sp\n"
        "	ldrh r3, [r4, #0x28]\n"
        ".L08052048:\n"
        "	str r5, [sp, #0x6c]\n"
        "	lsls r2, r2, #5\n"
        "	ldr r5, .L08052084 @ =0x06010080\n"
        "	adds r2, r2, r5\n"
        "	adds r0, r6, #0\n"
        "	mov r1, r8\n"
        "	bl DmaCommand_InitializeCopy\n"
        "	mov sl, r6\n"
        "	ldr r6, [sp, #0x6c]\n"
        "	ldr r1, [r6, #4]\n"
        "	ldr r0, [r6, #0xc]\n"
        "	cmp r1, r0\n"
        "	beq .L08052088\n"
        "	cmp r1, #0\n"
        "	beq .L08052074\n"
        "	adds r0, r1, #0\n"
        "	mov r1, sl\n"
        "	ldm r1!, {r2, r3, r4}\n"
        "	stm r0!, {r2, r3, r4}\n"
        "	ldr r1, [r1]\n"
        "	str r1, [r0]\n"
        ".L08052074:\n"
        "	ldr r5, [sp, #0x6c]\n"
        "	ldr r0, [r5, #4]\n"
        "	adds r0, #0x10\n"
        "	str r0, [r5, #4]\n"
        "	b .L0805215C\n"
        "	.align 2, 0\n"
        ".L08052080: .4byte 0x000008B8\n"
        ".L08052084: .4byte 0x06010080\n"
        ".L08052088:\n"
        "	str r1, [sp, #0x70]\n"
        "	mov r6, sb\n"
        "	str r6, [sp, #0x68]\n"
        "	ldr r1, [sp, #0x6c]\n"
        "	ldr r0, [r1]\n"
        "	ldr r2, [sp, #0x70]\n"
        "	subs r0, r2, r0\n"
        "	asrs r4, r0, #4\n"
        "	str r4, [sp, #0x64]\n"
        "	add r1, sp, #0x68\n"
        "	add r0, sp, #0x64\n"
        "	cmp r4, #1\n"
        "	bhs .L080520A4\n"
        "	adds r0, r1, #0\n"
        ".L080520A4:\n"
        "	ldr r0, [r0]\n"
        "	adds r0, r4, r0\n"
        "	cmp r0, #0\n"
        "	beq .L080520C2\n"
        "	lsls r4, r0, #4\n"
        "	adds r0, r4, #0\n"
        "	bl malloc\n"
        "	mov sb, r4\n"
        "	cmp r0, #0\n"
        "	bne .L080520C6\n"
        "	mov r0, sb\n"
        "	bl func_080D3BC0\n"
        "	b .L080520C6\n"
        ".L080520C2:\n"
        "	movs r0, #0\n"
        "	mov sb, r0\n"
        ".L080520C6:\n"
        "	adds r4, r0, #0\n"
        "	mov r8, r4\n"
        "	ldr r3, [sp, #0x6c]\n"
        "	ldr r2, [r3]\n"
        "	mov r3, r8\n"
        "	ldr r4, [sp, #0x70]\n"
        "	cmp r2, r4\n"
        "	beq .L080520F0\n"
        ".L080520D6:\n"
        "	cmp r3, #0\n"
        "	beq .L080520E6\n"
        "	adds r0, r3, #0\n"
        "	adds r1, r2, #0\n"
        "	ldm r1!, {r4, r5, r6}\n"
        "	stm r0!, {r4, r5, r6}\n"
        "	ldr r1, [r1]\n"
        "	str r1, [r0]\n"
        ".L080520E6:\n"
        "	adds r2, #0x10\n"
        "	adds r3, #0x10\n"
        "	ldr r5, [sp, #0x70]\n"
        "	cmp r2, r5\n"
        "	bne .L080520D6\n"
        ".L080520F0:\n"
        "	adds r4, r3, #0\n"
        "	ldr r0, [sp, #0x68]\n"
        "	cmp r0, #1\n"
        "	bne .L0805210C\n"
        "	cmp r4, #0\n"
        "	beq .L08052108\n"
        "	adds r0, r4, #0\n"
        "	mov r1, sl\n"
        "	ldm r1!, {r2, r3, r6}\n"
        "	stm r0!, {r2, r3, r6}\n"
        "	ldr r1, [r1]\n"
        "	str r1, [r0]\n"
        ".L08052108:\n"
        "	adds r4, #0x10\n"
        "	b .L08052134\n"
        ".L0805210C:\n"
        "	mov ip, r0\n"
        "	adds r2, r4, #0\n"
        "	cmp r0, #0\n"
        "	beq .L08052132\n"
        ".L08052114:\n"
        "	cmp r2, #0\n"
        "	beq .L08052124\n"
        "	adds r0, r2, #0\n"
        "	mov r1, sl\n"
        "	ldm r1!, {r4, r5, r6}\n"
        "	stm r0!, {r4, r5, r6}\n"
        "	ldr r1, [r1]\n"
        "	str r1, [r0]\n"
        ".L08052124:\n"
        "	movs r0, #1\n"
        "	rsbs r0, r0, #0\n"
        "	add ip, r0\n"
        "	adds r2, #0x10\n"
        "	mov r1, ip\n"
        "	cmp r1, #0\n"
        "	bne .L08052114\n"
        ".L08052132:\n"
        "	adds r4, r2, #0\n"
        ".L08052134:\n"
        "	ldr r3, [sp, #0x6c]\n"
        "	ldr r2, [r3, #4]\n"
        "	ldr r0, [r3]\n"
        "	adds r1, r0, #0\n"
        "	cmp r0, r2\n"
        "	beq .L08052146\n"
        ".L08052140:\n"
        "	adds r1, #0x10\n"
        "	cmp r1, r2\n"
        "	bne .L08052140\n"
        ".L08052146:\n"
        "	cmp r0, #0\n"
        "	beq .L0805214E\n"
        "	bl free\n"
        ".L0805214E:\n"
        "	mov r0, sb\n"
        "	add r0, r8\n"
        "	mov r5, r8\n"
        "	ldr r6, [sp, #0x6c]\n"
        "	str r5, [r6]\n"
        "	str r4, [r6, #4]\n"
        "	str r0, [r6, #0xc]\n"
        ".L0805215C:\n"
        "	adds r0, r7, #0\n"
        "	bl HardwareContext_GetOamBuffer\n"
        "	adds r3, r0, #0\n"
        "	ldr r0, [sp, #0x1c]\n"
        "	adds r1, r0, #0\n"
        "	movs r2, #0\n"
        "	cmp r1, #0\n"
        "	beq .L08052172\n"
        "	mov r0, sp\n"
        "	ldrh r2, [r0, #0x20]\n"
        ".L08052172:\n"
        "	adds r0, r3, #0\n"
        "	mov r3, sp\n"
        "	bl func_0805E99C\n"
        ".L0805217A:\n"
        "	add sp, #0x74\n"
        "	pop {r3, r4, r5}\n"
        "	mov r8, r3\n"
        "	mov sb, r4\n"
        "	mov sl, r5\n"
        "	pop {r4, r5, r6, r7}\n"
        "	pop {r0}\n"
        "	bx r0\n"
        "	.align 2, 0\n"
    );
}

#endif // NONMATCHING

#if defined(NONMATCHING) && NONMATCHING != 0

struct FrisbeeSceneSprite
{
    FestivalResultsAnimatedSprite sprite;
    u8 visible;
    u8 padding[3];
};

struct FrisbeeSceneResourcePair
{
    FestivalResultsResource tiles;
    FestivalResultsResource palette;
};

struct FrisbeeSceneResources
{
    FrisbeeSceneResourcePair primary;
    FrisbeeSceneResourcePair symbols;
    FrisbeeSceneResourcePair staticFrames;
    FrisbeeSceneResourcePair character;
    FrisbeeSceneResourcePair indicator;
    FrisbeeSceneResourcePair secondary;
    FestivalResultsResource sharedTiles[2];
    FestivalResultsResource sharedPalette;
    FrisbeeSceneResourcePair modeSprites[2];
    FrisbeeSceneResourcePair decorations[4];
    FestivalResultsResource spriteListTiles;
    FestivalResultsResource spriteListPalettes[2];
};

struct FrisbeeCourseMarker
{
    i16 x;
    u16 frame;
};

struct FrisbeeArticleChoice
{
    void * vtable;
    u16 articleId;
};

struct FrisbeeInitializationState
{
    u32 hardware;
    FestivalSceneVtable * vtable;
    u8 * game;
    u32 messageState;
    void * messageWindow;
    u32 audioPlayers[3];
    u8 animationData[10][0x30];
    FrisbeeSceneSprite sprites[11];
    FrisbeeSceneResources resources;
    u16 backgroundFrames[4][24][32];
    u8 backgroundFrame;
    u8 backgroundFrameTimer;
    u16 gaugeTilemap[20][32];
    u16 reserved225a;
    u32 animationPhase;
    u32 animationVariant;
    i16 gaugeLimit;
    i16 affection;
    u8 padding2268[0x22c4 - 0x2268];
    i16 distance;
    i16 recordDistance;
    i16 firstThrowDistance;
    i16 secondThrowDistance;
    u8 visibleScores;
    u8 flashingScores;
    u8 flashTimer;
    u8 reserved22cf;
    i32 gaugePosition;
    i32 gaugeVelocity;
    u8 padding22d8[8];
    FrisbeeCourseMarker courseMarkers[16];
    u8 reserved2320;
    u8 inputFlags;
    u16 countdown;
    u8 scoreDisplayMode;
    u8 throwIndex;
    u8 distraction;
    u8 reserved2327;
    i16 dialoguePage;
    i16 gamePhase;
    i16 screenPhase;
    i16 exitRequested;
    u16 backgroundScroll;
    u16 reserved2332;
    u32 symbolTileOffsets[27];
    FrisbeeArticleChoice articleChoice;
};

typedef char FrisbeeInitializationLayout[
    sizeof(FrisbeeSceneSprite) == 0x38 &&
    offsetof(FrisbeeInitializationState, resources) == 0x468 &&
    offsetof(FrisbeeInitializationState, backgroundFrame) == 0x1d58 &&
    offsetof(FrisbeeInitializationState, animationPhase) == 0x225c &&
    offsetof(FrisbeeInitializationState, courseMarkers) == 0x22e0 &&
    offsetof(FrisbeeInitializationState, scoreDisplayMode) == 0x2324 &&
    offsetof(FrisbeeInitializationState, symbolTileOffsets) == 0x2334 &&
    offsetof(FrisbeeInitializationState, articleChoice) == 0x23a0 &&
    sizeof(FrisbeeInitializationState) == 0x23a8 ? 1 : -1];

EC void TilePool_Initialize(void *);
EC void * ResourcePool_Initialize(void *);
EC void TilePool_Destroy(void *, u32);
EC void ResourcePool_Destroy(void *, u32);
EC void * CreateMessageWindow(void *, u32, u32, u32, u32, void *, void *);
EC void ResourceHandle_Release(ResourceHandleOwner *, u32);
EC u8 vtable_unk_080E7944[], vtable_unk_080E7950[];
EC const u8 gUnk_0858BA28[], gUnk_0872DE44[], gUnk_08740454[], gUnk_0873E5B0[];
EC const u8 gUnk_0873DE44[], gUnk_0873D6D8[], gUnk_086678A0[], gUnk_0873A6E8[];
EC const u8 gUnk_0873ED1C[], gUnk_0871D51C[];
EC const u16 gUnk_080FA36C[];

inline void InitializeFrisbeeTileResource(FestivalResultsResource * resource, u32 order)
{
    TileHeapOwner_Initialize(resource);
    resource->handle = TileHandle_Allocate(resource, order);
}

inline void InitializeFrisbeePaletteResource(FestivalResultsResource * resource, bool allocate)
{
    ResourceHandles_Initialize(resource);
    resource->handle = allocate ? ResourceHandle_Allocate(resource) : 0;
}

inline void RenewFrisbeePalette(FestivalResultsResource * resource)
{
    ResourceHandle_Release((ResourceHandleOwner *) resource, resource->handle);
    resource->handle = ResourceHandle_Allocate(resource);
}

inline void InitializeFrisbeeSceneSprite(FrisbeeSceneSprite * destination, u8 * source, u32 clip)
{
    InitSpriteAnimator(&destination->sprite.animator, (SpriteAnimationSource *) source, clip, 256);
    InitializeFestivalResultsDrawOptions(&destination->sprite.options);
    destination->visible = 0;
}

EC SECTION(".text.frisbee.080522F8") FestivalResultsScreen * InitializeFrisbeeScreen(void * memory, void * game, u8 kind)
{
    FrisbeeInitializationState * screen = (FrisbeeInitializationState *) memory;
    FestivalResultsKeyRepeat repeat(30, 1);
    HardwareContext_InitializeWithKeyRepeat(screen, &repeat);
    screen->vtable = (FestivalSceneVtable *) vtable_unk_080E7944;
    screen->game = (u8 *) game;
    screen->messageState = 0;
    void * message = operator new(4);
    u32 tilePool;
    u32 palettePool;
    TilePool_Initialize(&tilePool);
    ResourcePool_Initialize(&palettePool);
    screen->messageWindow = CreateMessageWindow(message, 0, 31, 0, screen->messageState, &tilePool, &palettePool);
    ResourcePool_Destroy(&palettePool, 2);
    TilePool_Destroy(&tilePool, 2);
    AudioPlayer_Initialize(&screen->audioPlayers[0], 1);
    AudioPlayer_Initialize(&screen->audioPlayers[1], 0);
    AudioPlayer_Initialize(&screen->audioPlayers[2], 2);
    InitSpriteAnimationData((SpriteAnimationData *) screen->animationData[0], gUnk_0858BA28);
    InitSpriteAnimationData((SpriteAnimationData *) screen->animationData[1], gUnk_0872DE44);
    InitSpriteAnimationData((SpriteAnimationData *) screen->animationData[2], gUnk_08740454);
    InitSpriteAnimationData((SpriteAnimationData *) screen->animationData[3], gUnk_0873E5B0);
    InitSpriteAnimationData((SpriteAnimationData *) screen->animationData[4], gUnk_0873DE44);
    InitSpriteAnimationData((SpriteAnimationData *) screen->animationData[5], gUnk_0873D6D8);
    InitSpriteAnimationData((SpriteAnimationData *) screen->animationData[6], gUnk_086678A0);
    InitSpriteAnimationData((SpriteAnimationData *) screen->animationData[7], gUnk_0873A6E8);
    InitSpriteAnimationData((SpriteAnimationData *) screen->animationData[8], gUnk_0873ED1C);
    InitSpriteAnimationData((SpriteAnimationData *) screen->animationData[9], gUnk_0871D51C);
    InitializeFrisbeeSceneSprite(&screen->sprites[0], screen->animationData[0], 0x8e);
    InitializeFrisbeeSceneSprite(&screen->sprites[1], screen->animationData[0], 0x33b);
    InitializeFrisbeeSceneSprite(&screen->sprites[2], screen->animationData[1], 0);
    InitializeFrisbeeSceneSprite(&screen->sprites[3], screen->animationData[2], 0);
    InitializeFrisbeeSceneSprite(&screen->sprites[4], screen->animationData[0], 0x91a);
    InitializeFrisbeeSceneSprite(&screen->sprites[5], screen->animationData[6], 0xc9);
    InitializeFrisbeeSceneSprite(&screen->sprites[6], screen->animationData[8], 1);
    InitializeFrisbeeSceneSprite(&screen->sprites[7], screen->animationData[8], 2);
    InitializeFrisbeeSceneSprite(&screen->sprites[8], screen->animationData[0], 0x641);
    InitializeFrisbeeSceneSprite(&screen->sprites[9], screen->animationData[9], 2);
    InitializeFrisbeeSceneSprite(&screen->sprites[10], screen->animationData[6], 0xa7);
    FrisbeeSceneResources * resources = &screen->resources;
    InitializeFrisbeeTileResource(&resources->primary.tiles, 4);
    InitializeFrisbeePaletteResource(&resources->primary.palette, true);
    InitializeFrisbeeTileResource(&resources->symbols.tiles, 7);
    InitializeFrisbeePaletteResource(&resources->symbols.palette, true);
    InitializeFrisbeeTileResource(&resources->staticFrames.tiles, 3);
    InitializeFrisbeePaletteResource(&resources->staticFrames.palette, true);
    InitializeFrisbeeTileResource(&resources->character.tiles, 6);
    InitializeFrisbeePaletteResource(&resources->character.palette, true);
    InitializeFrisbeeTileResource(&resources->indicator.tiles, 2);
    InitializeFrisbeePaletteResource(&resources->indicator.palette, true);
    InitializeFrisbeeTileResource(&resources->secondary.tiles, 2);
    InitializeFrisbeePaletteResource(&resources->secondary.palette, true);
    InitializeFrisbeeTileResource(&resources->sharedTiles[0], 3);
    InitializeFrisbeeTileResource(&resources->sharedTiles[1], 3);
    InitializeFrisbeePaletteResource(&resources->sharedPalette, true);
    for (u32 sprite = 0; sprite < 2; ++sprite)
    {
        InitializeFrisbeeTileResource(&resources->modeSprites[sprite].tiles, 3);
        InitializeFrisbeePaletteResource(&resources->modeSprites[sprite].palette, false);
    }
    for (u32 sprite = 0; sprite < 4; ++sprite)
    {
        InitializeFrisbeeTileResource(&resources->decorations[sprite].tiles, 4);
        InitializeFrisbeePaletteResource(&resources->decorations[sprite].palette, false);
    }
    InitializeFrisbeeTileResource(&resources->spriteListTiles, 4);
    for (u32 palette = 0; palette < 2; ++palette)
        InitializeFrisbeePaletteResource(&resources->spriteListPalettes[palette], false);
    for (u32 palette = 0; palette < 2; ++palette)
        RenewFrisbeePalette(&resources->spriteListPalettes[palette]);
    screen->scoreDisplayMode = kind;
    screen->articleChoice.vtable = vtable_unk_080E7950;
    screen->articleChoice.articleId = 0;
    screen->gaugeLimit = (*(u32 *) (screen->game + 0x1c9c) >> 13) & 255;
    screen->affection = ((Animal *) (screen->game + 0x1c70))->GetAffection();
    screen->animationPhase = 0;
    screen->animationVariant = 0;
    screen->backgroundFrame = 0;
    screen->backgroundFrameTimer = 0;
    screen->firstThrowDistance = 0;
    screen->secondThrowDistance = 0;
    screen->recordDistance = *(u16 *) (screen->game + 0x1c9c) & 1023;
    screen->visibleScores = 7;
    screen->flashingScores = 0;
    screen->flashTimer = 0;
    screen->throwIndex = 0;
    screen->distraction = (screen->game[0x1c9d] >> 2) & 7;
    screen->inputFlags = 0;
    screen->screenPhase = 2;
    return (FestivalResultsScreen *) screen;
}

inline void UploadFrisbeeFramePalette(const SpriteFrameView & frame, FestivalResultsResource * palette)
{
    const void * pixels = frame.palette_bytes.data;
    u32 index = ResourceHandle_GetIndex((ResourceHandleOwner *) palette, palette->handle);
    Dma3_Copy(pixels, (void *) (0x05000200 + index * 32), frame.palette_bytes.data ? frame.palette_bytes.length : 0);
}

inline void UploadFrisbeeFrameTiles(const SpriteFrameView & frame, FestivalResultsResource * tiles, u32 byteOffset)
{
    const void * pixels = frame.tile_bytes.data;
    u32 index = TileHandle_GetTileIndex((TileHeapOwner *) tiles, tiles->handle);
    Dma3_Copy(pixels, (void *) (0x06010000 + index * 32 + byteOffset), frame.tile_bytes.data ? frame.tile_bytes.length : 0);
}

EC SECTION(".text.frisbee.08055264") void InitializeFrisbeeGraphics(void * memory)
{
    FrisbeeInitializationState * screen = (FrisbeeInitializationState *) memory;
    FrisbeeSceneResources * resources = &screen->resources;
    SpriteFrameView frame = GetFestivalResultsAnimationFrame(&screen->sprites[1].sprite.animator);
    UploadFrisbeeFramePalette(frame, &resources->primary.palette);
    SpriteAnimator * symbols = &screen->sprites[2].sprite.animator;
    frame = GetFestivalResultsAnimationFrame(symbols);
    UploadFrisbeeFramePalette(frame, &resources->symbols.palette);
    u32 tileOffset = 0;
    for (u32 symbol = 0; symbol < 27; ++symbol)
    {
        SetSpriteAnimatorClip(symbols, symbol);
        frame = GetFestivalResultsAnimationFrame(symbols);
        screen->symbolTileOffsets[symbol] = tileOffset;
        UploadFrisbeeFrameTiles(frame, &resources->symbols.tiles, tileOffset * 32);
        tileOffset += (frame.tile_bytes.data ? frame.tile_bytes.length : 0) >> 5;
    }
    frame = GetFestivalResultsAnimationFrame(&screen->sprites[3].sprite.animator);
    UploadFrisbeeFramePalette(frame, &resources->staticFrames.palette);
    tileOffset = 0;
    for (u32 frameIndex = 0; frameIndex < 3; ++frameIndex)
    {
        frame = GetSpriteAnimationDataFrame((SpriteAnimationData *) screen->animationData[2], frameIndex);
        UploadFrisbeeFrameTiles(frame, &resources->staticFrames.tiles, tileOffset * 32);
        tileOffset += (frame.tile_bytes.data ? frame.tile_bytes.length : 0) >> 5;
    }
    SpriteAnimator * indicator = &screen->sprites[4].sprite.animator;
    SetSpriteAnimatorClip(indicator, 0x91a);
    frame = GetFestivalResultsAnimationFrame(indicator);
    UploadFrisbeeFramePalette(frame, &resources->indicator.palette);
    UploadFrisbeeFrameTiles(frame, &resources->indicator.tiles, 0);
    SetSpriteAnimatorClip(indicator, 0x91b);
    frame = GetFestivalResultsAnimationFrame(indicator);
    UploadFrisbeeFrameTiles(frame, &resources->indicator.tiles, 64);
    frame = GetFestivalResultsAnimationFrame(&screen->sprites[5].sprite.animator);
    UploadFrisbeeFramePalette(frame, &resources->secondary.palette);
    screen->sprites[5].visible = 0;
    frame = GetFestivalResultsAnimationFrame(&screen->sprites[6].sprite.animator);
    UploadFrisbeeFramePalette(frame, &resources->sharedPalette);
    if (screen->scoreDisplayMode == 1)
    {
        SpriteAnimator * decoration = &screen->sprites[8].sprite.animator;
        for (u32 sprite = 0; sprite < 3; ++sprite)
        {
            FrisbeeSceneResourcePair * allocation = &resources->decorations[sprite];
            RenewFrisbeePalette(&allocation->palette);
            SetSpriteAnimatorClip(decoration, gUnk_080FA36C[sprite]);
            frame = GetFestivalResultsAnimationFrame(decoration);
            UploadFrisbeeFramePalette(frame, &allocation->palette);
            UploadFrisbeeFrameTiles(frame, &allocation->tiles, 0);
        }
        i16 position = 40;
        for (u32 marker = 0; marker < 16; ++marker)
        {
            i32 spacing = marker & 1 ? ((rand() >> 8) & 1) + 1 : ((rand() >> 8) & 3) + 4;
            screen->courseMarkers[marker].x = position + spacing * 24;
            position = screen->courseMarkers[marker].x;
            screen->courseMarkers[marker].frame = marker % 3;
        }
    }
    else
    {
        RenewFrisbeePalette(&resources->modeSprites[0].palette);
        frame = GetFestivalResultsAnimationFrame(&screen->sprites[9].sprite.animator);
        UploadFrisbeeFramePalette(frame, &resources->modeSprites[0].palette);
        UploadFrisbeeFrameTiles(frame, &resources->modeSprites[0].tiles, 0);
        screen->sprites[9].visible = 0;
        RenewFrisbeePalette(&resources->modeSprites[1].palette);
        screen->sprites[10].visible = 0;
    }
}

#else

EC NAKED SECTION(".text.frisbee.080522F8") FestivalResultsScreen * InitializeFrisbeeScreen(void *, void *, u8)
{
    asm_unified(
        "	push {r4, r5, r6, r7, lr}\n"
        "	mov r7, sl\n"
        "	mov r6, sb\n"
        "	mov r5, r8\n"
        "	push {r5, r6, r7}\n"
        "	sub sp, #0x24\n"
        "	adds r7, r0, #0\n"
        "	adds r6, r1, #0\n"
        "	lsls r2, r2, #0x18\n"
        "	lsrs r2, r2, #0x18\n"
        "	str r2, [sp, #0x18]\n"
        "	add r1, sp, #0x14\n"
        "	movs r0, #0x1e\n"
        "	movs r2, #1\n"
        "	movs r4, #0\n"
        "	movs r5, #0\n"
        "	strh r0, [r1]\n"
        "	strh r2, [r1, #2]\n"
        "	adds r0, r7, #0\n"
        "	bl HardwareContext_InitializeWithKeyRepeat\n"
        "	ldr r0, .L08052710 @ =vtable_unk_080E7944\n"
        "	str r0, [r7, #4]\n"
        "	str r6, [r7, #8]\n"
        "	str r5, [r7, #0xc]\n"
        "	movs r0, #4\n"
        "	bl __builtin_new\n"
        "	mov r8, r0\n"
        "	add r0, sp, #0xc\n"
        "	bl TilePool_Initialize\n"
        "	add r6, sp, #0x10\n"
        "	adds r0, r6, #0\n"
        "	bl ResourcePool_Initialize\n"
        "	ldr r0, [r7, #0xc]\n"
        "	str r0, [sp]\n"
        "	add r0, sp, #0xc\n"
        "	str r0, [sp, #4]\n"
        "	str r6, [sp, #8]\n"
        "	mov r0, r8\n"
        "	movs r1, #0\n"
        "	movs r2, #0x1f\n"
        "	movs r3, #0\n"
        "	bl CreateMessageWindow\n"
        "	str r0, [r7, #0x10]\n"
        "	adds r0, r6, #0\n"
        "	movs r1, #2\n"
        "	bl ResourcePool_Destroy\n"
        "	add r0, sp, #0xc\n"
        "	movs r1, #2\n"
        "	bl TilePool_Destroy\n"
        "	adds r0, r7, #0\n"
        "	adds r0, #0x14\n"
        "	movs r1, #1\n"
        "	bl AudioPlayer_Initialize\n"
        "	adds r0, r7, #0\n"
        "	adds r0, #0x18\n"
        "	movs r1, #0\n"
        "	bl AudioPlayer_Initialize\n"
        "	adds r0, r7, #0\n"
        "	adds r0, #0x1c\n"
        "	movs r1, #2\n"
        "	bl AudioPlayer_Initialize\n"
        "	adds r6, r7, #0\n"
        "	adds r6, #0x20\n"
        "	ldr r1, .L08052714 @ =gUnk_0858BA28\n"
        "	adds r0, r6, #0\n"
        "	bl func_0805E6CC\n"
        "	movs r1, #0x50\n"
        "	adds r1, r1, r7\n"
        "	mov sl, r1\n"
        "	ldr r1, .L08052718 @ =gUnk_0872DE44\n"
        "	mov r0, sl\n"
        "	bl func_0805E6CC\n"
        "	adds r2, r7, #0\n"
        "	adds r2, #0x80\n"
        "	str r2, [sp, #0x1c]\n"
        "	ldr r1, .L0805271C @ =gUnk_08740454\n"
        "	adds r0, r2, #0\n"
        "	bl func_0805E6CC\n"
        "	adds r0, r7, #0\n"
        "	adds r0, #0xb0\n"
        "	ldr r1, .L08052720 @ =gUnk_0873E5B0\n"
        "	bl func_0805E6CC\n"
        "	adds r0, r7, #0\n"
        "	adds r0, #0xe0\n"
        "	ldr r1, .L08052724 @ =gUnk_0873DE44\n"
        "	bl func_0805E6CC\n"
        "	movs r1, #0x88\n"
        "	lsls r1, r1, #1\n"
        "	adds r0, r7, r1\n"
        "	ldr r1, .L08052728 @ =gUnk_0873D6D8\n"
        "	bl func_0805E6CC\n"
        "	movs r2, #0xa0\n"
        "	lsls r2, r2, #1\n"
        "	adds r2, r2, r7\n"
        "	mov sb, r2\n"
        "	ldr r1, .L0805272C @ =gUnk_086678A0\n"
        "	mov r0, sb\n"
        "	bl func_0805E6CC\n"
        "	movs r1, #0xb8\n"
        "	lsls r1, r1, #1\n"
        "	adds r0, r7, r1\n"
        "	ldr r1, .L08052730 @ =gUnk_0873A6E8\n"
        "	bl func_0805E6CC\n"
        "	movs r2, #0xd0\n"
        "	lsls r2, r2, #1\n"
        "	adds r2, r2, r7\n"
        "	mov r8, r2\n"
        "	ldr r1, .L08052734 @ =gUnk_0873ED1C\n"
        "	mov r0, r8\n"
        "	bl func_0805E6CC\n"
        "	movs r0, #0xe8\n"
        "	lsls r0, r0, #1\n"
        "	adds r0, r7, r0\n"
        "	str r0, [sp, #0x20]\n"
        "	ldr r1, .L08052738 @ =gUnk_0871D51C\n"
        "	bl func_0805E6CC\n"
        "	movs r1, #0x80\n"
        "	lsls r1, r1, #2\n"
        "	adds r0, r7, r1\n"
        "	adds r1, r6, #0\n"
        "	movs r2, #0x8e\n"
        "	movs r3, #0x80\n"
        "	lsls r3, r3, #1\n"
        "	bl func_0805E824\n"
        "	movs r2, #0x85\n"
        "	lsls r2, r2, #2\n"
        "	adds r0, r7, r2\n"
        "	strh r5, [r0]\n"
        "	strh r5, [r0, #2]\n"
        "	strh r5, [r0, #4]\n"
        "	strh r5, [r0, #6]\n"
        "	strh r5, [r0, #8]\n"
        "	str r5, [r0, #0xc]\n"
        "	strb r4, [r0, #0x10]\n"
        "	strb r4, [r0, #0x11]\n"
        "	str r5, [r0, #0x14]\n"
        "	strb r4, [r0, #0x18]\n"
        "	movs r1, #0x8d\n"
        "	lsls r1, r1, #2\n"
        "	adds r0, r7, r1\n"
        "	strb r4, [r0]\n"
        "	adds r2, #0x24\n"
        "	adds r0, r7, r2\n"
        "	adds r1, r6, #0\n"
        "	ldr r2, .L0805273C @ =0x0000033B\n"
        "	movs r3, #0x80\n"
        "	lsls r3, r3, #1\n"
        "	bl func_0805E824\n"
        "	movs r1, #0x93\n"
        "	lsls r1, r1, #2\n"
        "	adds r0, r7, r1\n"
        "	strh r5, [r0]\n"
        "	strh r5, [r0, #2]\n"
        "	strh r5, [r0, #4]\n"
        "	strh r5, [r0, #6]\n"
        "	strh r5, [r0, #8]\n"
        "	str r5, [r0, #0xc]\n"
        "	strb r4, [r0, #0x10]\n"
        "	strb r4, [r0, #0x11]\n"
        "	str r5, [r0, #0x14]\n"
        "	strb r4, [r0, #0x18]\n"
        "	movs r2, #0x9b\n"
        "	lsls r2, r2, #2\n"
        "	adds r0, r7, r2\n"
        "	strb r4, [r0]\n"
        "	adds r1, #0x24\n"
        "	adds r0, r7, r1\n"
        "	mov r1, sl\n"
        "	movs r2, #0\n"
        "	movs r3, #0x80\n"
        "	lsls r3, r3, #1\n"
        "	bl func_0805E824\n"
        "	movs r2, #0xa1\n"
        "	lsls r2, r2, #2\n"
        "	adds r0, r7, r2\n"
        "	strh r5, [r0]\n"
        "	strh r5, [r0, #2]\n"
        "	strh r5, [r0, #4]\n"
        "	strh r5, [r0, #6]\n"
        "	strh r5, [r0, #8]\n"
        "	str r5, [r0, #0xc]\n"
        "	strb r4, [r0, #0x10]\n"
        "	strb r4, [r0, #0x11]\n"
        "	str r5, [r0, #0x14]\n"
        "	strb r4, [r0, #0x18]\n"
        "	movs r1, #0xa9\n"
        "	lsls r1, r1, #2\n"
        "	adds r0, r7, r1\n"
        "	strb r4, [r0]\n"
        "	adds r2, #0x24\n"
        "	adds r0, r7, r2\n"
        "	ldr r1, [sp, #0x1c]\n"
        "	movs r2, #0\n"
        "	movs r3, #0x80\n"
        "	lsls r3, r3, #1\n"
        "	bl func_0805E824\n"
        "	movs r1, #0xaf\n"
        "	lsls r1, r1, #2\n"
        "	adds r0, r7, r1\n"
        "	strh r5, [r0]\n"
        "	strh r5, [r0, #2]\n"
        "	strh r5, [r0, #4]\n"
        "	strh r5, [r0, #6]\n"
        "	strh r5, [r0, #8]\n"
        "	str r5, [r0, #0xc]\n"
        "	strb r4, [r0, #0x10]\n"
        "	strb r4, [r0, #0x11]\n"
        "	str r5, [r0, #0x14]\n"
        "	strb r4, [r0, #0x18]\n"
        "	movs r2, #0xb7\n"
        "	lsls r2, r2, #2\n"
        "	adds r0, r7, r2\n"
        "	strb r4, [r0]\n"
        "	adds r1, #0x24\n"
        "	adds r0, r7, r1\n"
        "	adds r1, r6, #0\n"
        "	ldr r2, .L08052740 @ =0x0000091A\n"
        "	movs r3, #0x80\n"
        "	lsls r3, r3, #1\n"
        "	bl func_0805E824\n"
        "	movs r2, #0xbd\n"
        "	lsls r2, r2, #2\n"
        "	adds r0, r7, r2\n"
        "	strh r5, [r0]\n"
        "	strh r5, [r0, #2]\n"
        "	strh r5, [r0, #4]\n"
        "	strh r5, [r0, #6]\n"
        "	strh r5, [r0, #8]\n"
        "	str r5, [r0, #0xc]\n"
        "	strb r4, [r0, #0x10]\n"
        "	strb r4, [r0, #0x11]\n"
        "	str r5, [r0, #0x14]\n"
        "	strb r4, [r0, #0x18]\n"
        "	movs r1, #0xc5\n"
        "	lsls r1, r1, #2\n"
        "	adds r0, r7, r1\n"
        "	strb r4, [r0]\n"
        "	adds r2, #0x24\n"
        "	adds r0, r7, r2\n"
        "	mov r1, sb\n"
        "	movs r2, #0xc9\n"
        "	movs r3, #0x80\n"
        "	lsls r3, r3, #1\n"
        "	bl func_0805E824\n"
        "	movs r1, #0xcb\n"
        "	lsls r1, r1, #2\n"
        "	adds r0, r7, r1\n"
        "	strh r5, [r0]\n"
        "	strh r5, [r0, #2]\n"
        "	strh r5, [r0, #4]\n"
        "	strh r5, [r0, #6]\n"
        "	strh r5, [r0, #8]\n"
        "	str r5, [r0, #0xc]\n"
        "	strb r4, [r0, #0x10]\n"
        "	strb r4, [r0, #0x11]\n"
        "	str r5, [r0, #0x14]\n"
        "	strb r4, [r0, #0x18]\n"
        "	movs r2, #0xd3\n"
        "	lsls r2, r2, #2\n"
        "	adds r0, r7, r2\n"
        "	strb r4, [r0]\n"
        "	adds r1, #0x24\n"
        "	adds r0, r7, r1\n"
        "	mov r1, r8\n"
        "	movs r2, #1\n"
        "	movs r3, #0x80\n"
        "	lsls r3, r3, #1\n"
        "	bl func_0805E824\n"
        "	movs r2, #0xd9\n"
        "	lsls r2, r2, #2\n"
        "	adds r0, r7, r2\n"
        "	strh r5, [r0]\n"
        "	strh r5, [r0, #2]\n"
        "	strh r5, [r0, #4]\n"
        "	strh r5, [r0, #6]\n"
        "	strh r5, [r0, #8]\n"
        "	str r5, [r0, #0xc]\n"
        "	strb r4, [r0, #0x10]\n"
        "	strb r4, [r0, #0x11]\n"
        "	str r5, [r0, #0x14]\n"
        "	strb r4, [r0, #0x18]\n"
        "	movs r1, #0xe1\n"
        "	lsls r1, r1, #2\n"
        "	adds r0, r7, r1\n"
        "	strb r4, [r0]\n"
        "	adds r2, #0x24\n"
        "	adds r0, r7, r2\n"
        "	mov r1, r8\n"
        "	movs r2, #2\n"
        "	movs r3, #0x80\n"
        "	lsls r3, r3, #1\n"
        "	bl func_0805E824\n"
        "	movs r1, #0xe7\n"
        "	lsls r1, r1, #2\n"
        "	adds r0, r7, r1\n"
        "	strh r5, [r0]\n"
        "	strh r5, [r0, #2]\n"
        "	strh r5, [r0, #4]\n"
        "	strh r5, [r0, #6]\n"
        "	strh r5, [r0, #8]\n"
        "	str r5, [r0, #0xc]\n"
        "	strb r4, [r0, #0x10]\n"
        "	strb r4, [r0, #0x11]\n"
        "	str r5, [r0, #0x14]\n"
        "	strb r4, [r0, #0x18]\n"
        "	movs r2, #0xef\n"
        "	lsls r2, r2, #2\n"
        "	adds r0, r7, r2\n"
        "	strb r4, [r0]\n"
        "	adds r1, #0x24\n"
        "	adds r0, r7, r1\n"
        "	adds r1, r6, #0\n"
        "	ldr r2, .L08052744 @ =0x00000641\n"
        "	movs r3, #0x80\n"
        "	lsls r3, r3, #1\n"
        "	bl func_0805E824\n"
        "	movs r2, #0xf5\n"
        "	lsls r2, r2, #2\n"
        "	adds r0, r7, r2\n"
        "	strh r5, [r0]\n"
        "	strh r5, [r0, #2]\n"
        "	strh r5, [r0, #4]\n"
        "	strh r5, [r0, #6]\n"
        "	strh r5, [r0, #8]\n"
        "	str r5, [r0, #0xc]\n"
        "	strb r4, [r0, #0x10]\n"
        "	strb r4, [r0, #0x11]\n"
        "	str r5, [r0, #0x14]\n"
        "	strb r4, [r0, #0x18]\n"
        "	movs r1, #0xfd\n"
        "	lsls r1, r1, #2\n"
        "	adds r0, r7, r1\n"
        "	strb r4, [r0]\n"
        "	adds r2, #0x24\n"
        "	adds r0, r7, r2\n"
        "	ldr r1, [sp, #0x20]\n"
        "	movs r2, #2\n"
        "	movs r3, #0x80\n"
        "	lsls r3, r3, #1\n"
        "	bl func_0805E824\n"
        "	ldr r1, .L08052748 @ =0x0000040C\n"
        "	adds r0, r7, r1\n"
        "	strh r5, [r0]\n"
        "	strh r5, [r0, #2]\n"
        "	strh r5, [r0, #4]\n"
        "	strh r5, [r0, #6]\n"
        "	strh r5, [r0, #8]\n"
        "	str r5, [r0, #0xc]\n"
        "	strb r4, [r0, #0x10]\n"
        "	strb r4, [r0, #0x11]\n"
        "	str r5, [r0, #0x14]\n"
        "	strb r4, [r0, #0x18]\n"
        "	ldr r2, .L0805274C @ =0x0000042C\n"
        "	adds r0, r7, r2\n"
        "	strb r4, [r0]\n"
        "	adds r1, #0x24\n"
        "	adds r0, r7, r1\n"
        "	mov r1, sb\n"
        "	movs r2, #0xa7\n"
        "	movs r3, #0x80\n"
        "	lsls r3, r3, #1\n"
        "	bl func_0805E824\n"
        "	ldr r2, .L08052750 @ =0x00000444\n"
        "	adds r0, r7, r2\n"
        "	strh r5, [r0]\n"
        "	strh r5, [r0, #2]\n"
        "	strh r5, [r0, #4]\n"
        "	strh r5, [r0, #6]\n"
        "	strh r5, [r0, #8]\n"
        "	str r5, [r0, #0xc]\n"
        "	strb r4, [r0, #0x10]\n"
        "	strb r4, [r0, #0x11]\n"
        "	str r5, [r0, #0x14]\n"
        "	strb r4, [r0, #0x18]\n"
        "	ldr r1, .L08052754 @ =0x00000464\n"
        "	adds r0, r7, r1\n"
        "	strb r4, [r0]\n"
        "	adds r2, #0x24\n"
        "	adds r4, r7, r2\n"
        "	adds r0, r4, #0\n"
        "	bl TileHeapOwner_Initialize\n"
        "	adds r0, r4, #0\n"
        "	movs r1, #4\n"
        "	bl TileHandle_Allocate\n"
        "	str r0, [r4, #4]\n"
        "	movs r0, #0x8e\n"
        "	lsls r0, r0, #3\n"
        "	adds r4, r7, r0\n"
        "	adds r0, r4, #0\n"
        "	bl ResourceHandles_Initialize\n"
        "	adds r0, r4, #0\n"
        "	bl ResourceHandle_Allocate\n"
        "	str r0, [r4, #4]\n"
        "	movs r1, #0x8f\n"
        "	lsls r1, r1, #3\n"
        "	adds r4, r7, r1\n"
        "	adds r0, r4, #0\n"
        "	bl TileHeapOwner_Initialize\n"
        "	adds r0, r4, #0\n"
        "	movs r1, #7\n"
        "	bl TileHandle_Allocate\n"
        "	str r0, [r4, #4]\n"
        "	movs r2, #0x90\n"
        "	lsls r2, r2, #3\n"
        "	adds r4, r7, r2\n"
        "	adds r0, r4, #0\n"
        "	bl ResourceHandles_Initialize\n"
        "	adds r0, r4, #0\n"
        "	bl ResourceHandle_Allocate\n"
        "	str r0, [r4, #4]\n"
        "	movs r0, #0x91\n"
        "	lsls r0, r0, #3\n"
        "	adds r4, r7, r0\n"
        "	adds r0, r4, #0\n"
        "	bl TileHeapOwner_Initialize\n"
        "	adds r0, r4, #0\n"
        "	movs r1, #3\n"
        "	bl TileHandle_Allocate\n"
        "	str r0, [r4, #4]\n"
        "	movs r1, #0x92\n"
        "	lsls r1, r1, #3\n"
        "	adds r4, r7, r1\n"
        "	adds r0, r4, #0\n"
        "	bl ResourceHandles_Initialize\n"
        "	adds r0, r4, #0\n"
        "	bl ResourceHandle_Allocate\n"
        "	str r0, [r4, #4]\n"
        "	movs r2, #0x93\n"
        "	lsls r2, r2, #3\n"
        "	adds r4, r7, r2\n"
        "	adds r0, r4, #0\n"
        "	bl TileHeapOwner_Initialize\n"
        "	adds r0, r4, #0\n"
        "	movs r1, #6\n"
        "	bl TileHandle_Allocate\n"
        "	str r0, [r4, #4]\n"
        "	movs r0, #0x94\n"
        "	lsls r0, r0, #3\n"
        "	adds r4, r7, r0\n"
        "	adds r0, r4, #0\n"
        "	bl ResourceHandles_Initialize\n"
        "	adds r0, r4, #0\n"
        "	bl ResourceHandle_Allocate\n"
        "	str r0, [r4, #4]\n"
        "	movs r1, #0x95\n"
        "	lsls r1, r1, #3\n"
        "	adds r4, r7, r1\n"
        "	adds r0, r4, #0\n"
        "	bl TileHeapOwner_Initialize\n"
        "	adds r0, r4, #0\n"
        "	movs r1, #2\n"
        "	bl TileHandle_Allocate\n"
        "	str r0, [r4, #4]\n"
        "	movs r2, #0x96\n"
        "	lsls r2, r2, #3\n"
        "	adds r4, r7, r2\n"
        "	adds r0, r4, #0\n"
        "	bl ResourceHandles_Initialize\n"
        "	adds r0, r4, #0\n"
        "	bl ResourceHandle_Allocate\n"
        "	str r0, [r4, #4]\n"
        "	movs r0, #0x97\n"
        "	lsls r0, r0, #3\n"
        "	adds r4, r7, r0\n"
        "	adds r0, r4, #0\n"
        "	bl TileHeapOwner_Initialize\n"
        "	adds r0, r4, #0\n"
        "	movs r1, #2\n"
        "	bl TileHandle_Allocate\n"
        "	b .L08052758\n"
        "	.align 2, 0\n"
        ".L08052710: .4byte vtable_unk_080E7944\n"
        ".L08052714: .4byte gUnk_0858BA28\n"
        ".L08052718: .4byte gUnk_0872DE44\n"
        ".L0805271C: .4byte gUnk_08740454\n"
        ".L08052720: .4byte gUnk_0873E5B0\n"
        ".L08052724: .4byte gUnk_0873DE44\n"
        ".L08052728: .4byte gUnk_0873D6D8\n"
        ".L0805272C: .4byte gUnk_086678A0\n"
        ".L08052730: .4byte gUnk_0873A6E8\n"
        ".L08052734: .4byte gUnk_0873ED1C\n"
        ".L08052738: .4byte gUnk_0871D51C\n"
        ".L0805273C: .4byte 0x0000033B\n"
        ".L08052740: .4byte 0x0000091A\n"
        ".L08052744: .4byte 0x00000641\n"
        ".L08052748: .4byte 0x0000040C\n"
        ".L0805274C: .4byte 0x0000042C\n"
        ".L08052750: .4byte 0x00000444\n"
        ".L08052754: .4byte 0x00000464\n"
        ".L08052758:\n"
        "	str r0, [r4, #4]\n"
        "	movs r1, #0x98\n"
        "	lsls r1, r1, #3\n"
        "	adds r4, r7, r1\n"
        "	adds r0, r4, #0\n"
        "	bl ResourceHandles_Initialize\n"
        "	adds r0, r4, #0\n"
        "	bl ResourceHandle_Allocate\n"
        "	str r0, [r4, #4]\n"
        "	movs r2, #0x99\n"
        "	lsls r2, r2, #3\n"
        "	adds r4, r7, r2\n"
        "	adds r0, r4, #0\n"
        "	bl TileHeapOwner_Initialize\n"
        "	adds r0, r4, #0\n"
        "	movs r1, #3\n"
        "	bl TileHandle_Allocate\n"
        "	str r0, [r4, #4]\n"
        "	movs r0, #0x9a\n"
        "	lsls r0, r0, #3\n"
        "	adds r4, r7, r0\n"
        "	adds r0, r4, #0\n"
        "	bl TileHeapOwner_Initialize\n"
        "	adds r0, r4, #0\n"
        "	movs r1, #3\n"
        "	bl TileHandle_Allocate\n"
        "	str r0, [r4, #4]\n"
        "	movs r1, #0x9b\n"
        "	lsls r1, r1, #3\n"
        "	adds r4, r7, r1\n"
        "	adds r0, r4, #0\n"
        "	bl ResourceHandles_Initialize\n"
        "	adds r0, r4, #0\n"
        "	bl ResourceHandle_Allocate\n"
        "	str r0, [r4, #4]\n"
        "	movs r2, #0x9c\n"
        "	lsls r2, r2, #3\n"
        "	adds r4, r7, r2\n"
        "	adds r0, r4, #0\n"
        "	bl TileHeapOwner_Initialize\n"
        "	adds r0, r4, #0\n"
        "	movs r1, #3\n"
        "	bl TileHandle_Allocate\n"
        "	str r0, [r4, #4]\n"
        "	movs r0, #0x9d\n"
        "	lsls r0, r0, #3\n"
        "	adds r4, r7, r0\n"
        "	adds r0, r4, #0\n"
        "	bl ResourceHandles_Initialize\n"
        "	str r5, [r4, #4]\n"
        "	movs r1, #0x9e\n"
        "	lsls r1, r1, #3\n"
        "	adds r4, r7, r1\n"
        "	adds r0, r4, #0\n"
        "	bl TileHeapOwner_Initialize\n"
        "	adds r0, r4, #0\n"
        "	movs r1, #3\n"
        "	bl TileHandle_Allocate\n"
        "	str r0, [r4, #4]\n"
        "	movs r2, #0x9f\n"
        "	lsls r2, r2, #3\n"
        "	adds r4, r7, r2\n"
        "	adds r0, r4, #0\n"
        "	bl ResourceHandles_Initialize\n"
        "	str r5, [r4, #4]\n"
        "	movs r0, #0xa0\n"
        "	lsls r0, r0, #3\n"
        "	adds r5, r7, r0\n"
        "	movs r6, #3\n"
        ".L080527FE:\n"
        "	adds r0, r5, #0\n"
        "	bl TileHeapOwner_Initialize\n"
        "	adds r0, r5, #0\n"
        "	movs r1, #4\n"
        "	bl TileHandle_Allocate\n"
        "	str r0, [r5, #4]\n"
        "	adds r4, r5, #0\n"
        "	adds r4, #8\n"
        "	adds r0, r4, #0\n"
        "	bl ResourceHandles_Initialize\n"
        "	movs r0, #0\n"
        "	str r0, [r4, #4]\n"
        "	adds r5, #0x10\n"
        "	subs r6, #1\n"
        "	subs r0, #1\n"
        "	cmp r6, r0\n"
        "	bne .L080527FE\n"
        "	movs r1, #0xa8\n"
        "	lsls r1, r1, #3\n"
        "	adds r1, r1, r7\n"
        "	mov r8, r1\n"
        "	mov r0, r8\n"
        "	bl TileHeapOwner_Initialize\n"
        "	mov r0, r8\n"
        "	movs r1, #4\n"
        "	bl TileHandle_Allocate\n"
        "	mov r2, r8\n"
        "	str r0, [r2, #4]\n"
        "	movs r0, #0xa9\n"
        "	lsls r0, r0, #3\n"
        "	adds r4, r7, r0\n"
        "	movs r5, #1\n"
        "	movs r1, #0\n"
        "	mov sb, r1\n"
        ".L0805284C:\n"
        "	adds r0, r4, #0\n"
        "	bl ResourceHandles_Initialize\n"
        "	mov r2, sb\n"
        "	str r2, [r4, #4]\n"
        "	adds r4, #8\n"
        "	subs r5, #1\n"
        "	cmp r5, r6\n"
        "	bne .L0805284C\n"
        "	movs r6, #0\n"
        "	mov r5, r8\n"
        "	adds r5, #0xc\n"
        ".L08052864:\n"
        "	lsls r4, r6, #3\n"
        "	add r4, r8\n"
        "	adds r4, #8\n"
        "	ldr r1, [r5]\n"
        "	adds r0, r4, #0\n"
        "	bl ResourceHandle_Release\n"
        "	adds r0, r4, #0\n"
        "	bl ResourceHandle_Allocate\n"
        "	str r0, [r5]\n"
        "	adds r5, #8\n"
        "	adds r6, #1\n"
        "	cmp r6, #1\n"
        "	bls .L08052864\n"
        "	movs r0, #2\n"
        "	mov r8, r0\n"
        "	ldr r1, .L08052940 @ =0x00002324\n"
        "	adds r0, r7, r1\n"
        "	movs r4, #0\n"
        "	mov r2, sp\n"
        "	ldrb r2, [r2, #0x18]\n"
        "	strb r2, [r0]\n"
        "	ldr r0, .L08052944 @ =0x000023A0\n"
        "	adds r1, r7, r0\n"
        "	ldr r0, .L08052948 @ =vtable_unk_080E7950\n"
        "	str r0, [r1]\n"
        "	movs r5, #0\n"
        "	strh r4, [r1, #4]\n"
        "	ldr r0, [r7, #8]\n"
        "	ldr r6, .L0805294C @ =0x00001C9C\n"
        "	adds r0, r0, r6\n"
        "	ldr r0, [r0]\n"
        "	lsls r0, r0, #0xb\n"
        "	lsrs r0, r0, #0x18\n"
        "	ldr r2, .L08052950 @ =0x00002264\n"
        "	adds r1, r7, r2\n"
        "	strh r0, [r1]\n"
        "	ldr r0, [r7, #8]\n"
        "	ldr r1, .L08052954 @ =0x00001C70\n"
        "	adds r0, r0, r1\n"
        "	bl GetAffection__C6Animal\n"
        "	ldr r2, .L08052958 @ =0x00002266\n"
        "	adds r1, r7, r2\n"
        "	strh r0, [r1]\n"
        "	ldr r1, .L0805295C @ =0x0000225C\n"
        "	adds r0, r7, r1\n"
        "	str r4, [r0]\n"
        "	subs r2, #6\n"
        "	adds r0, r7, r2\n"
        "	str r4, [r0]\n"
        "	ldr r1, .L08052960 @ =0x00001D58\n"
        "	adds r0, r7, r1\n"
        "	strb r5, [r0]\n"
        "	ldr r2, .L08052964 @ =0x00001D59\n"
        "	adds r0, r7, r2\n"
        "	strb r5, [r0]\n"
        "	ldr r1, .L08052968 @ =0x000022C8\n"
        "	adds r0, r7, r1\n"
        "	strh r4, [r0]\n"
        "	ldr r2, .L0805296C @ =0x000022CA\n"
        "	adds r0, r7, r2\n"
        "	strh r4, [r0]\n"
        "	ldr r0, [r7, #8]\n"
        "	adds r0, r0, r6\n"
        "	ldrh r0, [r0]\n"
        "	lsls r0, r0, #0x16\n"
        "	lsrs r0, r0, #0x16\n"
        "	subs r2, #4\n"
        "	adds r1, r7, r2\n"
        "	strh r0, [r1]\n"
        "	ldr r0, .L08052970 @ =0x000022CC\n"
        "	adds r1, r7, r0\n"
        "	movs r0, #7\n"
        "	strb r0, [r1]\n"
        "	ldr r1, .L08052974 @ =0x000022CD\n"
        "	adds r0, r7, r1\n"
        "	strb r5, [r0]\n"
        "	adds r2, #8\n"
        "	adds r0, r7, r2\n"
        "	strb r5, [r0]\n"
        "	adds r1, #0x58\n"
        "	adds r0, r7, r1\n"
        "	strb r5, [r0]\n"
        "	ldr r0, [r7, #8]\n"
        "	ldr r2, .L08052978 @ =0x00001C9D\n"
        "	adds r0, r0, r2\n"
        "	ldrb r0, [r0]\n"
        "	lsls r0, r0, #0x1b\n"
        "	lsrs r0, r0, #0x1d\n"
        "	ldr r2, .L0805297C @ =0x00002326\n"
        "	adds r1, r7, r2\n"
        "	strb r0, [r1]\n"
        "	ldr r1, .L08052980 @ =0x00002321\n"
        "	adds r0, r7, r1\n"
        "	strb r5, [r0]\n"
        "	adds r2, #6\n"
        "	adds r0, r7, r2\n"
        "	mov r1, r8\n"
        "	strh r1, [r0]\n"
        "	adds r0, r7, #0\n"
        "	add sp, #0x24\n"
        "	pop {r3, r4, r5}\n"
        "	mov r8, r3\n"
        "	mov sb, r4\n"
        "	mov sl, r5\n"
        "	pop {r4, r5, r6, r7}\n"
        "	pop {r1}\n"
        "	bx r1\n"
        "	.align 2, 0\n"
        ".L08052940: .4byte 0x00002324\n"
        ".L08052944: .4byte 0x000023A0\n"
        ".L08052948: .4byte vtable_unk_080E7950\n"
        ".L0805294C: .4byte 0x00001C9C\n"
        ".L08052950: .4byte 0x00002264\n"
        ".L08052954: .4byte 0x00001C70\n"
        ".L08052958: .4byte 0x00002266\n"
        ".L0805295C: .4byte 0x0000225C\n"
        ".L08052960: .4byte 0x00001D58\n"
        ".L08052964: .4byte 0x00001D59\n"
        ".L08052968: .4byte 0x000022C8\n"
        ".L0805296C: .4byte 0x000022CA\n"
        ".L08052970: .4byte 0x000022CC\n"
        ".L08052974: .4byte 0x000022CD\n"
        ".L08052978: .4byte 0x00001C9D\n"
        ".L0805297C: .4byte 0x00002326\n"
        ".L08052980: .4byte 0x00002321\n"
    );
}

EC NAKED SECTION(".text.frisbee.08055264") void InitializeFrisbeeGraphics(void *)
{
    asm_unified(
        "	push {r4, r5, r6, r7, lr}\n"
        "	mov r7, sl\n"
        "	mov r6, sb\n"
        "	mov r5, r8\n"
        "	push {r5, r6, r7}\n"
        "	sub sp, #0x64\n"
        "	adds r7, r0, #0\n"
        "	mov r1, sp\n"
        "	movs r0, #0\n"
        "	str r0, [sp]\n"
        "	strh r0, [r1, #4]\n"
        "	add r1, sp, #8\n"
        "	str r0, [sp, #8]\n"
        "	strh r0, [r1, #4]\n"
        "	add r5, sp, #0x10\n"
        "	str r0, [sp, #0x10]\n"
        "	strh r0, [r5, #4]\n"
        "	add r1, sp, #0x18\n"
        "	str r0, [sp, #0x18]\n"
        "	strh r0, [r1, #4]\n"
        "	movs r2, #0x8e\n"
        "	lsls r2, r2, #2\n"
        "	adds r0, r7, r2\n"
        "	ldr r1, [r0]\n"
        "	ldr r3, [r1]\n"
        "	ldrh r2, [r0, #0xc]\n"
        "	movs r4, #0x8f\n"
        "	lsls r4, r4, #2\n"
        "	adds r0, r7, r4\n"
        "	lsls r2, r2, #2\n"
        "	ldr r0, [r0]\n"
        "	adds r0, r0, r2\n"
        "	ldrh r2, [r0]\n"
        "	add r0, sp, #0x20\n"
        "	ldr r3, [r3, #0x10]\n"
        "	bl _call_via_r3\n"
        "	add r4, sp, #0x20\n"
        "	adds r0, r4, #0\n"
        "	adds r1, r4, #0\n"
        "	movs r2, #0x20\n"
        "	bl memcpy\n"
        "	mov r1, sp\n"
        "	adds r0, r4, #0\n"
        "	ldm r0!, {r2, r3, r6}\n"
        "	stm r1!, {r2, r3, r6}\n"
        "	ldm r0!, {r2, r3, r6}\n"
        "	stm r1!, {r2, r3, r6}\n"
        "	ldm r0!, {r2, r6}\n"
        "	stm r1!, {r2, r6}\n"
        "	ldr r3, [sp, #0x10]\n"
        "	mov r8, r3\n"
        "	movs r6, #0x8e\n"
        "	lsls r6, r6, #3\n"
        "	adds r0, r7, r6\n"
        "	ldr r1, [r0, #4]\n"
        "	bl ResourceHandle_GetIndex\n"
        "	lsls r0, r0, #5\n"
        "	ldr r1, .L0805568C @ =0x05000200\n"
        "	mov sb, r1\n"
        "	adds r1, r0, r1\n"
        "	ldr r0, [sp, #0x10]\n"
        "	movs r2, #0\n"
        "	mov sl, r4\n"
        "	cmp r0, #0\n"
        "	beq .L080552F0\n"
        "	mov r3, sp\n"
        "	ldrh r2, [r3, #0x14]\n"
        ".L080552F0:\n"
        "	mov r0, r8\n"
        "	bl Dma3_Copy\n"
        "	movs r4, #0x9c\n"
        "	lsls r4, r4, #2\n"
        "	adds r0, r7, r4\n"
        "	ldr r1, [r0]\n"
        "	ldr r3, [r1]\n"
        "	ldrh r2, [r0, #0xc]\n"
        "	movs r5, #0x9d\n"
        "	lsls r5, r5, #2\n"
        "	adds r4, r7, r5\n"
        "	lsls r2, r2, #2\n"
        "	ldr r0, [r4]\n"
        "	adds r0, r0, r2\n"
        "	ldrh r2, [r0]\n"
        "	mov r0, sl\n"
        "	ldr r3, [r3, #0x10]\n"
        "	bl _call_via_r3\n"
        "	mov r0, sl\n"
        "	mov r1, sl\n"
        "	movs r2, #0x20\n"
        "	bl memcpy\n"
        "	mov r1, sp\n"
        "	mov r0, sl\n"
        "	ldm r0!, {r2, r3, r6}\n"
        "	stm r1!, {r2, r3, r6}\n"
        "	ldm r0!, {r2, r5, r6}\n"
        "	stm r1!, {r2, r5, r6}\n"
        "	ldm r0!, {r3, r5}\n"
        "	stm r1!, {r3, r5}\n"
        "	ldr r5, [sp, #0x10]\n"
        "	movs r6, #0x90\n"
        "	lsls r6, r6, #3\n"
        "	adds r0, r7, r6\n"
        "	ldr r1, [r0, #4]\n"
        "	bl ResourceHandle_GetIndex\n"
        "	lsls r0, r0, #5\n"
        "	mov r2, sb\n"
        "	adds r1, r0, r2\n"
        "	ldr r0, [sp, #0x10]\n"
        "	movs r2, #0\n"
        "	str r4, [sp, #0x60]\n"
        "	cmp r0, #0\n"
        "	beq .L08055354\n"
        "	mov r3, sp\n"
        "	ldrh r2, [r3, #0x14]\n"
        ".L08055354:\n"
        "	adds r0, r5, #0\n"
        "	bl Dma3_Copy\n"
        "	movs r6, #0\n"
        "	movs r5, #0\n"
        "	movs r4, #0xab\n"
        "	lsls r4, r4, #2\n"
        "	adds r4, r7, r4\n"
        "	str r4, [sp, #0x48]\n"
        "	adds r0, r7, #0\n"
        "	adds r0, #0x80\n"
        "	str r0, [sp, #0x54]\n"
        "	movs r1, #0xb9\n"
        "	lsls r1, r1, #2\n"
        "	adds r1, r7, r1\n"
        "	str r1, [sp, #0x4c]\n"
        "	movs r2, #0xc7\n"
        "	lsls r2, r2, #2\n"
        "	adds r2, r7, r2\n"
        "	str r2, [sp, #0x50]\n"
        "	movs r3, #0xd5\n"
        "	lsls r3, r3, #2\n"
        "	adds r3, r7, r3\n"
        "	str r3, [sp, #0x58]\n"
        "	movs r4, #0x9c\n"
        "	lsls r4, r4, #2\n"
        "	adds r4, r4, r7\n"
        "	mov r8, r4\n"
        "	mov sb, sl\n"
        ".L0805538E:\n"
        "	mov r0, r8\n"
        "	adds r1, r5, #0\n"
        "	bl func_0805E860\n"
        "	mov r0, r8\n"
        "	ldr r1, [r0]\n"
        "	ldr r3, [r1]\n"
        "	ldrh r2, [r0, #0xc]\n"
        "	lsls r2, r2, #2\n"
        "	ldr r4, [sp, #0x60]\n"
        "	ldr r0, [r4]\n"
        "	adds r0, r0, r2\n"
        "	ldrh r2, [r0]\n"
        "	add r0, sp, #0x20\n"
        "	ldr r3, [r3, #0x10]\n"
        "	bl _call_via_r3\n"
        "	mov r0, sb\n"
        "	mov r1, sb\n"
        "	movs r2, #0x20\n"
        "	bl memcpy\n"
        "	mov r1, sp\n"
        "	mov r0, sb\n"
        "	ldm r0!, {r2, r3, r4}\n"
        "	stm r1!, {r2, r3, r4}\n"
        "	ldm r0!, {r2, r3, r4}\n"
        "	stm r1!, {r2, r3, r4}\n"
        "	ldm r0!, {r2, r3}\n"
        "	stm r1!, {r2, r3}\n"
        "	lsls r1, r5, #2\n"
        "	ldr r4, .L08055690 @ =0x00002334\n"
        "	adds r0, r7, r4\n"
        "	adds r0, r0, r1\n"
        "	str r6, [r0]\n"
        "	ldr r4, [sp, #8]\n"
        "	movs r1, #0x8f\n"
        "	lsls r1, r1, #3\n"
        "	adds r0, r7, r1\n"
        "	ldr r1, [r0, #4]\n"
        "	bl TileHandle_GetTileIndex\n"
        "	adds r0, r0, r6\n"
        "	lsls r0, r0, #5\n"
        "	ldr r2, .L08055694 @ =0x06010000\n"
        "	adds r1, r0, r2\n"
        "	ldr r0, [sp, #8]\n"
        "	movs r2, #0\n"
        "	cmp r0, #0\n"
        "	beq .L080553F6\n"
        "	mov r3, sp\n"
        "	ldrh r2, [r3, #0xc]\n"
        ".L080553F6:\n"
        "	adds r0, r4, #0\n"
        "	bl Dma3_Copy\n"
        "	ldr r0, [sp, #8]\n"
        "	movs r1, #0\n"
        "	cmp r0, #0\n"
        "	beq .L08055408\n"
        "	mov r4, sp\n"
        "	ldrh r1, [r4, #0xc]\n"
        ".L08055408:\n"
        "	lsrs r0, r1, #5\n"
        "	adds r6, r6, r0\n"
        "	adds r5, #1\n"
        "	cmp r5, #0x1a\n"
        "	ble .L0805538E\n"
        "	movs r5, #0xaa\n"
        "	lsls r5, r5, #2\n"
        "	adds r0, r7, r5\n"
        "	ldr r1, [r0]\n"
        "	ldr r3, [r1]\n"
        "	ldrh r2, [r0, #0xc]\n"
        "	lsls r2, r2, #2\n"
        "	ldr r6, [sp, #0x48]\n"
        "	ldr r0, [r6]\n"
        "	adds r0, r0, r2\n"
        "	ldrh r2, [r0]\n"
        "	mov r0, sb\n"
        "	ldr r3, [r3, #0x10]\n"
        "	bl _call_via_r3\n"
        "	mov r0, sl\n"
        "	mov r1, sl\n"
        "	movs r2, #0x20\n"
        "	bl memcpy\n"
        "	mov r1, sp\n"
        "	mov r0, sl\n"
        "	ldm r0!, {r2, r3, r4}\n"
        "	stm r1!, {r2, r3, r4}\n"
        "	ldm r0!, {r2, r5, r6}\n"
        "	stm r1!, {r2, r5, r6}\n"
        "	ldm r0!, {r3, r4}\n"
        "	stm r1!, {r3, r4}\n"
        "	ldr r4, [sp, #0x10]\n"
        "	movs r5, #0x92\n"
        "	lsls r5, r5, #3\n"
        "	adds r0, r7, r5\n"
        "	ldr r1, [r0, #4]\n"
        "	bl ResourceHandle_GetIndex\n"
        "	lsls r0, r0, #5\n"
        "	ldr r6, .L0805568C @ =0x05000200\n"
        "	adds r1, r0, r6\n"
        "	ldr r0, [sp, #0x10]\n"
        "	movs r2, #0\n"
        "	cmp r0, #0\n"
        "	beq .L0805546A\n"
        "	mov r0, sp\n"
        "	ldrh r2, [r0, #0x14]\n"
        ".L0805546A:\n"
        "	adds r0, r4, #0\n"
        "	bl Dma3_Copy\n"
        "	movs r6, #0\n"
        "	movs r5, #0\n"
        "	mov sb, sl\n"
        "	mov r1, sp\n"
        "	adds r1, #8\n"
        "	str r1, [sp, #0x40]\n"
        "	movs r2, #0x91\n"
        "	lsls r2, r2, #3\n"
        "	adds r2, r2, r7\n"
        "	mov r8, r2\n"
        ".L08055484:\n"
        "	mov r0, sb\n"
        "	ldr r1, [sp, #0x54]\n"
        "	adds r2, r5, #0\n"
        "	bl func_0805E790\n"
        "	mov r1, sp\n"
        "	mov r0, sb\n"
        "	ldm r0!, {r2, r3, r4}\n"
        "	stm r1!, {r2, r3, r4}\n"
        "	ldm r0!, {r2, r3, r4}\n"
        "	stm r1!, {r2, r3, r4}\n"
        "	ldm r0!, {r3, r4}\n"
        "	stm r1!, {r3, r4}\n"
        "	ldr r4, [sp, #8]\n"
        "	mov r0, r8\n"
        "	ldr r1, [r0, #4]\n"
        "	bl TileHandle_GetTileIndex\n"
        "	adds r0, r0, r6\n"
        "	lsls r0, r0, #5\n"
        "	ldr r2, .L08055694 @ =0x06010000\n"
        "	adds r1, r0, r2\n"
        "	ldr r0, [sp, #8]\n"
        "	movs r2, #0\n"
        "	cmp r0, #0\n"
        "	beq .L080554BC\n"
        "	mov r3, sp\n"
        "	ldrh r2, [r3, #0xc]\n"
        ".L080554BC:\n"
        "	adds r0, r4, #0\n"
        "	bl Dma3_Copy\n"
        "	ldr r0, [sp, #8]\n"
        "	movs r1, #0\n"
        "	cmp r0, #0\n"
        "	beq .L080554CE\n"
        "	ldr r4, [sp, #0x40]\n"
        "	ldrh r1, [r4, #4]\n"
        ".L080554CE:\n"
        "	lsrs r0, r1, #5\n"
        "	adds r6, r6, r0\n"
        "	adds r5, #1\n"
        "	cmp r5, #2\n"
        "	ble .L08055484\n"
        "	movs r5, #0xb8\n"
        "	lsls r5, r5, #2\n"
        "	adds r6, r7, r5\n"
        "	ldr r1, .L08055698 @ =0x0000091A\n"
        "	adds r0, r6, #0\n"
        "	bl func_0805E860\n"
        "	ldr r1, [r6]\n"
        "	ldr r3, [r1]\n"
        "	ldrh r2, [r6, #0xc]\n"
        "	lsls r2, r2, #2\n"
        "	ldr r4, [sp, #0x4c]\n"
        "	ldr r0, [r4]\n"
        "	adds r0, r0, r2\n"
        "	ldrh r2, [r0]\n"
        "	mov r0, sb\n"
        "	ldr r3, [r3, #0x10]\n"
        "	bl _call_via_r3\n"
        "	mov r4, sl\n"
        "	adds r0, r4, #0\n"
        "	adds r1, r4, #0\n"
        "	movs r2, #0x20\n"
        "	bl memcpy\n"
        "	mov r1, sp\n"
        "	adds r0, r4, #0\n"
        "	ldm r0!, {r2, r3, r5}\n"
        "	stm r1!, {r2, r3, r5}\n"
        "	ldm r0!, {r2, r3, r5}\n"
        "	stm r1!, {r2, r3, r5}\n"
        "	ldm r0!, {r2, r5}\n"
        "	stm r1!, {r2, r5}\n"
        "	mov r3, sp\n"
        "	adds r3, #0x10\n"
        "	str r3, [sp, #0x44]\n"
        "	ldr r5, [sp, #0x10]\n"
        "	movs r1, #0x96\n"
        "	lsls r1, r1, #3\n"
        "	adds r0, r7, r1\n"
        "	ldr r1, [r0, #4]\n"
        "	bl ResourceHandle_GetIndex\n"
        "	lsls r0, r0, #5\n"
        "	ldr r2, .L0805568C @ =0x05000200\n"
        "	adds r1, r0, r2\n"
        "	ldr r0, [sp, #0x10]\n"
        "	movs r2, #0\n"
        "	cmp r0, #0\n"
        "	beq .L08055540\n"
        "	ldr r3, [sp, #0x44]\n"
        "	ldrh r2, [r3, #4]\n"
        ".L08055540:\n"
        "	adds r0, r5, #0\n"
        "	bl Dma3_Copy\n"
        "	add r5, sp, #8\n"
        "	mov sb, r5\n"
        "	ldr r0, [sp, #8]\n"
        "	mov r8, r0\n"
        "	movs r1, #0x95\n"
        "	lsls r1, r1, #3\n"
        "	adds r5, r7, r1\n"
        "	ldr r1, [r5, #4]\n"
        "	adds r0, r5, #0\n"
        "	bl TileHandle_GetTileIndex\n"
        "	lsls r0, r0, #5\n"
        "	ldr r2, .L08055694 @ =0x06010000\n"
        "	adds r1, r0, r2\n"
        "	ldr r0, [sp, #8]\n"
        "	movs r2, #0\n"
        "	cmp r0, #0\n"
        "	beq .L0805556E\n"
        "	mov r3, sb\n"
        "	ldrh r2, [r3, #4]\n"
        ".L0805556E:\n"
        "	mov r0, r8\n"
        "	bl Dma3_Copy\n"
        "	ldr r1, .L0805569C @ =0x0000091B\n"
        "	adds r0, r6, #0\n"
        "	bl func_0805E860\n"
        "	ldr r1, [r6]\n"
        "	ldr r3, [r1]\n"
        "	ldrh r2, [r6, #0xc]\n"
        "	lsls r2, r2, #2\n"
        "	ldr r6, [sp, #0x4c]\n"
        "	ldr r0, [r6]\n"
        "	adds r0, r0, r2\n"
        "	ldrh r2, [r0]\n"
        "	adds r0, r4, #0\n"
        "	ldr r3, [r3, #0x10]\n"
        "	bl _call_via_r3\n"
        "	adds r0, r4, #0\n"
        "	adds r1, r4, #0\n"
        "	movs r2, #0x20\n"
        "	bl memcpy\n"
        "	mov r1, sp\n"
        "	adds r0, r4, #0\n"
        "	ldm r0!, {r2, r3, r6}\n"
        "	stm r1!, {r2, r3, r6}\n"
        "	ldm r0!, {r2, r3, r6}\n"
        "	stm r1!, {r2, r3, r6}\n"
        "	ldm r0!, {r2, r3}\n"
        "	stm r1!, {r2, r3}\n"
        "	ldr r6, [sp, #8]\n"
        "	ldr r1, [r5, #4]\n"
        "	adds r0, r5, #0\n"
        "	bl TileHandle_GetTileIndex\n"
        "	lsls r0, r0, #5\n"
        "	ldr r5, .L080556A0 @ =0x06010040\n"
        "	adds r1, r0, r5\n"
        "	ldr r0, [sp, #8]\n"
        "	movs r2, #0\n"
        "	cmp r0, #0\n"
        "	beq .L080555CA\n"
        "	mov r0, sb\n"
        "	ldrh r2, [r0, #4]\n"
        ".L080555CA:\n"
        "	adds r0, r6, #0\n"
        "	bl Dma3_Copy\n"
        "	movs r1, #0xc6\n"
        "	lsls r1, r1, #2\n"
        "	adds r0, r7, r1\n"
        "	ldr r1, [r0]\n"
        "	ldr r3, [r1]\n"
        "	ldrh r2, [r0, #0xc]\n"
        "	lsls r2, r2, #2\n"
        "	ldr r5, [sp, #0x50]\n"
        "	ldr r0, [r5]\n"
        "	adds r0, r0, r2\n"
        "	ldrh r2, [r0]\n"
        "	adds r0, r4, #0\n"
        "	ldr r3, [r3, #0x10]\n"
        "	bl _call_via_r3\n"
        "	adds r0, r4, #0\n"
        "	adds r1, r4, #0\n"
        "	movs r2, #0x20\n"
        "	bl memcpy\n"
        "	mov r1, sp\n"
        "	adds r0, r4, #0\n"
        "	ldm r0!, {r2, r3, r6}\n"
        "	stm r1!, {r2, r3, r6}\n"
        "	ldm r0!, {r2, r5, r6}\n"
        "	stm r1!, {r2, r5, r6}\n"
        "	ldm r0!, {r3, r5}\n"
        "	stm r1!, {r3, r5}\n"
        "	ldr r5, [sp, #0x10]\n"
        "	movs r6, #0x98\n"
        "	lsls r6, r6, #3\n"
        "	adds r0, r7, r6\n"
        "	ldr r1, [r0, #4]\n"
        "	bl ResourceHandle_GetIndex\n"
        "	lsls r0, r0, #5\n"
        "	ldr r2, .L0805568C @ =0x05000200\n"
        "	adds r1, r0, r2\n"
        "	ldr r0, [sp, #0x10]\n"
        "	movs r2, #0\n"
        "	cmp r0, #0\n"
        "	beq .L08055628\n"
        "	ldr r3, [sp, #0x44]\n"
        "	ldrh r2, [r3, #4]\n"
        ".L08055628:\n"
        "	adds r0, r5, #0\n"
        "	bl Dma3_Copy\n"
        "	movs r5, #0xd3\n"
        "	lsls r5, r5, #2\n"
        "	adds r0, r7, r5\n"
        "	movs r6, #0\n"
        "	strb r6, [r0]\n"
        "	movs r1, #0xd4\n"
        "	lsls r1, r1, #2\n"
        "	adds r0, r7, r1\n"
        "	ldr r1, [r0]\n"
        "	ldr r3, [r1]\n"
        "	ldrh r2, [r0, #0xc]\n"
        "	lsls r2, r2, #2\n"
        "	ldr r5, [sp, #0x58]\n"
        "	ldr r0, [r5]\n"
        "	adds r0, r0, r2\n"
        "	ldrh r2, [r0]\n"
        "	adds r0, r4, #0\n"
        "	ldr r3, [r3, #0x10]\n"
        "	bl _call_via_r3\n"
        "	adds r0, r4, #0\n"
        "	adds r1, r4, #0\n"
        "	movs r2, #0x20\n"
        "	bl memcpy\n"
        "	mov r1, sp\n"
        "	adds r0, r4, #0\n"
        "	ldm r0!, {r2, r3, r4}\n"
        "	stm r1!, {r2, r3, r4}\n"
        "	ldm r0!, {r2, r3, r5}\n"
        "	stm r1!, {r2, r3, r5}\n"
        "	ldm r0!, {r4, r5}\n"
        "	stm r1!, {r4, r5}\n"
        "	ldr r4, [sp, #0x10]\n"
        "	movs r1, #0x9b\n"
        "	lsls r1, r1, #3\n"
        "	adds r0, r7, r1\n"
        "	ldr r1, [r0, #4]\n"
        "	bl ResourceHandle_GetIndex\n"
        "	lsls r0, r0, #5\n"
        "	ldr r2, .L0805568C @ =0x05000200\n"
        "	adds r1, r0, r2\n"
        "	ldr r0, [sp, #0x10]\n"
        "	movs r2, #0\n"
        "	cmp r0, #0\n"
        "	b .L080556A4\n"
        "	.align 2, 0\n"
        ".L0805568C: .4byte 0x05000200\n"
        ".L08055690: .4byte 0x00002334\n"
        ".L08055694: .4byte 0x06010000\n"
        ".L08055698: .4byte 0x0000091A\n"
        ".L0805569C: .4byte 0x0000091B\n"
        ".L080556A0: .4byte 0x06010040\n"
        ".L080556A4:\n"
        "	beq .L080556AA\n"
        "	ldr r3, [sp, #0x44]\n"
        "	ldrh r2, [r3, #4]\n"
        ".L080556AA:\n"
        "	adds r0, r4, #0\n"
        "	bl Dma3_Copy\n"
        "	ldr r4, .L080557A4 @ =0x00002324\n"
        "	adds r0, r7, r4\n"
        "	ldrb r0, [r0]\n"
        "	cmp r0, #1\n"
        "	beq .L080556BC\n"
        "	b .L080557E8\n"
        ".L080556BC:\n"
        "	movs r5, #0\n"
        "	mov sb, r5\n"
        "	movs r6, #0xf1\n"
        "	lsls r6, r6, #2\n"
        "	adds r6, r7, r6\n"
        "	str r6, [sp, #0x5c]\n"
        "	movs r0, #0xf0\n"
        "	lsls r0, r0, #2\n"
        "	adds r0, r0, r7\n"
        "	mov r8, r0\n"
        "	movs r1, #0xa0\n"
        "	lsls r1, r1, #3\n"
        "	adds r5, r7, r1\n"
        "	movs r2, #0xa1\n"
        "	lsls r2, r2, #3\n"
        "	adds r6, r7, r2\n"
        ".L080556DC:\n"
        "	ldr r1, [r5, #0xc]\n"
        "	adds r0, r6, #0\n"
        "	bl ResourceHandle_Release\n"
        "	adds r0, r6, #0\n"
        "	bl ResourceHandle_Allocate\n"
        "	str r0, [r5, #0xc]\n"
        "	ldr r1, .L080557A8 @ =gUnk_080FA36C\n"
        "	mov r3, sb\n"
        "	lsls r0, r3, #1\n"
        "	adds r0, r0, r1\n"
        "	ldrh r1, [r0]\n"
        "	mov r0, r8\n"
        "	bl func_0805E860\n"
        "	mov r4, r8\n"
        "	ldr r1, [r4]\n"
        "	ldr r3, [r1]\n"
        "	ldrh r2, [r4, #0xc]\n"
        "	lsls r2, r2, #2\n"
        "	ldr r4, [sp, #0x5c]\n"
        "	ldr r0, [r4]\n"
        "	adds r0, r0, r2\n"
        "	ldrh r2, [r0]\n"
        "	add r0, sp, #0x20\n"
        "	ldr r3, [r3, #0x10]\n"
        "	bl _call_via_r3\n"
        "	mov r0, sl\n"
        "	mov r1, sl\n"
        "	movs r2, #0x20\n"
        "	bl memcpy\n"
        "	mov r1, sp\n"
        "	mov r0, sl\n"
        "	ldm r0!, {r2, r3, r4}\n"
        "	stm r1!, {r2, r3, r4}\n"
        "	ldm r0!, {r2, r3, r4}\n"
        "	stm r1!, {r2, r3, r4}\n"
        "	ldm r0!, {r2, r3}\n"
        "	stm r1!, {r2, r3}\n"
        "	ldr r4, [sp, #0x10]\n"
        "	ldr r1, [r5, #0xc]\n"
        "	adds r0, r6, #0\n"
        "	bl ResourceHandle_GetIndex\n"
        "	lsls r0, r0, #5\n"
        "	ldr r2, .L080557AC @ =0x05000200\n"
        "	adds r1, r0, r2\n"
        "	ldr r0, [sp, #0x10]\n"
        "	movs r2, #0\n"
        "	cmp r0, #0\n"
        "	beq .L0805574C\n"
        "	mov r3, sp\n"
        "	ldrh r2, [r3, #0x14]\n"
        ".L0805574C:\n"
        "	adds r0, r4, #0\n"
        "	bl Dma3_Copy\n"
        "	ldr r4, [sp, #8]\n"
        "	ldr r1, [r5, #4]\n"
        "	adds r0, r5, #0\n"
        "	bl TileHandle_GetTileIndex\n"
        "	lsls r0, r0, #5\n"
        "	ldr r2, .L080557B0 @ =0x06010000\n"
        "	adds r1, r0, r2\n"
        "	ldr r0, [sp, #8]\n"
        "	movs r2, #0\n"
        "	cmp r0, #0\n"
        "	beq .L0805576E\n"
        "	mov r3, sp\n"
        "	ldrh r2, [r3, #0xc]\n"
        ".L0805576E:\n"
        "	adds r0, r4, #0\n"
        "	bl Dma3_Copy\n"
        "	adds r5, #0x10\n"
        "	adds r6, #0x10\n"
        "	movs r4, #1\n"
        "	add sb, r4\n"
        "	mov r0, sb\n"
        "	cmp r0, #2\n"
        "	ble .L080556DC\n"
        "	movs r6, #0x28\n"
        "	movs r5, #0\n"
        "	mov r8, r4\n"
        "	ldr r1, .L080557B4 @ =0x000022E0\n"
        "	adds r4, r7, r1\n"
        ".L0805578C:\n"
        "	adds r0, r5, #0\n"
        "	mov r2, r8\n"
        "	ands r0, r2\n"
        "	cmp r0, #0\n"
        "	beq .L080557B8\n"
        "	bl rand\n"
        "	asrs r0, r0, #8\n"
        "	mov r3, r8\n"
        "	ands r0, r3\n"
        "	adds r0, #1\n"
        "	b .L080557C4\n"
        "	.align 2, 0\n"
        ".L080557A4: .4byte 0x00002324\n"
        ".L080557A8: .4byte gUnk_080FA36C\n"
        ".L080557AC: .4byte 0x05000200\n"
        ".L080557B0: .4byte 0x06010000\n"
        ".L080557B4: .4byte 0x000022E0\n"
        ".L080557B8:\n"
        "	bl rand\n"
        "	asrs r0, r0, #8\n"
        "	movs r1, #3\n"
        "	ands r0, r1\n"
        "	adds r0, #4\n"
        ".L080557C4:\n"
        "	lsls r1, r0, #1\n"
        "	adds r1, r1, r0\n"
        "	lsls r1, r1, #3\n"
        "	lsls r0, r6, #0x10\n"
        "	asrs r0, r0, #0x10\n"
        "	adds r0, r0, r1\n"
        "	strh r0, [r4]\n"
        "	ldrh r6, [r4]\n"
        "	adds r0, r5, #0\n"
        "	movs r1, #3\n"
        "	bl __modsi3\n"
        "	strh r0, [r4, #2]\n"
        "	adds r4, #4\n"
        "	adds r5, #1\n"
        "	cmp r5, #0xf\n"
        "	ble .L0805578C\n"
        "	b .L080558A2\n"
        ".L080557E8:\n"
        "	movs r5, #0x9d\n"
        "	lsls r5, r5, #3\n"
        "	adds r4, r7, r5\n"
        "	ldr r1, [r4, #4]\n"
        "	adds r0, r4, #0\n"
        "	bl ResourceHandle_Release\n"
        "	adds r0, r4, #0\n"
        "	bl ResourceHandle_Allocate\n"
        "	str r0, [r4, #4]\n"
        "	movs r1, #0xfe\n"
        "	lsls r1, r1, #2\n"
        "	adds r0, r7, r1\n"
        "	ldr r1, [r0]\n"
        "	ldr r3, [r1]\n"
        "	ldrh r2, [r0, #0xc]\n"
        "	subs r5, #0xec\n"
        "	adds r0, r7, r5\n"
        "	lsls r2, r2, #2\n"
        "	ldr r0, [r0]\n"
        "	adds r0, r0, r2\n"
        "	ldrh r2, [r0]\n"
        "	mov r0, sl\n"
        "	ldr r3, [r3, #0x10]\n"
        "	bl _call_via_r3\n"
        "	mov r0, sl\n"
        "	mov r1, sl\n"
        "	movs r2, #0x20\n"
        "	bl memcpy\n"
        "	mov r1, sp\n"
        "	mov r0, sl\n"
        "	ldm r0!, {r2, r3, r5}\n"
        "	stm r1!, {r2, r3, r5}\n"
        "	ldm r0!, {r2, r3, r5}\n"
        "	stm r1!, {r2, r3, r5}\n"
        "	ldm r0!, {r2, r3}\n"
        "	stm r1!, {r2, r3}\n"
        "	ldr r5, [sp, #0x10]\n"
        "	ldr r1, [r4, #4]\n"
        "	adds r0, r4, #0\n"
        "	bl ResourceHandle_GetIndex\n"
        "	lsls r0, r0, #5\n"
        "	ldr r4, .L080558B4 @ =0x05000200\n"
        "	adds r1, r0, r4\n"
        "	ldr r0, [sp, #0x10]\n"
        "	movs r2, #0\n"
        "	cmp r0, #0\n"
        "	beq .L08055854\n"
        "	mov r0, sp\n"
        "	ldrh r2, [r0, #0x14]\n"
        ".L08055854:\n"
        "	adds r0, r5, #0\n"
        "	bl Dma3_Copy\n"
        "	ldr r4, [sp, #8]\n"
        "	movs r1, #0x9c\n"
        "	lsls r1, r1, #3\n"
        "	adds r0, r7, r1\n"
        "	ldr r1, [r0, #4]\n"
        "	bl TileHandle_GetTileIndex\n"
        "	lsls r0, r0, #5\n"
        "	ldr r2, .L080558B8 @ =0x06010000\n"
        "	adds r1, r0, r2\n"
        "	ldr r0, [sp, #8]\n"
        "	movs r2, #0\n"
        "	cmp r0, #0\n"
        "	beq .L0805587A\n"
        "	mov r3, sp\n"
        "	ldrh r2, [r3, #0xc]\n"
        ".L0805587A:\n"
        "	adds r0, r4, #0\n"
        "	bl Dma3_Copy\n"
        "	ldr r4, .L080558BC @ =0x0000042C\n"
        "	adds r0, r7, r4\n"
        "	strb r6, [r0]\n"
        "	movs r5, #0x9f\n"
        "	lsls r5, r5, #3\n"
        "	adds r4, r7, r5\n"
        "	ldr r1, [r4, #4]\n"
        "	adds r0, r4, #0\n"
        "	bl ResourceHandle_Release\n"
        "	adds r0, r4, #0\n"
        "	bl ResourceHandle_Allocate\n"
        "	str r0, [r4, #4]\n"
        "	ldr r1, .L080558C0 @ =0x00000464\n"
        "	adds r0, r7, r1\n"
        "	strb r6, [r0]\n"
        ".L080558A2:\n"
        "	add sp, #0x64\n"
        "	pop {r3, r4, r5}\n"
        "	mov r8, r3\n"
        "	mov sb, r4\n"
        "	mov sl, r5\n"
        "	pop {r4, r5, r6, r7}\n"
        "	pop {r0}\n"
        "	bx r0\n"
        "	.align 2, 0\n"
        ".L080558B4: .4byte 0x05000200\n"
        ".L080558B8: .4byte 0x06010000\n"
        ".L080558BC: .4byte 0x0000042C\n"
        ".L080558C0: .4byte 0x00000464\n"
    );
}

#endif // NONMATCHING

#if defined(NONMATCHING) && NONMATCHING != 0

enum HorseRaceScreenPhase
{
    HorseRaceBettingFadeIn = 0,
    HorseRaceBettingInput,
    HorseRaceLeaveConfirmation,
    HorseRaceLeaveResponse,
    HorseRaceLeaveClosing,
    HorseRaceLeaveFadeOut,
    HorseRaceWaitLeaveFade,
    HorseRaceBetConfirmation,
    HorseRaceBetResponse,
    HorseRaceBetClosing,
    HorseRaceBettingFadeOut,
    HorseRaceWaitBettingFade,
    HorseRaceUnusedBettingPhase,
    HorseRaceCourseFadeIn,
    HorseRacePlayerIntroduction,
    HorseRacePlayerName,
    HorseRacePlayerInstructions,
    HorseRacePlayerReady,
    HorseRacePlayerCountdownLong,
    HorseRacePlayerCountdownShort,
    HorseRacePlayerCountdownFinish,
    HorseRacePlayerStartConfirmation,
    HorseRaceAnnounceEntrants,
    HorseRaceStartingDelay,
    HorseRaceRunning,
    HorseRaceFinishDelay,
    HorseRaceAnnounceResults,
    HorseRaceCourseFadeOut,
    HorseRaceWaitCourseFade,
    HorseRacePayoutFadeIn,
    HorseRaceHeatResults,
    HorseRaceAwardMedals,
    HorseRacePayoutMessageDelay,
    HorseRacePostRaceDialogue,
    HorseRacePayoutFadeOut,
    HorseRaceWaitPayoutFade,
    HorseRaceComplete
};

struct HorseRaceLaneResources
{
    FestivalResultsResource tiles;
    FestivalResultsResource palettes[2];
};

struct HorseRaceSceneResources
{
    FrisbeeSceneResourcePair courseEnd;
    FrisbeeSceneResourcePair courseMarker;
    FrisbeeSceneResourcePair startEffect;
    FrisbeeSceneResourcePair startingBanner;
    FrisbeeSceneResourcePair betting;
    FrisbeeSceneResourcePair bettingGlyphs;
    FestivalResultsResource promptPalette;
    FestivalResultsResource sprintEffectTiles;
    FestivalResultsResource laneEffectTiles;
    FestivalResultsResource sprintEffectPalette;
    FrisbeeSceneResourcePair bettingCursor;
    FestivalResultsResource entrantOverlayTiles;
    HorseRaceLaneResources horses[4];
};

struct HorseRaceScreenEntrant
{
    i32 baseSpeed, sprintSpeed, acceleration, deceleration, speed, distanceLeft;
    i16 phaseTimer, stamina;
    u8 staminaTimer, paceRating, sprintRating, finishRank;
    u16 entrantId, sprintPhase;
    u8 sprintChances[4];
    i16 odds, medalsWagered;
};

struct HorseRaceTextArguments
{
    void * vtable;
    u32 entrants[4];
    i32 heatNumber;
    const char * horseName;
};

union HorseRaceSavedProgress
{
    u32 packed;
    struct
    {
        u16 heatAndMedals;
        u8 flags;
        u8 reserved;
    } bytes;
};

struct HorseRaceGameData
{
    u8 padding0000[0x1aa8];
    u32 wallet;
    u8 padding1aac[0x2c1c - 0x1aac];
    u8 entrants[12];
    HorseRaceLineup::Racer racers[4];
    HorseRaceSavedProgress progress;
};

struct HorseRaceScreenState
{
    u32 hardware;
    FestivalSceneVtable * vtable;
    HorseRaceGameData * game;
    u32 messageState;
    void * messageWindow;
    u32 audioPlayers[3];
    u8 animationData[9][0x30];
    FrisbeeSceneSprite courseEnd;
    FrisbeeSceneSprite horses[5];
    FrisbeeSceneSprite startEffect;
    FrisbeeSceneSprite bettingGraphics;
    FrisbeeSceneSprite sprintEffects[4];
    FrisbeeSceneSprite laneEffects[4];
    FrisbeeSceneSprite bettingCursor;
    FrisbeeSceneSprite entrantOverlay;
    HorseRaceSceneResources resources;
    u8 padding06b8[0x13fc - 0x6b8];
    i16 finishCount;
    i16 finishOrder[4];
    i16 timer;
    i16 playerEffortClip;
    i16 selectedHorse;
    u8 padding140c[2];
    u8 playerIsRacing;
    u8 reserved140f;
    u32 funds;
    u32 remainingFunds;
    i32 medalBalance;
    i16 heat;
    i16 medalPayout;
    i16 totalTickets;
    i16 awardDelay;
    i16 phase;
    u8 helpVisible;
    u8 raceFlags;
    u8 startOnCourse;
    u8 dialoguePhase;
    u8 exitRequested;
    u8 reserved142b;
    HorseRaceScreenEntrant racers[4];
    Animal * playerHorse;
    HorseRaceTextArguments textArguments;
};

typedef char HorseRaceScreenLayout[
    offsetof(HorseRaceScreenState, courseEnd) == 0x1d0 &&
    offsetof(HorseRaceScreenState, resources) == 0x5c0 &&
    offsetof(HorseRaceScreenState, finishCount) == 0x13fc &&
    offsetof(HorseRaceScreenState, timer) == 0x1406 &&
    offsetof(HorseRaceScreenState, funds) == 0x1410 &&
    offsetof(HorseRaceScreenState, phase) == 0x1424 &&
    offsetof(HorseRaceScreenState, racers) == 0x142c &&
    offsetof(HorseRaceScreenState, playerHorse) == 0x14dc &&
    offsetof(HorseRaceScreenState, textArguments) == 0x14e0 &&
    sizeof(HorseRaceScreenEntrant) == 0x2c && sizeof(HorseRaceScreenState) == 0x14fc &&
    offsetof(HorseRaceGameData, progress) == 0x2c48 ? 1 : -1];

EC const u8 gUnk_0872EE78[], gUnk_0873CCB4[], gUnk_0873D234[], gUnk_0873CF90[];
EC const u8 gUnk_087401A4[], gUnk_08728208[];
EC u8 vtable_unk_080E7970[], vtable_unk_080E797C[];
EC void InitHorseRaceEntrants(void *);
EC void LoadHorseRaceBettingScreenGraphics(void *);
EC void LoadHorseRaceBettingTableGraphics(void *, u32);
EC void LoadHorseRaceHelpTextTiles(void *);
EC void UpdateRaceDisplayGlyphs(void *, u32);
EC void DrawHorseRaceBettingScreenObjects(void *);
EC void LoadHorseRaceCourseGraphics(void *);
EC void UpdateHorseRaceCourseScroll(void *);
EC void LoadHorseRaceObjectGraphics(void *);
EC void DrawHorseRaceSceneObjects(void *);
EC i32 UpdateHorseRaceProgress(void *);
EC u32 HardwareContext_GetRepeatedKeys(void *);
EC void ClearMessageWindowPortrait(void *);
EC void SetMessageWindowPortrait(void *, u32);
EC u32 func_0809ACC0(void *, u32);

inline HorseRaceLineup * GetHorseRaceLineup(HorseRaceGameData * game)
{
    return (HorseRaceLineup *) game->entrants;
}

EC SECTION(".text.horse_race.0805806C") FestivalResultsScreen * InitializeHorseRaceScreen(void * memory, void * game, u8 startOnCourse)
{
    HorseRaceScreenState * screen = (HorseRaceScreenState *) memory;
    FestivalResultsKeyRepeat repeat(30, 1);
    HardwareContext_InitializeWithKeyRepeat(screen, &repeat);
    screen->vtable = (FestivalSceneVtable *) vtable_unk_080E7970;
    screen->game = (HorseRaceGameData *) game;
    screen->messageState = 0;
    void * message = operator new(4);
    u32 tilePool;
    u32 palettePool;
    TilePool_Initialize(&tilePool);
    ResourcePool_Initialize(&palettePool);
    screen->messageWindow = CreateMessageWindow(message, 0, 31, 0, screen->messageState, &tilePool, &palettePool);
    ResourcePool_Destroy(&palettePool, 2);
    TilePool_Destroy(&tilePool, 2);
    AudioPlayer_Initialize(&screen->audioPlayers[0], 1);
    AudioPlayer_Initialize(&screen->audioPlayers[1], 0);
    AudioPlayer_Initialize(&screen->audioPlayers[2], 2);
    InitSpriteAnimationData((SpriteAnimationData *) screen->animationData[0], gUnk_0872EE78);
    InitSpriteAnimationData((SpriteAnimationData *) screen->animationData[1], gUnk_0873CCB4);
    InitSpriteAnimationData((SpriteAnimationData *) screen->animationData[2], gUnk_0873D234);
    InitSpriteAnimationData((SpriteAnimationData *) screen->animationData[3], gUnk_0873CF90);
    InitSpriteAnimationData((SpriteAnimationData *) screen->animationData[4], gUnk_0873DE44);
    InitSpriteAnimationData((SpriteAnimationData *) screen->animationData[5], gUnk_0873ED1C);
    InitSpriteAnimationData((SpriteAnimationData *) screen->animationData[6], gUnk_087401A4);
    InitSpriteAnimationData((SpriteAnimationData *) screen->animationData[7], gUnk_08728208);
    InitSpriteAnimationData((SpriteAnimationData *) screen->animationData[8], gUnk_0858BA28);
    InitializeFrisbeeSceneSprite(&screen->courseEnd, screen->animationData[0], 0);
    InitializeFrisbeeSceneSprite(&screen->horses[0], screen->animationData[8], 0x762);
    InitializeFrisbeeSceneSprite(&screen->horses[1], screen->animationData[8], 0x73e);
    InitializeFrisbeeSceneSprite(&screen->horses[2], screen->animationData[8], 0x74a);
    InitializeFrisbeeSceneSprite(&screen->horses[3], screen->animationData[8], 0x756);
    InitializeFrisbeeSceneSprite(&screen->horses[4], screen->animationData[8], 0x76e);
    InitializeFrisbeeSceneSprite(&screen->startEffect, screen->animationData[2], 0);
    InitializeFrisbeeSceneSprite(&screen->bettingGraphics, screen->animationData[3], 0);
    for (u32 lane = 0; lane < 4; ++lane)
        InitializeFrisbeeSceneSprite(&screen->sprintEffects[lane], screen->animationData[5], 0);
    for (u32 lane = 0; lane < 4; ++lane)
        InitializeFrisbeeSceneSprite(&screen->laneEffects[lane], screen->animationData[6], 0);
    InitializeFrisbeeSceneSprite(&screen->bettingCursor, screen->animationData[7], 0);
    InitializeFrisbeeSceneSprite(&screen->entrantOverlay, screen->animationData[8], 0x91c);
    HorseRaceSceneResources * resources = &screen->resources;
    InitializeFrisbeeTileResource(&resources->courseEnd.tiles, 4);
    InitializeFrisbeePaletteResource(&resources->courseEnd.palette, false);
    InitializeFrisbeeTileResource(&resources->courseMarker.tiles, 4);
    InitializeFrisbeePaletteResource(&resources->courseMarker.palette, false);
    InitializeFrisbeeTileResource(&resources->startEffect.tiles, 5);
    InitializeFrisbeePaletteResource(&resources->startEffect.palette, false);
    InitializeFrisbeeTileResource(&resources->startingBanner.tiles, 6);
    InitializeFrisbeePaletteResource(&resources->startingBanner.palette, false);
    InitializeFrisbeeTileResource(&resources->betting.tiles, 4);
    InitializeFrisbeePaletteResource(&resources->betting.palette, true);
    InitializeFrisbeeTileResource(&resources->bettingGlyphs.tiles, 7);
    InitializeFrisbeePaletteResource(&resources->bettingGlyphs.palette, true);
    InitializeFrisbeePaletteResource(&resources->promptPalette, true);
    InitializeFrisbeeTileResource(&resources->sprintEffectTiles, 4);
    InitializeFrisbeeTileResource(&resources->laneEffectTiles, 4);
    InitializeFrisbeePaletteResource(&resources->sprintEffectPalette, false);
    InitializeFrisbeeTileResource(&resources->bettingCursor.tiles, 2);
    InitializeFrisbeePaletteResource(&resources->bettingCursor.palette, true);
    InitializeFrisbeeTileResource(&resources->entrantOverlayTiles, 3);
    for (u32 lane = 0; lane < 4; ++lane)
    {
        InitializeFrisbeeTileResource(&resources->horses[lane].tiles, 5);
        for (u32 palette = 0; palette < 2; ++palette)
            InitializeFrisbeePaletteResource(&resources->horses[lane].palettes[palette], false);
        for (u32 palette = 0; palette < 2; ++palette)
            RenewFrisbeePalette(&resources->horses[lane].palettes[palette]);
    }
    screen->textArguments.vtable = vtable_unk_080E797C;
    for (u32 entrant = 0; entrant < 4; ++entrant) screen->textArguments.entrants[entrant] = 0;
    screen->textArguments.heatNumber = 0;
    screen->textArguments.horseName = 0;
    HorseRaceLineup * lineup = GetHorseRaceLineup(screen->game);
    if (AreHorseRaceHeatsFinished(lineup)) InitializeHorseRaceLineup(lineup, 0, 1);
    screen->startOnCourse = startOnCourse;
    screen->funds = screen->game->wallet;
    screen->remainingFunds = screen->game->wallet;
    screen->medalBalance = (screen->game->progress.packed >> 2) & 0x1ffff;
    if (screen->medalBalance > 99999) screen->medalBalance = 99999;
    screen->playerEffortClip = 0;
    screen->medalPayout = 0;
    screen->totalTickets = 0;
    screen->heat = screen->game->progress.packed & 3;
    screen->playerIsRacing = screen->heat == 2 ? (screen->game->progress.bytes.flags >> 5) & 1 : 0;
    screen->raceFlags = 0;
    screen->helpVisible = 0;
    screen->phase = HorseRaceBettingFadeIn;
    screen->dialoguePhase = HorseRaceDialogueComplete;
    screen->playerHorse = ((Farm *) ((u8 *) screen->game + 0x14))->GetHorse();
    return (FestivalResultsScreen *) screen;
}

inline void ClearHorseRacePalette(FestivalResultsResource * resource)
{
    ResourceHandle_Release((ResourceHandleOwner *) resource, resource->handle);
    resource->handle = 0;
}

inline bool StepHorseRaceBetting(HorseRaceScreenState * screen, const FestivalFadeOwner & fade)
{
    switch (screen->phase)
    {
    case HorseRaceBettingFadeIn:
        if (!IsFestivalFadeScheduled(fade.task))
        {
            screen->selectedHorse = 0;
            ++screen->phase;
        }
        break;
    case HorseRaceBettingInput:
        if (!screen->helpVisible)
        {
            if (HardwareContext_GetHeldKeys(screen) & 4)
            {
                HardwareContext_GetDisplayRegisters(screen)->control = 0x0c40;
                HardwareContext_GetDisplayRegisters(screen)->backgroundControl[2] = 0x1f49;
                screen->helpVisible = 1;
                break;
            }
        }
        else
        {
            if (!(HardwareContext_GetHeldKeys(screen) & 4))
            {
                HardwareContext_GetDisplayRegisters(screen)->control = 0x1e40;
                HardwareContext_GetDisplayRegisters(screen)->backgroundControl[2] = 0x1d41;
                screen->helpVisible = 0;
            }
            break;
        }
        if (HardwareContext_GetPressedKeys(screen) & 0x40)
        {
            screen->selectedHorse = screen->selectedHorse > 0 ? screen->selectedHorse - 1 : 4;
            AudioPlayer_StartSong(&screen->audioPlayers[2], 0xcb);
        }
        else if (HardwareContext_GetPressedKeys(screen) & 0x80)
        {
            screen->selectedHorse = screen->selectedHorse > 3 ? 0 : screen->selectedHorse + 1;
            AudioPlayer_StartSong(&screen->audioPlayers[2], 0xcb);
        }
        if (screen->selectedHorse != 4)
        {
            i32 change = 0;
            if (HardwareContext_GetRepeatedKeys(screen) & 0x10) change = 1;
            else if (HardwareContext_GetRepeatedKeys(screen) & 0x20) change = -1;
            else if (HardwareContext_GetRepeatedKeys(screen) & 0x100) change = 10;
            else if (HardwareContext_GetRepeatedKeys(screen) & 0x200) change = -10;
            if (change)
            {
                AdjustHorseRaceBet((HorseRaceBettingState *) screen, change);
                AudioPlayer_StartSong(&screen->audioPlayers[2], 0xcb);
                break;
            }
        }
        if (HardwareContext_GetPressedKeys(screen) & 2)
        {
            AudioPlayer_StartSong(&screen->audioPlayers[2], 0xc6);
            screen->dialoguePhase = HorseRaceDialogueStart;
            screen->phase = HorseRaceLeaveConfirmation;
        }
        else if ((HardwareContext_GetPressedKeys(screen) & 8) ||
            ((HardwareContext_GetPressedKeys(screen) & 1) && screen->selectedHorse == 4))
        {
            AudioPlayer_StartSong(&screen->audioPlayers[2], 0xc5);
            screen->totalTickets = 0;
            for (u32 entrant = 0; entrant < 4; ++entrant)
                screen->totalTickets += screen->racers[entrant].medalsWagered;
            screen->dialoguePhase = HorseRaceDialogueStart;
            screen->phase = screen->totalTickets > 0 ? HorseRaceBetConfirmation : HorseRaceLeaveConfirmation;
        }
        break;
    case HorseRaceLeaveConfirmation: case HorseRaceLeaveResponse: case HorseRaceLeaveClosing:
    case HorseRaceBetConfirmation: case HorseRaceBetResponse: case HorseRaceBetClosing:
    {
        bool leaving = screen->phase <= HorseRaceLeaveClosing;
        UpdateHorseRaceDialogue((HorseRaceDialogueState *) screen);
        if (screen->dialoguePhase == HorseRaceDialogueComplete)
        {
            if (!screen->exitRequested)
                screen->phase = leaving ? HorseRaceLeaveFadeOut : HorseRaceBettingFadeOut;
            else
            {
                screen->phase = HorseRaceBettingInput;
                LoadHorseRaceHelpTextTiles(screen);
            }
        }
        break;
    }
    case HorseRaceLeaveFadeOut: case HorseRaceBettingFadeOut:
        DisplayFade_StartOut(&fade.task->fade, 0x889, 1, 1);
        AppendFestivalFade(HardwareContext_GetFrameTasks(screen), fade);
        ++screen->phase;
        break;
    case HorseRaceWaitLeaveFade:
        if (!IsFestivalFadeScheduled(fade.task))
        {
            screen->game->progress.bytes.flags |= 0x40;
            return false;
        }
        break;
    case HorseRaceWaitBettingFade:
        if (!IsFestivalFadeScheduled(fade.task))
        {
            func_0809ACC0(&screen->game->wallet, screen->totalTickets * 50);
            screen->funds -= screen->totalTickets * 50;
            screen->phase = HorseRaceCourseFadeIn;
        }
        break;
    }
    return true;
}

inline void StepHorseRaceCourse(HorseRaceScreenState * screen, const FestivalFadeOwner & fade)
{
    switch (screen->phase)
    {
    case HorseRaceCourseFadeIn:
        if (!IsFestivalFadeScheduled(fade.task))
        {
            screen->dialoguePhase = HorseRaceDialogueStart;
            if (!screen->playerIsRacing)
            {
                ClearMessageWindowPortrait(screen->messageWindow);
                screen->phase = HorseRaceAnnounceEntrants;
            }
            else
            {
                SetMessageWindowPortrait(screen->messageWindow, 0x75);
                ++screen->phase;
            }
        }
        break;
    case HorseRacePlayerIntroduction: case HorseRacePlayerName: case HorseRacePlayerInstructions:
    case HorseRacePlayerReady: case HorseRacePlayerCountdownLong: case HorseRacePlayerCountdownShort:
    case HorseRacePlayerCountdownFinish: case HorseRacePlayerStartConfirmation:
        UpdateHorseRaceDialogue((HorseRaceDialogueState *) screen);
        if (screen->dialoguePhase == HorseRaceDialogueComplete)
        {
            screen->dialoguePhase = HorseRaceDialogueStart;
            ClearMessageWindowPortrait(screen->messageWindow);
            ++screen->phase;
        }
        break;
    case HorseRaceAnnounceEntrants:
        for (u32 entrant = 0; entrant < 4; ++entrant)
            screen->textArguments.entrants[entrant] = screen->racers[entrant].entrantId;
        screen->textArguments.horseName = screen->playerHorse->GetName();
        UpdateHorseRaceDialogue((HorseRaceDialogueState *) screen);
        if (screen->dialoguePhase == HorseRaceDialogueComplete)
        {
            ++screen->phase;
            screen->timer = 120;
            screen->raceFlags |= 2;
        }
        break;
    case HorseRaceStartingDelay:
        screen->timer = (i16) (screen->timer - 1);
        if (screen->timer <= 0)
        {
            SetSpriteAnimatorClip(&screen->horses[0].sprite.animator, 0x766);
            SetSpriteAnimatorClip(&screen->horses[1].sprite.animator, 0x742);
            SetSpriteAnimatorClip(&screen->horses[2].sprite.animator, 0x74e);
            SetSpriteAnimatorClip(&screen->horses[3].sprite.animator, 0x75a);
            SetSpriteAnimatorClip(&screen->horses[4].sprite.animator, 0x772);
            screen->finishCount = 0;
            for (i32 entrant = 3; entrant >= 0; --entrant) screen->finishOrder[entrant] = entrant;
            AudioPlayer_StartSong(&screen->audioPlayers[2], 0xb9);
            ++screen->phase;
        }
        break;
    case HorseRaceRunning:
        if (UpdateHorseRaceProgress(screen) > 3)
        {
            screen->timer = 120;
            ++screen->phase;
        }
        UpdateHorseRaceCourseScroll(screen);
        break;
    case HorseRaceFinishDelay:
        screen->timer = (i16) (screen->timer - 1);
        if (screen->timer <= 0)
        {
            if (screen->playerIsRacing == 1 && screen->finishOrder[0] == 2)
            {
                screen->game->progress.bytes.flags |= 0x80;
                screen->playerHorse->SetFestivalWinner();
            }
            screen->raceFlags &= ~2;
            screen->dialoguePhase = HorseRaceDialogueStart;
            ++screen->phase;
        }
        break;
    case HorseRaceAnnounceResults:
        for (u32 place = 0; place < 4; ++place)
            screen->textArguments.entrants[place] = screen->racers[screen->finishOrder[place]].entrantId;
        UpdateHorseRaceDialogue((HorseRaceDialogueState *) screen);
        if (screen->dialoguePhase == HorseRaceDialogueComplete) ++screen->phase;
        break;
    case HorseRaceCourseFadeOut:
        DisplayFade_StartOut(&fade.task->fade, 0x889, 1, 1);
        AppendFestivalFade(HardwareContext_GetFrameTasks(screen), fade);
        ++screen->phase;
        break;
    case HorseRaceWaitCourseFade:
        if (!IsFestivalFadeScheduled(fade.task)) ++screen->phase;
        break;
    }
}

inline void StepHorseRacePayout(HorseRaceScreenState * screen, const FestivalFadeOwner & fade)
{
    switch (screen->phase)
    {
    case HorseRacePayoutFadeIn:
        if (!IsFestivalFadeScheduled(fade.task))
        {
            ClearMessageWindowPortrait(screen->messageWindow);
            screen->dialoguePhase = HorseRaceDialogueStart;
            ++screen->phase;
        }
        break;
    case HorseRaceHeatResults:
        screen->textArguments.heatNumber = screen->heat + 1;
        UpdateHorseRaceDialogue((HorseRaceDialogueState *) screen);
        if (screen->dialoguePhase == HorseRaceDialogueComplete)
        {
            screen->awardDelay = 8;
            screen->totalTickets = 0;
            screen->timer = 60;
            ++screen->phase;
        }
        break;
    case HorseRaceAwardMedals:
        if (HardwareContext_GetPressedKeys(screen) & 1)
        {
            screen->awardDelay = 0;
            if (screen->timer == 0)
            {
                screen->medalBalance += screen->medalPayout;
                if (screen->medalBalance > 99999) screen->medalBalance = 99999;
                screen->medalPayout = 0;
                AudioPlayer_StartSong(&screen->audioPlayers[2], 0xba);
            }
        }
        if (screen->timer > 0) --screen->timer;
        else if (screen->medalPayout > 0)
        {
            AudioPlayer_StartSong(&screen->audioPlayers[2], 0xba);
            --screen->medalPayout;
            ++screen->medalBalance;
            if (screen->medalBalance > 99999) screen->medalBalance = 99999;
            screen->totalTickets = (i16) (screen->totalTickets + 1);
            if (screen->totalTickets % 5 == 0 && screen->awardDelay > 0) --screen->awardDelay;
            screen->timer = screen->awardDelay;
        }
        else
        {
            screen->game->progress.packed = (screen->game->progress.packed & 0xfff80003) |
                ((screen->medalBalance & 0x1ffff) << 2);
            screen->timer = 30;
            ++screen->phase;
        }
        break;
    case HorseRacePayoutMessageDelay:
        screen->timer = (i16) (screen->timer - 1);
        // This phase advances while the decremented timer is still positive.
        if (screen->timer > 0)
        {
            SetMessageWindowPortrait(screen->messageWindow, 0x75);
            screen->dialoguePhase = HorseRaceDialogueStart;
            ++screen->phase;
        }
        break;
    case HorseRacePostRaceDialogue:
        UpdateHorseRaceDialogue((HorseRaceDialogueState *) screen);
        if (screen->dialoguePhase == HorseRaceDialogueComplete && (HardwareContext_GetPressedKeys(screen) & 1))
            ++screen->phase;
        break;
    case HorseRacePayoutFadeOut:
        DisplayFade_StartOut(&fade.task->fade, 0x889, 1, 1);
        AppendFestivalFade(HardwareContext_GetFrameTasks(screen), fade);
        ++screen->phase;
        break;
    case HorseRaceWaitPayoutFade:
        if (!IsFestivalFadeScheduled(fade.task))
        {
            ++screen->phase;
            AdvanceHorseRaceHeat(GetHorseRaceLineup(screen->game), 1);
        }
        break;
    }
}

EC SECTION(".text.horse_race.080588AC") FestivalRunResult RunHorseRaceScreen(FestivalResultsScreen * memory)
{
    HorseRaceScreenState * screen = (HorseRaceScreenState *) memory;
    HardwareContext_ForceBlank(screen);
    ((FestivalResultsDisplayState *) HardwareContext_GetDisplayRegisters(screen))->blendControl = 0x3f;
    u32 initialPhase;
    FestivalFadeOwner fade = CreateFestivalFade(screen, initialPhase);
    SetMessageWindowPortrait(screen->messageWindow, 0x75);
    for (u32 entrant = 0; entrant < 4; ++entrant)
    {
        const HorseRaceLineup::Racer * source = &screen->game->racers[entrant];
        HorseRaceScreenEntrant * destination = &screen->racers[entrant];
        destination->entrantId = source->profile;
        destination->paceRating = source->speed;
        destination->sprintRating = source->stamina;
        destination->odds = source->paceDelay;
        destination->medalsWagered = 0;
    }
    InitHorseRaceEntrants(screen);
    screen->game->progress.bytes.flags &= ~0x40;
    screen->game->progress.bytes.flags &= ~0x80;
    if (screen->startOnCourse) screen->phase = HorseRaceCourseFadeIn;
    else
    {
        LoadHorseRaceBettingScreenGraphics(screen);
        LoadHorseRaceBettingTableGraphics(screen, 0);
        LoadHorseRaceHelpTextTiles(screen);
        DisplayFade_StartIn(&fade.task->fade, 0x889, 1, 1);
        AppendFestivalFade(HardwareContext_GetFrameTasks(screen), fade);
    }
    while (screen->phase != HorseRaceCourseFadeIn)
    {
        HardwareContext_CommitFrame(screen);
        HardwareContext_UpdateKeys(screen);
        if (!StepHorseRaceBetting(screen, fade)) return FestivalRunResult();
        UpdateRaceDisplayGlyphs(screen, 0);
        DrawHorseRaceBettingScreenObjects(screen);
    }
    HardwareContext_ForceBlank(screen);
    HorseRaceSceneResources * resources = &screen->resources;
    ClearHorseRacePalette(&resources->betting.palette);
    ClearHorseRacePalette(&resources->bettingGlyphs.palette);
    ClearHorseRacePalette(&resources->promptPalette);
    ClearHorseRacePalette(&resources->bettingCursor.palette);
    RenewFrisbeePalette(&resources->courseEnd.palette);
    RenewFrisbeePalette(&resources->courseMarker.palette);
    RenewFrisbeePalette(&resources->startEffect.palette);
    RenewFrisbeePalette(&resources->startingBanner.palette);
    RenewFrisbeePalette(&resources->sprintEffectPalette);
    LoadHorseRaceCourseGraphics(screen);
    UpdateHorseRaceCourseScroll(screen);
    LoadHorseRaceObjectGraphics(screen);
    AudioPlayer_StartSong(&screen->audioPlayers[1], 0x21);
    DisplayFade_StartIn(&fade.task->fade, 0x889, 1, 1);
    AppendFestivalFade(HardwareContext_GetFrameTasks(screen), fade);
    while (screen->phase != HorseRacePayoutFadeIn)
    {
        HardwareContext_CommitFrame(screen);
        HardwareContext_UpdateKeys(screen);
        if ((HardwareContext_GetPressedKeys(screen) & 8) && (screen->raceFlags & 2))
        {
            screen->raceFlags ^= 1;
            if (screen->raceFlags & 1) AudioPlayer_StartSong(&screen->audioPlayers[2], 0xb8);
        }
        if (!(screen->raceFlags & 1)) StepHorseRaceCourse(screen, fade);
        DrawHorseRaceSceneObjects(screen);
    }
    HardwareContext_ForceBlank(screen);
    for (u32 lane = 0; lane < 4; ++lane)
        for (u32 palette = 0; palette < 2; ++palette)
            ClearHorseRacePalette(&resources->horses[lane].palettes[palette]);
    RenewFrisbeePalette(&resources->betting.palette);
    RenewFrisbeePalette(&resources->bettingGlyphs.palette);
    RenewFrisbeePalette(&resources->promptPalette);
    screen->selectedHorse = -1;
    LoadHorseRaceBettingScreenGraphics(screen);
    LoadHorseRaceBettingTableGraphics(screen, 1);
    const HorseRaceScreenEntrant * winner = &screen->racers[screen->finishOrder[0]];
    screen->medalPayout = (u32) (u16) winner->medalsWagered * (u16) winner->odds;
    DisplayFade_StartIn(&fade.task->fade, 0x889, 1, 1);
    AppendFestivalFade(HardwareContext_GetFrameTasks(screen), fade);
    while (screen->phase != HorseRaceComplete)
    {
        HardwareContext_CommitFrame(screen);
        HardwareContext_UpdateKeys(screen);
        StepHorseRacePayout(screen, fade);
        UpdateRaceDisplayGlyphs(screen, 1);
        DrawHorseRaceBettingScreenObjects(screen);
    }
    return FestivalRunResult();
}

#else

EC NAKED SECTION(".text.horse_race.0805806C") FestivalResultsScreen * InitializeHorseRaceScreen(void *, void *, u8)
{
    asm_unified(
        "	push {r4, r5, r6, r7, lr}\n"
        "	mov r7, sl\n"
        "	mov r6, sb\n"
        "	mov r5, r8\n"
        "	push {r5, r6, r7}\n"
        "	sub sp, #0x28\n"
        "	mov sl, r0\n"
        "	adds r6, r1, #0\n"
        "	lsls r2, r2, #0x18\n"
        "	lsrs r2, r2, #0x18\n"
        "	str r2, [sp, #0x18]\n"
        "	add r1, sp, #0x14\n"
        "	movs r0, #0x1e\n"
        "	movs r2, #1\n"
        "	movs r5, #0\n"
        "	movs r4, #0\n"
        "	strh r0, [r1]\n"
        "	strh r2, [r1, #2]\n"
        "	mov r0, sl\n"
        "	bl HardwareContext_InitializeWithKeyRepeat\n"
        "	ldr r0, .L08058480 @ =vtable_unk_080E7970\n"
        "	mov r1, sl\n"
        "	str r0, [r1, #4]\n"
        "	str r6, [r1, #8]\n"
        "	str r4, [r1, #0xc]\n"
        "	movs r0, #4\n"
        "	bl __builtin_new\n"
        "	mov r8, r0\n"
        "	add r0, sp, #0xc\n"
        "	bl TilePool_Initialize\n"
        "	add r6, sp, #0x10\n"
        "	adds r0, r6, #0\n"
        "	bl ResourcePool_Initialize\n"
        "	mov r2, sl\n"
        "	ldr r0, [r2, #0xc]\n"
        "	str r0, [sp]\n"
        "	add r0, sp, #0xc\n"
        "	str r0, [sp, #4]\n"
        "	str r6, [sp, #8]\n"
        "	mov r0, r8\n"
        "	movs r1, #0\n"
        "	movs r2, #0x1f\n"
        "	movs r3, #0\n"
        "	bl CreateMessageWindow\n"
        "	mov r1, sl\n"
        "	str r0, [r1, #0x10]\n"
        "	adds r0, r6, #0\n"
        "	movs r1, #2\n"
        "	bl ResourcePool_Destroy\n"
        "	add r0, sp, #0xc\n"
        "	movs r1, #2\n"
        "	bl TilePool_Destroy\n"
        "	mov r0, sl\n"
        "	adds r0, #0x14\n"
        "	movs r1, #1\n"
        "	bl AudioPlayer_Initialize\n"
        "	mov r0, sl\n"
        "	adds r0, #0x18\n"
        "	movs r1, #0\n"
        "	bl AudioPlayer_Initialize\n"
        "	mov r0, sl\n"
        "	adds r0, #0x1c\n"
        "	movs r1, #2\n"
        "	bl AudioPlayer_Initialize\n"
        "	movs r2, #0x20\n"
        "	add r2, sl\n"
        "	mov r8, r2\n"
        "	ldr r1, .L08058484 @ =gUnk_0872EE78\n"
        "	mov r0, r8\n"
        "	bl func_0805E6CC\n"
        "	mov r0, sl\n"
        "	adds r0, #0x50\n"
        "	ldr r1, .L08058488 @ =gUnk_0873CCB4\n"
        "	bl func_0805E6CC\n"
        "	mov r0, sl\n"
        "	adds r0, #0x80\n"
        "	str r0, [sp, #0x1c]\n"
        "	ldr r1, .L0805848C @ =gUnk_0873D234\n"
        "	bl func_0805E6CC\n"
        "	mov r1, sl\n"
        "	adds r1, #0xb0\n"
        "	str r1, [sp, #0x20]\n"
        "	ldr r1, .L08058490 @ =gUnk_0873CF90\n"
        "	ldr r0, [sp, #0x20]\n"
        "	bl func_0805E6CC\n"
        "	mov r0, sl\n"
        "	adds r0, #0xe0\n"
        "	ldr r1, .L08058494 @ =gUnk_0873DE44\n"
        "	bl func_0805E6CC\n"
        "	movs r2, #0x88\n"
        "	lsls r2, r2, #1\n"
        "	add r2, sl\n"
        "	mov sb, r2\n"
        "	ldr r1, .L08058498 @ =gUnk_0873ED1C\n"
        "	mov r0, sb\n"
        "	bl func_0805E6CC\n"
        "	movs r7, #0xa0\n"
        "	lsls r7, r7, #1\n"
        "	add r7, sl\n"
        "	ldr r1, .L0805849C @ =gUnk_087401A4\n"
        "	adds r0, r7, #0\n"
        "	bl func_0805E6CC\n"
        "	movs r0, #0xb8\n"
        "	lsls r0, r0, #1\n"
        "	add r0, sl\n"
        "	str r0, [sp, #0x24]\n"
        "	ldr r1, .L080584A0 @ =gUnk_08728208\n"
        "	bl func_0805E6CC\n"
        "	movs r6, #0xd0\n"
        "	lsls r6, r6, #1\n"
        "	add r6, sl\n"
        "	ldr r1, .L080584A4 @ =gUnk_0858BA28\n"
        "	adds r0, r6, #0\n"
        "	bl func_0805E6CC\n"
        "	movs r0, #0xe8\n"
        "	lsls r0, r0, #1\n"
        "	add r0, sl\n"
        "	mov r1, r8\n"
        "	movs r2, #0\n"
        "	movs r3, #0x80\n"
        "	lsls r3, r3, #1\n"
        "	bl func_0805E824\n"
        "	movs r0, #0xf2\n"
        "	lsls r0, r0, #1\n"
        "	add r0, sl\n"
        "	strh r4, [r0]\n"
        "	strh r4, [r0, #2]\n"
        "	strh r4, [r0, #4]\n"
        "	strh r4, [r0, #6]\n"
        "	strh r4, [r0, #8]\n"
        "	str r4, [r0, #0xc]\n"
        "	strb r5, [r0, #0x10]\n"
        "	strb r5, [r0, #0x11]\n"
        "	str r4, [r0, #0x14]\n"
        "	strb r5, [r0, #0x18]\n"
        "	movs r0, #0x81\n"
        "	lsls r0, r0, #2\n"
        "	add r0, sl\n"
        "	strb r5, [r0]\n"
        "	movs r0, #0x82\n"
        "	lsls r0, r0, #2\n"
        "	add r0, sl\n"
        "	adds r1, r6, #0\n"
        "	ldr r2, .L080584A8 @ =0x00000762\n"
        "	movs r3, #0x80\n"
        "	lsls r3, r3, #1\n"
        "	bl func_0805E824\n"
        "	movs r0, #0x87\n"
        "	lsls r0, r0, #2\n"
        "	add r0, sl\n"
        "	strh r4, [r0]\n"
        "	strh r4, [r0, #2]\n"
        "	strh r4, [r0, #4]\n"
        "	strh r4, [r0, #6]\n"
        "	strh r4, [r0, #8]\n"
        "	str r4, [r0, #0xc]\n"
        "	strb r5, [r0, #0x10]\n"
        "	strb r5, [r0, #0x11]\n"
        "	str r4, [r0, #0x14]\n"
        "	strb r5, [r0, #0x18]\n"
        "	movs r0, #0x8f\n"
        "	lsls r0, r0, #2\n"
        "	add r0, sl\n"
        "	strb r5, [r0]\n"
        "	movs r0, #0x90\n"
        "	lsls r0, r0, #2\n"
        "	add r0, sl\n"
        "	adds r1, r6, #0\n"
        "	ldr r2, .L080584AC @ =0x0000073E\n"
        "	movs r3, #0x80\n"
        "	lsls r3, r3, #1\n"
        "	bl func_0805E824\n"
        "	movs r0, #0x95\n"
        "	lsls r0, r0, #2\n"
        "	add r0, sl\n"
        "	strh r4, [r0]\n"
        "	strh r4, [r0, #2]\n"
        "	strh r4, [r0, #4]\n"
        "	strh r4, [r0, #6]\n"
        "	strh r4, [r0, #8]\n"
        "	str r4, [r0, #0xc]\n"
        "	strb r5, [r0, #0x10]\n"
        "	strb r5, [r0, #0x11]\n"
        "	str r4, [r0, #0x14]\n"
        "	strb r5, [r0, #0x18]\n"
        "	movs r0, #0x9d\n"
        "	lsls r0, r0, #2\n"
        "	add r0, sl\n"
        "	strb r5, [r0]\n"
        "	movs r0, #0x9e\n"
        "	lsls r0, r0, #2\n"
        "	add r0, sl\n"
        "	adds r1, r6, #0\n"
        "	ldr r2, .L080584B0 @ =0x0000074A\n"
        "	movs r3, #0x80\n"
        "	lsls r3, r3, #1\n"
        "	bl func_0805E824\n"
        "	movs r0, #0xa3\n"
        "	lsls r0, r0, #2\n"
        "	add r0, sl\n"
        "	strh r4, [r0]\n"
        "	strh r4, [r0, #2]\n"
        "	strh r4, [r0, #4]\n"
        "	strh r4, [r0, #6]\n"
        "	strh r4, [r0, #8]\n"
        "	str r4, [r0, #0xc]\n"
        "	strb r5, [r0, #0x10]\n"
        "	strb r5, [r0, #0x11]\n"
        "	str r4, [r0, #0x14]\n"
        "	strb r5, [r0, #0x18]\n"
        "	movs r0, #0xab\n"
        "	lsls r0, r0, #2\n"
        "	add r0, sl\n"
        "	strb r5, [r0]\n"
        "	movs r0, #0xac\n"
        "	lsls r0, r0, #2\n"
        "	add r0, sl\n"
        "	adds r1, r6, #0\n"
        "	ldr r2, .L080584B4 @ =0x00000756\n"
        "	movs r3, #0x80\n"
        "	lsls r3, r3, #1\n"
        "	bl func_0805E824\n"
        "	movs r0, #0xb1\n"
        "	lsls r0, r0, #2\n"
        "	add r0, sl\n"
        "	strh r4, [r0]\n"
        "	strh r4, [r0, #2]\n"
        "	strh r4, [r0, #4]\n"
        "	strh r4, [r0, #6]\n"
        "	strh r4, [r0, #8]\n"
        "	str r4, [r0, #0xc]\n"
        "	strb r5, [r0, #0x10]\n"
        "	strb r5, [r0, #0x11]\n"
        "	str r4, [r0, #0x14]\n"
        "	strb r5, [r0, #0x18]\n"
        "	movs r0, #0xb9\n"
        "	lsls r0, r0, #2\n"
        "	add r0, sl\n"
        "	strb r5, [r0]\n"
        "	movs r0, #0xba\n"
        "	lsls r0, r0, #2\n"
        "	add r0, sl\n"
        "	adds r1, r6, #0\n"
        "	ldr r2, .L080584B8 @ =0x0000076E\n"
        "	movs r3, #0x80\n"
        "	lsls r3, r3, #1\n"
        "	bl func_0805E824\n"
        "	movs r0, #0xbf\n"
        "	lsls r0, r0, #2\n"
        "	add r0, sl\n"
        "	strh r4, [r0]\n"
        "	strh r4, [r0, #2]\n"
        "	strh r4, [r0, #4]\n"
        "	strh r4, [r0, #6]\n"
        "	strh r4, [r0, #8]\n"
        "	str r4, [r0, #0xc]\n"
        "	strb r5, [r0, #0x10]\n"
        "	strb r5, [r0, #0x11]\n"
        "	str r4, [r0, #0x14]\n"
        "	strb r5, [r0, #0x18]\n"
        "	movs r0, #0xc7\n"
        "	lsls r0, r0, #2\n"
        "	add r0, sl\n"
        "	strb r5, [r0]\n"
        "	movs r0, #0xc8\n"
        "	lsls r0, r0, #2\n"
        "	add r0, sl\n"
        "	ldr r1, [sp, #0x1c]\n"
        "	movs r2, #0\n"
        "	movs r3, #0x80\n"
        "	lsls r3, r3, #1\n"
        "	bl func_0805E824\n"
        "	movs r0, #0xcd\n"
        "	lsls r0, r0, #2\n"
        "	add r0, sl\n"
        "	strh r4, [r0]\n"
        "	strh r4, [r0, #2]\n"
        "	strh r4, [r0, #4]\n"
        "	strh r4, [r0, #6]\n"
        "	strh r4, [r0, #8]\n"
        "	str r4, [r0, #0xc]\n"
        "	strb r5, [r0, #0x10]\n"
        "	strb r5, [r0, #0x11]\n"
        "	str r4, [r0, #0x14]\n"
        "	strb r5, [r0, #0x18]\n"
        "	movs r0, #0xd5\n"
        "	lsls r0, r0, #2\n"
        "	add r0, sl\n"
        "	strb r5, [r0]\n"
        "	movs r0, #0xd6\n"
        "	lsls r0, r0, #2\n"
        "	add r0, sl\n"
        "	ldr r1, [sp, #0x20]\n"
        "	movs r2, #0\n"
        "	movs r3, #0x80\n"
        "	lsls r3, r3, #1\n"
        "	bl func_0805E824\n"
        "	movs r0, #0xdb\n"
        "	lsls r0, r0, #2\n"
        "	add r0, sl\n"
        "	strh r4, [r0]\n"
        "	strh r4, [r0, #2]\n"
        "	strh r4, [r0, #4]\n"
        "	strh r4, [r0, #6]\n"
        "	strh r4, [r0, #8]\n"
        "	str r4, [r0, #0xc]\n"
        "	strb r5, [r0, #0x10]\n"
        "	strb r5, [r0, #0x11]\n"
        "	str r4, [r0, #0x14]\n"
        "	strb r5, [r0, #0x18]\n"
        "	movs r0, #0xe3\n"
        "	lsls r0, r0, #2\n"
        "	add r0, sl\n"
        "	strb r5, [r0]\n"
        "	movs r0, #0xe4\n"
        "	lsls r0, r0, #2\n"
        "	add r0, sl\n"
        "	mov r1, sb\n"
        "	movs r2, #0\n"
        "	movs r3, #0x80\n"
        "	lsls r3, r3, #1\n"
        "	bl func_0805E824\n"
        "	movs r0, #0xe9\n"
        "	lsls r0, r0, #2\n"
        "	add r0, sl\n"
        "	strh r4, [r0]\n"
        "	strh r4, [r0, #2]\n"
        "	strh r4, [r0, #4]\n"
        "	strh r4, [r0, #6]\n"
        "	strh r4, [r0, #8]\n"
        "	str r4, [r0, #0xc]\n"
        "	strb r5, [r0, #0x10]\n"
        "	strb r5, [r0, #0x11]\n"
        "	str r4, [r0, #0x14]\n"
        "	strb r5, [r0, #0x18]\n"
        "	movs r0, #0xf1\n"
        "	lsls r0, r0, #2\n"
        "	add r0, sl\n"
        "	strb r5, [r0]\n"
        "	movs r0, #0xf2\n"
        "	lsls r0, r0, #2\n"
        "	add r0, sl\n"
        "	mov r1, sb\n"
        "	movs r2, #0\n"
        "	movs r3, #0x80\n"
        "	lsls r3, r3, #1\n"
        "	bl func_0805E824\n"
        "	movs r0, #0xf7\n"
        "	lsls r0, r0, #2\n"
        "	add r0, sl\n"
        "	strh r4, [r0]\n"
        "	strh r4, [r0, #2]\n"
        "	strh r4, [r0, #4]\n"
        "	strh r4, [r0, #6]\n"
        "	strh r4, [r0, #8]\n"
        "	str r4, [r0, #0xc]\n"
        "	strb r5, [r0, #0x10]\n"
        "	strb r5, [r0, #0x11]\n"
        "	str r4, [r0, #0x14]\n"
        "	strb r5, [r0, #0x18]\n"
        "	movs r0, #0xff\n"
        "	lsls r0, r0, #2\n"
        "	add r0, sl\n"
        "	strb r5, [r0]\n"
        "	movs r0, #0x80\n"
        "	lsls r0, r0, #3\n"
        "	add r0, sl\n"
        "	mov r1, sb\n"
        "	movs r2, #0\n"
        "	movs r3, #0x80\n"
        "	lsls r3, r3, #1\n"
        "	bl func_0805E824\n"
        "	ldr r0, .L080584BC @ =0x00000414\n"
        "	add r0, sl\n"
        "	strh r4, [r0]\n"
        "	strh r4, [r0, #2]\n"
        "	strh r4, [r0, #4]\n"
        "	strh r4, [r0, #6]\n"
        "	strh r4, [r0, #8]\n"
        "	str r4, [r0, #0xc]\n"
        "	strb r5, [r0, #0x10]\n"
        "	strb r5, [r0, #0x11]\n"
        "	str r4, [r0, #0x14]\n"
        "	strb r5, [r0, #0x18]\n"
        "	ldr r0, .L080584C0 @ =0x00000434\n"
        "	add r0, sl\n"
        "	strb r5, [r0]\n"
        "	movs r0, #0x87\n"
        "	lsls r0, r0, #3\n"
        "	add r0, sl\n"
        "	mov r1, sb\n"
        "	movs r2, #0\n"
        "	movs r3, #0x80\n"
        "	lsls r3, r3, #1\n"
        "	bl func_0805E824\n"
        "	ldr r0, .L080584C4 @ =0x0000044C\n"
        "	add r0, sl\n"
        "	strh r4, [r0]\n"
        "	strh r4, [r0, #2]\n"
        "	strh r4, [r0, #4]\n"
        "	strh r4, [r0, #6]\n"
        "	strh r4, [r0, #8]\n"
        "	str r4, [r0, #0xc]\n"
        "	strb r5, [r0, #0x10]\n"
        "	strb r5, [r0, #0x11]\n"
        "	str r4, [r0, #0x14]\n"
        "	strb r5, [r0, #0x18]\n"
        "	ldr r0, .L080584C8 @ =0x0000046C\n"
        "	add r0, sl\n"
        "	strb r5, [r0]\n"
        "	movs r0, #0x8e\n"
        "	lsls r0, r0, #3\n"
        "	add r0, sl\n"
        "	adds r1, r7, #0\n"
        "	movs r2, #0\n"
        "	movs r3, #0x80\n"
        "	lsls r3, r3, #1\n"
        "	bl func_0805E824\n"
        "	ldr r0, .L080584CC @ =0x00000484\n"
        "	add r0, sl\n"
        "	strh r4, [r0]\n"
        "	strh r4, [r0, #2]\n"
        "	strh r4, [r0, #4]\n"
        "	strh r4, [r0, #6]\n"
        "	strh r4, [r0, #8]\n"
        "	str r4, [r0, #0xc]\n"
        "	movs r1, #0\n"
        "	strb r1, [r0, #0x10]\n"
        "	strb r4, [r0, #0x11]\n"
        "	str r4, [r0, #0x14]\n"
        "	strb r5, [r0, #0x18]\n"
        "	ldr r0, .L080584D0 @ =0x000004A4\n"
        "	add r0, sl\n"
        "	strb r5, [r0]\n"
        "	movs r0, #0x95\n"
        "	lsls r0, r0, #3\n"
        "	add r0, sl\n"
        "	adds r1, r7, #0\n"
        "	movs r2, #0\n"
        "	movs r3, #0x80\n"
        "	lsls r3, r3, #1\n"
        "	bl func_0805E824\n"
        "	ldr r0, .L080584D4 @ =0x000004BC\n"
        "	add r0, sl\n"
        "	strh r4, [r0]\n"
        "	strh r4, [r0, #2]\n"
        "	strh r4, [r0, #4]\n"
        "	strh r4, [r0, #6]\n"
        "	strh r4, [r0, #8]\n"
        "	str r4, [r0, #0xc]\n"
        "	strb r5, [r0, #0x10]\n"
        "	strb r5, [r0, #0x11]\n"
        "	str r4, [r0, #0x14]\n"
        "	strb r5, [r0, #0x18]\n"
        "	ldr r0, .L080584D8 @ =0x000004DC\n"
        "	add r0, sl\n"
        "	strb r5, [r0]\n"
        "	movs r0, #0x9c\n"
        "	lsls r0, r0, #3\n"
        "	add r0, sl\n"
        "	adds r1, r7, #0\n"
        "	movs r2, #0\n"
        "	movs r3, #0x80\n"
        "	lsls r3, r3, #1\n"
        "	bl func_0805E824\n"
        "	ldr r0, .L080584DC @ =0x000004F4\n"
        "	add r0, sl\n"
        "	strh r4, [r0]\n"
        "	strh r4, [r0, #2]\n"
        "	strh r4, [r0, #4]\n"
        "	strh r4, [r0, #6]\n"
        "	strh r4, [r0, #8]\n"
        "	str r4, [r0, #0xc]\n"
        "	strb r5, [r0, #0x10]\n"
        "	strb r5, [r0, #0x11]\n"
        "	str r4, [r0, #0x14]\n"
        "	strb r5, [r0, #0x18]\n"
        "	ldr r0, .L080584E0 @ =0x00000514\n"
        "	add r0, sl\n"
        "	strb r5, [r0]\n"
        "	movs r0, #0xa3\n"
        "	lsls r0, r0, #3\n"
        "	add r0, sl\n"
        "	adds r1, r7, #0\n"
        "	movs r2, #0\n"
        "	movs r3, #0x80\n"
        "	lsls r3, r3, #1\n"
        "	b .L080584E4\n"
        "	.align 2, 0\n"
        ".L08058480: .4byte vtable_unk_080E7970\n"
        ".L08058484: .4byte gUnk_0872EE78\n"
        ".L08058488: .4byte gUnk_0873CCB4\n"
        ".L0805848C: .4byte gUnk_0873D234\n"
        ".L08058490: .4byte gUnk_0873CF90\n"
        ".L08058494: .4byte gUnk_0873DE44\n"
        ".L08058498: .4byte gUnk_0873ED1C\n"
        ".L0805849C: .4byte gUnk_087401A4\n"
        ".L080584A0: .4byte gUnk_08728208\n"
        ".L080584A4: .4byte gUnk_0858BA28\n"
        ".L080584A8: .4byte 0x00000762\n"
        ".L080584AC: .4byte 0x0000073E\n"
        ".L080584B0: .4byte 0x0000074A\n"
        ".L080584B4: .4byte 0x00000756\n"
        ".L080584B8: .4byte 0x0000076E\n"
        ".L080584BC: .4byte 0x00000414\n"
        ".L080584C0: .4byte 0x00000434\n"
        ".L080584C4: .4byte 0x0000044C\n"
        ".L080584C8: .4byte 0x0000046C\n"
        ".L080584CC: .4byte 0x00000484\n"
        ".L080584D0: .4byte 0x000004A4\n"
        ".L080584D4: .4byte 0x000004BC\n"
        ".L080584D8: .4byte 0x000004DC\n"
        ".L080584DC: .4byte 0x000004F4\n"
        ".L080584E0: .4byte 0x00000514\n"
        ".L080584E4:\n"
        "	bl func_0805E824\n"
        "	ldr r0, .L080587F8 @ =0x0000052C\n"
        "	add r0, sl\n"
        "	strh r4, [r0]\n"
        "	strh r4, [r0, #2]\n"
        "	strh r4, [r0, #4]\n"
        "	strh r4, [r0, #6]\n"
        "	strh r4, [r0, #8]\n"
        "	str r4, [r0, #0xc]\n"
        "	strb r5, [r0, #0x10]\n"
        "	strb r5, [r0, #0x11]\n"
        "	str r4, [r0, #0x14]\n"
        "	strb r5, [r0, #0x18]\n"
        "	ldr r0, .L080587FC @ =0x0000054C\n"
        "	add r0, sl\n"
        "	strb r5, [r0]\n"
        "	movs r0, #0xaa\n"
        "	lsls r0, r0, #3\n"
        "	add r0, sl\n"
        "	ldr r1, [sp, #0x24]\n"
        "	movs r2, #0\n"
        "	movs r3, #0x80\n"
        "	lsls r3, r3, #1\n"
        "	bl func_0805E824\n"
        "	ldr r0, .L08058800 @ =0x00000564\n"
        "	add r0, sl\n"
        "	strh r4, [r0]\n"
        "	strh r4, [r0, #2]\n"
        "	strh r4, [r0, #4]\n"
        "	strh r4, [r0, #6]\n"
        "	strh r4, [r0, #8]\n"
        "	str r4, [r0, #0xc]\n"
        "	strb r5, [r0, #0x10]\n"
        "	strb r5, [r0, #0x11]\n"
        "	str r4, [r0, #0x14]\n"
        "	strb r5, [r0, #0x18]\n"
        "	ldr r0, .L08058804 @ =0x00000584\n"
        "	add r0, sl\n"
        "	strb r5, [r0]\n"
        "	movs r0, #0xb1\n"
        "	lsls r0, r0, #3\n"
        "	add r0, sl\n"
        "	adds r1, r6, #0\n"
        "	ldr r2, .L08058808 @ =0x0000091C\n"
        "	movs r3, #0x80\n"
        "	lsls r3, r3, #1\n"
        "	bl func_0805E824\n"
        "	ldr r0, .L0805880C @ =0x0000059C\n"
        "	add r0, sl\n"
        "	strh r4, [r0]\n"
        "	strh r4, [r0, #2]\n"
        "	strh r4, [r0, #4]\n"
        "	strh r4, [r0, #6]\n"
        "	strh r4, [r0, #8]\n"
        "	str r4, [r0, #0xc]\n"
        "	strb r5, [r0, #0x10]\n"
        "	strb r5, [r0, #0x11]\n"
        "	str r4, [r0, #0x14]\n"
        "	strb r5, [r0, #0x18]\n"
        "	ldr r0, .L08058810 @ =0x000005BC\n"
        "	add r0, sl\n"
        "	strb r5, [r0]\n"
        "	movs r5, #0xb8\n"
        "	lsls r5, r5, #3\n"
        "	add r5, sl\n"
        "	adds r0, r5, #0\n"
        "	bl TileHeapOwner_Initialize\n"
        "	adds r0, r5, #0\n"
        "	movs r1, #4\n"
        "	bl TileHandle_Allocate\n"
        "	str r0, [r5, #4]\n"
        "	movs r5, #0xb9\n"
        "	lsls r5, r5, #3\n"
        "	add r5, sl\n"
        "	adds r0, r5, #0\n"
        "	bl ResourceHandles_Initialize\n"
        "	str r4, [r5, #4]\n"
        "	movs r5, #0xba\n"
        "	lsls r5, r5, #3\n"
        "	add r5, sl\n"
        "	adds r0, r5, #0\n"
        "	bl TileHeapOwner_Initialize\n"
        "	adds r0, r5, #0\n"
        "	movs r1, #4\n"
        "	bl TileHandle_Allocate\n"
        "	str r0, [r5, #4]\n"
        "	movs r5, #0xbb\n"
        "	lsls r5, r5, #3\n"
        "	add r5, sl\n"
        "	adds r0, r5, #0\n"
        "	bl ResourceHandles_Initialize\n"
        "	str r4, [r5, #4]\n"
        "	movs r5, #0xbc\n"
        "	lsls r5, r5, #3\n"
        "	add r5, sl\n"
        "	adds r0, r5, #0\n"
        "	bl TileHeapOwner_Initialize\n"
        "	adds r0, r5, #0\n"
        "	movs r1, #5\n"
        "	bl TileHandle_Allocate\n"
        "	str r0, [r5, #4]\n"
        "	movs r5, #0xbd\n"
        "	lsls r5, r5, #3\n"
        "	add r5, sl\n"
        "	adds r0, r5, #0\n"
        "	bl ResourceHandles_Initialize\n"
        "	str r4, [r5, #4]\n"
        "	movs r5, #0xbe\n"
        "	lsls r5, r5, #3\n"
        "	add r5, sl\n"
        "	adds r0, r5, #0\n"
        "	bl TileHeapOwner_Initialize\n"
        "	adds r0, r5, #0\n"
        "	movs r1, #6\n"
        "	bl TileHandle_Allocate\n"
        "	str r0, [r5, #4]\n"
        "	movs r5, #0xbf\n"
        "	lsls r5, r5, #3\n"
        "	add r5, sl\n"
        "	adds r0, r5, #0\n"
        "	bl ResourceHandles_Initialize\n"
        "	str r4, [r5, #4]\n"
        "	movs r5, #0xc0\n"
        "	lsls r5, r5, #3\n"
        "	add r5, sl\n"
        "	adds r0, r5, #0\n"
        "	bl TileHeapOwner_Initialize\n"
        "	adds r0, r5, #0\n"
        "	movs r1, #4\n"
        "	bl TileHandle_Allocate\n"
        "	str r0, [r5, #4]\n"
        "	movs r5, #0xc1\n"
        "	lsls r5, r5, #3\n"
        "	add r5, sl\n"
        "	adds r0, r5, #0\n"
        "	bl ResourceHandles_Initialize\n"
        "	adds r0, r5, #0\n"
        "	bl ResourceHandle_Allocate\n"
        "	str r0, [r5, #4]\n"
        "	movs r5, #0xc2\n"
        "	lsls r5, r5, #3\n"
        "	add r5, sl\n"
        "	adds r0, r5, #0\n"
        "	bl TileHeapOwner_Initialize\n"
        "	adds r0, r5, #0\n"
        "	movs r1, #7\n"
        "	bl TileHandle_Allocate\n"
        "	str r0, [r5, #4]\n"
        "	movs r5, #0xc3\n"
        "	lsls r5, r5, #3\n"
        "	add r5, sl\n"
        "	adds r0, r5, #0\n"
        "	bl ResourceHandles_Initialize\n"
        "	adds r0, r5, #0\n"
        "	bl ResourceHandle_Allocate\n"
        "	str r0, [r5, #4]\n"
        "	movs r5, #0xc4\n"
        "	lsls r5, r5, #3\n"
        "	add r5, sl\n"
        "	adds r0, r5, #0\n"
        "	bl ResourceHandles_Initialize\n"
        "	adds r0, r5, #0\n"
        "	bl ResourceHandle_Allocate\n"
        "	str r0, [r5, #4]\n"
        "	movs r5, #0xc5\n"
        "	lsls r5, r5, #3\n"
        "	add r5, sl\n"
        "	adds r0, r5, #0\n"
        "	bl TileHeapOwner_Initialize\n"
        "	adds r0, r5, #0\n"
        "	movs r1, #4\n"
        "	bl TileHandle_Allocate\n"
        "	str r0, [r5, #4]\n"
        "	movs r5, #0xc6\n"
        "	lsls r5, r5, #3\n"
        "	add r5, sl\n"
        "	adds r0, r5, #0\n"
        "	bl TileHeapOwner_Initialize\n"
        "	adds r0, r5, #0\n"
        "	movs r1, #4\n"
        "	bl TileHandle_Allocate\n"
        "	str r0, [r5, #4]\n"
        "	movs r5, #0xc7\n"
        "	lsls r5, r5, #3\n"
        "	add r5, sl\n"
        "	adds r0, r5, #0\n"
        "	bl ResourceHandles_Initialize\n"
        "	str r4, [r5, #4]\n"
        "	movs r4, #0xc8\n"
        "	lsls r4, r4, #3\n"
        "	add r4, sl\n"
        "	adds r0, r4, #0\n"
        "	bl TileHeapOwner_Initialize\n"
        "	adds r0, r4, #0\n"
        "	movs r1, #2\n"
        "	bl TileHandle_Allocate\n"
        "	str r0, [r4, #4]\n"
        "	movs r4, #0xc9\n"
        "	lsls r4, r4, #3\n"
        "	add r4, sl\n"
        "	adds r0, r4, #0\n"
        "	bl ResourceHandles_Initialize\n"
        "	adds r0, r4, #0\n"
        "	bl ResourceHandle_Allocate\n"
        "	str r0, [r4, #4]\n"
        "	movs r4, #0xca\n"
        "	lsls r4, r4, #3\n"
        "	add r4, sl\n"
        "	adds r0, r4, #0\n"
        "	bl TileHeapOwner_Initialize\n"
        "	adds r0, r4, #0\n"
        "	movs r1, #3\n"
        "	bl TileHandle_Allocate\n"
        "	str r0, [r4, #4]\n"
        "	movs r0, #0xcb\n"
        "	lsls r0, r0, #3\n"
        "	add r0, sl\n"
        "	movs r7, #3\n"
        ".L080586E0:\n"
        "	adds r6, r0, #0\n"
        "	bl TileHeapOwner_Initialize\n"
        "	adds r0, r6, #0\n"
        "	movs r1, #5\n"
        "	bl TileHandle_Allocate\n"
        "	str r0, [r6, #4]\n"
        "	adds r4, r6, #0\n"
        "	adds r4, #8\n"
        "	movs r5, #1\n"
        "	movs r1, #0x18\n"
        "	adds r1, r1, r6\n"
        "	mov sb, r1\n"
        "	subs r7, #1\n"
        "	mov r8, r7\n"
        ".L08058700:\n"
        "	adds r0, r4, #0\n"
        "	bl ResourceHandles_Initialize\n"
        "	movs r2, #0\n"
        "	str r2, [r4, #4]\n"
        "	adds r4, #8\n"
        "	subs r5, #1\n"
        "	movs r0, #1\n"
        "	rsbs r0, r0, #0\n"
        "	cmp r5, r0\n"
        "	bne .L08058700\n"
        "	movs r7, #0\n"
        "	adds r5, r6, #0\n"
        "	adds r5, #0xc\n"
        ".L0805871C:\n"
        "	lsls r4, r7, #3\n"
        "	adds r4, r4, r6\n"
        "	adds r4, #8\n"
        "	ldr r1, [r5]\n"
        "	adds r0, r4, #0\n"
        "	bl ResourceHandle_Release\n"
        "	adds r0, r4, #0\n"
        "	bl ResourceHandle_Allocate\n"
        "	str r0, [r5]\n"
        "	adds r5, #8\n"
        "	adds r7, #1\n"
        "	cmp r7, #1\n"
        "	bls .L0805871C\n"
        "	mov r0, sb\n"
        "	mov r7, r8\n"
        "	movs r1, #1\n"
        "	rsbs r1, r1, #0\n"
        "	cmp r7, r1\n"
        "	bne .L080586E0\n"
        "	movs r0, #0xa7\n"
        "	lsls r0, r0, #5\n"
        "	add r0, sl\n"
        "	ldr r1, .L08058814 @ =vtable_unk_080E797C\n"
        "	str r1, [r0]\n"
        "	movs r4, #0\n"
        "	str r4, [r0, #4]\n"
        "	str r4, [r0, #8]\n"
        "	str r4, [r0, #0xc]\n"
        "	str r4, [r0, #0x10]\n"
        "	str r4, [r0, #0x14]\n"
        "	str r4, [r0, #0x18]\n"
        "	mov r2, sl\n"
        "	ldr r0, [r2, #8]\n"
        "	ldr r1, .L08058818 @ =0x00002C1C\n"
        "	adds r0, r0, r1\n"
        "	bl AreHorseRaceHeatsFinished\n"
        "	lsls r0, r0, #0x18\n"
        "	cmp r0, #0\n"
        "	beq .L08058780\n"
        "	mov r2, sl\n"
        "	ldr r0, [r2, #8]\n"
        "	ldr r1, .L08058818 @ =0x00002C1C\n"
        "	adds r0, r0, r1\n"
        "	movs r1, #0\n"
        "	movs r2, #1\n"
        "	bl InitializeHorseRaceLineup\n"
        ".L08058780:\n"
        "	ldr r0, .L0805881C @ =0x00001428\n"
        "	add r0, sl\n"
        "	mov r2, sp\n"
        "	ldrb r2, [r2, #0x18]\n"
        "	strb r2, [r0]\n"
        "	mov r0, sl\n"
        "	ldr r1, [r0, #8]\n"
        "	ldr r2, .L08058820 @ =0x00001AA8\n"
        "	adds r0, r1, r2\n"
        "	ldr r2, [r0]\n"
        "	ldr r0, .L08058824 @ =0x00001410\n"
        "	add r0, sl\n"
        "	str r2, [r0]\n"
        "	ldr r0, .L08058828 @ =0x00001414\n"
        "	add r0, sl\n"
        "	str r2, [r0]\n"
        "	ldr r2, .L0805882C @ =0x00001418\n"
        "	add r2, sl\n"
        "	ldr r3, .L08058830 @ =0x00002C48\n"
        "	adds r1, r1, r3\n"
        "	ldr r0, [r1]\n"
        "	lsls r0, r0, #0xd\n"
        "	lsrs r0, r0, #0xf\n"
        "	str r0, [r2]\n"
        "	ldr r1, .L08058834 @ =0x0001869F\n"
        "	cmp r0, r1\n"
        "	ble .L080587B8\n"
        "	str r1, [r2]\n"
        ".L080587B8:\n"
        "	ldr r0, .L08058838 @ =0x00001408\n"
        "	add r0, sl\n"
        "	strh r4, [r0]\n"
        "	ldr r0, .L0805883C @ =0x0000141E\n"
        "	add r0, sl\n"
        "	strh r4, [r0]\n"
        "	movs r0, #0xa1\n"
        "	lsls r0, r0, #5\n"
        "	add r0, sl\n"
        "	strh r4, [r0]\n"
        "	mov r1, sl\n"
        "	ldr r0, [r1, #8]\n"
        "	adds r0, r0, r3\n"
        "	ldrb r0, [r0]\n"
        "	lsls r0, r0, #0x1e\n"
        "	lsrs r0, r0, #0x1e\n"
        "	ldr r1, .L08058840 @ =0x0000141C\n"
        "	add r1, sl\n"
        "	strh r0, [r1]\n"
        "	cmp r0, #2\n"
        "	bne .L0805884C\n"
        "	mov r2, sl\n"
        "	ldr r0, [r2, #8]\n"
        "	ldr r1, .L08058844 @ =0x00002C4A\n"
        "	adds r0, r0, r1\n"
        "	ldrb r0, [r0]\n"
        "	lsls r0, r0, #0x1a\n"
        "	lsrs r0, r0, #0x1f\n"
        "	ldr r1, .L08058848 @ =0x0000140E\n"
        "	add r1, sl\n"
        "	b .L08058852\n"
        "	.align 2, 0\n"
        ".L080587F8: .4byte 0x0000052C\n"
        ".L080587FC: .4byte 0x0000054C\n"
        ".L08058800: .4byte 0x00000564\n"
        ".L08058804: .4byte 0x00000584\n"
        ".L08058808: .4byte 0x0000091C\n"
        ".L0805880C: .4byte 0x0000059C\n"
        ".L08058810: .4byte 0x000005BC\n"
        ".L08058814: .4byte vtable_unk_080E797C\n"
        ".L08058818: .4byte 0x00002C1C\n"
        ".L0805881C: .4byte 0x00001428\n"
        ".L08058820: .4byte 0x00001AA8\n"
        ".L08058824: .4byte 0x00001410\n"
        ".L08058828: .4byte 0x00001414\n"
        ".L0805882C: .4byte 0x00001418\n"
        ".L08058830: .4byte 0x00002C48\n"
        ".L08058834: .4byte 0x0001869F\n"
        ".L08058838: .4byte 0x00001408\n"
        ".L0805883C: .4byte 0x0000141E\n"
        ".L08058840: .4byte 0x0000141C\n"
        ".L08058844: .4byte 0x00002C4A\n"
        ".L08058848: .4byte 0x0000140E\n"
        ".L0805884C:\n"
        "	ldr r1, .L08058894 @ =0x0000140E\n"
        "	add r1, sl\n"
        "	movs r0, #0\n"
        ".L08058852:\n"
        "	strb r0, [r1]\n"
        "	ldr r0, .L08058898 @ =0x00001427\n"
        "	add r0, sl\n"
        "	movs r1, #0\n"
        "	strb r1, [r0]\n"
        "	ldr r0, .L0805889C @ =0x00001426\n"
        "	add r0, sl\n"
        "	strb r1, [r0]\n"
        "	ldr r0, .L080588A0 @ =0x00001424\n"
        "	add r0, sl\n"
        "	strh r1, [r0]\n"
        "	ldr r1, .L080588A4 @ =0x00001429\n"
        "	add r1, sl\n"
        "	movs r0, #2\n"
        "	strb r0, [r1]\n"
        "	mov r2, sl\n"
        "	ldr r0, [r2, #8]\n"
        "	adds r0, #0x14\n"
        "	bl GetHorse__4Farm\n"
        "	ldr r1, .L080588A8 @ =0x000014DC\n"
        "	add r1, sl\n"
        "	str r0, [r1]\n"
        "	mov r0, sl\n"
        "	add sp, #0x28\n"
        "	pop {r3, r4, r5}\n"
        "	mov r8, r3\n"
        "	mov sb, r4\n"
        "	mov sl, r5\n"
        "	pop {r4, r5, r6, r7}\n"
        "	pop {r1}\n"
        "	bx r1\n"
        "	.align 2, 0\n"
        ".L08058894: .4byte 0x0000140E\n"
        ".L08058898: .4byte 0x00001427\n"
        ".L0805889C: .4byte 0x00001426\n"
        ".L080588A0: .4byte 0x00001424\n"
        ".L080588A4: .4byte 0x00001429\n"
        ".L080588A8: .4byte 0x000014DC\n"
    );
}

EC NAKED SECTION(".text.horse_race.080588AC") FestivalRunResult RunHorseRaceScreen(FestivalResultsScreen *)
{
    asm_unified(
        "	push {r4, r5, r6, r7, lr}\n"
        "	mov r7, sl\n"
        "	mov r6, sb\n"
        "	mov r5, r8\n"
        "	push {r5, r6, r7}\n"
        "	sub sp, #0x24\n"
        "	str r0, [sp, #0x1c]\n"
        "	adds r6, r1, #0\n"
        "	adds r0, r6, #0\n"
        "	bl HardwareContext_ForceBlank\n"
        "	adds r0, r6, #0\n"
        "	bl HardwareContext_GetDisplayRegisters\n"
        "	mov r1, sp\n"
        "	movs r2, #0x3f\n"
        "	strh r2, [r1]\n"
        "	adds r0, #0x50\n"
        "	strh r2, [r0]\n"
        "	movs r0, #0x10\n"
        "	bl __builtin_new\n"
        "	adds r4, r0, #0\n"
        "	adds r0, r6, #0\n"
        "	bl HardwareContext_GetDisplayRegisters\n"
        "	adds r1, r0, #0\n"
        "	movs r0, #0\n"
        "	str r0, [r4]\n"
        "	str r0, [r4, #4]\n"
        "	ldr r0, .L08058994 @ =gDisplayFadeTaskVtable\n"
        "	str r0, [r4, #8]\n"
        "	adds r0, r4, #0\n"
        "	adds r0, #0xc\n"
        "	bl DisplayFade_Initialize\n"
        "	str r4, [sp, #4]\n"
        "	ldr r0, [r6, #0x10]\n"
        "	movs r1, #0x75\n"
        "	bl SetMessageWindowPortrait\n"
        "	movs r4, #0\n"
        "	add r0, sp, #8\n"
        "	mov sl, r0\n"
        "	movs r5, #0\n"
        ".L08058906:\n"
        "	movs r0, #0x2c\n"
        "	adds r2, r4, #0\n"
        "	muls r2, r0, r2\n"
        "	adds r2, r6, r2\n"
        "	ldr r0, [r6, #8]\n"
        "	lsls r3, r4, #3\n"
        "	adds r0, r0, r3\n"
        "	ldr r1, .L08058998 @ =0x00002C2A\n"
        "	adds r0, r0, r1\n"
        "	ldrb r1, [r0]\n"
        "	ldr r7, .L0805899C @ =0x0000144C\n"
        "	adds r0, r2, r7\n"
        "	strh r1, [r0]\n"
        "	ldr r0, [r6, #8]\n"
        "	adds r0, r0, r3\n"
        "	ldr r1, .L080589A0 @ =0x00002C28\n"
        "	adds r0, r0, r1\n"
        "	ldrb r1, [r0]\n"
        "	subs r7, #3\n"
        "	adds r0, r2, r7\n"
        "	strb r1, [r0]\n"
        "	ldr r0, [r6, #8]\n"
        "	adds r0, r0, r3\n"
        "	ldr r1, .L080589A4 @ =0x00002C29\n"
        "	adds r0, r0, r1\n"
        "	ldrb r1, [r0]\n"
        "	adds r7, #1\n"
        "	adds r0, r2, r7\n"
        "	strb r1, [r0]\n"
        "	ldr r0, [r6, #8]\n"
        "	adds r0, r0, r3\n"
        "	ldr r1, .L080589A8 @ =0x00002C2C\n"
        "	adds r0, r0, r1\n"
        "	ldrh r1, [r0]\n"
        "	ldr r3, .L080589AC @ =0x00001454\n"
        "	adds r0, r2, r3\n"
        "	strh r1, [r0]\n"
        "	adds r7, #0xc\n"
        "	adds r2, r2, r7\n"
        "	strh r5, [r2]\n"
        "	adds r4, #1\n"
        "	cmp r4, #3\n"
        "	ble .L08058906\n"
        "	adds r0, r6, #0\n"
        "	bl InitHorseRaceEntrants\n"
        "	ldr r1, [r6, #8]\n"
        "	ldr r3, .L080589B0 @ =0x00002C4A\n"
        "	adds r1, r1, r3\n"
        "	ldrb r2, [r1]\n"
        "	movs r0, #0x41\n"
        "	rsbs r0, r0, #0\n"
        "	ands r0, r2\n"
        "	strb r0, [r1]\n"
        "	ldr r1, [r6, #8]\n"
        "	adds r1, r1, r3\n"
        "	ldrb r2, [r1]\n"
        "	movs r0, #0x7f\n"
        "	ands r0, r2\n"
        "	strb r0, [r1]\n"
        "	ldr r1, .L080589B4 @ =0x00001428\n"
        "	adds r0, r6, r1\n"
        "	ldrb r0, [r0]\n"
        "	cmp r0, #0\n"
        "	beq .L080589BC\n"
        "	ldr r2, .L080589B8 @ =0x00001424\n"
        "	adds r1, r6, r2\n"
        "	movs r0, #0xd\n"
        "	strh r0, [r1]\n"
        "	b .L080589EE\n"
        "	.align 2, 0\n"
        ".L08058994: .4byte gDisplayFadeTaskVtable\n"
        ".L08058998: .4byte 0x00002C2A\n"
        ".L0805899C: .4byte 0x0000144C\n"
        ".L080589A0: .4byte 0x00002C28\n"
        ".L080589A4: .4byte 0x00002C29\n"
        ".L080589A8: .4byte 0x00002C2C\n"
        ".L080589AC: .4byte 0x00001454\n"
        ".L080589B0: .4byte 0x00002C4A\n"
        ".L080589B4: .4byte 0x00001428\n"
        ".L080589B8: .4byte 0x00001424\n"
        ".L080589BC:\n"
        "	adds r0, r6, #0\n"
        "	bl LoadHorseRaceBettingScreenGraphics\n"
        "	adds r0, r6, #0\n"
        "	movs r1, #0\n"
        "	bl LoadHorseRaceBettingTableGraphics\n"
        "	adds r0, r6, #0\n"
        "	bl LoadHorseRaceHelpTextTiles\n"
        "	ldr r0, [sp, #4]\n"
        "	ldr r1, .L08058A20 @ =0x00000889\n"
        "	adds r0, #0xc\n"
        "	movs r2, #1\n"
        "	movs r3, #1\n"
        "	bl DisplayFade_StartIn\n"
        "	adds r0, r6, #0\n"
        "	bl HardwareContext_GetFrameTasks\n"
        "	ldr r2, [r0, #8]\n"
        "	ldr r1, [sp, #4]\n"
        "	ldr r2, [r2, #0x10]\n"
        "	bl _call_via_r2\n"
        ".L080589EE:\n"
        "	ldr r3, .L08058A24 @ =0x00001424\n"
        "	adds r0, r6, r3\n"
        "	movs r4, #0\n"
        "	ldrsh r0, [r0, r4]\n"
        "	cmp r0, #0xd\n"
        "	bne .L080589FC\n"
        "	b .L08058E4C\n"
        ".L080589FC:\n"
        "	adds r0, r6, #0\n"
        "	bl HardwareContext_CommitFrame\n"
        "	adds r0, r6, #0\n"
        "	bl HardwareContext_UpdateKeys\n"
        "	ldr r7, .L08058A24 @ =0x00001424\n"
        "	adds r0, r6, r7\n"
        "	movs r1, #0\n"
        "	ldrsh r0, [r0, r1]\n"
        "	cmp r0, #0xb\n"
        "	bls .L08058A16\n"
        "	b .L08058E30\n"
        ".L08058A16:\n"
        "	lsls r0, r0, #2\n"
        "	ldr r1, .L08058A28 @ =.L08058A2C\n"
        "	adds r0, r0, r1\n"
        "	ldr r0, [r0]\n"
        "	mov pc, r0\n"
        "	.align 2, 0\n"
        ".L08058A20: .4byte 0x00000889\n"
        ".L08058A24: .4byte 0x00001424\n"
        ".L08058A28: .4byte .L08058A2C\n"
        ".L08058A2C: @ jump table\n"
        "	.4byte .L08058A5C @ case 0\n"
        "	.4byte .L08058A80 @ case 1\n"
        "	.4byte .L08058CCC @ case 2\n"
        "	.4byte .L08058CCC @ case 3\n"
        "	.4byte .L08058CCC @ case 4\n"
        "	.4byte .L08058D54 @ case 5\n"
        "	.4byte .L08058DD4 @ case 6\n"
        "	.4byte .L08058D0C @ case 7\n"
        "	.4byte .L08058D0C @ case 8\n"
        "	.4byte .L08058D0C @ case 9\n"
        "	.4byte .L08058D54 @ case 10\n"
        "	.4byte .L08058D88 @ case 11\n"
        ".L08058A5C:\n"
        "	ldr r0, [sp, #4]\n"
        "	ldr r1, [r0]\n"
        "	rsbs r0, r1, #0\n"
        "	orrs r0, r1\n"
        "	lsrs r1, r0, #0x1f\n"
        "	cmp r1, #0\n"
        "	beq .L08058A6C\n"
        "	b .L08058E30\n"
        ".L08058A6C:\n"
        "	ldr r2, .L08058A78 @ =0x0000140A\n"
        "	adds r0, r6, r2\n"
        "	strh r1, [r0]\n"
        "	ldr r3, .L08058A7C @ =0x00001424\n"
        "	adds r1, r6, r3\n"
        "	b .L08058D76\n"
        "	.align 2, 0\n"
        ".L08058A78: .4byte 0x0000140A\n"
        ".L08058A7C: .4byte 0x00001424\n"
        ".L08058A80:\n"
        "	ldr r4, .L08058AC0 @ =0x00001426\n"
        "	adds r5, r6, r4\n"
        "	ldrb r0, [r5]\n"
        "	cmp r0, #0\n"
        "	bne .L08058AC8\n"
        "	adds r0, r6, #0\n"
        "	bl HardwareContext_GetHeldKeys\n"
        "	movs r1, #4\n"
        "	ands r0, r1\n"
        "	cmp r0, #0\n"
        "	beq .L08058B08\n"
        "	adds r0, r6, #0\n"
        "	bl HardwareContext_GetDisplayRegisters\n"
        "	mov r2, sp\n"
        "	movs r7, #0xc4\n"
        "	lsls r7, r7, #4\n"
        "	adds r1, r7, #0\n"
        "	strh r1, [r2]\n"
        "	strh r1, [r0]\n"
        "	adds r0, r6, #0\n"
        "	bl HardwareContext_GetDisplayRegisters\n"
        "	mov r2, sp\n"
        "	ldr r3, .L08058AC4 @ =0x00001F49\n"
        "	adds r1, r3, #0\n"
        "	strh r1, [r2]\n"
        "	strh r1, [r0, #0xc]\n"
        "	movs r0, #1\n"
        "	strb r0, [r5]\n"
        "	b .L08058E30\n"
        "	.align 2, 0\n"
        ".L08058AC0: .4byte 0x00001426\n"
        ".L08058AC4: .4byte 0x00001F49\n"
        ".L08058AC8:\n"
        "	adds r0, r6, #0\n"
        "	bl HardwareContext_GetHeldKeys\n"
        "	movs r1, #4\n"
        "	ands r0, r1\n"
        "	lsls r0, r0, #0x18\n"
        "	lsrs r4, r0, #0x18\n"
        "	cmp r4, #0\n"
        "	beq .L08058ADC\n"
        "	b .L08058E30\n"
        ".L08058ADC:\n"
        "	adds r0, r6, #0\n"
        "	bl HardwareContext_GetDisplayRegisters\n"
        "	mov r2, sp\n"
        "	movs r7, #0xf2\n"
        "	lsls r7, r7, #5\n"
        "	adds r1, r7, #0\n"
        "	strh r1, [r2]\n"
        "	strh r1, [r0]\n"
        "	adds r0, r6, #0\n"
        "	bl HardwareContext_GetDisplayRegisters\n"
        "	mov r2, sp\n"
        "	ldr r3, .L08058B04 @ =0x00001D41\n"
        "	adds r1, r3, #0\n"
        "	strh r1, [r2]\n"
        "	strh r1, [r0, #0xc]\n"
        "	strb r4, [r5]\n"
        "	b .L08058E30\n"
        "	.align 2, 0\n"
        ".L08058B04: .4byte 0x00001D41\n"
        ".L08058B08:\n"
        "	adds r0, r6, #0\n"
        "	bl HardwareContext_GetPressedKeys\n"
        "	movs r1, #0x40\n"
        "	ands r0, r1\n"
        "	cmp r0, #0\n"
        "	beq .L08058B44\n"
        "	ldr r4, .L08058B28 @ =0x0000140A\n"
        "	adds r0, r6, r4\n"
        "	ldrh r1, [r0]\n"
        "	movs r7, #0\n"
        "	ldrsh r0, [r0, r7]\n"
        "	cmp r0, #0\n"
        "	ble .L08058B2C\n"
        "	subs r1, #1\n"
        "	b .L08058B2E\n"
        "	.align 2, 0\n"
        ".L08058B28: .4byte 0x0000140A\n"
        ".L08058B2C:\n"
        "	movs r1, #4\n"
        ".L08058B2E:\n"
        "	ldr r2, .L08058B40 @ =0x0000140A\n"
        "	adds r0, r6, r2\n"
        "	strh r1, [r0]\n"
        "	adds r0, r6, #0\n"
        "	adds r0, #0x1c\n"
        "	movs r1, #0xcb\n"
        "	bl AudioPlayer_StartSong\n"
        "	b .L08058B7A\n"
        "	.align 2, 0\n"
        ".L08058B40: .4byte 0x0000140A\n"
        ".L08058B44:\n"
        "	adds r0, r6, #0\n"
        "	bl HardwareContext_GetPressedKeys\n"
        "	movs r1, #0x80\n"
        "	ands r0, r1\n"
        "	cmp r0, #0\n"
        "	beq .L08058B7A\n"
        "	ldr r3, .L08058B64 @ =0x0000140A\n"
        "	adds r0, r6, r3\n"
        "	ldrh r1, [r0]\n"
        "	movs r4, #0\n"
        "	ldrsh r0, [r0, r4]\n"
        "	cmp r0, #3\n"
        "	bgt .L08058B68\n"
        "	adds r1, #1\n"
        "	b .L08058B6A\n"
        "	.align 2, 0\n"
        ".L08058B64: .4byte 0x0000140A\n"
        ".L08058B68:\n"
        "	movs r1, #0\n"
        ".L08058B6A:\n"
        "	ldr r7, .L08058B9C @ =0x0000140A\n"
        "	adds r0, r6, r7\n"
        "	strh r1, [r0]\n"
        "	adds r0, r6, #0\n"
        "	adds r0, #0x1c\n"
        "	movs r1, #0xcb\n"
        "	bl AudioPlayer_StartSong\n"
        ".L08058B7A:\n"
        "	ldr r1, .L08058B9C @ =0x0000140A\n"
        "	adds r0, r6, r1\n"
        "	movs r2, #0\n"
        "	ldrsh r0, [r0, r2]\n"
        "	cmp r0, #4\n"
        "	beq .L08058BF4\n"
        "	movs r4, #0\n"
        "	adds r0, r6, #0\n"
        "	bl HardwareContext_GetRepeatedKeys\n"
        "	movs r1, #0x10\n"
        "	ands r0, r1\n"
        "	cmp r0, #0\n"
        "	beq .L08058BA0\n"
        "	movs r4, #1\n"
        "	b .L08058BE0\n"
        "	.align 2, 0\n"
        ".L08058B9C: .4byte 0x0000140A\n"
        ".L08058BA0:\n"
        "	adds r0, r6, #0\n"
        "	bl HardwareContext_GetRepeatedKeys\n"
        "	movs r1, #0x20\n"
        "	ands r0, r1\n"
        "	cmp r0, #0\n"
        "	beq .L08058BB4\n"
        "	movs r4, #1\n"
        "	rsbs r4, r4, #0\n"
        "	b .L08058BE0\n"
        ".L08058BB4:\n"
        "	adds r0, r6, #0\n"
        "	bl HardwareContext_GetRepeatedKeys\n"
        "	lsrs r0, r0, #8\n"
        "	movs r1, #1\n"
        "	ands r1, r0\n"
        "	cmp r1, #0\n"
        "	beq .L08058BC8\n"
        "	movs r4, #0xa\n"
        "	b .L08058BE0\n"
        ".L08058BC8:\n"
        "	adds r0, r6, #0\n"
        "	bl HardwareContext_GetRepeatedKeys\n"
        "	lsrs r0, r0, #8\n"
        "	movs r1, #2\n"
        "	ands r1, r0\n"
        "	cmp r1, #0\n"
        "	beq .L08058BDC\n"
        "	movs r4, #0xa\n"
        "	rsbs r4, r4, #0\n"
        ".L08058BDC:\n"
        "	cmp r4, #0\n"
        "	beq .L08058BF4\n"
        ".L08058BE0:\n"
        "	adds r0, r6, #0\n"
        "	adds r1, r4, #0\n"
        "	bl AdjustHorseRaceBet\n"
        "	adds r0, r6, #0\n"
        "	adds r0, #0x1c\n"
        "	movs r1, #0xcb\n"
        "	bl AudioPlayer_StartSong\n"
        "	b .L08058E30\n"
        ".L08058BF4:\n"
        "	adds r0, r6, #0\n"
        "	bl HardwareContext_GetPressedKeys\n"
        "	movs r1, #2\n"
        "	ands r0, r1\n"
        "	cmp r0, #0\n"
        "	beq .L08058C24\n"
        "	adds r0, r6, #0\n"
        "	adds r0, #0x1c\n"
        "	movs r1, #0xc6\n"
        "	bl AudioPlayer_StartSong\n"
        "	ldr r3, .L08058C1C @ =0x00001429\n"
        "	adds r1, r6, r3\n"
        "	movs r0, #0\n"
        "	strb r0, [r1]\n"
        "	ldr r4, .L08058C20 @ =0x00001424\n"
        "	adds r1, r6, r4\n"
        "	b .L08058CBC\n"
        "	.align 2, 0\n"
        ".L08058C1C: .4byte 0x00001429\n"
        ".L08058C20: .4byte 0x00001424\n"
        ".L08058C24:\n"
        "	movs r4, #0\n"
        "	adds r0, r6, #0\n"
        "	bl HardwareContext_GetPressedKeys\n"
        "	movs r1, #8\n"
        "	ands r0, r1\n"
        "	cmp r0, #0\n"
        "	bne .L08058C4E\n"
        "	adds r0, r6, #0\n"
        "	bl HardwareContext_GetPressedKeys\n"
        "	movs r1, #1\n"
        "	ands r0, r1\n"
        "	cmp r0, #0\n"
        "	beq .L08058C50\n"
        "	ldr r7, .L08058CA0 @ =0x0000140A\n"
        "	adds r0, r6, r7\n"
        "	movs r1, #0\n"
        "	ldrsh r0, [r0, r1]\n"
        "	cmp r0, #4\n"
        "	bne .L08058C50\n"
        ".L08058C4E:\n"
        "	movs r4, #1\n"
        ".L08058C50:\n"
        "	cmp r4, #0\n"
        "	bne .L08058C56\n"
        "	b .L08058E30\n"
        ".L08058C56:\n"
        "	adds r0, r6, #0\n"
        "	adds r0, #0x1c\n"
        "	movs r1, #0xc5\n"
        "	bl AudioPlayer_StartSong\n"
        "	movs r2, #0xa1\n"
        "	lsls r2, r2, #5\n"
        "	adds r1, r6, r2\n"
        "	movs r0, #0\n"
        "	strh r0, [r1]\n"
        "	ldr r3, .L08058CA4 @ =0x00001456\n"
        "	adds r2, r6, r3\n"
        "	movs r3, #3\n"
        ".L08058C70:\n"
        "	ldrh r0, [r2]\n"
        "	ldrh r4, [r1]\n"
        "	adds r0, r0, r4\n"
        "	strh r0, [r1]\n"
        "	adds r2, #0x2c\n"
        "	subs r3, #1\n"
        "	cmp r3, #0\n"
        "	bge .L08058C70\n"
        "	movs r7, #0xa1\n"
        "	lsls r7, r7, #5\n"
        "	adds r0, r6, r7\n"
        "	movs r1, #0\n"
        "	ldrsh r0, [r0, r1]\n"
        "	cmp r0, #0\n"
        "	ble .L08058CB0\n"
        "	ldr r2, .L08058CA8 @ =0x00001429\n"
        "	adds r1, r6, r2\n"
        "	movs r0, #0\n"
        "	strb r0, [r1]\n"
        "	ldr r3, .L08058CAC @ =0x00001424\n"
        "	adds r1, r6, r3\n"
        "	movs r0, #7\n"
        "	strh r0, [r1]\n"
        "	b .L08058E30\n"
        "	.align 2, 0\n"
        ".L08058CA0: .4byte 0x0000140A\n"
        ".L08058CA4: .4byte 0x00001456\n"
        ".L08058CA8: .4byte 0x00001429\n"
        ".L08058CAC: .4byte 0x00001424\n"
        ".L08058CB0:\n"
        "	ldr r4, .L08058CC4 @ =0x00001429\n"
        "	adds r1, r6, r4\n"
        "	movs r0, #0\n"
        "	strb r0, [r1]\n"
        "	ldr r7, .L08058CC8 @ =0x00001424\n"
        "	adds r1, r6, r7\n"
        ".L08058CBC:\n"
        "	movs r0, #2\n"
        "	strh r0, [r1]\n"
        "	b .L08058E30\n"
        "	.align 2, 0\n"
        ".L08058CC4: .4byte 0x00001429\n"
        ".L08058CC8: .4byte 0x00001424\n"
        ".L08058CCC:\n"
        "	adds r0, r6, #0\n"
        "	bl UpdateHorseRaceDialogue\n"
        "	ldr r1, .L08058CF4 @ =0x00001429\n"
        "	adds r0, r6, r1\n"
        "	ldrb r0, [r0]\n"
        "	cmp r0, #2\n"
        "	beq .L08058CDE\n"
        "	b .L08058E30\n"
        ".L08058CDE:\n"
        "	ldr r2, .L08058CF8 @ =0x0000142A\n"
        "	adds r0, r6, r2\n"
        "	ldrb r0, [r0]\n"
        "	cmp r0, #0\n"
        "	bne .L08058D00\n"
        "	ldr r3, .L08058CFC @ =0x00001424\n"
        "	adds r1, r6, r3\n"
        "	movs r0, #5\n"
        "	strh r0, [r1]\n"
        "	b .L08058E30\n"
        "	.align 2, 0\n"
        ".L08058CF4: .4byte 0x00001429\n"
        ".L08058CF8: .4byte 0x0000142A\n"
        ".L08058CFC: .4byte 0x00001424\n"
        ".L08058D00:\n"
        "	ldr r4, .L08058D08 @ =0x00001424\n"
        "	adds r1, r6, r4\n"
        "	b .L08058D44\n"
        "	.align 2, 0\n"
        ".L08058D08: .4byte 0x00001424\n"
        ".L08058D0C:\n"
        "	adds r0, r6, #0\n"
        "	bl UpdateHorseRaceDialogue\n"
        "	ldr r7, .L08058D34 @ =0x00001429\n"
        "	adds r0, r6, r7\n"
        "	ldrb r0, [r0]\n"
        "	cmp r0, #2\n"
        "	beq .L08058D1E\n"
        "	b .L08058E30\n"
        ".L08058D1E:\n"
        "	ldr r1, .L08058D38 @ =0x0000142A\n"
        "	adds r0, r6, r1\n"
        "	ldrb r0, [r0]\n"
        "	cmp r0, #0\n"
        "	bne .L08058D40\n"
        "	ldr r2, .L08058D3C @ =0x00001424\n"
        "	adds r1, r6, r2\n"
        "	movs r0, #0xa\n"
        "	strh r0, [r1]\n"
        "	b .L08058E30\n"
        "	.align 2, 0\n"
        ".L08058D34: .4byte 0x00001429\n"
        ".L08058D38: .4byte 0x0000142A\n"
        ".L08058D3C: .4byte 0x00001424\n"
        ".L08058D40:\n"
        "	ldr r3, .L08058D50 @ =0x00001424\n"
        "	adds r1, r6, r3\n"
        ".L08058D44:\n"
        "	movs r0, #1\n"
        "	strh r0, [r1]\n"
        "	adds r0, r6, #0\n"
        "	bl LoadHorseRaceHelpTextTiles\n"
        "	b .L08058E30\n"
        "	.align 2, 0\n"
        ".L08058D50: .4byte 0x00001424\n"
        ".L08058D54:\n"
        "	ldr r0, [sp, #4]\n"
        "	ldr r1, .L08058D80 @ =0x00000889\n"
        "	adds r0, #0xc\n"
        "	movs r2, #1\n"
        "	movs r3, #1\n"
        "	bl DisplayFade_StartOut\n"
        "	adds r0, r6, #0\n"
        "	bl HardwareContext_GetFrameTasks\n"
        "	ldr r2, [r0, #8]\n"
        "	ldr r1, [sp, #4]\n"
        "	ldr r2, [r2, #0x10]\n"
        "	bl _call_via_r2\n"
        "	ldr r4, .L08058D84 @ =0x00001424\n"
        "	adds r1, r6, r4\n"
        ".L08058D76:\n"
        "	ldrh r0, [r1]\n"
        "	adds r0, #1\n"
        "	strh r0, [r1]\n"
        "	b .L08058E30\n"
        "	.align 2, 0\n"
        ".L08058D80: .4byte 0x00000889\n"
        ".L08058D84: .4byte 0x00001424\n"
        ".L08058D88:\n"
        "	ldr r0, [sp, #4]\n"
        "	ldr r1, [r0]\n"
        "	rsbs r0, r1, #0\n"
        "	orrs r0, r1\n"
        "	cmp r0, #0\n"
        "	blt .L08058E30\n"
        "	ldr r0, [r6, #8]\n"
        "	ldr r7, .L08058DC8 @ =0x00001AA8\n"
        "	adds r0, r0, r7\n"
        "	movs r1, #0xa1\n"
        "	lsls r1, r1, #5\n"
        "	adds r5, r6, r1\n"
        "	movs r2, #0\n"
        "	ldrsh r1, [r5, r2]\n"
        "	movs r4, #0x32\n"
        "	muls r1, r4, r1\n"
        "	bl func_0809ACC0\n"
        "	ldr r3, .L08058DCC @ =0x00001410\n"
        "	adds r2, r6, r3\n"
        "	movs r7, #0\n"
        "	ldrsh r0, [r5, r7]\n"
        "	adds r1, r0, #0\n"
        "	muls r1, r4, r1\n"
        "	ldr r0, [r2]\n"
        "	subs r0, r0, r1\n"
        "	str r0, [r2]\n"
        "	ldr r0, .L08058DD0 @ =0x00001424\n"
        "	adds r1, r6, r0\n"
        "	movs r0, #0xd\n"
        "	strh r0, [r1]\n"
        "	b .L08058E30\n"
        "	.align 2, 0\n"
        ".L08058DC8: .4byte 0x00001AA8\n"
        ".L08058DCC: .4byte 0x00001410\n"
        ".L08058DD0: .4byte 0x00001424\n"
        ".L08058DD4:\n"
        "	ldr r0, [sp, #4]\n"
        "	ldr r1, [r0]\n"
        "	rsbs r0, r1, #0\n"
        "	orrs r0, r1\n"
        "	lsrs r3, r0, #0x1f\n"
        "	cmp r3, #0\n"
        "	bne .L08058E30\n"
        "	ldr r0, [r6, #8]\n"
        "	ldr r1, .L08058E2C @ =0x00002C4A\n"
        "	adds r0, r0, r1\n"
        "	ldrb r1, [r0]\n"
        "	movs r2, #0x40\n"
        "	orrs r1, r2\n"
        "	strb r1, [r0]\n"
        "	str r3, [sp, #8]\n"
        "	mov r2, sl\n"
        "	str r2, [sp, #0xc]\n"
        "	str r3, [sp, #0x10]\n"
        "	str r3, [r2]\n"
        "	ldr r4, [sp, #0x1c]\n"
        "	str r3, [r4]\n"
        "	ldr r1, [sp, #8]\n"
        "	cmp r1, #0\n"
        "	beq .L08058E10\n"
        "	ldr r0, [r1]\n"
        "	ldr r2, [r0, #8]\n"
        "	adds r0, r1, #0\n"
        "	movs r1, #3\n"
        "	bl _call_via_r2\n"
        ".L08058E10:\n"
        "	ldr r1, [sp, #4]\n"
        "	cmp r1, #0\n"
        "	bne .L08058E1A\n"
        "	bl .L08059764\n"
        ".L08058E1A:\n"
        "	ldr r0, [r1, #8]\n"
        "	ldr r2, [r0, #0xc]\n"
        "	adds r0, r1, #0\n"
        "	movs r1, #3\n"
        "	bl _call_via_r2\n"
        "	bl .L08059764\n"
        "	.align 2, 0\n"
        ".L08058E2C: .4byte 0x00002C4A\n"
        ".L08058E30:\n"
        "	adds r0, r6, #0\n"
        "	movs r1, #0\n"
        "	bl UpdateRaceDisplayGlyphs\n"
        "	adds r0, r6, #0\n"
        "	bl DrawHorseRaceBettingScreenObjects\n"
        "	ldr r7, .L08058FB4 @ =0x00001424\n"
        "	adds r0, r6, r7\n"
        "	movs r1, #0\n"
        "	ldrsh r0, [r0, r1]\n"
        "	cmp r0, #0xd\n"
        "	beq .L08058E4C\n"
        "	b .L080589FC\n"
        ".L08058E4C:\n"
        "	adds r0, r6, #0\n"
        "	bl HardwareContext_ForceBlank\n"
        "	movs r2, #0xc1\n"
        "	lsls r2, r2, #3\n"
        "	adds r4, r6, r2\n"
        "	ldr r1, [r4, #4]\n"
        "	adds r0, r4, #0\n"
        "	bl ResourceHandle_Release\n"
        "	movs r5, #0\n"
        "	str r5, [r4, #4]\n"
        "	movs r3, #0xc3\n"
        "	lsls r3, r3, #3\n"
        "	adds r4, r6, r3\n"
        "	ldr r1, [r4, #4]\n"
        "	adds r0, r4, #0\n"
        "	bl ResourceHandle_Release\n"
        "	str r5, [r4, #4]\n"
        "	movs r7, #0xc4\n"
        "	lsls r7, r7, #3\n"
        "	adds r4, r6, r7\n"
        "	ldr r1, [r4, #4]\n"
        "	adds r0, r4, #0\n"
        "	bl ResourceHandle_Release\n"
        "	str r5, [r4, #4]\n"
        "	movs r0, #0xc9\n"
        "	lsls r0, r0, #3\n"
        "	adds r4, r6, r0\n"
        "	ldr r1, [r4, #4]\n"
        "	adds r0, r4, #0\n"
        "	bl ResourceHandle_Release\n"
        "	str r5, [r4, #4]\n"
        "	movs r1, #0xb9\n"
        "	lsls r1, r1, #3\n"
        "	adds r4, r6, r1\n"
        "	ldr r1, [r4, #4]\n"
        "	adds r0, r4, #0\n"
        "	bl ResourceHandle_Release\n"
        "	adds r0, r4, #0\n"
        "	bl ResourceHandle_Allocate\n"
        "	str r0, [r4, #4]\n"
        "	movs r2, #0xbb\n"
        "	lsls r2, r2, #3\n"
        "	adds r4, r6, r2\n"
        "	ldr r1, [r4, #4]\n"
        "	adds r0, r4, #0\n"
        "	bl ResourceHandle_Release\n"
        "	adds r0, r4, #0\n"
        "	bl ResourceHandle_Allocate\n"
        "	str r0, [r4, #4]\n"
        "	movs r3, #0xbd\n"
        "	lsls r3, r3, #3\n"
        "	adds r4, r6, r3\n"
        "	ldr r1, [r4, #4]\n"
        "	adds r0, r4, #0\n"
        "	bl ResourceHandle_Release\n"
        "	adds r0, r4, #0\n"
        "	bl ResourceHandle_Allocate\n"
        "	str r0, [r4, #4]\n"
        "	subs r7, #0x28\n"
        "	adds r4, r6, r7\n"
        "	ldr r1, [r4, #4]\n"
        "	adds r0, r4, #0\n"
        "	bl ResourceHandle_Release\n"
        "	adds r0, r4, #0\n"
        "	bl ResourceHandle_Allocate\n"
        "	str r0, [r4, #4]\n"
        "	movs r0, #0xc7\n"
        "	lsls r0, r0, #3\n"
        "	adds r4, r6, r0\n"
        "	ldr r1, [r4, #4]\n"
        "	adds r0, r4, #0\n"
        "	bl ResourceHandle_Release\n"
        "	adds r0, r4, #0\n"
        "	bl ResourceHandle_Allocate\n"
        "	str r0, [r4, #4]\n"
        "	adds r0, r6, #0\n"
        "	bl LoadHorseRaceCourseGraphics\n"
        "	adds r0, r6, #0\n"
        "	bl UpdateHorseRaceCourseScroll\n"
        "	adds r0, r6, #0\n"
        "	bl LoadHorseRaceObjectGraphics\n"
        "	adds r0, r6, #0\n"
        "	adds r0, #0x18\n"
        "	movs r1, #0x21\n"
        "	bl AudioPlayer_StartSong\n"
        "	ldr r0, [sp, #4]\n"
        "	ldr r1, .L08058FB8 @ =0x00000889\n"
        "	adds r0, #0xc\n"
        "	movs r2, #1\n"
        "	movs r3, #1\n"
        "	bl DisplayFade_StartIn\n"
        "	adds r0, r6, #0\n"
        "	bl HardwareContext_GetFrameTasks\n"
        "	ldr r2, [r0, #8]\n"
        "	ldr r1, [sp, #4]\n"
        "	ldr r2, [r2, #0x10]\n"
        "	bl _call_via_r2\n"
        "	ldr r1, .L08058FB4 @ =0x00001424\n"
        "	adds r0, r6, r1\n"
        "	movs r2, #0\n"
        "	ldrsh r0, [r0, r2]\n"
        "	mov r3, sp\n"
        "	adds r3, #0x14\n"
        "	str r3, [sp, #0x20]\n"
        "	cmp r0, #0x1d\n"
        "	bne .L08058F4E\n"
        "	b .L08059352\n"
        ".L08058F4E:\n"
        "	adds r0, r6, #0\n"
        "	bl HardwareContext_CommitFrame\n"
        "	adds r0, r6, #0\n"
        "	bl HardwareContext_UpdateKeys\n"
        "	movs r4, #0\n"
        "	adds r0, r6, #0\n"
        "	bl HardwareContext_GetPressedKeys\n"
        "	movs r1, #8\n"
        "	ands r0, r1\n"
        "	cmp r0, #0\n"
        "	beq .L08058F7C\n"
        "	ldr r4, .L08058FBC @ =0x00001427\n"
        "	adds r0, r6, r4\n"
        "	ldrb r1, [r0]\n"
        "	movs r0, #2\n"
        "	ands r0, r1\n"
        "	lsls r0, r0, #0x18\n"
        "	lsrs r0, r0, #0x18\n"
        "	rsbs r0, r0, #0\n"
        "	lsrs r4, r0, #0x1f\n"
        ".L08058F7C:\n"
        "	cmp r4, #0\n"
        "	beq .L08058F9E\n"
        "	ldr r7, .L08058FBC @ =0x00001427\n"
        "	adds r2, r6, r7\n"
        "	ldrb r1, [r2]\n"
        "	movs r0, #1\n"
        "	eors r1, r0\n"
        "	strb r1, [r2]\n"
        "	movs r0, #1\n"
        "	ands r1, r0\n"
        "	cmp r1, #0\n"
        "	beq .L08058FC0\n"
        "	adds r0, r6, #0\n"
        "	adds r0, #0x1c\n"
        "	movs r1, #0xb8\n"
        "	bl AudioPlayer_StartSong\n"
        ".L08058F9E:\n"
        "	ldr r1, .L08058FBC @ =0x00001427\n"
        "	adds r0, r6, r1\n"
        "	ldrb r1, [r0]\n"
        "	movs r0, #1\n"
        "	ands r0, r1\n"
        "	cmp r0, #0\n"
        "	beq .L08058FC0\n"
        "	adds r0, r6, #0\n"
        "	bl DrawHorseRaceSceneObjects\n"
        "	b .L08059344\n"
        "	.align 2, 0\n"
        ".L08058FB4: .4byte 0x00001424\n"
        ".L08058FB8: .4byte 0x00000889\n"
        ".L08058FBC: .4byte 0x00001427\n"
        ".L08058FC0:\n"
        "	ldr r2, .L08058FDC @ =0x00001424\n"
        "	adds r0, r6, r2\n"
        "	ldrh r0, [r0]\n"
        "	subs r0, #0xd\n"
        "	lsls r0, r0, #0x10\n"
        "	asrs r0, r0, #0x10\n"
        "	cmp r0, #0xf\n"
        "	bls .L08058FD2\n"
        "	b .L0805933E\n"
        ".L08058FD2:\n"
        "	lsls r0, r0, #2\n"
        "	ldr r1, .L08058FE0 @ =.L08058FE4\n"
        "	adds r0, r0, r1\n"
        "	ldr r0, [r0]\n"
        "	mov pc, r0\n"
        "	.align 2, 0\n"
        ".L08058FDC: .4byte 0x00001424\n"
        ".L08058FE0: .4byte .L08058FE4\n"
        ".L08058FE4: @ jump table\n"
        "	.4byte .L08059024 @ case 0\n"
        "	.4byte .L08059074 @ case 1\n"
        "	.4byte .L08059074 @ case 2\n"
        "	.4byte .L08059074 @ case 3\n"
        "	.4byte .L08059074 @ case 4\n"
        "	.4byte .L08059074 @ case 5\n"
        "	.4byte .L08059074 @ case 6\n"
        "	.4byte .L08059074 @ case 7\n"
        "	.4byte .L08059074 @ case 8\n"
        "	.4byte .L080590A0 @ case 9\n"
        "	.4byte .L08059134 @ case 10\n"
        "	.4byte .L080591C4 @ case 11\n"
        "	.4byte .L080591F0 @ case 12\n"
        "	.4byte .L0805926C @ case 13\n"
        "	.4byte .L080592FC @ case 14\n"
        "	.4byte .L08059328 @ case 15\n"
        ".L08059024:\n"
        "	ldr r0, [sp, #4]\n"
        "	ldr r1, [r0]\n"
        "	rsbs r0, r1, #0\n"
        "	orrs r0, r1\n"
        "	lsrs r1, r0, #0x1f\n"
        "	cmp r1, #0\n"
        "	beq .L08059034\n"
        "	b .L0805933E\n"
        ".L08059034:\n"
        "	ldr r3, .L08059054 @ =0x00001429\n"
        "	adds r0, r6, r3\n"
        "	strb r1, [r0]\n"
        "	ldr r4, .L08059058 @ =0x0000140E\n"
        "	adds r0, r6, r4\n"
        "	ldrb r0, [r0]\n"
        "	cmp r0, #0\n"
        "	bne .L08059060\n"
        "	ldr r0, [r6, #0x10]\n"
        "	bl ClearMessageWindowPortrait\n"
        "	ldr r7, .L0805905C @ =0x00001424\n"
        "	adds r1, r6, r7\n"
        "	movs r0, #0x16\n"
        "	b .L0805933C\n"
        "	.align 2, 0\n"
        ".L08059054: .4byte 0x00001429\n"
        ".L08059058: .4byte 0x0000140E\n"
        ".L0805905C: .4byte 0x00001424\n"
        ".L08059060:\n"
        "	ldr r0, [r6, #0x10]\n"
        "	movs r1, #0x75\n"
        "	bl SetMessageWindowPortrait\n"
        "	ldr r0, .L08059070 @ =0x00001424\n"
        "	adds r1, r6, r0\n"
        "	b .L08059338\n"
        "	.align 2, 0\n"
        ".L08059070: .4byte 0x00001424\n"
        ".L08059074:\n"
        "	adds r0, r6, #0\n"
        "	bl UpdateHorseRaceDialogue\n"
        "	ldr r2, .L08059098 @ =0x00001429\n"
        "	adds r1, r6, r2\n"
        "	ldrb r0, [r1]\n"
        "	cmp r0, #2\n"
        "	beq .L08059086\n"
        "	b .L0805933E\n"
        ".L08059086:\n"
        "	movs r0, #0\n"
        "	strb r0, [r1]\n"
        "	ldr r0, [r6, #0x10]\n"
        "	bl ClearMessageWindowPortrait\n"
        "	ldr r3, .L0805909C @ =0x00001424\n"
        "	adds r1, r6, r3\n"
        "	b .L08059338\n"
        "	.align 2, 0\n"
        ".L08059098: .4byte 0x00001429\n"
        ".L0805909C: .4byte 0x00001424\n"
        ".L080590A0:\n"
        "	ldr r4, .L08059114 @ =0x000014E4\n"
        "	adds r1, r6, r4\n"
        "	ldr r7, .L08059118 @ =0x0000144C\n"
        "	adds r0, r6, r7\n"
        "	ldrh r0, [r0]\n"
        "	str r0, [r1]\n"
        "	ldr r0, .L0805911C @ =0x000014E8\n"
        "	adds r1, r6, r0\n"
        "	ldr r2, .L08059120 @ =0x00001478\n"
        "	adds r0, r6, r2\n"
        "	ldrh r0, [r0]\n"
        "	str r0, [r1]\n"
        "	ldr r3, .L08059124 @ =0x000014EC\n"
        "	adds r1, r6, r3\n"
        "	subs r4, #0x40\n"
        "	adds r0, r6, r4\n"
        "	ldrh r0, [r0]\n"
        "	str r0, [r1]\n"
        "	adds r7, #0xa4\n"
        "	adds r1, r6, r7\n"
        "	adds r2, #0x58\n"
        "	adds r0, r6, r2\n"
        "	ldrh r0, [r0]\n"
        "	str r0, [r1]\n"
        "	subs r3, #0x10\n"
        "	adds r0, r6, r3\n"
        "	ldr r0, [r0]\n"
        "	bl GetName__C6Animal\n"
        "	adds r4, #0x54\n"
        "	adds r1, r6, r4\n"
        "	str r0, [r1]\n"
        "	adds r0, r6, #0\n"
        "	bl UpdateHorseRaceDialogue\n"
        "	subs r7, #0xc7\n"
        "	adds r0, r6, r7\n"
        "	ldrb r0, [r0]\n"
        "	cmp r0, #2\n"
        "	beq .L080590F2\n"
        "	b .L0805933E\n"
        ".L080590F2:\n"
        "	ldr r0, .L08059128 @ =0x00001424\n"
        "	adds r1, r6, r0\n"
        "	ldrh r0, [r1]\n"
        "	adds r0, #1\n"
        "	strh r0, [r1]\n"
        "	ldr r2, .L0805912C @ =0x00001406\n"
        "	adds r1, r6, r2\n"
        "	movs r0, #0x78\n"
        "	strh r0, [r1]\n"
        "	ldr r3, .L08059130 @ =0x00001427\n"
        "	adds r2, r6, r3\n"
        "	ldrb r1, [r2]\n"
        "	movs r0, #2\n"
        "	orrs r0, r1\n"
        "	strb r0, [r2]\n"
        "	b .L0805933E\n"
        "	.align 2, 0\n"
        ".L08059114: .4byte 0x000014E4\n"
        ".L08059118: .4byte 0x0000144C\n"
        ".L0805911C: .4byte 0x000014E8\n"
        ".L08059120: .4byte 0x00001478\n"
        ".L08059124: .4byte 0x000014EC\n"
        ".L08059128: .4byte 0x00001424\n"
        ".L0805912C: .4byte 0x00001406\n"
        ".L08059130: .4byte 0x00001427\n"
        ".L08059134:\n"
        "	ldr r4, .L080591A4 @ =0x00001406\n"
        "	adds r1, r6, r4\n"
        "	ldrh r0, [r1]\n"
        "	subs r0, #1\n"
        "	movs r4, #0\n"
        "	strh r0, [r1]\n"
        "	lsls r0, r0, #0x10\n"
        "	cmp r0, #0\n"
        "	ble .L08059148\n"
        "	b .L0805933E\n"
        ".L08059148:\n"
        "	movs r7, #0x82\n"
        "	lsls r7, r7, #2\n"
        "	adds r0, r6, r7\n"
        "	ldr r1, .L080591A8 @ =0x00000766\n"
        "	bl func_0805E860\n"
        "	movs r1, #0x90\n"
        "	lsls r1, r1, #2\n"
        "	adds r0, r6, r1\n"
        "	ldr r1, .L080591AC @ =0x00000742\n"
        "	bl func_0805E860\n"
        "	movs r2, #0x9e\n"
        "	lsls r2, r2, #2\n"
        "	adds r0, r6, r2\n"
        "	ldr r1, .L080591B0 @ =0x0000074E\n"
        "	bl func_0805E860\n"
        "	movs r3, #0xac\n"
        "	lsls r3, r3, #2\n"
        "	adds r0, r6, r3\n"
        "	ldr r1, .L080591B4 @ =0x0000075A\n"
        "	bl func_0805E860\n"
        "	adds r7, #0xe0\n"
        "	adds r0, r6, r7\n"
        "	ldr r1, .L080591B8 @ =0x00000772\n"
        "	bl func_0805E860\n"
        "	ldr r1, .L080591BC @ =0x000013FC\n"
        "	adds r0, r6, r1\n"
        "	strh r4, [r0]\n"
        "	adds r0, r6, #0\n"
        "	adds r0, #0x1c\n"
        "	movs r2, #3\n"
        "	ldr r3, .L080591C0 @ =0x00001404\n"
        "	adds r1, r6, r3\n"
        ".L08059192:\n"
        "	strh r2, [r1]\n"
        "	subs r1, #2\n"
        "	subs r2, #1\n"
        "	cmp r2, #0\n"
        "	bge .L08059192\n"
        "	movs r1, #0xb9\n"
        "	bl AudioPlayer_StartSong\n"
        "	b .L08059334\n"
        "	.align 2, 0\n"
        ".L080591A4: .4byte 0x00001406\n"
        ".L080591A8: .4byte 0x00000766\n"
        ".L080591AC: .4byte 0x00000742\n"
        ".L080591B0: .4byte 0x0000074E\n"
        ".L080591B4: .4byte 0x0000075A\n"
        ".L080591B8: .4byte 0x00000772\n"
        ".L080591BC: .4byte 0x000013FC\n"
        ".L080591C0: .4byte 0x00001404\n"
        ".L080591C4:\n"
        "	adds r0, r6, #0\n"
        "	bl UpdateHorseRaceProgress\n"
        "	cmp r0, #3\n"
        "	ble .L080591E0\n"
        "	ldr r7, .L080591E8 @ =0x00001406\n"
        "	adds r1, r6, r7\n"
        "	movs r0, #0x78\n"
        "	strh r0, [r1]\n"
        "	ldr r0, .L080591EC @ =0x00001424\n"
        "	adds r1, r6, r0\n"
        "	ldrh r0, [r1]\n"
        "	adds r0, #1\n"
        "	strh r0, [r1]\n"
        ".L080591E0:\n"
        "	adds r0, r6, #0\n"
        "	bl UpdateHorseRaceCourseScroll\n"
        "	b .L0805933E\n"
        "	.align 2, 0\n"
        ".L080591E8: .4byte 0x00001406\n"
        ".L080591EC: .4byte 0x00001424\n"
        ".L080591F0:\n"
        "	ldr r2, .L0805924C @ =0x00001406\n"
        "	adds r1, r6, r2\n"
        "	ldrh r0, [r1]\n"
        "	subs r0, #1\n"
        "	strh r0, [r1]\n"
        "	lsls r0, r0, #0x10\n"
        "	cmp r0, #0\n"
        "	ble .L08059202\n"
        "	b .L0805933E\n"
        ".L08059202:\n"
        "	ldr r3, .L08059250 @ =0x0000140E\n"
        "	adds r0, r6, r3\n"
        "	ldrb r0, [r0]\n"
        "	cmp r0, #1\n"
        "	bne .L08059230\n"
        "	ldr r4, .L08059254 @ =0x000013FE\n"
        "	adds r0, r6, r4\n"
        "	movs r7, #0\n"
        "	ldrsh r0, [r0, r7]\n"
        "	cmp r0, #2\n"
        "	bne .L08059230\n"
        "	ldr r2, [r6, #8]\n"
        "	ldr r0, .L08059258 @ =0x00002C4A\n"
        "	adds r2, r2, r0\n"
        "	ldrb r0, [r2]\n"
        "	movs r1, #0x80\n"
        "	orrs r0, r1\n"
        "	strb r0, [r2]\n"
        "	ldr r1, .L0805925C @ =0x000014DC\n"
        "	adds r0, r6, r1\n"
        "	ldr r0, [r0]\n"
        "	bl SetFestivalWinner__6Animal\n"
        ".L08059230:\n"
        "	ldr r3, .L08059260 @ =0x00001427\n"
        "	adds r2, r6, r3\n"
        "	ldrb r1, [r2]\n"
        "	movs r0, #0xfd\n"
        "	ands r0, r1\n"
        "	movs r1, #0\n"
        "	strb r0, [r2]\n"
        "	ldr r4, .L08059264 @ =0x00001429\n"
        "	adds r0, r6, r4\n"
        "	strb r1, [r0]\n"
        "	ldr r7, .L08059268 @ =0x00001424\n"
        "	adds r1, r6, r7\n"
        "	b .L08059338\n"
        "	.align 2, 0\n"
        ".L0805924C: .4byte 0x00001406\n"
        ".L08059250: .4byte 0x0000140E\n"
        ".L08059254: .4byte 0x000013FE\n"
        ".L08059258: .4byte 0x00002C4A\n"
        ".L0805925C: .4byte 0x000014DC\n"
        ".L08059260: .4byte 0x00001427\n"
        ".L08059264: .4byte 0x00001429\n"
        ".L08059268: .4byte 0x00001424\n"
        ".L0805926C:\n"
        "	ldr r0, .L080592E0 @ =0x000014E4\n"
        "	adds r3, r6, r0\n"
        "	ldr r1, .L080592E4 @ =0x000013FE\n"
        "	adds r0, r6, r1\n"
        "	movs r2, #0\n"
        "	ldrsh r0, [r0, r2]\n"
        "	movs r2, #0x2c\n"
        "	muls r0, r2, r0\n"
        "	adds r0, r6, r0\n"
        "	adds r1, #0x4e\n"
        "	adds r0, r0, r1\n"
        "	ldrh r0, [r0]\n"
        "	str r0, [r3]\n"
        "	ldr r4, .L080592E8 @ =0x000014E8\n"
        "	adds r3, r6, r4\n"
        "	movs r7, #0xa0\n"
        "	lsls r7, r7, #5\n"
        "	adds r0, r6, r7\n"
        "	movs r4, #0\n"
        "	ldrsh r0, [r0, r4]\n"
        "	muls r0, r2, r0\n"
        "	adds r0, r6, r0\n"
        "	adds r0, r0, r1\n"
        "	ldrh r0, [r0]\n"
        "	str r0, [r3]\n"
        "	adds r7, #0xec\n"
        "	adds r3, r6, r7\n"
        "	ldr r4, .L080592EC @ =0x00001402\n"
        "	adds r0, r6, r4\n"
        "	movs r7, #0\n"
        "	ldrsh r0, [r0, r7]\n"
        "	muls r0, r2, r0\n"
        "	adds r0, r6, r0\n"
        "	adds r0, r0, r1\n"
        "	ldrh r0, [r0]\n"
        "	str r0, [r3]\n"
        "	ldr r0, .L080592F0 @ =0x000014F0\n"
        "	adds r3, r6, r0\n"
        "	adds r4, #2\n"
        "	adds r0, r6, r4\n"
        "	movs r7, #0\n"
        "	ldrsh r0, [r0, r7]\n"
        "	muls r0, r2, r0\n"
        "	adds r0, r6, r0\n"
        "	adds r0, r0, r1\n"
        "	ldrh r0, [r0]\n"
        "	str r0, [r3]\n"
        "	adds r0, r6, #0\n"
        "	bl UpdateHorseRaceDialogue\n"
        "	ldr r1, .L080592F4 @ =0x00001429\n"
        "	adds r0, r6, r1\n"
        "	ldrb r0, [r0]\n"
        "	cmp r0, #2\n"
        "	bne .L0805933E\n"
        "	ldr r2, .L080592F8 @ =0x00001424\n"
        "	adds r1, r6, r2\n"
        "	b .L08059338\n"
        "	.align 2, 0\n"
        ".L080592E0: .4byte 0x000014E4\n"
        ".L080592E4: .4byte 0x000013FE\n"
        ".L080592E8: .4byte 0x000014E8\n"
        ".L080592EC: .4byte 0x00001402\n"
        ".L080592F0: .4byte 0x000014F0\n"
        ".L080592F4: .4byte 0x00001429\n"
        ".L080592F8: .4byte 0x00001424\n"
        ".L080592FC:\n"
        "	ldr r0, [sp, #4]\n"
        "	ldr r1, .L08059320 @ =0x00000889\n"
        "	adds r0, #0xc\n"
        "	movs r2, #1\n"
        "	movs r3, #1\n"
        "	bl DisplayFade_StartOut\n"
        "	adds r0, r6, #0\n"
        "	bl HardwareContext_GetFrameTasks\n"
        "	ldr r2, [r0, #8]\n"
        "	ldr r1, [sp, #4]\n"
        "	ldr r2, [r2, #0x10]\n"
        "	bl _call_via_r2\n"
        "	ldr r3, .L08059324 @ =0x00001424\n"
        "	adds r1, r6, r3\n"
        "	b .L08059338\n"
        "	.align 2, 0\n"
        ".L08059320: .4byte 0x00000889\n"
        ".L08059324: .4byte 0x00001424\n"
        ".L08059328:\n"
        "	ldr r0, [sp, #4]\n"
        "	ldr r1, [r0]\n"
        "	rsbs r0, r1, #0\n"
        "	orrs r0, r1\n"
        "	cmp r0, #0\n"
        "	blt .L0805933E\n"
        ".L08059334:\n"
        "	ldr r4, .L0805943C @ =0x00001424\n"
        "	adds r1, r6, r4\n"
        ".L08059338:\n"
        "	ldrh r0, [r1]\n"
        "	adds r0, #1\n"
        ".L0805933C:\n"
        "	strh r0, [r1]\n"
        ".L0805933E:\n"
        "	adds r0, r6, #0\n"
        "	bl DrawHorseRaceSceneObjects\n"
        ".L08059344:\n"
        "	ldr r7, .L0805943C @ =0x00001424\n"
        "	adds r0, r6, r7\n"
        "	movs r1, #0\n"
        "	ldrsh r0, [r0, r1]\n"
        "	cmp r0, #0x1d\n"
        "	beq .L08059352\n"
        "	b .L08058F4E\n"
        ".L08059352:\n"
        "	adds r0, r6, #0\n"
        "	bl HardwareContext_ForceBlank\n"
        "	movs r2, #0\n"
        "	mov sb, r2\n"
        "	movs r3, #0xcd\n"
        "	lsls r3, r3, #3\n"
        "	adds r7, r6, r3\n"
        "	ldr r0, .L08059440 @ =0x00000664\n"
        "	adds r4, r6, r0\n"
        "	movs r1, #0xcc\n"
        "	lsls r1, r1, #3\n"
        "	adds r5, r6, r1\n"
        "	movs r2, #3\n"
        "	mov r8, r2\n"
        ".L08059370:\n"
        "	ldr r1, [r4]\n"
        "	adds r0, r5, #0\n"
        "	bl ResourceHandle_Release\n"
        "	mov r3, sb\n"
        "	str r3, [r4]\n"
        "	ldr r1, [r4, #8]\n"
        "	adds r0, r7, #0\n"
        "	bl ResourceHandle_Release\n"
        "	mov r0, sb\n"
        "	str r0, [r4, #8]\n"
        "	adds r7, #0x18\n"
        "	adds r4, #0x18\n"
        "	adds r5, #0x18\n"
        "	movs r1, #1\n"
        "	rsbs r1, r1, #0\n"
        "	add r8, r1\n"
        "	mov r2, r8\n"
        "	cmp r2, #0\n"
        "	bge .L08059370\n"
        "	movs r3, #0xc1\n"
        "	lsls r3, r3, #3\n"
        "	adds r4, r6, r3\n"
        "	ldr r1, [r4, #4]\n"
        "	adds r0, r4, #0\n"
        "	bl ResourceHandle_Release\n"
        "	adds r0, r4, #0\n"
        "	bl ResourceHandle_Allocate\n"
        "	str r0, [r4, #4]\n"
        "	movs r7, #0xc3\n"
        "	lsls r7, r7, #3\n"
        "	adds r4, r6, r7\n"
        "	ldr r1, [r4, #4]\n"
        "	adds r0, r4, #0\n"
        "	bl ResourceHandle_Release\n"
        "	adds r0, r4, #0\n"
        "	bl ResourceHandle_Allocate\n"
        "	str r0, [r4, #4]\n"
        "	movs r0, #0xc4\n"
        "	lsls r0, r0, #3\n"
        "	adds r4, r6, r0\n"
        "	ldr r1, [r4, #4]\n"
        "	adds r0, r4, #0\n"
        "	bl ResourceHandle_Release\n"
        "	adds r0, r4, #0\n"
        "	bl ResourceHandle_Allocate\n"
        "	str r0, [r4, #4]\n"
        "	ldr r2, .L08059444 @ =0x0000140A\n"
        "	adds r1, r6, r2\n"
        "	ldr r0, .L08059448 @ =0x0000FFFF\n"
        "	strh r0, [r1]\n"
        "	adds r0, r6, #0\n"
        "	bl LoadHorseRaceBettingScreenGraphics\n"
        "	adds r0, r6, #0\n"
        "	movs r1, #1\n"
        "	bl LoadHorseRaceBettingTableGraphics\n"
        "	ldr r3, .L0805944C @ =0x000013FE\n"
        "	adds r0, r6, r3\n"
        "	movs r4, #0\n"
        "	ldrsh r1, [r0, r4]\n"
        "	movs r0, #0x2c\n"
        "	muls r0, r1, r0\n"
        "	adds r0, r6, r0\n"
        "	ldr r7, .L08059450 @ =0x00001456\n"
        "	adds r1, r0, r7\n"
        "	ldr r2, .L08059454 @ =0x00001454\n"
        "	adds r0, r0, r2\n"
        "	ldrh r1, [r1]\n"
        "	ldrh r0, [r0]\n"
        "	adds r3, r1, #0\n"
        "	muls r3, r0, r3\n"
        "	adds r1, r3, #0\n"
        "	ldr r4, .L08059458 @ =0x0000141E\n"
        "	adds r0, r6, r4\n"
        "	strh r1, [r0]\n"
        "	ldr r0, [sp, #4]\n"
        "	ldr r1, .L0805945C @ =0x00000889\n"
        "	adds r0, #0xc\n"
        "	movs r2, #1\n"
        "	movs r3, #1\n"
        "	bl DisplayFade_StartIn\n"
        "	adds r0, r6, #0\n"
        "	bl HardwareContext_GetFrameTasks\n"
        "	ldr r2, [r0, #8]\n"
        "	ldr r1, [sp, #4]\n"
        "	ldr r2, [r2, #0x10]\n"
        "	bl _call_via_r2\n"
        "	subs r7, #0x32\n"
        "	b .L08059722\n"
        "	.align 2, 0\n"
        ".L0805943C: .4byte 0x00001424\n"
        ".L08059440: .4byte 0x00000664\n"
        ".L08059444: .4byte 0x0000140A\n"
        ".L08059448: .4byte 0x0000FFFF\n"
        ".L0805944C: .4byte 0x000013FE\n"
        ".L08059450: .4byte 0x00001456\n"
        ".L08059454: .4byte 0x00001454\n"
        ".L08059458: .4byte 0x0000141E\n"
        ".L0805945C: .4byte 0x00000889\n"
        ".L08059460:\n"
        "	adds r0, r6, #0\n"
        "	bl HardwareContext_CommitFrame\n"
        "	adds r0, r6, #0\n"
        "	bl HardwareContext_UpdateKeys\n"
        "	ldr r2, .L08059488 @ =0x00001424\n"
        "	adds r0, r6, r2\n"
        "	ldrh r0, [r0]\n"
        "	subs r0, #0x1d\n"
        "	lsls r0, r0, #0x10\n"
        "	asrs r0, r0, #0x10\n"
        "	cmp r0, #7\n"
        "	bls .L0805947E\n"
        "	b .L08059712\n"
        ".L0805947E:\n"
        "	lsls r0, r0, #2\n"
        "	ldr r1, .L0805948C @ =.L08059490\n"
        "	adds r0, r0, r1\n"
        "	ldr r0, [r0]\n"
        "	mov pc, r0\n"
        "	.align 2, 0\n"
        ".L08059488: .4byte 0x00001424\n"
        ".L0805948C: .4byte .L08059490\n"
        ".L08059490: @ jump table\n"
        "	.4byte .L080594B0 @ case 0\n"
        "	.4byte .L080594DC @ case 1\n"
        "	.4byte .L08059534 @ case 2\n"
        "	.4byte .L0805965C @ case 3\n"
        "	.4byte .L08059690 @ case 4\n"
        "	.4byte .L080596BC @ case 5\n"
        "	.4byte .L080596F0 @ case 6\n"
        "	.4byte .L08059712 @ case 7\n"
        ".L080594B0:\n"
        "	ldr r0, [sp, #4]\n"
        "	ldr r1, [r0]\n"
        "	rsbs r0, r1, #0\n"
        "	orrs r0, r1\n"
        "	lsrs r4, r0, #0x1f\n"
        "	cmp r4, #0\n"
        "	beq .L080594C0\n"
        "	b .L08059712\n"
        ".L080594C0:\n"
        "	ldr r0, [r6, #0x10]\n"
        "	bl ClearMessageWindowPortrait\n"
        "	ldr r3, .L080594D4 @ =0x00001429\n"
        "	adds r0, r6, r3\n"
        "	strb r4, [r0]\n"
        "	ldr r4, .L080594D8 @ =0x00001424\n"
        "	adds r1, r6, r4\n"
        "	b .L080596DE\n"
        "	.align 2, 0\n"
        ".L080594D4: .4byte 0x00001429\n"
        ".L080594D8: .4byte 0x00001424\n"
        ".L080594DC:\n"
        "	ldr r7, .L08059520 @ =0x000014F4\n"
        "	adds r1, r6, r7\n"
        "	ldr r2, .L08059524 @ =0x0000141C\n"
        "	adds r0, r6, r2\n"
        "	movs r3, #0\n"
        "	ldrsh r0, [r0, r3]\n"
        "	adds r0, #1\n"
        "	str r0, [r1]\n"
        "	adds r0, r6, #0\n"
        "	bl UpdateHorseRaceDialogue\n"
        "	ldr r4, .L08059528 @ =0x00001429\n"
        "	adds r0, r6, r4\n"
        "	ldrb r0, [r0]\n"
        "	cmp r0, #2\n"
        "	beq .L080594FE\n"
        "	b .L08059712\n"
        ".L080594FE:\n"
        "	subs r7, #0xd2\n"
        "	adds r1, r6, r7\n"
        "	movs r2, #0\n"
        "	movs r0, #8\n"
        "	strh r0, [r1]\n"
        "	movs r1, #0xa1\n"
        "	lsls r1, r1, #5\n"
        "	adds r0, r6, r1\n"
        "	strh r2, [r0]\n"
        "	ldr r2, .L0805952C @ =0x00001406\n"
        "	adds r1, r6, r2\n"
        "	movs r0, #0x3c\n"
        "	strh r0, [r1]\n"
        "	ldr r3, .L08059530 @ =0x00001424\n"
        "	adds r1, r6, r3\n"
        "	b .L080596DE\n"
        "	.align 2, 0\n"
        ".L08059520: .4byte 0x000014F4\n"
        ".L08059524: .4byte 0x0000141C\n"
        ".L08059528: .4byte 0x00001429\n"
        ".L0805952C: .4byte 0x00001406\n"
        ".L08059530: .4byte 0x00001424\n"
        ".L08059534:\n"
        "	adds r0, r6, #0\n"
        "	bl HardwareContext_GetPressedKeys\n"
        "	movs r1, #1\n"
        "	ands r0, r1\n"
        "	cmp r0, #0\n"
        "	beq .L0805957C\n"
        "	ldr r4, .L08059590 @ =0x00001422\n"
        "	adds r0, r6, r4\n"
        "	movs r1, #0\n"
        "	strh r1, [r0]\n"
        "	ldr r7, .L08059594 @ =0x00001406\n"
        "	adds r0, r6, r7\n"
        "	movs r1, #0\n"
        "	ldrsh r4, [r0, r1]\n"
        "	cmp r4, #0\n"
        "	bne .L0805957C\n"
        "	ldr r3, .L08059598 @ =0x00001418\n"
        "	adds r2, r6, r3\n"
        "	adds r7, #0x18\n"
        "	adds r3, r6, r7\n"
        "	movs r0, #0\n"
        "	ldrsh r1, [r3, r0]\n"
        "	ldr r0, [r2]\n"
        "	adds r0, r0, r1\n"
        "	str r0, [r2]\n"
        "	ldr r1, .L0805959C @ =0x0001869F\n"
        "	cmp r0, r1\n"
        "	ble .L08059570\n"
        "	str r1, [r2]\n"
        ".L08059570:\n"
        "	strh r4, [r3]\n"
        "	adds r0, r6, #0\n"
        "	adds r0, #0x1c\n"
        "	movs r1, #0xba\n"
        "	bl AudioPlayer_StartSong\n"
        ".L0805957C:\n"
        "	ldr r1, .L08059594 @ =0x00001406\n"
        "	adds r5, r6, r1\n"
        "	ldrh r1, [r5]\n"
        "	movs r2, #0\n"
        "	ldrsh r0, [r5, r2]\n"
        "	cmp r0, #0\n"
        "	ble .L080595A0\n"
        "	subs r0, r1, #1\n"
        "	strh r0, [r5]\n"
        "	b .L08059712\n"
        "	.align 2, 0\n"
        ".L08059590: .4byte 0x00001422\n"
        ".L08059594: .4byte 0x00001406\n"
        ".L08059598: .4byte 0x00001418\n"
        ".L0805959C: .4byte 0x0001869F\n"
        ".L080595A0:\n"
        "	ldr r3, .L0805960C @ =0x0000141E\n"
        "	adds r4, r6, r3\n"
        "	movs r7, #0\n"
        "	ldrsh r0, [r4, r7]\n"
        "	cmp r0, #0\n"
        "	ble .L08059620\n"
        "	adds r0, r6, #0\n"
        "	adds r0, #0x1c\n"
        "	movs r1, #0xba\n"
        "	bl AudioPlayer_StartSong\n"
        "	ldrh r0, [r4]\n"
        "	subs r0, #1\n"
        "	strh r0, [r4]\n"
        "	ldr r0, .L08059610 @ =0x00001418\n"
        "	adds r1, r6, r0\n"
        "	ldr r0, [r1]\n"
        "	adds r0, #1\n"
        "	str r0, [r1]\n"
        "	ldr r2, .L08059614 @ =0x0001869F\n"
        "	cmp r0, r2\n"
        "	ble .L080595CE\n"
        "	str r2, [r1]\n"
        ".L080595CE:\n"
        "	movs r2, #0xa1\n"
        "	lsls r2, r2, #5\n"
        "	adds r1, r6, r2\n"
        "	ldrh r0, [r1]\n"
        "	adds r0, #1\n"
        "	strh r0, [r1]\n"
        "	movs r3, #0\n"
        "	ldrsh r0, [r1, r3]\n"
        "	movs r1, #5\n"
        "	bl __modsi3\n"
        "	lsls r0, r0, #0x10\n"
        "	cmp r0, #0\n"
        "	bne .L080595FC\n"
        "	ldr r4, .L08059618 @ =0x00001422\n"
        "	adds r1, r6, r4\n"
        "	ldrh r2, [r1]\n"
        "	movs r7, #0\n"
        "	ldrsh r0, [r1, r7]\n"
        "	cmp r0, #0\n"
        "	ble .L080595FC\n"
        "	subs r0, r2, #1\n"
        "	strh r0, [r1]\n"
        ".L080595FC:\n"
        "	ldr r1, .L08059618 @ =0x00001422\n"
        "	adds r0, r6, r1\n"
        "	ldrh r1, [r0]\n"
        "	ldr r2, .L0805961C @ =0x00001406\n"
        "	adds r0, r6, r2\n"
        "	strh r1, [r0]\n"
        "	b .L08059712\n"
        "	.align 2, 0\n"
        ".L0805960C: .4byte 0x0000141E\n"
        ".L08059610: .4byte 0x00001418\n"
        ".L08059614: .4byte 0x0001869F\n"
        ".L08059618: .4byte 0x00001422\n"
        ".L0805961C: .4byte 0x00001406\n"
        ".L08059620:\n"
        "	ldr r3, [r6, #8]\n"
        "	ldr r4, .L08059648 @ =0x00001418\n"
        "	adds r0, r6, r4\n"
        "	ldr r2, [r0]\n"
        "	ldr r7, .L0805964C @ =0x00002C48\n"
        "	adds r3, r3, r7\n"
        "	ldr r0, .L08059650 @ =0x0001FFFF\n"
        "	ands r2, r0\n"
        "	lsls r2, r2, #2\n"
        "	ldr r0, [r3]\n"
        "	ldr r1, .L08059654 @ =0xFFF80003\n"
        "	ands r0, r1\n"
        "	orrs r0, r2\n"
        "	str r0, [r3]\n"
        "	movs r0, #0x1e\n"
        "	strh r0, [r5]\n"
        "	ldr r0, .L08059658 @ =0x00001424\n"
        "	adds r1, r6, r0\n"
        "	b .L080596DE\n"
        "	.align 2, 0\n"
        ".L08059648: .4byte 0x00001418\n"
        ".L0805964C: .4byte 0x00002C48\n"
        ".L08059650: .4byte 0x0001FFFF\n"
        ".L08059654: .4byte 0xFFF80003\n"
        ".L08059658: .4byte 0x00001424\n"
        ".L0805965C:\n"
        "	ldr r2, .L08059684 @ =0x00001406\n"
        "	adds r1, r6, r2\n"
        "	ldrh r0, [r1]\n"
        "	subs r0, #1\n"
        "	movs r4, #0\n"
        "	strh r0, [r1]\n"
        "	lsls r0, r0, #0x10\n"
        "	cmp r0, #0\n"
        "	ble .L08059712\n"
        "	ldr r0, [r6, #0x10]\n"
        "	movs r1, #0x75\n"
        "	bl SetMessageWindowPortrait\n"
        "	ldr r3, .L08059688 @ =0x00001429\n"
        "	adds r0, r6, r3\n"
        "	strb r4, [r0]\n"
        "	ldr r4, .L0805968C @ =0x00001424\n"
        "	adds r1, r6, r4\n"
        "	b .L080596DE\n"
        "	.align 2, 0\n"
        ".L08059684: .4byte 0x00001406\n"
        ".L08059688: .4byte 0x00001429\n"
        ".L0805968C: .4byte 0x00001424\n"
        ".L08059690:\n"
        "	adds r0, r6, #0\n"
        "	bl UpdateHorseRaceDialogue\n"
        "	ldr r7, .L080596B4 @ =0x00001429\n"
        "	adds r0, r6, r7\n"
        "	ldrb r0, [r0]\n"
        "	cmp r0, #2\n"
        "	bne .L08059712\n"
        "	adds r0, r6, #0\n"
        "	bl HardwareContext_GetPressedKeys\n"
        "	movs r1, #1\n"
        "	ands r0, r1\n"
        "	cmp r0, #0\n"
        "	beq .L08059712\n"
        "	ldr r0, .L080596B8 @ =0x00001424\n"
        "	adds r1, r6, r0\n"
        "	b .L080596DE\n"
        "	.align 2, 0\n"
        ".L080596B4: .4byte 0x00001429\n"
        ".L080596B8: .4byte 0x00001424\n"
        ".L080596BC:\n"
        "	ldr r0, [sp, #4]\n"
        "	ldr r1, .L080596E8 @ =0x00000889\n"
        "	adds r0, #0xc\n"
        "	movs r2, #1\n"
        "	movs r3, #1\n"
        "	bl DisplayFade_StartOut\n"
        "	adds r0, r6, #0\n"
        "	bl HardwareContext_GetFrameTasks\n"
        "	ldr r2, [r0, #8]\n"
        "	ldr r1, [sp, #4]\n"
        "	ldr r2, [r2, #0x10]\n"
        "	bl _call_via_r2\n"
        "	ldr r2, .L080596EC @ =0x00001424\n"
        "	adds r1, r6, r2\n"
        ".L080596DE:\n"
        "	ldrh r0, [r1]\n"
        "	adds r0, #1\n"
        "	strh r0, [r1]\n"
        "	b .L08059712\n"
        "	.align 2, 0\n"
        ".L080596E8: .4byte 0x00000889\n"
        ".L080596EC: .4byte 0x00001424\n"
        ".L080596F0:\n"
        "	ldr r0, [sp, #4]\n"
        "	ldr r1, [r0]\n"
        "	rsbs r0, r1, #0\n"
        "	orrs r0, r1\n"
        "	cmp r0, #0\n"
        "	blt .L08059712\n"
        "	ldr r3, .L08059778 @ =0x00001424\n"
        "	adds r0, r6, r3\n"
        "	ldrh r1, [r0]\n"
        "	adds r1, #1\n"
        "	strh r1, [r0]\n"
        "	ldr r0, [r6, #8]\n"
        "	ldr r4, .L0805977C @ =0x00002C1C\n"
        "	adds r0, r0, r4\n"
        "	movs r1, #1\n"
        "	bl AdvanceHorseRaceHeat\n"
        ".L08059712:\n"
        "	adds r0, r6, #0\n"
        "	movs r1, #1\n"
        "	bl UpdateRaceDisplayGlyphs\n"
        "	adds r0, r6, #0\n"
        "	bl DrawHorseRaceBettingScreenObjects\n"
        "	ldr r7, .L08059778 @ =0x00001424\n"
        ".L08059722:\n"
        "	adds r0, r6, r7\n"
        "	movs r1, #0\n"
        "	ldrsh r0, [r0, r1]\n"
        "	cmp r0, #0x24\n"
        "	beq .L0805972E\n"
        "	b .L08059460\n"
        ".L0805972E:\n"
        "	movs r0, #0\n"
        "	str r0, [sp, #8]\n"
        "	mov r2, sl\n"
        "	str r2, [sp, #0x14]\n"
        "	ldr r3, [sp, #0x20]\n"
        "	str r0, [r3, #4]\n"
        "	str r0, [r2]\n"
        "	ldr r4, [sp, #0x1c]\n"
        "	str r0, [r4]\n"
        "	ldr r1, [sp, #8]\n"
        "	cmp r1, #0\n"
        "	beq .L08059752\n"
        "	ldr r0, [r1]\n"
        "	ldr r2, [r0, #8]\n"
        "	adds r0, r1, #0\n"
        "	movs r1, #3\n"
        "	bl _call_via_r2\n"
        ".L08059752:\n"
        "	ldr r1, [sp, #4]\n"
        "	cmp r1, #0\n"
        "	beq .L08059764\n"
        "	ldr r0, [r1, #8]\n"
        "	ldr r2, [r0, #0xc]\n"
        "	adds r0, r1, #0\n"
        "	movs r1, #3\n"
        "	bl _call_via_r2\n"
        ".L08059764:\n"
        "	ldr r0, [sp, #0x1c]\n"
        "	add sp, #0x24\n"
        "	pop {r3, r4, r5}\n"
        "	mov r8, r3\n"
        "	mov sb, r4\n"
        "	mov sl, r5\n"
        "	pop {r4, r5, r6, r7}\n"
        "	pop {r1}\n"
        "	bx r1\n"
        "	.align 2, 0\n"
        ".L08059778: .4byte 0x00001424\n"
        ".L0805977C: .4byte 0x00002C1C\n"
    );
}

#endif // NONMATCHING

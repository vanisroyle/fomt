// Chicken festival and Harvest Sprite minigame helpers (0x080B5000-0x080BFFFF).
#include "prelude.h"
#include <new>
#include <string.h>

EC int rand();

struct FestivalChicken
{
    u32 action;
    u32 previousAction;
    i32 facing;
    u32 previousFacing;
    u32 movementDecision;
    u32 reaction;
    i32 ringDistance;
    u8 actionFrames;
    u8 unknown_1D;
    u16 x;
    u16 y;
    u8 affection;
    u8 speed;
    u8 unknown_24;
    u8 unknown_25;
    u8 cheerCooldown;
    u8 unknown_27;
    u8 unknown_28;
    u8 unknown_29;
    u16 displayY;
    u8 cheerRequested;
    u8 animationDirty;
    u8 unknown_2E;
    u8 movementBias;
    u8 canCheer;
    u8 unknown_31;
    u8 unknown_32[13];
    u8 unknown_3F;
};

struct ChickenFestivalCombat
{
    u8 unknown_000[0x6c];
    FestivalChicken chickens[2];
};

EC u8 GetFestivalRivalRelativeDirection(ChickenFestivalCombat * state, u8 chicken, u8 rival);

EC SECTION(".text.gb_080B9E1C") void TurnFestivalChickenTowardRival(ChickenFestivalCombat * state, u8 chicken) // 0x080B9E1C
{
    u8 rival = chicken + 1;
    if (rival > 1)
        rival = 0;
    i32 facing = state->chickens[chicken].facing;
    u32 range = 256;
    if (((range * (rand() & 0xffff)) >> 16) < state->chickens[chicken].affection)
    {
        u32 sides = 2;
        i32 coin = (sides * (rand() & 0xffff)) >> 16;
        switch (GetFestivalRivalRelativeDirection(state, chicken, rival))
        {
        case 0:
            facing = state->chickens[chicken].facing;
            break;
        case 4:
            if (coin <= 0)
                break;
        case 1:
            facing = state->chickens[chicken].facing + 1;
            break;
        case 5:
            if (coin > 0)
                facing = state->chickens[chicken].facing + 1;
            else
                facing = state->chickens[chicken].facing + 2;
            break;
        case 6:
            if (coin > 0)
                facing = state->chickens[chicken].facing + 3;
            else
                facing = state->chickens[chicken].facing + 2;
            break;
        case 2:
            facing = state->chickens[chicken].facing + 2;
            break;
        case 7:
            if (coin <= 0)
                break;
        case 3:
            facing = state->chickens[chicken].facing + 3;
            break;
        }
    }
    if (facing > 3)
        facing -= 4;
    state->chickens[chicken].facing = facing;
    state->chickens[chicken].action = 0;
}

static inline u16 DisplaySetting(u16 const & value)
{
    return value;
}

struct FestivalDisplayRegisters
{
    u16 control;
    u8 unknown_02[6];
    u16 backgroundControl[4];
    u16 scroll[4][2];
};

EC FestivalDisplayRegisters * HardwareContext_GetDisplayRegisters(void *);
EC void * HardwareContext_GetState(void *);
EC void * HardwareContext_GetOamBuffer(void *);
EC void * HardwareContext_GetFrameTasks(void *);
EC void * HardwareContext_GetVBlankTasks(void *);
EC void HardwareContext_CommitFrame(void *);
EC void HardwareContext_UpdateKeys(void *);
EC i32 UpdateMessageWindow(void *, void *, void *, void *, void *, void *, void *);
EC void FormatMessageInteger(i32, char *, u32);
EC void ClearMessageWindowPortrait(void *);
EC i32 GetMessageWindowPhase(void *);
EC void OpenMessageWindow(void *);
EC void CloseMessageWindow(void *);
EC void SetMessageWindowText(void *, char const *);
EC void EnableMessageWindowInstantText(void *);
EC void DisableMessageWindowInstantText(void *);

struct ChickenFestivalRound
{
    u8 unknown_000[0x6c];
    FestivalChicken chickens[2];
    u8 unknown_0EC[0xb18 - 0xec];
    i32 round;
    u8 unknown_B1C[0xb2c - 0xb1c];
    u8 rematch;
    u8 playerAffection;
    u8 unknown_B2E[0xb3a - 0xb2e];
    u8 unknown_B3A;
    u8 unknown_B3B[5];
    u32 unknown_B40;
    u32 unknown_B44;
    u8 unknown_B48[8];
    u32 unknown_B50;
    u8 unknown_B54[7];
    u8 unknown_B5B;
    u8 unknown_B5C[2];
    u8 chickenSpeed;
};

EC void CreateFestivalChickenSprites(ChickenFestivalRound * state, u32 chicken);

EC SECTION(".text.gb_080B8578") void ResetChickenFestivalRound(ChickenFestivalRound * state) // 0x080B8578
{
    u16 setting;

    HardwareContext_GetDisplayRegisters(state)->control = DisplaySetting(setting = 0x1e40);
    HardwareContext_GetDisplayRegisters(state)->backgroundControl[1] = DisplaySetting(setting = 0x1f45);
    HardwareContext_GetDisplayRegisters(state)->backgroundControl[2] = DisplaySetting(setting = 0x1e43);
    HardwareContext_GetDisplayRegisters(state)->backgroundControl[3] = DisplaySetting(setting = 0x1d46);
    for (u8 i = 0; i < 2; i++)
    {
        state->chickens[i].cheerRequested = 0;
        state->chickens[i].actionFrames = 0;
        state->chickens[i].unknown_1D = 0;
        state->chickens[i].animationDirty = 0;
        state->chickens[i].unknown_2E = 0;
        state->chickens[i].x = 0x7800;
        state->chickens[i].y = 0x3a00 + i * 0x1800;
        state->chickens[i].speed = state->chickenSpeed;
        state->chickens[i].movementBias = 0;
        state->chickens[i].action = 2;
        state->chickens[i].previousAction = 2;
        state->chickens[i].unknown_31 = 1;
        state->chickens[i].movementDecision = 3;
        state->chickens[i].reaction = 0;
        state->chickens[i].unknown_24 = 0;
        state->chickens[i].canCheer = 1;
        state->chickens[i].unknown_25 = 0;
        state->chickens[i].cheerCooldown = 0;
        state->chickens[i].unknown_27 = state->unknown_B5B;
        state->chickens[i].unknown_28 = 2;
        state->chickens[i].unknown_29 = 1;
        state->chickens[i].unknown_3F = 0;
    }
    state->chickens[0].facing = 2;
    state->chickens[0].previousFacing = 3;
    state->chickens[1].facing = 0;
    state->chickens[1].previousFacing = 1;
    CreateFestivalChickenSprites(state, 0);
    CreateFestivalChickenSprites(state, 1);
    state->unknown_B40 = state->unknown_B44 = 1;
    state->unknown_B50 = 0;
    switch (state->round)
    {
    case 0:
        if (state->rematch == 0)
        {
            u32 range = 0x56;
            state->chickens[1].affection = (range * (rand() & 0xffff)) >> 16;
        }
        else
        {
            u32 range = 0x80;
            state->chickens[1].affection = (range * (rand() & 0xffff)) >> 16;
        }
        break;
    case 1:
        if (state->rematch == 0)
        {
            u32 range = 0xab;
            state->chickens[1].affection = (range * (rand() & 0xffff)) >> 16;
        }
        else
        {
            u32 range = 0x100;
            state->chickens[1].affection = (range * (rand() & 0xffff)) >> 16;
        }
        break;
    case 2:
        if (state->rematch == 0)
        {
            u32 range = 0x100;
            state->chickens[1].affection = (range * (rand() & 0xffff)) >> 16;
        }
        else
        {
            u32 range = 0x55;
            u32 roll = range * (rand() & 0xffff);
            u8 * affection = &state->chickens[1].affection;
            *affection = (roll >> 16) + 0xab;
        }
        break;
    }
    state->chickens[0].affection = state->playerAffection;
    state->unknown_B3A = 0;
}

struct SpriteHarvestingMessageScene
{
    u8 unknown_000[0x418];
    void * messageWindow;
    u8 unknown_41C[0x57c - 0x41c];
    u8 messageAudio[0x5a0 - 0x57c];
    i32 phase;
    u8 unknown_5A4[0x600 - 0x5a4];
    u8 target;
};

EC void func_080BDF40(SpriteHarvestingMessageScene *);
EC const char gUnk_08107F60[];
EC const char gUnk_08107F68[];
EC const char gUnk_08107F78[];

static inline void CopyMessagePrefix(char * text, char const * prefix)
{
    *reinterpret_cast<volatile u32 *>(text) = *reinterpret_cast<u32 const *>(prefix);
    reinterpret_cast<volatile u16 *>(text)[2] = reinterpret_cast<u16 const *>(prefix)[2];
}

EC SECTION(".text.gb_080BF0EC") void RunSpriteHarvestingTargetMessage(SpriteHarvestingMessageScene * scene) // 0x080BF0EC
{
    char number[4];
    char prefix[8];
    char leadingText[16];
    char trailingText[12];
    char text[36];
    u16 setting;

    FormatMessageInteger(scene->target, number, 0);
    memcpy(prefix, gUnk_08107F60, 6);
    memcpy(leadingText, gUnk_08107F68, 15);
    memcpy(trailingText, gUnk_08107F78, 10);
    CopyMessagePrefix(text, gUnk_08107F60);
    CopyMessagePrefix(text, gUnk_08107F60);
    strcat(text, gUnk_08107F68);
    strcat(text, number);
    strcat(text, gUnk_08107F78);

    u32 needsOpening = 1;
    i32 visibleFrames = 0;
    HardwareContext_GetDisplayRegisters(scene)->control = DisplaySetting(setting = 0x1740);
    ClearMessageWindowPortrait(scene->messageWindow);
    {
        void * window = scene->messageWindow;
        void * input = HardwareContext_GetState(scene);
        void * oam = HardwareContext_GetOamBuffer(scene);
        void * registers = HardwareContext_GetDisplayRegisters(scene);
        void * frameTasks = HardwareContext_GetFrameTasks(scene);
        void * vblankTasks = HardwareContext_GetVBlankTasks(scene);
        void * messageAudio = scene->messageAudio;
        UpdateMessageWindow(window, input, oam, registers, frameTasks, vblankTasks, messageAudio);
    }
    func_080BDF40(scene);
    while (scene->phase == 1)
    {
        HardwareContext_CommitFrame(scene);
        HardwareContext_UpdateKeys(scene);
        i32 previousPhase = GetMessageWindowPhase(scene->messageWindow);
        void * window = scene->messageWindow;
        void * input = HardwareContext_GetState(scene);
        void * oam = HardwareContext_GetOamBuffer(scene);
        void * registers = HardwareContext_GetDisplayRegisters(scene);
        void * frameTasks = HardwareContext_GetFrameTasks(scene);
        void * vblankTasks = HardwareContext_GetVBlankTasks(scene);
        void * messageAudio = scene->messageAudio;
        switch (UpdateMessageWindow(window, input, oam, registers, frameTasks, vblankTasks, messageAudio))
        {
        case 0:
            if (needsOpening == 0)
                scene->phase = 2;
            else
                OpenMessageWindow(scene->messageWindow);
            break;
        case 3:
            if (previousPhase == 1)
            {
                SetMessageWindowText(scene->messageWindow, text);
                DisableMessageWindowInstantText(scene->messageWindow);
                needsOpening = 0;
            }
            break;
        case 1:
        case 2:
        case 4:
        case 5:
        case 6:
            break;
        }
        if (needsOpening == 0 && ++visibleFrames > 120)
        {
            EnableMessageWindowInstantText(scene->messageWindow);
            CloseMessageWindow(scene->messageWindow);
        }
        func_080BDF40(scene);
    }
}

struct SpriteHarvestingTimerScene;
#include "dma_queue.hh"
#include <stdlib.h>

struct MinigameTimerTileSize
{
    u16 width, height;
    MinigameTimerTileSize(u16 w, u16 h) : width(w), height(h) {}
};

struct MinigameTimerTileHandle;
EC u32 TileHandle_GetTileIndex(MinigameTimerTileHandle *, u32);

struct MinigameTimerTileHandle
{
    u32 metadata;
    u32 handle;

    u32 GetTileIndex() { return TileHandle_GetTileIndex(this, handle); }
};

EC void AudioPlayer_SetTempo(void *, u16);
EC void FillMessageTiles(MinigameTimerTileSize, void *, u32);
EC void DrawMessageTileStringWithColors(MinigameTimerTileSize, void *, u32, u32, char const *, u32, u32);
EC u32 TileHandle_GetTileIndex(MinigameTimerTileHandle *, u32);
EC void * func_080D3BC0(u32);

template <class T> inline T const & MinigameMax(T const & a, T const & b)
{
    return a < b ? b : a;
}

template <class T> inline void MinigameConstruct(T * p, T const & value)
{
    new (p) T(value);
}

template <class T> inline void MinigameDestroyOne(T * p)
{
    p->~T();
}

template <class T> inline void MinigameDestroyRange(T * first, T * last)
{
    for (; first != last; ++first)
        MinigameDestroyOne(first);
}

template <class T> inline void MinigameDestroy(T * first, T * last)
{
    MinigameDestroyRange(first, last);
}

template <class T> inline T * MinigameUninitializedCopy(T * first, T * last, T * result)
{
    T * cur = result;
    for (; first != last; ++first, ++cur)
        MinigameConstruct(cur, *first);
    return cur;
}

template <class T> inline T * MinigameUninitializedFill(T * first, u32 n, T const & value)
{
    T * cur = first;
    for (; n > 0; --n, ++cur)
        MinigameConstruct(cur, value);
    return cur;
}

inline void * MinigameAllocateBytes(u32 bytes)
{
    void * result = malloc(bytes);
    if (result == 0)
        result = func_080D3BC0(bytes);
    return result;
}

template <class T> struct MinigameVector
{
    T * start;
    T * finish;
    u32 allocator;
    T * endOfStorage;

    u32 size() const { return finish - start; }

    static T * Allocate(u32 n) { return n != 0 ? static_cast<T *>(MinigameAllocateBytes(n * sizeof(T))) : 0; }

    void InsertOverflow(T * position, T const & value, u32 fillLength)
    {
        u32 const oldSize = size();
        u32 const length = oldSize + MinigameMax(oldSize, fillLength);
        T * newStart = Allocate(length);
        T * newFinish = newStart;
        newFinish = MinigameUninitializedCopy(start, position, newStart);
        if (fillLength == 1)
        {
            MinigameConstruct(newFinish, value);
            ++newFinish;
        }
        else
            newFinish = MinigameUninitializedFill(newFinish, fillLength, value);
        Clear();
        Set(newStart, newFinish, newStart + length);
    }

    static void Deallocate(T * p)
    {
        if (p != 0)
            free(p);
    }

    void Clear()
    {
        MinigameDestroy(start, finish);
        Deallocate(start);
    }

    void Set(T * newStart, T * newFinish, T * newEnd)
    {
        start = newStart;
        finish = newFinish;
        endOfStorage = newEnd;
    }

    void push_back(T const & value)
    {
        if (finish != endOfStorage)
        {
            MinigameConstruct(finish, value);
            ++finish;
        }
        else
            InsertOverflow(finish, value, 1);
    }
};

struct MinigameDmaCommand
{
    u32 isFill;
    void const * source;
    void * destination;
    u32 control;

    MinigameDmaCommand(void const * source, void * destination, u32 bytes) asm("DmaCommand_InitializeCopy");
};

EC MinigameVector<MinigameDmaCommand> * HardwareContext_GetDmaQueue(SpriteHarvestingTimerScene *);

static inline u32 MinigameTimerTileBytes(u8 width, u8 height)
{
    return width * height * 32;
}

static inline void QueueMinigameObjTiles(MinigameVector<MinigameDmaCommand> * queue, void const * source, u32 tile, u32 bytes)
{
    queue->push_back(MinigameDmaCommand(source, reinterpret_cast<u8 *>(0x06010000) + tile * 32, bytes));
}

static inline void DrawMinigameTimerText(void * tiles, char const * text, u8 foreground, u8 background)
{
    DrawMessageTileStringWithColors(MinigameTimerTileSize(4, 2), tiles, 0, 0, text, foreground, background);
}
struct SpriteHarvestingTimerScene
{
    STRUCT_PAD(0, 0xC);
    u8 timerTiles[0x56c];
    u8 music[8];
    u8 effects[0x20];
    u32 phase;
    STRUCT_PAD(0x5A4, 0x5AC);
    u32 unknown_5AC;
    MinigameTimerTileHandle timerSprite;
    STRUCT_PAD(0x5B8, 0x5FD);
    u8 roundTimer;
};

EC void AudioPlayer_StartSong(void *, u32);
EC char const gUnk_08107DB8[];

EC SECTION(".text.gb_080BE728") void UpdateSpriteHarvestingTimer(SpriteHarvestingTimerScene * scene, u32 frame) // 0x080BE728
{
    if (frame != 60)
        return;

    char text[4];
    if (--scene->roundTimer == 9)
        AudioPlayer_SetTempo(scene->music, 0x180);
    FormatMessageInteger(scene->roundTimer, text, 0);
    if (scene->roundTimer < 10)
    {
        char padding[2];
        memcpy(padding, gUnk_08107DB8, 2);
        text[1] = text[0];
        text[0] = '0';
    }

    FillMessageTiles(MinigameTimerTileSize(4, 2), scene->timerTiles, 0);
    if (scene->roundTimer >= 10)
        DrawMinigameTimerText(scene->timerTiles, text, 0, 1);
    else
        DrawMinigameTimerText(scene->timerTiles, text, 0, 3);

    QueueMinigameObjTiles(HardwareContext_GetDmaQueue(scene), scene->timerTiles, scene->timerSprite.GetTileIndex(), MinigameTimerTileBytes(4, 2));

    if (scene->roundTimer == 0)
    {
        scene->phase = 4;
        scene->unknown_5AC = 0;
        AudioPlayer_SetTempo(scene->music, 0x100);
        AudioPlayer_StartSong(scene->effects, 0xBB);
    }
}

// Harvest Sprite watering minigame phases (0x080C0000-0x080C7F58).
#include "prelude.h"
#include "sprite_animation.hh"
#include "smart_ptr.hh"
#include <new>
#include <stdlib.h>
#include <string.h>

struct WateringCellFlag
{
    u8 active;
    u8 state;
    u8 cell;
    u8 unknown_03;
};

struct WateringFade
{
    u32 active;
    u8 unknown_04[8];
    u8 fade[1];
    bool Busy() const { return active != 0; }
};

struct WateringTasks;

struct WateringTaskMethods
{
    u8 unknown_00[0x10];
    void (* enqueue)(WateringTasks *, WateringFade *);
};

struct WateringTasks
{
    u8 unknown_00[8];
    WateringTaskMethods const * methods;
};

struct WateringScene
{
    STRUCT_PAD(0, 0x544);
    WateringFade * fade;
    STRUCT_PAD(0x548, 0x818);
    u8 effects[0x84];
    u32 phase;
    i32 step;
    STRUCT_PAD(0x8A4, 0x8B0);
    u32 round;
    u8 cursorX;
    u8 cursorY;
    STRUCT_PAD(0x8B6, 0x8BC);
    u32 unknown_8BC;
    STRUCT_PAD(0x8C0, 0x8C4);
    u8 unknown_8C4;
    u8 markerVisible;
    STRUCT_PAD(0x8C6, 0x8C8);
    WateringCellFlag sequence[15];
    WateringCellFlag cells[25];
    STRUCT_PAD(0x968, 0x97D);
    u8 markerX;
    u8 markerY;
};

struct WateringRoundTiming
{
    u8 stepFrames;
    u8 count;
    u8 endFrames;
    u8 unknown_03;
};

EC const WateringRoundTiming gUnk_08107FE0[];
EC int rand(void);
EC u16 * HardwareContext_GetDisplayRegisters(void *);
EC WateringTasks * HardwareContext_GetFrameTasks(void *);
EC void HardwareContext_CommitFrame(void *);
EC void DisplayFade_StartOut(void *, i16, u32, u32);
EC void AudioPlayer_StartSong(void *, u32);
struct WateringPosition
{
    u32 packed;
    WateringPosition(WateringPosition const & other) : packed(other.packed) {}
};
EC WateringPosition GetSpriteWateringCellPosition(void * state, u32 cell);
EC void func_080C2D54(void *);

static inline u32 RandomBelow(u16 range)
{
    return (u32)((u16)rand() * range) >> 16;
}

EC void RunSpriteWateringSequenceDemo(WateringScene * scene) asm("func_080C5378");

EC SECTION(".text.g4_080C5378") void RunSpriteWateringSequenceDemo(WateringScene * scene) // 0x080C5378
{
    u8 used[25];
    u16 displayControl;
    int timer, shown, i;
    int stepFrames, count, endFrames;

    scene->cursorX = 0x78;
    scene->cursorY = 0x98;
    scene->unknown_8BC = 2;
    scene->unknown_8C4 = 1;
    timer = 0;
    shown = 0;
    stepFrames = gUnk_08107FE0[scene->round].stepFrames;
    count = gUnk_08107FE0[scene->round].count;
    endFrames = gUnk_08107FE0[scene->round].endFrames;

    u16 * control = &displayControl;
    for (i = 0; i < 25; i++)
    {
        scene->cells[i].active = 0;
        scene->cells[i].state = 0;
    }
    for (i = 0; i < 15; i++)
    {
        scene->sequence[i].active = 0;
        scene->sequence[i].state = 0;
    }
    for (i = 0; i < 25; i++)
        used[i] = 0;

    for (i = 0; i < count; i++)
        scene->sequence[i].cell = RandomBelow(25 - i);
    used[scene->sequence[0].cell] = 1;
    for (i = 0; i < count - 1; i++)
    {
        int skip = scene->sequence[i + 1].cell;
        scene->sequence[i + 1].cell = 0xFF;
        while (skip >= 0)
        {
            scene->sequence[i + 1].cell++;
            if (!used[scene->sequence[i + 1].cell])
                skip--;
        }
        used[scene->sequence[i + 1].cell] = 1;
    }
    if (count <= 14)
        scene->sequence[count].active = 1;

    u16 * registers = HardwareContext_GetDisplayRegisters(scene);
    *control = 0x1640;
    *registers = *control;
    func_080C2D54(scene);

    int current = 0;
    while (scene->phase == 2)
    {
        HardwareContext_CommitFrame(scene);
        switch (scene->step)
        {
        case 0:
            if (timer == 0)
            {
                if (scene->sequence[current].active)
                {
                    scene->step = 1;
                    break;
                }
                scene->markerVisible = 1;
                AudioPlayer_StartSong(scene->effects, 0xBE);
                WateringPosition x = GetSpriteWateringCellPosition(scene, scene->sequence[current].cell);
                scene->markerX = x.packed + 8;
                WateringPosition y = GetSpriteWateringCellPosition(scene, scene->sequence[current].cell);
                scene->markerY = (y.packed >> 8) + 0x18;
            }
            else if (timer == 20)
            {
                scene->cells[scene->sequence[current].cell].active = 1;
            }
            else if (timer == stepFrames)
            {
                timer = -1;
                scene->markerVisible = 0;
                current++;
            }
            timer++;
            break;
        case 1:
            if (shown == endFrames)
            {
                scene->step = 2;
                if (!scene->fade->Busy())
                {
                    DisplayFade_StartOut(scene->fade->fade, 0x889, 1, 1);
                    WateringTasks * tasks = HardwareContext_GetFrameTasks(scene);
                    tasks->methods->enqueue(tasks, scene->fade);
                }
            }
            shown++;
            break;
        case 2:
            if (!scene->fade->Busy())
            {
                scene->step = 0;
                scene->phase = 3;
            }
            break;
        }
        func_080C2D54(scene);
    }
}

EC void * func_080D3BC0(u32);

template <class T> inline T const & PlayMax(T const & a, T const & b)
{
    return a < b ? b : a;
}

template <class T> inline void PlayConstruct(T * p, T const & value)
{
    new (p) T(value);
}

template <class T> inline void PlayDestroyOne(T * p)
{
    p->~T();
}

template <class T> inline void PlayDestroyRange(T * first, T * last)
{
    for (; first != last; ++first)
        PlayDestroyOne(first);
}

template <class T> inline void PlayDestroy(T * first, T * last)
{
    PlayDestroyRange(first, last);
}

template <class T> inline T * PlayUninitializedCopy(T * first, T * last, T * result)
{
    T * cur = result;
    for (; first != last; ++first, ++cur)
        PlayConstruct(cur, *first);
    return cur;
}

template <class T> inline T * PlayUninitializedFill(T * first, u32 n, T const & value)
{
    T * cur = first;
    for (; n > 0; --n, ++cur)
        PlayConstruct(cur, value);
    return cur;
}

inline void * PlayAllocateBytes(u32 bytes)
{
    void * result = malloc(bytes);
    if (result == 0)
        result = func_080D3BC0(bytes);
    return result;
}

template <class T> struct PlayVector
{
    T * start;
    T * finish;
    u32 allocator;
    T * endOfStorage;

    u32 size() const { return finish - start; }

    static T * Allocate(u32 n) { return n != 0 ? static_cast<T *>(PlayAllocateBytes(n * sizeof(T))) : 0; }

    void InsertOverflow(T * position, T const & value, u32 fillLength)
    {
        u32 const oldSize = size();
        u32 const length = oldSize + PlayMax(oldSize, fillLength);
        T * newStart = Allocate(length);
        T * newFinish = newStart;
        newFinish = PlayUninitializedCopy(start, position, newStart);
        if (fillLength == 1)
        {
            PlayConstruct(newFinish, value);
            ++newFinish;
        }
        else
            newFinish = PlayUninitializedFill(newFinish, fillLength, value);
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
        PlayDestroy(start, finish);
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
            PlayConstruct(finish, value);
            ++finish;
        }
        else
            InsertOverflow(finish, value, 1);
    }
};

struct PlayDmaCommand
{
    u32 isFill;
    void const * source;
    void * destination;
    u32 control;

    PlayDmaCommand(void const * source, void * destination, u32 bytes) asm("DmaCommand_InitializeCopy");
};

struct PlayCursorFrame : SpriteFrameView
{
    PlayCursorFrame() {}
    PlayCursorFrame(PlayCursorFrame const & other)
    {
        memcpy(this, &other, sizeof(*this));
    }
};

struct PlayCursorSource : SpriteAnimationSource
{
    virtual PlayCursorFrame GetFrame(u32 frame_id) const;
};

struct PlayCursorAnimator : SpriteAnimator
{
    SpriteKeyframe const & GetKeyframe(u32 index) const { return clip.keyframes[index]; }
    PlayCursorFrame GetFrame() const
    {
        return static_cast<PlayCursorSource const *>(source)->GetFrame(GetKeyframe(keyframe).frame);
    }
};

struct PlayTileHandle;
EC u32 TileHandle_GetTileIndex(PlayTileHandle *, u32);

struct PlayTileHandle
{
    u32 metadata;
    u32 handle;

    u32 GetTileIndex() { return TileHandle_GetTileIndex(this, handle); }
};

struct WateringPlayScene
{
    STRUCT_PAD(0, 0xC);
    u8 timerTiles[0x514];
    SpriteAnimationSource const * resultCursorSource;
    SpriteAnimationSource const * cursorSource;
    STRUCT_PAD(0x528, 0x544);
    WateringFade * fade;
    STRUCT_PAD(0x548, 0x550);
    SmartPtr<PlayCursorAnimator> cursor;
    STRUCT_PAD(0x554, 0x558);
    PlayCursorFrame cursorFrame;
    STRUCT_PAD(0x578, 0x5A0);
    SpriteAnimator * unknown_5A0;
    STRUCT_PAD(0x5A4, 0x5F0);
    SpriteAnimator * unknown_5F0;
    STRUCT_PAD(0x5F4, 0x728);
    SpriteAnimator * unknown_728;
    STRUCT_PAD(0x72C, 0x83C);
    PlayTileHandle timerSprite;
    PlayTileHandle cursorTiles;
    STRUCT_PAD(0x84C, 0x89C);
    i32 phase;
    STRUCT_PAD(0x8A0, 0x8A4);
    i32 paused;
    STRUCT_PAD(0x8A8, 0x8AC);
    i32 round;
    STRUCT_PAD(0x8B0, 0x8BC);
    u32 unknown_8BC;
    STRUCT_PAD(0x8C0, 0x8C4);
    u8 unknown_8C4;
    u8 markerVisible;
    STRUCT_PAD(0x8C6, 0x969);
    u8 unknown_969;
    STRUCT_PAD(0x96A, 0x96E);
    u8 totalScore;
    u8 roundScore;
    STRUCT_PAD(0x970, 0x979);
    u8 unknown_979;
    u8 unknown_97A;
    u8 roundTimer;
};

EC PlayVector<PlayDmaCommand> * HardwareContext_GetDmaQueue(WateringPlayScene *);
EC void HardwareContext_UpdateKeys(WateringPlayScene *);
EC void func_080C76D4(WateringPlayScene *);
EC void UpdateSpriteWateringActionInput(WateringPlayScene *);
EC void UpdateSpriteWateringDirectionInput(WateringPlayScene *);
EC void ToggleSpriteWateringPause(WateringPlayScene *);
EC void UpdateSpriteWateringTimer(WateringPlayScene *, u32);

template <class T> static inline u32 PlaySliceLength(SpriteFrameSlice<T> const & slice)
{
    return slice.data != nullptr ? slice.length : 0;
}

template <class T> static inline T const * PlaySliceData(SpriteFrameSlice<T> const & slice)
{
    return slice.data;
}

static inline void QueuePlayObjTiles(PlayVector<PlayDmaCommand> * queue, void const * source, u32 tile, u32 bytes)
{
    queue->push_back(PlayDmaCommand(source, reinterpret_cast<u8 *>(0x06010000) + tile * 32, bytes));
}

static inline void QueuePlayPalette(PlayVector<PlayDmaCommand> * queue, void const * source, u32 bytes)
{
    queue->push_back(PlayDmaCommand(source, reinterpret_cast<u8 *>(0x05000260), bytes));
}

EC void RunSpriteWateringPlay(WateringPlayScene * scene) asm("func_080C5710");

EC SECTION(".text.g4_080C5710") void RunSpriteWateringPlay(WateringPlayScene * scene) // 0x080C5710
{
    int frame = 0;

    scene->cursor = static_cast<PlayCursorAnimator *>(InitSpriteAnimator((SpriteAnimator *) operator new(sizeof(SpriteAnimator)), scene->cursorSource, 0, 0x100));
    SetSpriteAnimatorClip(scene->cursor.Get(), 0);
    scene->cursorFrame = scene->cursor->GetFrame();
    QueuePlayObjTiles(HardwareContext_GetDmaQueue(scene), PlaySliceData(scene->cursorFrame.tile_bytes), scene->cursorTiles.GetTileIndex(), PlaySliceLength(scene->cursorFrame.tile_bytes));
    QueuePlayPalette(HardwareContext_GetDmaQueue(scene), PlaySliceData(scene->cursorFrame.palette_bytes), PlaySliceLength(scene->cursorFrame.palette_bytes));

    func_080C2D54(scene);
    while (scene->phase == 4)
    {
        HardwareContext_CommitFrame(scene);
        HardwareContext_UpdateKeys(scene);
        switch (scene->paused)
        {
        case 0:
            UpdateSpriteWateringActionInput(scene);
            UpdateSpriteWateringDirectionInput(scene);
            func_080C76D4(scene);
            ToggleSpriteWateringPause(scene);
            frame++;
            UpdateSpriteWateringTimer(scene, frame);
            if (frame == 60)
                frame = 0;
            break;
        case 1:
            ToggleSpriteWateringPause(scene);
            break;
        }
        func_080C2D54(scene);
    }
}

struct PlayTileSize
{
    u16 width, height;
    PlayTileSize(u16 w, u16 h) : width(w), height(h) {}
};

EC void DisplayFade_StartIn(void *, i16, u32, u32);
EC void FormatMessageInteger(i32, char *, u32);
EC void FillMessageTiles(PlayTileSize, void *, u32);
EC void DrawMessageTileStringWithColors(PlayTileSize, void *, u32, u32, char const *, u32, u32);

static inline u32 PlayTimerTileBytes(u8 width, u8 height)
{
    return width * height * 32;
}

static inline void DrawPlayTimerText(void * tiles, char const * text, u8 foreground, u8 background)
{
    DrawMessageTileStringWithColors(PlayTileSize(4, 2), tiles, 0, 0, text, foreground, background);
}

static inline void ClearPlayByte(u8 & value)
{
    value = 0;
}

static inline void StartPlayFadeOut(WateringFade * fade, i16 color)
{
    DisplayFade_StartOut(fade->fade, color, 1, 1);
}

static inline void StartPlayFadeIn(WateringFade * fade, i16 color)
{
    DisplayFade_StartIn(fade->fade, color, 1, 1);
}

static inline void SetPlayAnimatorSpeed(SpriteAnimator * animator, u16 speed)
{
    animator->speed_q8 = speed;
}

EC void RunSpriteWateringRoundResult(WateringPlayScene * scene) asm("func_080C5A6C");

EC SECTION(".text.g4_080C5A6C") void RunSpriteWateringRoundResult(WateringPlayScene * scene) // 0x080C5A6C
{
    char text[4];
    int timer = 0;

    scene->unknown_5F0->speed_q8 = timer;
    scene->unknown_5A0->speed_q8 = timer;
    scene->unknown_728->speed_q8 = 0x100;
    SetSpriteAnimatorClip(scene->unknown_728, 6);
    scene->markerVisible = 0;
    scene->unknown_8BC = 3;
    scene->unknown_8C4 = 1;

    func_080C2D54(scene);
    while (scene->phase == 5)
    {
        HardwareContext_CommitFrame(scene);
        if (scene->round <= 1)
        {
            if (timer == 180)
            {
                scene->round++;
                scene->phase = 2;
                ClearPlayByte(scene->unknown_969);
                scene->cursor = static_cast<PlayCursorAnimator *>(InitSpriteAnimator((SpriteAnimator *) operator new(sizeof(SpriteAnimator)), scene->resultCursorSource, 0, 0x100));
                SetSpriteAnimatorClip(scene->cursor.Get(), 0);
                scene->cursorFrame = scene->cursor->GetFrame();
                QueuePlayObjTiles(HardwareContext_GetDmaQueue(scene), PlaySliceData(scene->cursorFrame.tile_bytes), scene->cursorTiles.GetTileIndex(), PlaySliceLength(scene->cursorFrame.tile_bytes));
                QueuePlayPalette(HardwareContext_GetDmaQueue(scene), PlaySliceData(scene->cursorFrame.palette_bytes), PlaySliceLength(scene->cursorFrame.palette_bytes));
                scene->totalScore += scene->roundScore;
                ClearPlayByte(scene->roundScore);
                ClearPlayByte(scene->unknown_979);
                ClearPlayByte(scene->unknown_97A);
                ClearPlayByte(scene->markerVisible);
            }
            timer++;
        }
        else
        {
            scene->phase = 6;
            scene->totalScore += scene->roundScore;
        }
        func_080C2D54(scene);
    }

    if (scene->phase == 2)
    {
        if (!scene->fade->Busy())
        {
            StartPlayFadeOut(scene->fade, 0x889);
            WateringTasks * tasks = HardwareContext_GetFrameTasks(scene);
            tasks->methods->enqueue(tasks, scene->fade);
        }
        while (scene->fade->Busy())
        {
            HardwareContext_CommitFrame(scene);
            func_080C2D54(scene);
        }
        StartPlayFadeIn(scene->fade, 0x889);
        WateringTasks * tasks = HardwareContext_GetFrameTasks(scene);
        tasks->methods->enqueue(tasks, scene->fade);

        SetPlayAnimatorSpeed(scene->unknown_5F0, 0x100);
        SetPlayAnimatorSpeed(scene->unknown_5A0, 0x100);
        SetPlayAnimatorSpeed(scene->unknown_728, 0x100);
        scene->roundTimer = 25;

        FormatMessageInteger(25, text, 0);
        FillMessageTiles(PlayTileSize(4, 2), scene->timerTiles, 0);
        DrawPlayTimerText(scene->timerTiles, text, 0, 1);
        QueuePlayObjTiles(HardwareContext_GetDmaQueue(scene), scene->timerTiles, scene->timerSprite.GetTileIndex(), PlayTimerTileBytes(4, 2));
    }
}

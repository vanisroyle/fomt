// Chicken Festival scene loop.
#include "prelude.h"
#include "scene.hh"
#include <new>

struct ChickenFestivalBusyFlag
{
    u32 active;
    bool IsActive() const { return active != 0; }
};

struct ChickenFestivalScene
{
    STRUCT_PAD(0, 0x704);
    u8 audio[0x9C];
    ChickenFestivalBusyFlag * transition;
    STRUCT_PAD(0x7A4, 0xB14);
    i32 phase;
    STRUCT_PAD(0xB18, 0xB32);
    u8 finished;
};

struct ChickenFestivalDisplayRegisters
{
    STRUCT_PAD(0, 0x50);
    u16 blendControl;
};

struct ChickenFestivalLayerMask
{
    u16 value;
    ChickenFestivalLayerMask(u16 layers) : value(layers) {}
    operator u16() const { return value; }
};

struct ChickenFestivalSceneResult
{
    struct Transfer
    {
        ChickenFestivalSceneResult * source;
        AUnk_0800080C * value;
        Transfer(ChickenFestivalSceneResult * owner, AUnk_0800080C * ptr) : source(owner), value(ptr) {}
    };

    mutable AUnk_0800080C * inner;

    explicit ChickenFestivalSceneResult(AUnk_0800080C * value = nullptr) : inner(value) {}
    ChickenFestivalSceneResult(ChickenFestivalSceneResult const & other) : inner(other.inner) { other.inner = nullptr; }
    ChickenFestivalSceneResult(Transfer const & transfer)
    {
        AUnk_0800080C * value = transfer.value;
        transfer.source->inner = nullptr;
        inner = value;
    }
    ~ChickenFestivalSceneResult() { delete inner; }

    Transfer Move() { return Transfer(this, inner); }
};

EC void BlankChickenFestivalDisplay(ChickenFestivalScene *);
EC ChickenFestivalDisplayRegisters * HardwareContext_GetDisplayRegisters(ChickenFestivalScene *);
EC void ResetChickenFestivalScene(ChickenFestivalScene *);
EC void AudioPlayer_StartSong(void *, u32);
EC void HardwareContext_CommitFrame(ChickenFestivalScene *);
EC void func_080B469C(ChickenFestivalScene *);
EC void func_080B5824(ChickenFestivalScene *);
EC void func_080B7648(ChickenFestivalScene *);
EC void func_080B888C(ChickenFestivalScene *);

static inline void SetBlendControl(ChickenFestivalDisplayRegisters * display, u16 const & value)
{
    display->blendControl = value;
}

EC SECTION(".text.g_low_080B44EC") ChickenFestivalSceneResult func_080B44EC(ChickenFestivalScene * scene) // 0x080B44EC
{
    BlankChickenFestivalDisplay(scene);
    // The original keeps an unused stack copy of the layer mask.
    volatile u16 layerMaskCopy;
    ChickenFestivalDisplayRegisters * display = HardwareContext_GetDisplayRegisters(scene);
    register volatile u16 * maskCopy asm("r1") = &layerMaskCopy;
    asm ("" : "+l" (maskCopy));
    register unsigned visibleLayers asm("r2") = 0x3F;
    asm ("" : "+l" (visibleLayers));
    *maskCopy = visibleLayers;
    display->blendControl = visibleLayers;
    ResetChickenFestivalScene(scene);
    AudioPlayer_StartSong(scene->audio, 0x21);

    while (!scene->finished)
    {
        HardwareContext_CommitFrame(scene);
        switch (scene->phase)
        {
        case 1: func_080B469C(scene); break;
        case 2: func_080B7648(scene); break;
        case 0: func_080B5824(scene); break;
        case 3: func_080B888C(scene); break;
        }
    }

    while (scene->transition->IsActive())
        HardwareContext_CommitFrame(scene);

    ChickenFestivalSceneResult next;
    return next.Move();
}

#include "dma_queue.hh"
#include <stdlib.h>
#include <string.h>

struct FeedingTimerTileSize
{
    u16 width, height;
    FeedingTimerTileSize(u16 w, u16 h) : width(w), height(h) {}
};

struct FeedingTimerTileHandle;
EC u32 TileHandle_GetTileIndex(FeedingTimerTileHandle *, u32);

struct FeedingTimerTileHandle
{
    u32 metadata;
    u32 handle;

    u32 GetTileIndex() { return TileHandle_GetTileIndex(this, handle); }
};

struct ChickenFeedingTimerScene
{
    STRUCT_PAD(0, 0xC);
    u8 timerTiles[0x800];
    u8 music[8];
    u8 effects[0x24];
    u32 phase;
    STRUCT_PAD(0x83C, 0x888);
    FeedingTimerTileHandle timerSprite;
    STRUCT_PAD(0x890, 0x90B);
    u8 roundTimer;
};

EC void AudioPlayer_SetTempo(void *, u16);
EC void FormatMessageInteger(i32, char *, u32);
EC void FillMessageTiles(FeedingTimerTileSize, void *, u32);
EC void DrawMessageTileStringWithColors(FeedingTimerTileSize, void *, u32, u32, char const *, u32, u32);
EC u32 TileHandle_GetTileIndex(FeedingTimerTileHandle *, u32);
EC void * func_080D3BC0(u32);
EC char const gUnk_08107568[];

template <class T> inline T const & FeedingMax(T const & a, T const & b)
{
    return a < b ? b : a;
}

template <class T> inline void FeedingConstruct(T * p, T const & value)
{
    new (p) T(value);
}

template <class T> inline void FeedingDestroyOne(T * p)
{
    p->~T();
}

template <class T> inline void FeedingDestroyRange(T * first, T * last)
{
    for (; first != last; ++first)
        FeedingDestroyOne(first);
}

template <class T> inline void FeedingDestroy(T * first, T * last)
{
    FeedingDestroyRange(first, last);
}

template <class T> inline T * FeedingUninitializedCopy(T * first, T * last, T * result)
{
    T * cur = result;
    for (; first != last; ++first, ++cur)
        FeedingConstruct(cur, *first);
    return cur;
}

template <class T> inline T * FeedingUninitializedFill(T * first, u32 n, T const & value)
{
    T * cur = first;
    for (; n > 0; --n, ++cur)
        FeedingConstruct(cur, value);
    return cur;
}

inline void * FeedingAllocateBytes(u32 bytes)
{
    void * result = malloc(bytes);
    if (result == 0)
        result = func_080D3BC0(bytes);
    return result;
}

template <class T> struct FeedingVector
{
    T * start;
    T * finish;
    u32 allocator;
    T * endOfStorage;

    u32 size() const { return finish - start; }

    static T * Allocate(u32 n) { return n != 0 ? static_cast<T *>(FeedingAllocateBytes(n * sizeof(T))) : 0; }

    void InsertOverflow(T * position, T const & value, u32 fillLength)
    {
        u32 const oldSize = size();
        u32 const length = oldSize + FeedingMax(oldSize, fillLength);
        T * newStart = Allocate(length);
        T * newFinish = newStart;
        newFinish = FeedingUninitializedCopy(start, position, newStart);
        if (fillLength == 1)
        {
            FeedingConstruct(newFinish, value);
            ++newFinish;
        }
        else
            newFinish = FeedingUninitializedFill(newFinish, fillLength, value);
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
        FeedingDestroy(start, finish);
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
            FeedingConstruct(finish, value);
            ++finish;
        }
        else
            InsertOverflow(finish, value, 1);
    }
};

struct FeedingDmaCommand
{
    u32 isFill;
    void const * source;
    void * destination;
    u32 control;

    FeedingDmaCommand(void const * source, void * destination, u32 bytes) asm("DmaCommand_InitializeCopy");
};

EC FeedingVector<FeedingDmaCommand> * HardwareContext_GetDmaQueue(ChickenFeedingTimerScene *);

static inline u32 FeedingTimerTileBytes(u8 width, u8 height)
{
    return width * height * 32;
}

static inline void QueueFeedingObjTiles(FeedingVector<FeedingDmaCommand> * queue, void const * source, u32 tile, u32 bytes)
{
    queue->push_back(FeedingDmaCommand(source, reinterpret_cast<u8 *>(0x06010000) + tile * 32, bytes));
}

static inline void DrawFeedingTimerText(void * tiles, char const * text, u8 foreground, u8 background)
{
    DrawMessageTileStringWithColors(FeedingTimerTileSize(4, 2), tiles, 0, 0, text, foreground, background);
}

EC SECTION(".text.g_low_080B0708") void func_080B0708(ChickenFeedingTimerScene * scene, u32 frame) // 0x080B0708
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
        memcpy(padding, gUnk_08107568, 2);
        text[1] = text[0];
        text[0] = '0';
    }

    FillMessageTiles(FeedingTimerTileSize(4, 2), scene->timerTiles, 0);
    if (scene->roundTimer >= 10)
        DrawFeedingTimerText(scene->timerTiles, text, 0, 1);
    else
        DrawFeedingTimerText(scene->timerTiles, text, 0, 3);

    QueueFeedingObjTiles(HardwareContext_GetDmaQueue(scene), scene->timerTiles, scene->timerSprite.GetTileIndex(), FeedingTimerTileBytes(4, 2));

    if (scene->roundTimer == 0)
    {
        scene->phase = 4;
        AudioPlayer_SetTempo(scene->music, 0x100);
        AudioPlayer_StartSong(scene->effects, 0xBB);
    }
}

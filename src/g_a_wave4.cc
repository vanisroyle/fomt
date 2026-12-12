// Map-scene routines from asm/code_809E804.s (0x080A6660-0x080B4FFF).
#include "prelude.h"
#include "smart_ptr.hh"
#include "sprite_animation.hh"

#include <stdlib.h>
#include <string.h>
#include <new>

struct Wave4TileOwner;
EC void TileHeapOwner_Initialize(Wave4TileOwner *);
EC void TileHandle_Release(Wave4TileOwner *, u32);
EC void TileHeapOwner_Destroy(Wave4TileOwner *, u32);

struct Wave4TileOwner
{
    void * heap;
    u32 handle;

    Wave4TileOwner()
    {
        TileHeapOwner_Initialize(this);
        handle = 0;
    }
    ~Wave4TileOwner()
    {
        TileHandle_Release(this, handle);
        TileHeapOwner_Destroy(this, 2);
    }
};

struct Wave4Span
{
    void const * data;
    u16 count;

    Wave4Span() : data(0), count(0) {}
    u32 Count() const { return data != 0 ? count : 0; }
};

struct Wave4Layer
{
    Wave4Span a, b, c, d;

    Wave4Layer() {}
    Wave4Layer(Wave4Layer const & other) { memcpy(this, &other, sizeof(*this)); }
};

struct Wave4Frame
{
    u16 id;
    u16 duration;
};

struct Wave4FrameList
{
    Wave4Frame const * frames;
    u32 count;

    Wave4Frame const & operator[](u32 index) const { return frames[index]; }
};

struct Wave4Graphics
{
    virtual ~Wave4Graphics();
    virtual Wave4FrameList GetFrames(u32 id);
    virtual Wave4Layer GetLayer(u16 frame);
    Wave4Layer Layer(u32 id, u32 index) { return Wave4Layer(GetLayer(GetFrames(id)[index].id)); }
};

struct Wave4Snapshot;
EC Wave4Snapshot * CopyMapTileCacheSnapshot(Wave4Snapshot * destination, Wave4Snapshot const * source);

struct Wave4Snapshot
{
    u8 width;
    u8 height;
    Wave4Layer layers[2];
    Wave4TileOwner tiles[2];

    Wave4Snapshot() : width(0), height(0) {}
    Wave4Snapshot(Wave4Graphics * graphics, u32 id) : width(0), height(0)
    {
        for (u32 j = 0; j < 2; j++)
        {
            layers[j] = graphics->Layer(id, j);
            if (layers[j].b.Count() == 0)
                break;
            if (layers[j].c.Count() == 0)
                break;
        }
    }
    Wave4Snapshot & operator=(Wave4Snapshot const & other) { return *CopyMapTileCacheSnapshot(this, &other); }
};

struct Wave4Scene
{
    virtual ~Wave4Scene();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3c();
    virtual void vf40();
    virtual void vf44();
    virtual u8 vf48(u32);
    virtual void vf4c();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5c();
    virtual void vf60();
    virtual Wave4Graphics * GetGraphics();
};

struct Wave4Pending
{
    u32 value;
    u8 active;

    Wave4Pending() : active(0) {}
};

struct Wave4ByteList
{
    u32 size;
    u8 data[20];

    u8 * end() { return &data[size]; }
    void push_back(u8 const & value)
    {
        if (size < 16)
        {
            new (end()) u8(value);
            size++;
        }
    }
    Wave4ByteList() : size(0) {}
};

static inline bool Wave4IsSpecialMap(i32 map)
{
    switch (map)
    {
    case 1:
    case 13:
    case 15:
        break;
    default:
        return false;
    }
    return true;
}

struct Wave4Effects
{
    Wave4Scene * scene;
    u8 special;
    u8 unk_05;
    u8 unk_06;
    Wave4Snapshot snapshots[10];
    Wave4ByteList list;
    Wave4Pending pending[16];

    Wave4Effects(Wave4Scene * owner, u32 map);
    u32 GraphicsId(u32 index) const;
};

inline u32 Wave4Effects::GraphicsId(u32 index) const
{
    if (special)
    {
        switch (index)
        {
        case 0: return 0x1d6;
        case 2: return 0x1a1;
        case 1: return 0x1a0;
        case 3: return 0x1a3;
        case 4: return 0x19f;
        case 5: return 0x145;
        case 6: return 0x1a2;
        case 7: return 0x1a4;
        case 8: return 0x19e;
        case 9: return 0x19d;
        }
    }
    else
    {
        switch (index)
        {
        case 0: return 0x1d6;
        case 2: return 0x117;
        case 1: return 0xd3;
        case 3: return 0x1ad;
        case 4: return 0x4d;
        case 5: return 0x145;
        case 6: return 0x188;
        case 7: return 0x1b2;
        case 8: return 0x3e;
        case 9: return 0x3c;
        }
    }
    return 0;
}

inline Wave4Effects::Wave4Effects(Wave4Scene * owner, u32 map)
    : scene(owner), special(Wave4IsSpecialMap(map)), unk_05(0), unk_06(0)
{
    Wave4Graphics * graphics = owner->GetGraphics();
    for (u32 i = 0; i < 10; i++)
    {
        Wave4Snapshot & slot = snapshots[i];
        slot = Wave4Snapshot(graphics, GraphicsId(i));
    }
    list.push_back(owner->vf48(3));
}

struct Wave4EffectQueue
{
    Wave4Effects * effects;
    Wave4EffectQueue(Wave4Scene * scene, u32 map) asm("func_080AAFC8");
};

SECTION(".text.080AAFC8") Wave4EffectQueue::Wave4EffectQueue(Wave4Scene * scene, u32 map) // 0x080AAFC8
    : effects(new Wave4Effects(scene, map))
{
}

EC void * func_080D3BC0(u32);

template <class T> inline T const & Wave4FeedMax(T const & a, T const & b)
{
    return a < b ? b : a;
}

template <class T> inline void Wave4FeedConstruct(T * p, T const & value)
{
    new (p) T(value);
}

template <class T> inline void Wave4FeedDestroyOne(T * p)
{
    p->~T();
}

template <class T> inline void Wave4FeedDestroyRange(T * first, T * last)
{
    for (; first != last; ++first)
        Wave4FeedDestroyOne(first);
}

template <class T> inline void Wave4FeedDestroy(T * first, T * last)
{
    Wave4FeedDestroyRange(first, last);
}

template <class T> inline T * Wave4FeedUninitializedCopy(T * first, T * last, T * result)
{
    T * cur = result;
    for (; first != last; ++first, ++cur)
        Wave4FeedConstruct(cur, *first);
    return cur;
}

template <class T> inline T * Wave4FeedUninitializedFill(T * first, u32 n, T const & value)
{
    T * cur = first;
    for (; n > 0; --n, ++cur)
        Wave4FeedConstruct(cur, value);
    return cur;
}

inline void * Wave4FeedAllocateBytes(u32 bytes)
{
    void * result = malloc(bytes);
    if (result == 0)
        result = func_080D3BC0(bytes);
    return result;
}

template <class T> struct Wave4FeedVector
{
    T * start;
    T * finish;
    u32 allocator;
    T * endOfStorage;

    u32 size() const { return finish - start; }

    static T * Allocate(u32 n) { return n != 0 ? static_cast<T *>(Wave4FeedAllocateBytes(n * sizeof(T))) : 0; }

    void InsertOverflow(T * position, T const & value, u32 fillLength)
    {
        u32 const oldSize = size();
        u32 const length = oldSize + Wave4FeedMax(oldSize, fillLength);
        T * newStart = Allocate(length);
        T * newFinish = newStart;
        newFinish = Wave4FeedUninitializedCopy(start, position, newStart);
        if (fillLength == 1)
        {
            Wave4FeedConstruct(newFinish, value);
            ++newFinish;
        }
        else
            newFinish = Wave4FeedUninitializedFill(newFinish, fillLength, value);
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
        Wave4FeedDestroy(start, finish);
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
            Wave4FeedConstruct(finish, value);
            ++finish;
        }
        else
            InsertOverflow(finish, value, 1);
    }
};

struct Wave4FeedDmaCommand
{
    u32 isFill;
    void const * source;
    void * destination;
    u32 control;

    Wave4FeedDmaCommand(void const * source, void * destination, u32 bytes) asm("DmaCommand_InitializeCopy");
};

struct Wave4FeedCursorFrame : SpriteFrameView
{
    Wave4FeedCursorFrame() {}
    Wave4FeedCursorFrame(Wave4FeedCursorFrame const & other)
    {
        memcpy(this, &other, sizeof(*this));
    }
};

struct Wave4FeedCursorSource : SpriteAnimationSource
{
    virtual Wave4FeedCursorFrame GetFrame(u32 frame_id) const;
};

struct Wave4FeedCursorAnimator : SpriteAnimator
{
    SpriteKeyframe const & GetKeyframe(u32 index) const { return clip.keyframes[index]; }
    Wave4FeedCursorFrame GetFrame() const
    {
        return static_cast<Wave4FeedCursorSource const *>(source)->GetFrame(GetKeyframe(keyframe).frame);
    }
};

struct Wave4FeedTileHandle;
EC u32 TileHandle_GetTileIndex(Wave4FeedTileHandle *, u32);

struct Wave4FeedTileHandle
{
    u32 metadata;
    u32 handle;

    u32 GetTileIndex() { return TileHandle_GetTileIndex(this, handle); }
};

struct Wave4FeedingScene
{
    STRUCT_PAD(0, 0x420);
    SpriteAnimationSource const * cursorSource;
    STRUCT_PAD(0x424, 0x4B0);
    SmartPtr<Wave4FeedCursorAnimator> cursor;
    STRUCT_PAD(0x4B4, 0x4B8);
    Wave4FeedCursorFrame cursorFrame;
    STRUCT_PAD(0x4D8, 0x838);
    i32 phase;
    i32 paused;
    STRUCT_PAD(0x840, 0x848);
    u32 chickenPhase[5];
    STRUCT_PAD(0x85C, 0x890);
    Wave4FeedTileHandle cursorTiles;
    STRUCT_PAD(0x898, 0x91A);
    u8 refreshChicken[5];
};

EC Wave4FeedVector<Wave4FeedDmaCommand> * HardwareContext_GetDmaQueue(Wave4FeedingScene *);
EC void HardwareContext_CommitFrame(Wave4FeedingScene *);
EC void HardwareContext_UpdateKeys(Wave4FeedingScene *);
EC u32 HardwareContext_GetPressedKeys(Wave4FeedingScene *);
EC void func_080AF814(Wave4FeedingScene *);
EC void HandleChickenFeedingInput(Wave4FeedingScene *);
EC void UpdateChickenFeedingChickens(Wave4FeedingScene *);
EC void AdvanceFeedingEffectTimers(Wave4FeedingScene *);
EC void ToggleFeedingPause(Wave4FeedingScene *);
EC void func_080B0708(Wave4FeedingScene *, u32);

template <class T> static inline u32 Wave4SliceLength(SpriteFrameSlice<T> const & slice)
{
    return slice.data != nullptr ? slice.length : 0;
}

template <class T> static inline T const * Wave4SliceData(SpriteFrameSlice<T> const & slice)
{
    return slice.data;
}

static inline void Wave4QueueObjTiles(Wave4FeedVector<Wave4FeedDmaCommand> * queue, void const * source, u32 tile, u32 bytes)
{
    queue->push_back(Wave4FeedDmaCommand(source, reinterpret_cast<u8 *>(0x06010000) + tile * 32, bytes));
}

static inline void Wave4QueuePalette(Wave4FeedVector<Wave4FeedDmaCommand> * queue, void const * source, u32 bytes)
{
    queue->push_back(Wave4FeedDmaCommand(source, reinterpret_cast<u8 *>(0x05000260), bytes));
}

// Runs the playable phase of the chicken feeding minigame.
EC SECTION(".text.080B1D94") void func_080B1D94(Wave4FeedingScene * scene) // 0x080B1D94
{
    int frame = 0;

    for (int i = 0; i < 5; i++)
    {
        scene->chickenPhase[i] = 1;
        scene->refreshChicken[i] = 1;
    }
    scene->cursor = static_cast<Wave4FeedCursorAnimator *>(InitSpriteAnimator((SpriteAnimator *) operator new(sizeof(SpriteAnimator)), scene->cursorSource, 0, 0x100));
    SetSpriteAnimatorClip(scene->cursor.Get(), 0);
    scene->cursorFrame = scene->cursor->GetFrame();
    Wave4QueueObjTiles(HardwareContext_GetDmaQueue(scene), Wave4SliceData(scene->cursorFrame.tile_bytes), scene->cursorTiles.GetTileIndex(), Wave4SliceLength(scene->cursorFrame.tile_bytes));
    Wave4QueuePalette(HardwareContext_GetDmaQueue(scene), Wave4SliceData(scene->cursorFrame.palette_bytes), Wave4SliceLength(scene->cursorFrame.palette_bytes));

    func_080AF814(scene);
    while (scene->phase == 3)
    {
        HardwareContext_CommitFrame(scene);
        HardwareContext_UpdateKeys(scene);
        switch (scene->paused)
        {
        case 0:
            HandleChickenFeedingInput(scene);
            UpdateChickenFeedingChickens(scene);
            AdvanceFeedingEffectTimers(scene);
            frame++;
            func_080B0708(scene, frame);
            if (frame == 60)
                frame = 0;
            break;
        case 1:
            if (HardwareContext_GetPressedKeys(scene) & 8)
                ToggleFeedingPause(scene);
            break;
        }
        func_080AF814(scene);
    }
}

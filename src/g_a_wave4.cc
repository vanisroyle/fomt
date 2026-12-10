// Map-scene routines from asm/code_809E804.s (0x080A6660-0x080B4FFF).
#include "prelude.h"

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

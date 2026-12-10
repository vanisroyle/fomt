#include "prelude.h"
#include "unknown_types.hh"

struct KeyRepeat
{
    u16 delay;
    u16 interval;
    void Set(u32 d, u32 i)
    {
        delay = d;
        interval = i;
    }
};
struct TilePool
{
    void * storage;
};
struct ResourcePool
{
    void * storage;
};
struct TileAllocation
{
    void * owner;
    u32 handle;
    inline void InitTiles(u32 count);
    inline void InitPalette();
};
struct PACKED CalendarDate
{
    u8 season : 2;
    u8 day : 5;
    void SetDay(u32 d)
    {
        if (d > 0x1d)
            d %= 0x1e;
        day = d;
    }
    void Set(u32 s, u8 d)
    {
        season = s;
        SetDay(d);
    }
};

EC void * __builtin_new(u32);
EC void HardwareContext_InitializeWithKeyRepeat(void *, KeyRepeat const *);
EC void TilePool_Initialize(TilePool *);
EC void TilePool_Destroy(TilePool *, int);
EC void ResourcePool_Initialize(ResourcePool *);
EC void ResourcePool_Destroy(ResourcePool *, int);
EC void * CreateMessageWindow(void *, u32, u32, u32, u32, TilePool *, ResourcePool *);
EC void AudioPlayer_Initialize(void *, u32);
EC void TileHeapOwner_Initialize(TileAllocation *);
EC u32 TileHandle_Allocate(TileAllocation *, u32);
EC void ResourceHandles_Initialize(TileAllocation *);
EC u32 ResourceHandle_Allocate(TileAllocation *);
EC const u32 vtable_unk_080E7AC4[];

inline void TileAllocation::InitTiles(u32 count)
{
    TileHeapOwner_Initialize(this);
    handle = TileHandle_Allocate(this, count);
}
inline void TileAllocation::InitPalette()
{
    ResourceHandles_Initialize(this);
    handle = ResourceHandle_Allocate(this);
}

struct CalendarMenu
{
    u32 hardware;
    const u32 * vtable;
    u32 unk8;
    void * messageWindow;
    u32 audio0;
    u32 audio1;
    TileAllocation tiles0;
    TileAllocation palette0;
    TileAllocation tiles1;
    TileAllocation palette1;
    i8 column;
    i8 row;
    u8 unk3a;
    u8 pad3b[9];
    u8 unk44;
    u8 pad45[0x448 - 0x45];
    CalendarDate date;
    i8 selected;
    i8 number;
    u8 pad44b;
    u16 unk44c;
    u16 unk44e;
};

EC SECTION(".text.f3_0806D990") CalendarMenu * func_0806D990(CalendarMenu * self, CalendarDate date)
{
    struct
    {
        TilePool tilePool;
        ResourcePool resourcePool;
        KeyRepeat repeat;
    } scratch;
    KeyRepeat * repeat = &scratch.repeat;
    repeat->Set(0x1e, 1);
    HardwareContext_InitializeWithKeyRepeat(self, repeat);
    self->vtable = vtable_unk_080E7AC4;
    self->unk8 = 0;
    void * window = __builtin_new(4);
    TilePool_Initialize(&scratch.tilePool);
    ResourcePool_Initialize(&scratch.resourcePool);
    self->messageWindow = CreateMessageWindow(window, 0, 0x1f, 0xf, self->unk8, &scratch.tilePool, &scratch.resourcePool);
    ResourcePool_Destroy(&scratch.resourcePool, 2);
    TilePool_Destroy(&scratch.tilePool, 2);
    AudioPlayer_Initialize(&self->audio0, 1);
    AudioPlayer_Initialize(&self->audio1, 2);
    self->tiles0.InitTiles(7);
    self->palette0.InitPalette();
    self->tiles1.InitTiles(3);
    self->palette1.InitPalette();
    self->date.Set(date.season, date.day);
    self->unk44c = 0;
    self->unk44e = 2;
    switch (self->date.season)
    {
    case 0: self->selected = 0; break;
    case 1: self->selected = 4; break;
    case 2: self->selected = 8; break;
    case 3: self->selected = 12; break;
    }
    self->number = self->date.day + 1;
    self->column = self->selected;
    self->row = 0;
    self->unk3a = 0;
    self->unk44 = 0;
    return self;
}

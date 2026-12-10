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

#include "sprite_animation.hh"

inline void WriteDisplayReg(u16 & reg, u16 const & value) { reg = value; }

struct ScrollDisplay
{
    STRUCT_PAD(0x00, 0x14);
    u16 bg1Hofs;
    u16 bg1Vofs;
    u16 bg2Hofs;
    u16 bg2Vofs;
    u16 bg3Hofs;
    u16 bg3Vofs;
    void Setbg1Hofs(u16 value) { WriteDisplayReg(bg1Hofs, value); }
    void Setbg1Vofs(u16 value) { WriteDisplayReg(bg1Vofs, value); }
    void Setbg2Hofs(u16 value) { WriteDisplayReg(bg2Hofs, value); }
    void Setbg2Vofs(u16 value) { WriteDisplayReg(bg2Vofs, value); }
    void Setbg3Hofs(u16 value) { WriteDisplayReg(bg3Hofs, value); }
    void Setbg3Vofs(u16 value) { WriteDisplayReg(bg3Vofs, value); }
};

struct ScrollFrameSource
{
    virtual ~ScrollFrameSource();
    virtual SpriteAnimationClip GetClip(u32 clip_id) const;
    virtual SpriteFrameView GetFrame(u32 frame_id) const;
};

struct ScrollArrowClip
{
    SpriteKeyframe const * keyframes;
    u16 length;

    SpriteKeyframe const & operator[](u32 index) const { return keyframes[index]; }
};

struct ScrollArrow
{
    ScrollFrameSource const * source;
    ScrollArrowClip clip;
    u16 keyframe;
    u16 timing[3];

    SpriteFrameView GetFrame() const { return source->GetFrame(clip[keyframe].frame); }
};

struct ScrollScene
{
    STRUCT_PAD(0x00, 0x10);
    i32 scrollY;
    i32 scrollX;
    u32 renderer;
    STRUCT_PAD(0x1c, 0x50);
    ScrollArrow up;
    ScrollArrow down;
    ScrollArrow right;
    ScrollArrow left;
};

EC ScrollDisplay * HardwareContext_GetDisplayRegisters(ScrollScene *);
EC void * HardwareContext_GetOamBuffer(ScrollScene *);
EC u32 func_0805E8F0(ScrollArrow *);
EC void func_08075AE8(u32 *, void *, SpriteFrameView const &, i32, i32);

EC SECTION(".text.f3_0806EFC0") void func_0806EFC0(ScrollScene * self, i32 dx, i32 dy)
{
    i32 y = self->scrollY + dy;
    if (y < 0)
        y = 0;
    else if (y > 0xc000)
        y = 0xc000;
    i32 x = self->scrollX + dx;
    if (x < 0)
        x = 0;
    else if (x > 0x11000)
        x = 0x11000;
    ScrollDisplay * display = HardwareContext_GetDisplayRegisters(self);
    u16 vofs = y / 256;
    u16 hofs = x / 256;
    display->Setbg3Vofs(vofs);
    display->Setbg2Vofs(vofs);
    display->Setbg1Vofs(vofs);
    display->Setbg3Hofs(hofs);
    display->Setbg2Hofs(hofs);
    display->Setbg1Hofs(hofs);
    func_0805E8F0(&self->up);
    func_0805E8F0(&self->down);
    func_0805E8F0(&self->right);
    func_0805E8F0(&self->left);
    void * oam = HardwareContext_GetOamBuffer(self);
    if (y > 0)
        func_08075AE8(&self->renderer, oam, self->up.GetFrame(), 0x74, 0);
    if (y < 0xc000)
        func_08075AE8(&self->renderer, oam, self->down.GetFrame(), 0x74, 0x98);
    if (x < 0x11000)
        func_08075AE8(&self->renderer, oam, self->right.GetFrame(), 0xe8, 0x4c);
    if (x > 0)
        func_08075AE8(&self->renderer, oam, self->left.GetFrame(), 0, 0x4c);
    self->scrollY = y;
    self->scrollX = x;
}

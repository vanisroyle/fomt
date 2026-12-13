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
    inline u32 PaletteIndex();
    inline u32 TileIndex();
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

struct CalendarCursorSprite
{
    union
    {
        u32 attributes;
        struct
        {
            u16 attr0;
            u16 x : 9;
        } position;
    };
    u16 tile;
    u16 value;
};
// Labels are 8-byte records starting at a 2-byte-aligned offset; agbcc pads
// nested structs to 4 bytes, so the first record is spelled out in place.
#define CALENDAR_LABEL_FIELDS(name) \
    i16 name##X; \
    u8 name##Y; \
    i16 name##Tile; \
    u16 name##Priority;
enum { CALENDAR_LABEL_SIZE = 8 };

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
    u8 pad3b;
    CalendarCursorSprite cursor;
    u8 unk44;
    u8 pad45;
    CALENDAR_LABEL_FIELDS(firstLabel)
    u8 otherLabels[0x7f * 8];
    i16 labelCount;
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

struct CalendarOamSprite
{
    u32 y : 8;
    u32 affineMode : 2;
    u32 objectMode : 2;
    u32 mosaic : 1;
    u32 bpp : 1;
    u32 shape : 2;
    u32 x : 9;
    u32 matrix : 3;
    u32 hflip : 1;
    u32 vflip : 1;
    u32 size : 2;
    u32 tile : 10;
    u32 priority : 2;
    u32 palette : 4;
    u32 unused : 16;
};

struct CalendarOamBuffer
{
    u8 count;
    CalendarCursorSprite * Slot(u32 index) { return reinterpret_cast<CalendarCursorSprite *>(reinterpret_cast<u8 *>(this) + (index * 8 + 4)); }
};
// slotRegister pins the destination pointer to the register agbcc originally chose.
#define CALENDAR_PUSH_SPRITE(buffer, attributesValue, tileValue, slotRegister) \
    do \
    { \
        CalendarOamBuffer * oam = (buffer); \
        u32 index = oam->count; \
        if (index <= 0x7f) \
        { \
            register CalendarCursorSprite * slot asm(slotRegister) = oam->Slot(index); \
            slot->attributes = (attributesValue); \
            slot->tile = (tileValue); \
            oam->count = index + 1; \
        } \
    } while (0)

EC u32 ResourceHandle_GetIndex(TileAllocation *, u32);
EC u32 TileHandle_GetTileIndex(TileAllocation *, u32);
inline u32 TileAllocation::PaletteIndex() { return ResourceHandle_GetIndex(this, handle); }
inline u32 TileAllocation::TileIndex() { return TileHandle_GetTileIndex(this, handle); }
EC CalendarOamBuffer * CalendarMenu_GetOamBuffer(CalendarMenu *) asm("HardwareContext_GetOamBuffer");

template <typename T> inline T & LabelField(T & first, i32 offset)
{
    return *reinterpret_cast<T *>(reinterpret_cast<u8 *>(&first) + offset);
}

EC SECTION(".text.f3_0806E7E0") void func_0806E7E0(CalendarMenu * self)
{
    CalendarOamSprite sprite;
    sprite.affineMode = 0;
    sprite.objectMode = 0;
    sprite.bpp = 0;
    sprite.shape = 2;
    sprite.matrix = 0;
    sprite.hflip = 0;
    sprite.vflip = 0;
    sprite.size = 0;
    sprite.palette = (u16) self->palette0.PaletteIndex();
    sprite.unused = 0;
    sprite.mosaic = 1;
    for (i32 i = self->labelCount - 1; i >= 0; i--)
    {
        i32 label = i * CALENDAR_LABEL_SIZE;
        sprite.priority = LabelField(self->firstLabelPriority, label);
        sprite.x = LabelField(self->firstLabelX, label);
        sprite.y = LabelField(self->firstLabelY, label);
        sprite.tile = (u16) (self->tiles0.TileIndex() + LabelField(self->firstLabelTile, label) * 2);
        CALENDAR_PUSH_SPRITE(CalendarMenu_GetOamBuffer(self), *reinterpret_cast<u32 *>(&sprite), reinterpret_cast<u16 *>(&sprite)[2], "r1");
    }
    if (self->unk44)
    {
        CALENDAR_PUSH_SPRITE(CalendarMenu_GetOamBuffer(self), self->cursor.attributes, self->cursor.tile, "r0");
        if (self->row == 0)
        {
            self->cursor.position.x = (self->column * 16 + 0x10);
            CALENDAR_PUSH_SPRITE(CalendarMenu_GetOamBuffer(self), self->cursor.attributes, self->cursor.tile, "r0");
            self->cursor.position.x = (self->column * 16 + 0x20);
            CALENDAR_PUSH_SPRITE(CalendarMenu_GetOamBuffer(self), self->cursor.attributes, self->cursor.tile, "r0");
        }
    }
}

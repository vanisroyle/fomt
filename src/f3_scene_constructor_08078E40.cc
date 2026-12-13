#include "prelude.h"

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_08078E40 constructs a scrolling message-list scene: hardware context
// with key repeat, audio player, cleared message tiles, two sprite animators
// feeding three sprite instances, and three tile-heap/resource-handle pairs
// for the row graphics. The scene kind argument selects the initial list
// configuration: fixed kinds 0x1000-0x1002 clear the mode bytes, anything
// else is a script/message index looked up in gUnk_0810828C.

EC void HardwareContext_InitializeWithKeyRepeat(void *, u32);
EC void AudioPlayer_Initialize(void *, u32);
EC void FillMessageTiles(u32, void *, u32);
EC void func_0805E6CC(void *, void const *);
EC void func_0805E824(void *, void *, u32, u32);
EC void TileHeapOwner_Initialize(void *);
EC u32 TileHandle_Allocate(void *, u32);
EC void ResourceHandles_Initialize(void *);
EC u32 ResourceHandle_Allocate(void *);

EC u8 vtable_unk_080E7BD0[];
EC u8 gUnk_08527094[];
EC u8 gUnk_08728208[];
EC u32 gUnk_0810828C[];

static SECTION(".text.f3_08078E40") void ZeroSpriteWorkArea78E40(u8 * area)
{
    *reinterpret_cast<u16 *>(area + 0x0) = 0;
    *reinterpret_cast<u16 *>(area + 0x2) = 0;
    *reinterpret_cast<u16 *>(area + 0x4) = 0;
    *reinterpret_cast<u16 *>(area + 0x6) = 0;
    *reinterpret_cast<u16 *>(area + 0x8) = 0;
    *reinterpret_cast<u32 *>(area + 0xc) = 0;
    area[0x10] = 0;
    area[0x11] = 0;
    *reinterpret_cast<u32 *>(area + 0x14) = 0;
    area[0x18] = 0;
    area[0x1c] = 0;
}

EC SECTION(".text.f3_08078E40") void * func_08078E40(void * object, void * input, u32 kind)
{
    u8 * self = static_cast<u8 *>(object);
    HardwareContext_InitializeWithKeyRepeat(object, 0x0001001e);
    *reinterpret_cast<u32 *>(self + 4) = reinterpret_cast<u32>(vtable_unk_080E7BD0);
    *reinterpret_cast<void **>(self + 8) = input;
    AudioPlayer_Initialize(self + 0xc, 1);
    FillMessageTiles(0x0002001c, self + 0x14, 0);

    func_0805E6CC(self + 0x714, gUnk_08527094);
    func_0805E6CC(self + 0x744, gUnk_08728208);
    func_0805E824(self + 0x774, self + 0x714, 0, 0x100);
    ZeroSpriteWorkArea78E40(self + 0x788);
    func_0805E824(self + 0x7a8, self + 0x714, 1, 0x100);
    ZeroSpriteWorkArea78E40(self + 0x7bc);
    func_0805E824(self + 0x7dc, self + 0x744, 0, 0x100);
    ZeroSpriteWorkArea78E40(self + 0x7f0);

    TileHeapOwner_Initialize(self + 0x810);
    *reinterpret_cast<u32 *>(self + 0x814) = TileHandle_Allocate(self + 0x810, 4);
    ResourceHandles_Initialize(self + 0x818);
    *reinterpret_cast<u32 *>(self + 0x81c) = ResourceHandle_Allocate(self + 0x818);
    TileHeapOwner_Initialize(self + 0x820);
    *reinterpret_cast<u32 *>(self + 0x824) = TileHandle_Allocate(self + 0x820, 6);
    ResourceHandles_Initialize(self + 0x828);
    *reinterpret_cast<u32 *>(self + 0x82c) = ResourceHandle_Allocate(self + 0x828);
    TileHeapOwner_Initialize(self + 0x830);
    *reinterpret_cast<u32 *>(self + 0x834) = TileHandle_Allocate(self + 0x830, 2);
    ResourceHandles_Initialize(self + 0x838);
    *reinterpret_cast<u32 *>(self + 0x83c) = ResourceHandle_Allocate(self + 0x838);

    *reinterpret_cast<u32 *>(self + 0xa60) = 0;
    *reinterpret_cast<u32 *>(self + 0xa64) = 0;
    *reinterpret_cast<u32 *>(self + 0xa6c) = 0;
    *reinterpret_cast<u16 *>(self + 0x840) = 0;
    *reinterpret_cast<u16 *>(self + 0x842) = 0;
    *reinterpret_cast<u16 *>(self + 0x856) = 0;
    *reinterpret_cast<u32 *>(self + 0x844) = 0;
    *reinterpret_cast<u16 *>(self + 0x84c) = 0;
    *reinterpret_cast<u16 *>(self + 0x84e) = 0;

    if (kind == 0x1000)
    {
        self[0xa56] = 0;
        self[0xa57] = 0;
        *reinterpret_cast<u32 *>(self + 0xa58) = 0;
    }
    else if (kind == 0x1001)
    {
        self[0xa56] = 0;
        self[0xa57] = 1;
        *reinterpret_cast<u32 *>(self + 0xa58) = 0;
    }
    else if (kind == 0x1002)
    {
        self[0xa56] = 0;
        self[0xa57] = 0;
        *reinterpret_cast<u32 *>(self + 0xa58) = 0;
    }
    else
    {
        *reinterpret_cast<u16 *>(self + 0xa70) = kind;
        *reinterpret_cast<u32 *>(self + 0xa5c) = gUnk_0810828C[static_cast<i16>(kind)];
        self[0xa56] = 1;
        self[0xa57] = 1;
        *reinterpret_cast<u32 *>(self + 0xa58) = 7;
    }
    return object;
}

#endif

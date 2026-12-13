#include "prelude.h"

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_08069F14 constructs a message scene: hardware context, two sprite
// animators feeding three instances, a message window created from temporary
// tile/resource pools, two fixed tile/resource pairs, and a bank of ten
// tile-heap/resource-handle pairs which are immediately released and
// reallocated with size order 2. The first word of the input is stolen into
// object+8 (scene-owner transfer); the kind argument selects the initial
// portrait (0 for kind 0, 0xb4 otherwise).

EC void HardwareContext_Initialize(void *);
EC void func_0805E6CC(void *, void const *);
EC void func_0805E824(void *, void *, u32, u32);
EC void TilePool_Initialize(void *);
EC void ResourcePool_Initialize(void *);
EC void CreateMessageWindow(void *, u32, u32, u32, u32, void *, void *);
EC void ResourcePool_Destroy(void *, u32);
EC void TilePool_Destroy(void *, u32);
EC void TileHeapOwner_Initialize(void *);
EC u32 TileHandle_Allocate(void *, u32);
EC void TileHandle_Release(void *, u32);
EC void ResourceHandles_Initialize(void *);
EC u32 ResourceHandle_Allocate(void *);
EC void ResourceHandle_Release(void *, u32);
EC void AudioPlayer_Initialize(void *, u32);
EC void SetMessageWindowPortrait(void *, u32);

EC u8 vtable_unk_080E7AA8[];
EC u8 gUnk_08527094[];
EC u8 gUnk_08728208[];

static SECTION(".text.f3_08069F14") void ZeroSpriteWorkArea69F14(u8 * area)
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

EC SECTION(".text.f3_08069F14") void * func_08069F14(void * object, u32 * input, void * arg3, u32 kind)
{
    u8 * self = static_cast<u8 *>(object);
    HardwareContext_Initialize(object);
    *reinterpret_cast<u32 *>(self + 4) = reinterpret_cast<u32>(vtable_unk_080E7AA8);
    u32 stolen = *input;
    *input = 0;
    *reinterpret_cast<u32 *>(self + 8) = stolen;
    *reinterpret_cast<void **>(self + 0xc) = arg3;
    *reinterpret_cast<u32 *>(self + 0x10) = kind;
    *reinterpret_cast<u32 *>(self + 0x14) = 0;
    *reinterpret_cast<u32 *>(self + 0x18) = 0xffffffff;
    *reinterpret_cast<u32 *>(self + 0x1c) = 0;
    *reinterpret_cast<u16 *>(self + 0x20) = 0;

    func_0805E6CC(self + 0x24, gUnk_08527094);
    func_0805E6CC(self + 0x54, gUnk_08728208);
    *reinterpret_cast<u16 *>(self + 0x84) = 0;
    *reinterpret_cast<u16 *>(self + 0x86) = 0;
    func_0805E824(self + 0x88, self + 0x24, 0, 0x100);
    ZeroSpriteWorkArea69F14(self + 0x9c);
    *reinterpret_cast<u16 *>(self + 0xbc) = 0;
    *reinterpret_cast<u16 *>(self + 0xbe) = 0;
    func_0805E824(self + 0xc0, self + 0x24, 1, 0x100);
    ZeroSpriteWorkArea69F14(self + 0xd4);
    *reinterpret_cast<u16 *>(self + 0xf4) = 0xc;
    *reinterpret_cast<u32 *>(self + 0xf8) = 0x18;
    func_0805E824(self + 0xfc, self + 0x54, 0, 0x100);
    ZeroSpriteWorkArea69F14(self + 0x110);
    self[0x12c] = 1;
    *reinterpret_cast<u32 *>(self + 0x130) = 0;

    u8 tilePool[4];
    u8 resourcePool[4];
    TilePool_Initialize(tilePool);
    ResourcePool_Initialize(resourcePool);
    CreateMessageWindow(self + 0x134, 0, 0x1d, 0, 0, tilePool, resourcePool);
    ResourcePool_Destroy(resourcePool, 2);
    TilePool_Destroy(tilePool, 2);
    *reinterpret_cast<u32 *>(self + 0x138) = 0;

    for (volatile i32 delay = 0xf; delay != -1; delay--)
    {
    }

    *reinterpret_cast<u32 *>(self + 0x3ea0) = 0;
    *reinterpret_cast<u32 *>(self + 0x3fa4) = 0;
    *reinterpret_cast<u32 *>(self + 0x4068) = 0;
    *reinterpret_cast<u32 *>(self + 0x40ac) = 0;

    TileHeapOwner_Initialize(self + 0x40b0);
    *reinterpret_cast<u32 *>(self + 0x40b4) = TileHandle_Allocate(self + 0x40b0, 1);
    ResourceHandles_Initialize(self + 0x40b8);
    *reinterpret_cast<u32 *>(self + 0x40bc) = ResourceHandle_Allocate(self + 0x40b8);
    TileHeapOwner_Initialize(self + 0x40c0);
    *reinterpret_cast<u32 *>(self + 0x40c4) = TileHandle_Allocate(self + 0x40c0, 2);
    ResourceHandles_Initialize(self + 0x40c8);
    *reinterpret_cast<u32 *>(self + 0x40cc) = ResourceHandle_Allocate(self + 0x40c8);

    for (i32 i = 0; i < 10; i++)
    {
        TileHeapOwner_Initialize(self + 0x40d0 + i * 8);
        *reinterpret_cast<u32 *>(self + 0x40d0 + i * 8 + 4) = 0;
    }
    for (i32 i = 0; i < 10; i++)
    {
        ResourceHandles_Initialize(self + 0x4120 + i * 8);
        *reinterpret_cast<u32 *>(self + 0x4120 + i * 8 + 4) = 0;
    }
    AudioPlayer_Initialize(self + 0x4170, 1);
    *reinterpret_cast<u32 *>(self + 0x4174) = 0;

    if (kind == 0)
        SetMessageWindowPortrait(self + 0x134, 0);
    else
        SetMessageWindowPortrait(self + 0x134, 0xb4);

    for (i32 i = 0; i < 10; i++)
    {
        u8 * heap = self + 0x40d0 + i * 8;
        u32 * tileSlot = reinterpret_cast<u32 *>(self + 0x40d4 + i * 8);
        TileHandle_Release(heap, *tileSlot);
        *tileSlot = TileHandle_Allocate(heap, 2);
        u8 * resources = self + 0x4120 + i * 8;
        u32 * resourceSlot = reinterpret_cast<u32 *>(self + 0x4124 + i * 8);
        ResourceHandle_Release(resources, *resourceSlot);
        *resourceSlot = ResourceHandle_Allocate(resources);
    }

    if (*input != 0)
    {
        typedef void (*Cleanup)(u32, u32);
        u32 value = *input;
        Cleanup cleanup = *reinterpret_cast<Cleanup *>(*reinterpret_cast<u32 *>(value) + 8);
        cleanup(value, 3);
    }
    return object;
}

#endif

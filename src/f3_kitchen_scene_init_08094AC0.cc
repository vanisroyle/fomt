#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_08094AC0 constructs the kitchen/cooking scene: initializes the
// inventory context, audio players, four graphics resources, seven
// animator slots, the tile and palette handles, the eight rucksack item
// slots, and builds the kitchen appliance bitmask from the farmhouse.

EC void InventoryMenu_InitializeContext(void *);
EC void AudioPlayer_Initialize(void *, u32);
EC void func_0805E6CC(void *, void const *);
EC void func_0805E824(void *, void *, u32, u32);
EC void TileHeapOwner_Initialize(void *);
EC void TileHandle_Allocate(void *, u32);
EC void ResourceHandles_Initialize(void *);
EC void ResourceHandle_Allocate(void *);
EC void __12RucksackItem(void *);
EC u8 HasKitchenKnife__C9FarmHouse(void *);
EC u8 HasKitchenFryingPan__C9FarmHouse(void *);
EC u8 HasKitchenPot__C9FarmHouse(void *);
EC u8 HasKitchenMixer__C9FarmHouse(void *);
EC u8 HasKitchenWhisk__C9FarmHouse(void *);
EC u8 HasKitchenRollingPin__C9FarmHouse(void *);
EC u8 HasKitchenOven__C9FarmHouse(void *);
EC u8 HasKitchenSeasoningSet__C9FarmHouse(void *);
EC u32 GetSize__C8Rucksack(void *);

EC u8 vtable_unk_080E8230[];
EC u8 vtable_unk_080E823C[];
EC u8 gUnk_08527094[];
EC u8 gUnk_08728208[];
EC u8 gUnk_08754C0C[];
EC u8 gUnk_08754674[];

static SECTION(".text.f3_08094AC0") void SetupAnimator08094AC0(u8 * object, u32 base, u8 * resource, u32 frame)
{
    func_0805E824(object + base, resource, frame, 0x100);
    u8 * state = object + base + 0x14;
    memset(state, 0, 0x14);
    state[0x18] = 0;
    object[base + 0x34] = 0;
}

static SECTION(".text.f3_08094AC0") void ZeroCursor08094AC0(u8 * object, u32 base)
{
    u16 * cursor = reinterpret_cast<u16 *>(object + base);
    cursor[0] = 0;
    cursor[9] &= 0xf000;
    object[base + 0x13] &= ~0x10;
    for (int i = 0; i < 8; i++)
    {
        cursor[2 + i] = 0;
    }
}

EC SECTION(".text.f3_08094AC0") void * func_08094AC0(void * object, void * arg1, u32 arg2)
{
    u8 * self = static_cast<u8 *>(object);

    InventoryMenu_InitializeContext(object);
    *reinterpret_cast<void **>(self + 4) = vtable_unk_080E8230;
    *reinterpret_cast<void **>(self + 0x8c) = arg1;
    AudioPlayer_Initialize(self + 0x90, 0);
    AudioPlayer_Initialize(self + 0x94, 2);

    func_0805E6CC(self + 0x98, gUnk_08527094);
    func_0805E6CC(self + 0xc8, gUnk_08728208);
    func_0805E6CC(self + 0xf8, gUnk_08754C0C);
    func_0805E6CC(self + 0x128, gUnk_08754674);

    SetupAnimator08094AC0(self, 0x158, self + 0x98, 3);
    SetupAnimator08094AC0(self, 0x190, self + 0x98, 2);
    SetupAnimator08094AC0(self, 0x1c8, self + 0x98, 0);
    SetupAnimator08094AC0(self, 0x200, self + 0x98, 1);
    SetupAnimator08094AC0(self, 0x238, self + 0xc8, 0);
    SetupAnimator08094AC0(self, 0x270, self + 0xf8, 1);
    SetupAnimator08094AC0(self, 0x2a8, self + 0x128, 0);

    TileHeapOwner_Initialize(self + 0x2e0);
    TileHandle_Allocate(self + 0x2e0, 2);
    ResourceHandles_Initialize(self + 0x2e8);
    *reinterpret_cast<u32 *>(self + 0x2ec) = 0;
    TileHeapOwner_Initialize(self + 0x2f0);
    TileHandle_Allocate(self + 0x2f0, 2);
    ResourceHandles_Initialize(self + 0x2f8);
    ResourceHandle_Allocate(self + 0x2f8);
    TileHeapOwner_Initialize(self + 0x300);
    TileHandle_Allocate(self + 0x300, 6);
    ResourceHandles_Initialize(self + 0x308);
    *reinterpret_cast<u32 *>(self + 0x30c) = 0;
    TileHeapOwner_Initialize(self + 0x310);
    TileHandle_Allocate(self + 0x310, 4);
    TileHeapOwner_Initialize(self + 0x318);
    TileHandle_Allocate(self + 0x318, 4);
    ResourceHandles_Initialize(self + 0x320);
    *reinterpret_cast<u32 *>(self + 0x324) = 0;
    TileHeapOwner_Initialize(self + 0x328);
    TileHandle_Allocate(self + 0x328, 7);

    ZeroCursor08094AC0(self, 0x334);
    ZeroCursor08094AC0(self, 0x348);

    for (int i = 0; i < 8; i++)
    {
        __12RucksackItem(self + 0x2bb0 + i * 4);
    }

    *reinterpret_cast<void **>(self + 0x33d8) = vtable_unk_080E823C;
    *reinterpret_cast<u16 *>(self + 0x33dc) = 0;
    self[0x33de] = 0;
    self[0x33df] = 0;
    self[0x35e] = static_cast<u8>(arg2);

    u8 * gameState = *reinterpret_cast<u8 **>(self + 0x8c);
    self[0x368] = gameState[0x2c1a];

    u16 applianceMask = 0;
    u8 * farmhouse = gameState + 0x1f4;
    if (HasKitchenKnife__C9FarmHouse(farmhouse) != 0)
    {
        applianceMask |= 1;
    }
    if (HasKitchenFryingPan__C9FarmHouse(farmhouse) != 0)
    {
        applianceMask |= 2;
    }
    if (HasKitchenPot__C9FarmHouse(farmhouse) != 0)
    {
        applianceMask |= 4;
    }
    if (HasKitchenMixer__C9FarmHouse(farmhouse) != 0)
    {
        applianceMask |= 8;
    }
    if (HasKitchenWhisk__C9FarmHouse(farmhouse) != 0)
    {
        applianceMask |= 0x10;
    }
    if (HasKitchenRollingPin__C9FarmHouse(farmhouse) != 0)
    {
        applianceMask |= 0x20;
    }
    if (HasKitchenOven__C9FarmHouse(farmhouse) != 0)
    {
        applianceMask |= 0x40;
    }
    if (HasKitchenSeasoningSet__C9FarmHouse(farmhouse) != 0)
    {
        applianceMask |= 0xf80;
    }
    *reinterpret_cast<u16 *>(self + 0x330) = applianceMask;

    u32 size = GetSize__C8Rucksack(gameState + 0x1c38);
    *reinterpret_cast<u32 *>(self + 0x2ba0) = size;

    for (int i = 0; i < 8; i++)
    {
        __12RucksackItem(self + 0x2bb0 + i * 4);
    }

    memset(self + 0x2ba7, 0, 9);
    *reinterpret_cast<u16 *>(self + 0x33d0) = 0;

    return object;
}

#endif

#include "prelude.h"
#include <string.h>
#include <stdlib.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_080701BC constructs the farm scene: display objects, sprite caches,
// and the actor spawns for the farmer, animals, NPCs and forage obstacles.

EC void HardwareContext_Initialize(void *);
EC void func_080756B0(void *);
EC void func_0805E6CC(void *, void const *);
EC void func_0805E824(void *, void const *, u32, u32);
EC void func_0805E790(void *, void const *, u32);
EC void func_080757E8(void *, void const *);
EC void func_080E2094(void *);
EC void func_0806F168(void *, u32, u32, u32, u32);
EC void func_0806FBA4(void *);
EC void func_0800E924(void *, void const *);
EC u32 func_0800E934(void const *);
EC u32 func_0800E940(void const *);
EC u8 func_0800F190(void const *);
EC u32 func_0800F204(void const *);
EC u32 func_0800F258(void const *);
EC u32 GetId__C7Article(u32);
EC u32 GetFirstSlotWithArticle__C8RucksackUi(void const *, u32);
EC u32 GetFirstSlotWith__C5ShelfUi(void const *, u32);
EC void *GetShelf__9FarmHouse(void const *);
EC void ItemCollection_GetExtraItems(void *, void const *);
EC void GetLocation__C3Npc(void const *, void *);
EC void __5ActorRC5Actor(void *, void const *);
EC u32 GetCapacity__C4Barn(void const *);
EC u32 method_0800D058__C4Barn(void const *);
EC u32 GetCow__C4BarnUi(void const *, u32);
EC u32 GetSheep__C4BarnUi(void const *, u32);
EC u32 GetCapacity__C4Coop(void const *);
EC u32 GetUnkEnt__C4Coop(void const *);
EC u32 GetChicken__C4CoopUi(void const *, u32);
EC u32 GetGrowthStage__C7Chicken(u32);
EC u32 GetEgg__C4CoopUi(void const *, u32);
EC u32 GetMapStateBit(void const *, u32);
EC u32 GetMapForageObstacle(void const *, u32, void *);
EC u32 GetUnkFlag11__C4Farm(void const *);
EC u32 func_0800E324(void *);
EC void *__builtin_new(u32);

EC u8 vtable_unk_080E7AEC[];
EC u8 vtable_unk_080E7AE0[];
EC u8 gUnk_08527094[];
EC u8 gUnk_087537D0[];

EC SECTION(".text.f3_080701BC") void * func_080701BC(void * object, void * gameState, void * chain)
{
    u8 * self = static_cast<u8 *>(object);
    *reinterpret_cast<void **>(self) = vtable_unk_080E7AEC;
    u8 * scene = static_cast<u8 *>(__builtin_new(0x1a0));
    void * next = *reinterpret_cast<void **>(chain);
    *reinterpret_cast<void **>(chain) = 0;

    HardwareContext_Initialize(scene);
    *reinterpret_cast<void **>(scene + 4) = vtable_unk_080E7AE0;
    *reinterpret_cast<void **>(scene + 8) = gameState;
    *reinterpret_cast<void **>(scene + 0xc) = next;
    *reinterpret_cast<u32 *>(scene + 0x10) = 0;
    *reinterpret_cast<u32 *>(scene + 0x14) = 0;
    func_080756B0(scene + 0x18);
    func_0805E6CC(scene + 0x20, gUnk_08527094);
    func_0805E824(scene + 0x50, scene + 0x20, 0, 0x100);
    func_0805E824(scene + 0x64, scene + 0x20, 1, 0x100);
    func_0805E824(scene + 0x78, scene + 0x20, 2, 0x100);
    func_0805E824(scene + 0x8c, scene + 0x20, 3, 0x100);
    func_0805E6CC(scene + 0xa0, gUnk_087537D0);
    *reinterpret_cast<u32 *>(scene + 0xd0) = 0;
    *reinterpret_cast<u32 *>(scene + 0xd4) = 0;
    *reinterpret_cast<u32 *>(scene + 0xdc) = 0;
    for (u32 i = 0; i < 4; i++)
    {
        func_080E2094(scene + 0xe0 + i * 0x30);
    }

    // Preload the sprite caches of both display objects.
    u8 buf[8] = {};
    u32 count = *reinterpret_cast<u16 *>(scene + 0x20 + 0x22);
    for (u32 i = 0; i < count; i++)
    {
        func_0805E790(buf, scene + 0x20, i);
        func_080757E8(scene + 0x18, buf);
    }
    count = *reinterpret_cast<u16 *>(scene + 0xa0 + 0x22);
    for (u32 i = 0; i < count; i++)
    {
        func_0805E790(buf, scene + 0xa0, i);
        func_080757E8(scene + 0x18, buf);
    }

    u8 * state = *reinterpret_cast<u8 **>(scene + 8);
    u8 * farmer = state + 0x1bd8;

    // Decode a packed 6-byte actor location into a spawn.
    u8 location[8] = {};
    u8 packed[8] = {};

    // The farmer.
    func_0800E924(location, farmer);
    memcpy(packed, location, 6);
    {
        u32 x = (((*reinterpret_cast<u16 *>(packed) & 0x3ff) << 6) | (packed[1] >> 2));
        u32 y = (((*reinterpret_cast<u16 *>(packed + 2) & 0x3ff) << 6) | (packed[3] >> 2));
        func_0806F168(scene, x, y, 0, 0);
    }

    // The dog, when its event flag is clear.
    if ((*reinterpret_cast<u8 *>(state + 0x219c) & 0x10) == 0)
    {
        __5ActorRC5Actor(location, state + 0x1c70);
        memcpy(packed, location, 6);
        u32 x = (((*reinterpret_cast<u16 *>(packed) & 0x3ff) << 6) | (packed[1] >> 2));
        u32 y = (((*reinterpret_cast<u16 *>(packed + 2) & 0x3ff) << 6) | (packed[3] >> 2));
        func_0806F168(scene, x, y, 1, 0);
    }

    // Spare items lying on the ground, when the farmer's hands are empty.
    if (func_0800E934(farmer) != 0)
    {
        u8 * hands = farmer + 0x54;
        if (func_0800F190(hands) != 0 || func_0800F204(hands) != 4)
        {
            ItemCollection_GetExtraItems(packed, state + 0xe5);
            func_0806F168(scene, 0, 0, 3, 3);
        }
    }

    // The ball, unless it is stored away.
    if (func_0800E940(farmer) != 0)
    {
        u8 * hands = farmer + 0x54;
        u32 hasBall = 0;
        if (func_0800F190(hands) == 0 && func_0800F204(hands) == 1)
        {
            u8 heldBuf[4] = {};
            *reinterpret_cast<u8 *>(heldBuf) = static_cast<u8>(func_0800F258(hands));
            if (GetId__C7Article(*reinterpret_cast<u8 *>(heldBuf)) == 0x35)
            {
                hasBall = 1;
            }
        }
        if (hasBall == 0 && GetFirstSlotWithArticle__C8RucksackUi(farmer + 0x60, 0x35) < 0)
        {
            void * shelf = GetShelf__9FarmHouse(state + 0xfa);
            if (shelf == 0 || GetFirstSlotWith__C5ShelfUi(shelf, 0x35) < 0)
            {
                memcpy(packed, state + 0x1ccc, 6);
                u32 x = (((*reinterpret_cast<u16 *>(packed) & 0x3ff) << 6) | (packed[1] >> 2));
                u32 y = (((*reinterpret_cast<u16 *>(packed + 2) & 0x3ff) << 6) | (packed[3] >> 2));
                func_0806F168(scene, x, y, 2, 2);
            }
            else
            {
                func_0806F168(scene, 0x1d, 0, 0, 2);
            }
        }
    }

    // Town NPCs present on the farm map.
    for (u32 i = 0; i < 7; i++)
    {
        GetLocation__C3Npc(state + 0x2010 + i * 0x24, location);
        memcpy(packed, location, 6);
        u32 x = (((*reinterpret_cast<u16 *>(packed) & 0x3ff) << 6) | (packed[1] >> 2));
        u32 y = (((*reinterpret_cast<u16 *>(packed + 2) & 0x3ff) << 6) | (packed[3] >> 2));
        func_0806F168(scene, x, y, 0xe, 0);
    }

    // Barn animals.
    {
        u32 capacity = GetCapacity__C4Barn(state + 0x5f0);
        u32 bound = method_0800D058__C4Barn(state + 0x5f0);
        for (u32 slot = 0; slot < capacity && slot < bound; slot++)
        {
            u32 animal = GetCow__C4BarnUi(state + 0x5f0, slot);
            if (animal == 0)
            {
                animal = GetSheep__C4BarnUi(state + 0x5f0, slot);
                if (animal == 0)
                {
                    continue;
                }
            }
            __5ActorRC5Actor(location, reinterpret_cast<void *>(animal));
            memcpy(packed, location, 6);
            u32 x = (((*reinterpret_cast<u16 *>(packed) & 0x3ff) << 6) | (packed[1] >> 2));
            u32 y = (((*reinterpret_cast<u16 *>(packed + 2) & 0x3ff) << 6) | (packed[3] >> 2));
            func_0806F168(scene, x, y, slot + 4, 0);
        }
    }

    // Coop chickens and eggs.
    {
        u32 capacity = GetCapacity__C4Coop(state + 0x410);
        u32 bound = GetUnkEnt__C4Coop(state + 0x410);
        for (u32 slot = 0; slot < capacity && slot < bound; slot++)
        {
            u32 chicken = GetChicken__C4CoopUi(state + 0x410, slot);
            if (chicken != 0 && GetGrowthStage__C7Chicken(chicken) != 0)
            {
                __5ActorRC5Actor(location, reinterpret_cast<void *>(chicken));
                memcpy(packed, location, 6);
                u32 x = (((*reinterpret_cast<u16 *>(packed) & 0x3ff) << 6) | (packed[1] >> 2));
                u32 y = (((*reinterpret_cast<u16 *>(packed + 2) & 0x3ff) << 6) | (packed[3] >> 2));
                func_0806F168(scene, x, y, slot + 8, 0);
            }
            u32 egg = GetEgg__C4CoopUi(state + 0x410, slot);
            if (egg != 0)
            {
                memcpy(packed, reinterpret_cast<void *>(egg), 6);
                u32 x = (((*reinterpret_cast<u16 *>(packed) & 0x3ff) << 6) | (packed[1] >> 2));
                u32 y = (((*reinterpret_cast<u16 *>(packed + 2) & 0x3ff) << 6) | (packed[3] >> 2));
                func_0806F168(scene, x, y, slot + 0xc, 0);
            }
        }
    }

    // The remaining farm animal.
    {
        __5ActorRC5Actor(location, state + 0x34dc);
        memcpy(packed, location, 6);
        u32 x = (((*reinterpret_cast<u16 *>(packed) & 0x3ff) << 6) | (packed[1] >> 2));
        u32 y = (((*reinterpret_cast<u16 *>(packed + 2) & 0x3ff) << 6) | (packed[3] >> 2));
        func_0806F168(scene, x, y, 0x12, 0);
    }

    // Forage obstacles: stumps, rocks and weeds.
    if (func_0800E324(scene) == 0)
    {
        // FIXME: loop bound approximate in the nonmatching transcription
        for (u32 i = 0; i < 0x40; i++)
        {
            if (GetMapStateBit(scene, i) != 0)
            {
                GetMapForageObstacle(scene, i, packed);
                func_0806F168(scene, 0xa, 0x11, 0, 0);
            }
        }
    }

    if (GetUnkFlag11__C4Farm(state + 0x14) != 0)
    {
        func_0806F168(scene, 0x88, 0xb4, 0x12, 0);
    }

    func_0806FBA4(scene);
    return scene;
}

#endif

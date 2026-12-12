#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_809E804.s.
//
// func_080A6660 rebuilds the farm and house maps from the game state:
// applying the upgrade and expansion patches, rendering the crop field,
// the farmhouse furniture and the building doors.

EC void ReloadMapTilemaps(void *);
EC u32 func_0800E324(void *);
EC void ApplyMapPatch(void *, void const *, u32, u32);
EC void ApplySavedMapTilePatch(void *, void const *, u32, u32);
EC void ApplyMapIndexedOverlayPatch(void *, u32);
EC void ApplyMapBuildingDoorPatch(void *, u32);
EC void ApplyFieldPlotToMap(void *, u32, u32, u32);
EC u32 method_0800AF5C__C9FieldPlotPC9FieldPlotT1(void const *, void const *);
EC u8 HasVase__C9FarmHouse(void const *);
EC u8 HasMirror__C9FarmHouse(void const *);
EC u8 HasClock__C9FarmHouse(void const *);
EC void *GetRecordPlayer__C9FarmHouse(void const *);
EC u8 HasAlbum__C12RecordPlayer(void const *);
EC u8 IsIncubatorOccupied__C4CoopUi(void const *, u32);
EC u8 HasKitchen__C9FarmHouse(void const *);
EC u8 HasCarpet__C9FarmHouse(void const *);
EC u8 HasLargeBed__C9FarmHouse(void const *);
EC u8 HasBathroom__C9FarmHouse(void const *);
EC u32 GetFridge__C9FarmHouse(void const *);
EC u32 GetShelf__C9FarmHouse(void const *);
EC u8 HasBushelForEnt__C4CoopUi(void const *, u32);
EC u8 HasBushelForStall__C4BarnUi(void const *, u32);
EC u8 HasBushelForPregnancyStall__C4BarnUi(void const *, u32);
EC void ApplyMapIndexedFixturePatch(void *, u32);
EC u32 GetPregnancyStallCapacity__C4Barn(void const *);
EC u32 GetUpgradeLevel__C4Barn(void const *);
EC u32 GetUpgradeLevel__C4Coop(void const *);
EC u32 GetCapacity__C4Barn(void const *);
EC u32 GetCapacity__C4Coop(void const *);
EC u32 GetUpgradeLevel__C9FarmHouse(void const *);
EC u8 method_0800C5C4__C4Coop(void const *);
EC u8 method_0800CF00__C4Barn(void const *);
EC u8 method_0800CF08__C4Barn(void const *);
EC u32 SaveProgress_GetFlagA(u8 const *);

EC u8 gUnk_08106D34[];
EC u8 gUnk_0810725C[];
EC u8 gUnk_0810730C[];
EC u8 gUnk_08107230[];
EC u8 gUnk_08107204[];
EC u8 gUnk_081072B4[];
EC u8 gUnk_08107288[];
EC u8 gUnk_081072E0[];
EC u8 gUnk_08106D1C[];
EC u8 gUnk_08106D04[];
EC u8 gUnk_08106E0C[];
EC u8 gUnk_08106D7C[];
EC u8 gUnk_08106BB4[];
EC u8 gUnk_08106BCC[];
EC u8 gUnk_08106BE4[];
EC u8 gUnk_08106B54[];
EC u8 gUnk_08106B9C[];
EC u8 gUnk_08106B0C[];
EC u8 gUnk_08106B6C[];
EC u8 gUnk_08106B84[];
EC u8 gUnk_08106C2C[];
EC u8 gUnk_081069D4[];
EC u8 gUnk_08106A04[];
EC u8 gUnk_08106A34[];
EC u8 gUnk_08106A64[];
EC u8 gUnk_08106944[];
EC u8 gUnk_0810695C[];
EC u8 gUnk_08106974[];
EC u8 gUnk_0810698C[];
EC u8 gUnk_081069A4[];
EC u8 gUnk_081069BC[];
EC u8 gUnk_081069EC[];
EC u8 gMapPatch_08106A94[];
EC u8 gMapPatch_08106AC4[];
EC u8 gMapPatch_08106B3C[];
EC u8 gUnk_08106C44[];
EC u8 gUnk_08106C5C[];
EC u8 gUnk_08106CA4[];
EC u8 gUnk_08106D4C[];
EC u8 gUnk_08106D64[];
EC u8 gUnk_08106D94[];
EC u8 gUnk_08106DF4[];
EC u8 gUnk_08106CD4[];

namespace
{

// Decode an event flag field exactly as the assembly does: the byte at
// gameState+offset is shifted left then right (u32 semantics).
inline u32 EventFlag2(u8 const * events, u32 offset, u32 lsl, u32 lsr)
{
    return (events[offset] << lsl) >> lsr;
}

} // namespace

EC SECTION(".text.g1_080A6660") void func_080A6660(void * object)
{
    u8 * self = static_cast<u8 *>(object);

    ReloadMapTilemaps(object);
    u8 * gameState = *reinterpret_cast<u8 **>(self + 0x94);
    u32 season = func_0800E324(gameState + 0x10);
    u32 mapId = *reinterpret_cast<u32 *>(self);
    if (mapId == 0x2d || mapId == 0x2e)
    {
        season = 1;
    }
    else if (mapId == 0x2f)
    {
        season = 3;
    }

    if (mapId == 1)
    {
        // Farm exterior: the upgrade fences and expansions.
        if (EventFlag2(gameState, 0x219c, 25, 30) == 1)
        {
            ApplyMapPatch(object, gUnk_08106D34, 0x17, 0x11);
        }
    }
    else if (mapId == 6)
    {
        // The farmhouse interior upgrade chain.
        if (EventFlag2(gameState, 0x21a9, 30, 30) == 1)
        {
            ApplyMapPatch(object, gUnk_0810725C, 0x13, 0x11);
        }
        if (EventFlag2(gameState, 0x21a0, 30, 30) == 1)
        {
            ApplyMapPatch(object, gUnk_0810730C, 0x16, 0x10);
        }
        if (EventFlag2(gameState, 0x219a, 23, 30) == 1)
        {
            ApplyMapPatch(object, gUnk_08107230, 0x13, 0x11);
        }
        if (EventFlag2(gameState, 0x219b, 26, 30) == 1)
        {
            ApplyMapPatch(object, gUnk_08107230, 0x13, 0x11);
            ApplyMapPatch(object, gUnk_08107204, 0x13, 0xc);
            ApplyMapPatch(object, gUnk_081072B4, 0x11, 0xf);
        }
        if (EventFlag2(gameState, 0x219d, 27, 30) == 1)
        {
            ApplyMapPatch(object, gUnk_08107288, 0x17, 0x17);
        }
        if (EventFlag2(gameState, 0x219e, 29, 30) == 1)
        {
            ApplyMapPatch(object, gUnk_08107204, 0x17, 0xc);
        }
        if (EventFlag2(gameState, 0x21a1, 27, 30) == 1)
        {
            ApplyMapPatch(object, gUnk_08107204, 0x17, 0xc);
            ApplyMapPatch(object, gUnk_081072B4, 0x11, 0xf);
        }
        if (EventFlag2(gameState, 0x21a2, 29, 30) == 1)
        {
            ApplyMapPatch(object, gUnk_08107204, 0x11, 0xc);
            ApplyMapPatch(object, gUnk_081072E0, 0x1b, 0x1a);
            ApplyMapPatch(object, gUnk_08107230, 0x13, 0x11);
        }
        // Farmhouse furniture.
        if (EventFlag2(gameState, 0x2186, 25, 30) == 1)
        {
            ApplyMapPatch(object, gUnk_08106E0C, 0x28, 0x1d);
        }
        ApplySavedMapTilePatch(object, gUnk_08106D04, 0x17, 0);
        // TRANSCRIPTION INCOMPLETE - furniture, doors pending
        // analysis in ~/permutations/080A6660/
    }

    if (mapId == 6)
    {
        // The farmhouse interior: mailbox, then the furniture series whose
        // positions grow with the house upgrade level.
        u8 const * house = gameState + 0x1f4;
        u32 tier = GetUpgradeLevel__C9FarmHouse(house);
        if (tier == 0)
        {
            ApplyMapPatch(object, gMapPatch_08106A94, 0x19, 0xf);
        }
        else if (tier == 1)
        {
            ApplyMapPatch(object, gMapPatch_08106A94, 0x28, 0xf);
        }
        else
        {
            ApplyMapPatch(object, gMapPatch_08106A94, 0x36, 0xf);
        }

        // Furniture positions shift right as the house expands.  The exact
        // coordinates below follow the assembly tables per tier.
        u32 base = 0;
        if (tier == 1)
        {
            base = 0xf;
        }
        else if (tier >= 2)
        {
            base = 0x17;
        }

        if (HasKitchen__C9FarmHouse(house) != 0)
        {
            ApplyMapPatch(object, gUnk_08106B54, tier == 0 ? 2 : 0xa, 1);
        }
        if (GetFridge__C9FarmHouse(house) != 0)
        {
            ApplyMapPatch(object, gMapPatch_08106AC4, tier == 0 ? 0xb : 0x13, 3);
        }
        if (GetShelf__C9FarmHouse(house) != 0)
        {
            ApplyMapPatch(object, gUnk_08106B54, tier == 0 ? 0xf : 0x17, 3);
        }
        if (GetRecordPlayer__C9FarmHouse(house) != 0)
        {
            if (HasAlbum__C12RecordPlayer(GetRecordPlayer__C9FarmHouse(house)) != 0)
            {
                ApplyMapPatch(object, gUnk_08106B0C, 0x10 + base, 0x11);
            }
            else
            {
                ApplyMapPatch(object, gMapPatch_08106B3C, 0x10 + base, 0x11);
            }
        }
        if (HasCarpet__C9FarmHouse(house) != 0)
        {
            ApplyMapPatch(object, gUnk_08106B9C, 0x17 + base, 0xa);
        }
        if (HasVase__C9FarmHouse(house) != 0)
        {
            ApplyMapPatch(object, gUnk_08106BB4, 0x13 + base, 6);
        }
        if (HasMirror__C9FarmHouse(house) != 0)
        {
            ApplyMapPatch(object, gUnk_08106BCC, 8 + base, 2);
        }
        if (HasClock__C9FarmHouse(house) != 0)
        {
            ApplyMapPatch(object, gUnk_08106BE4, 5 + base, 2);
        }
        if (tier >= 2)
        {
            if (HasLargeBed__C9FarmHouse(house) != 0)
            {
                ApplyMapPatch(object, gUnk_08106B84, 0x34, 1);
            }
            if (HasBathroom__C9FarmHouse(house) != 0)
            {
                ApplySavedMapTilePatch(object, gUnk_08106D04, 0xc, 0);
            }
        }
    }

    // The coop: fodder-bushel fixtures and incubator doors.
    {
        u8 const * coop = gameState + 0x410;
        u32 capacity = GetCapacity__C4Coop(coop);
        for (u32 slot = 0; slot < capacity; slot++)
        {
            if (HasBushelForEnt__C4CoopUi(coop, slot) != 0)
            {
                ApplyMapIndexedFixturePatch(object, slot);
            }
        }
        if (method_0800C5C4__C4Coop(coop) != 0)
        {
            ApplyMapPatch(object, gUnk_08106C2C, 0, 0);
        }
        for (u32 door = 0; door < 2; door++)
        {
            if (IsIncubatorOccupied__C4CoopUi(coop, door) != 0)
            {
                ApplyMapBuildingDoorPatch(object, door);
            }
        }
    }

    // Building appearances follow their upgrade levels.
    {
        u32 barnLevel = GetUpgradeLevel__C4Barn(gameState + 0x5f0);
        if (barnLevel == 0)
        {
            ApplyMapPatch(object, gUnk_081069D4, 0x3a, 2);
        }
        else if (barnLevel == 1)
        {
            ApplyMapPatch(object, gUnk_08106A04, 0x3a, 2);
        }
        u32 coopLevel = GetUpgradeLevel__C4Coop(gameState + 0x410);
        if (coopLevel == 0)
        {
            ApplyMapPatch(object, gUnk_08106A34, 0xe, 0x34);
        }
        else if (coopLevel == 1)
        {
            ApplyMapPatch(object, gUnk_08106A64, 0xe, 0x34);
        }
    }

    // The barn: fodder-bushel overlays for the stalls and pregnancy stalls,
    // plus the upgrade additions.
    {
        u8 const * barn = gameState + 0x5f0;
        u32 capacity = GetCapacity__C4Barn(barn);
        for (u32 slot = 0; slot < capacity; slot++)
        {
            if (HasBushelForStall__C4BarnUi(barn, slot) != 0)
            {
                ApplyMapIndexedOverlayPatch(object, slot);
            }
        }
        u32 pregnancyCapacity = GetPregnancyStallCapacity__C4Barn(barn);
        for (u32 slot = 0; slot < pregnancyCapacity; slot++)
        {
            if (HasBushelForPregnancyStall__C4BarnUi(barn, slot) != 0)
            {
                ApplyMapIndexedOverlayPatch(object, slot + 0x10);
            }
        }
    }

    // Barn upgrade additions and the final expansions.
    {
        u8 const * barn = gameState + 0x5f0;
        if (method_0800CF00__C4Barn(barn) != 0)
        {
            ApplyMapPatch(object, gUnk_08106C5C, 0xc, 5);
        }
        if (method_0800CF08__C4Barn(barn) != 0)
        {
            ApplyMapPatch(object, gUnk_08106C44, 8, 5);
        }
    }
    if (SaveProgress_GetFlagA(*reinterpret_cast<u8 **>(self + 0x94)) != 0)
    {
        ApplyMapPatch(object, gUnk_08106D4C, 0x24, 0);
    }

    if (mapId == 1)
    {
        // The crop field: walking the 43-wide plot grid, comparing each plot
        // with the one below it to pick the blending edge tiles.
        u8 * plots = gameState + 0x9dc;
        for (u32 row = 0; row < 0x18; row++)
        {
            u32 tileX = 0x22;
            for (u32 col = 0; col <= 0x2a; col++)
            {
                u8 * plot = plots + (col + row * 0x2b) * 4;
                u8 * below = 0;
                if ((col + (row + 1) * 0x2b) * 4 >= 0 && row + 1 <= 0x18)
                {
                    below = plots + (col + (row + 1) * 0x2b) * 4;
                }
                method_0800AF5C__C9FieldPlotPC9FieldPlotT1(plot, below);
                ApplyFieldPlotToMap(object, tileX, row * 2 + 0x16, reinterpret_cast<u32>(plot));
                tileX += 2;
            }
        }
    }

    (void)season;
}

#endif

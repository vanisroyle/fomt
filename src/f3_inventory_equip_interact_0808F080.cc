#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_0808F080 handles interacting with the equipped-tool slot: moving tools
// between the equipment, the rucksack grid and the tool chest, merging stacks
// of the same tool, swapping otherwise, with the cursed-tool rejection.

EC u8 IsEmpty__C9ToolStack(void const *);
EC u32 GetTool__C9ToolStack(void const *);
EC u32 GetAmount__C9ToolStack(void const *);
EC void AddAmount__9ToolStackUi(void *, u32);
EC void SubtractAmount__9ToolStackUi(void *, u32);
EC void __9ToolStack(void *);
EC u32 GetId__C4Tool(u32);
EC u32 GetIconId__C4Tool(u32);
EC u32 GetInventoryGridCellIndex(void *, u32, u32);
EC void *GetLeftInventoryUiEntry(void *, u32);
EC void *GetLeftInventorySpecialUiEntry(void *);
EC u32 GetUiEntryValue(void *);
EC void InventoryMenu_SetSpecialSlotEntry(void *, u32, u32, u32);
EC void InventoryMenu_SetSlotEntry(void *, u32, u32, u32, u32);
EC void InventoryMenu_SetAnimatedSpecialSlotEntry(void *, void const *, u32, u32);
EC void InventoryMenu_ClearLeftSpecialSlotCount(void *);
EC void ClearInventorySlotCount(void *, u32);
EC void ClearRightInventorySlotCount(void *, u32);
EC void DrawInventorySlotCount(void *, u32, u32);
EC void DrawRightInventorySlotCount(void *, u32, u32);
EC void DrawInventorySpecialSlotCount(void *, u32);
EC u32 GetToolAt__8RucksackUi(void *, u32);
EC void ExtractToolAt__8RucksackUi(void *, u32, void *);
EC void *GetToolStackAt__9ToolChestUi(void *, u32);
EC u8 IsCursedTool(void *, u32);
EC u32 func_0800E550(void *, u32);
EC void SetMessageWindowTextOptions(void *, u32, u32, u32);
EC u32 GetInventoryCursorPage(void *);

EC u8 gUnk_086678A0[];
EC u32 gUnk_08117B10[];

EC SECTION(".text.f3_0808F080") u32 func_0808F080(void * object, u32 slot, u32 cell)
{
    u8 * self = static_cast<u8 *>(object);
    u32 result = 1;

    if (slot == 0)
    {
        return result;
    }

    void * equipped = *reinterpret_cast<void **>(self + 0xfc);
    u8 * rucksack = *reinterpret_cast<u8 **>(self + 0x100);

    if (slot <= 8)
    {
        if (IsEmpty__C9ToolStack(equipped) != 0)
        {
            void * entry = GetLeftInventoryUiEntry(*reinterpret_cast<void **>(self + 0x78), GetInventoryGridCellIndex(object, slot, 0));
            u8 entryCopy[0xc];
            memcpy(entryCopy, entry, 0xc);
            if (*reinterpret_cast<u32 *>(entryCopy + 4) == 0 || *reinterpret_cast<u32 *>(entryCopy + 8) == 0)
            {
                return result;
            }
            InventoryMenu_SetSpecialSlotEntry(*reinterpret_cast<void **>(self + 0x78), *reinterpret_cast<u32 *>(entryCopy + 4), *reinterpret_cast<u32 *>(entryCopy + 8), GetUiEntryValue(entryCopy));
            ClearInventorySlotCount(*reinterpret_cast<void **>(self + 0x78), GetInventoryGridCellIndex(object, slot, 0));
            u8 extracted[4] = {};
            ExtractToolAt__8RucksackUi(rucksack, GetInventoryGridCellIndex(object, slot, 0), extracted);
            memcpy(equipped, extracted, 2);
            return result;
        }

        u8 specialCopy[0xc];
        memcpy(specialCopy, GetLeftInventorySpecialUiEntry(*reinterpret_cast<void **>(self + 0x78)), 0xc);
        u8 slotCopy[0xc];
        memcpy(slotCopy, GetLeftInventoryUiEntry(*reinterpret_cast<void **>(self + 0x78), GetInventoryGridCellIndex(object, slot, 0)), 0xc);

        u8 equippedCopy[4] = {};
        memcpy(equippedCopy, equipped, 2);
        if (IsCursedTool(object, GetTool__C9ToolStack(equippedCopy)) != 0)
        {
            SetMessageWindowTextOptions(self + 0x80, gUnk_08117B10[0], 0, 0);
            *reinterpret_cast<u32 *>(self + 0x108) = result;
            return 0;
        }

        if (*reinterpret_cast<u32 *>(slotCopy + 4) == 0 || *reinterpret_cast<u32 *>(slotCopy + 8) == 0)
        {
            // Empty grid slot: place the equipped tool into it.
            InventoryMenu_ClearLeftSpecialSlotCount(*reinterpret_cast<void **>(self + 0x78));
            InventoryMenu_SetSlotEntry(*reinterpret_cast<void **>(self + 0x78), GetInventoryGridCellIndex(object, slot, 0), *reinterpret_cast<u32 *>(specialCopy + 4), *reinterpret_cast<u32 *>(specialCopy + 8), GetUiEntryValue(specialCopy));
            memcpy(reinterpret_cast<void *>(GetToolAt__8RucksackUi(rucksack, GetInventoryGridCellIndex(object, slot, 0))), equipped, 2);
            u8 empty[4] = {};
            __9ToolStack(empty);
            memcpy(equipped, empty, 2);
            return result;
        }

        u8 gridTool[4] = {};
        memcpy(gridTool, reinterpret_cast<void *>(GetToolAt__8RucksackUi(rucksack, GetInventoryGridCellIndex(object, slot, 0))), 2);
        u8 sameTool = GetId__C4Tool(GetTool__C9ToolStack(equippedCopy)) == GetId__C4Tool(GetTool__C9ToolStack(gridTool));

        if (sameTool)
        {
            u32 room = 0x63 - GetAmount__C9ToolStack(equippedCopy);
            if (room >= GetAmount__C9ToolStack(gridTool))
            {
                AddAmount__9ToolStackUi(equipped, GetAmount__C9ToolStack(gridTool));
                u8 extracted[4] = {};
                ExtractToolAt__8RucksackUi(rucksack, GetInventoryGridCellIndex(object, slot, 0), extracted);
                DrawInventorySpecialSlotCount(*reinterpret_cast<void **>(self + 0x78), GetAmount__C9ToolStack(equipped));
                ClearInventorySlotCount(*reinterpret_cast<void **>(self + 0x78), GetInventoryGridCellIndex(object, slot, 0));
                return result;
            }
            AddAmount__9ToolStackUi(equipped, room);
            SubtractAmount__9ToolStackUi(reinterpret_cast<void *>(GetToolAt__8RucksackUi(rucksack, GetInventoryGridCellIndex(object, slot, 0))), room);
            DrawInventorySpecialSlotCount(*reinterpret_cast<void **>(self + 0x78), GetAmount__C9ToolStack(equipped));
            DrawInventorySlotCount(*reinterpret_cast<void **>(self + 0x78), GetInventoryGridCellIndex(object, slot, 0), GetAmount__C9ToolStack(reinterpret_cast<void *>(GetToolAt__8RucksackUi(rucksack, GetInventoryGridCellIndex(object, slot, 0)))));
            return result;
        }

        // Different tools: swap the equipment with the grid slot.
        InventoryMenu_SetSpecialSlotEntry(*reinterpret_cast<void **>(self + 0x78), *reinterpret_cast<u32 *>(slotCopy + 4), *reinterpret_cast<u32 *>(slotCopy + 8), GetUiEntryValue(slotCopy));
        InventoryMenu_SetSlotEntry(*reinterpret_cast<void **>(self + 0x78), GetInventoryGridCellIndex(object, slot, 0), *reinterpret_cast<u32 *>(specialCopy + 4), *reinterpret_cast<u32 *>(specialCopy + 8), GetUiEntryValue(specialCopy));
        u8 extracted[4] = {};
        ExtractToolAt__8RucksackUi(rucksack, GetInventoryGridCellIndex(object, slot, 0), extracted);
        u8 equippedSave[4] = {};
        memcpy(equippedSave, equipped, 2);
        memcpy(equipped, extracted, 2);
        memcpy(reinterpret_cast<void *>(GetToolAt__8RucksackUi(rucksack, GetInventoryGridCellIndex(object, slot, 0))), equippedSave, 2);
        return result;
    }

    // Right panel: the tool chest.
    u32 chestCell = GetInventoryGridCellIndex(object, slot, cell);
    void * chest = *reinterpret_cast<void **>(self + 0x104);
    u8 chestTool[4] = {};
    memcpy(chestTool, GetToolStackAt__9ToolChestUi(chest, chestCell), 2);

    if (IsEmpty__C9ToolStack(equipped) != 0)
    {
        if (IsEmpty__C9ToolStack(chestTool) != 0)
        {
            return result;
        }
        u32 taken = GetTool__C9ToolStack(chestTool);
        memcpy(equipped, chestTool, 2);
        void * chestStack = GetToolStackAt__9ToolChestUi(chest, chestCell);
        u8 empty[4] = {};
        __9ToolStack(empty);
        memcpy(chestStack, empty, 2);
        u8 toolBuf[4] = {};
        *reinterpret_cast<u8 *>(toolBuf) = static_cast<u8>(func_0800E550(*reinterpret_cast<u8 **>(self + 8) + 0x1bd8, taken));
        u32 icon = static_cast<u16>(GetIconId__C4Tool(*reinterpret_cast<u8 *>(toolBuf)));
        InventoryMenu_SetAnimatedSpecialSlotEntry(*reinterpret_cast<void **>(self + 0x78), gUnk_086678A0, icon, GetAmount__C9ToolStack(chestTool));
        if (*reinterpret_cast<u32 *>(*reinterpret_cast<u8 **>(self + 0x94) + 0xbc) == cell)
        {
            ClearRightInventorySlotCount(*reinterpret_cast<void **>(self + 0x7c), GetInventoryGridCellIndex(object, slot, 0));
        }
        return result;
    }

    u8 equippedCopy2[4] = {};
    memcpy(equippedCopy2, equipped, 2);
    if (IsCursedTool(object, GetTool__C9ToolStack(equippedCopy2)) != 0)
    {
        SetMessageWindowTextOptions(self + 0x80, gUnk_08117B10[0], 0, 0);
        *reinterpret_cast<u32 *>(self + 0x108) = result;
        return 0;
    }

    if (IsEmpty__C9ToolStack(chestTool) != 0)
    {
        // Empty chest slot: move the equipped tool into it.
        memcpy(GetToolStackAt__9ToolChestUi(chest, chestCell), equipped, 2);
        u8 empty[4] = {};
        __9ToolStack(empty);
        memcpy(equipped, empty, 2);
        if (*reinterpret_cast<u32 *>(*reinterpret_cast<u8 **>(self + 0x94) + 0xbc) == cell)
        {
            u32 icon = static_cast<u16>(GetIconId__C4Tool(GetTool__C9ToolStack(equippedCopy2)));
            DrawRightInventorySlotCount(*reinterpret_cast<void **>(self + 0x7c), GetInventoryGridCellIndex(object, slot, 0), GetAmount__C9ToolStack(equippedCopy2));
        }
        return result;
    }

    u8 sameTool2 = GetId__C4Tool(GetTool__C9ToolStack(chestTool)) == GetId__C4Tool(GetTool__C9ToolStack(equippedCopy2));
    if (sameTool2)
    {
        u32 room = 0x63 - GetAmount__C9ToolStack(equippedCopy2);
        if (room >= GetAmount__C9ToolStack(chestTool))
        {
            AddAmount__9ToolStackUi(equipped, GetAmount__C9ToolStack(chestTool));
            void * chestStack = GetToolStackAt__9ToolChestUi(chest, chestCell);
            u8 empty[4] = {};
            __9ToolStack(empty);
            memcpy(chestStack, empty, 2);
            DrawInventorySpecialSlotCount(*reinterpret_cast<void **>(self + 0x78), GetAmount__C9ToolStack(equipped));
            if (*reinterpret_cast<u32 *>(*reinterpret_cast<u8 **>(self + 0x94) + 0xbc) == GetInventoryCursorPage(*reinterpret_cast<void **>(self + 0x90)))
            {
                ClearRightInventorySlotCount(*reinterpret_cast<void **>(self + 0x7c), GetInventoryGridCellIndex(object, slot, 0));
            }
            return result;
        }
        AddAmount__9ToolStackUi(equipped, room);
        SubtractAmount__9ToolStackUi(GetToolStackAt__9ToolChestUi(chest, chestCell), room);
        DrawInventorySpecialSlotCount(*reinterpret_cast<void **>(self + 0x78), GetAmount__C9ToolStack(equipped));
        if (*reinterpret_cast<u32 *>(*reinterpret_cast<u8 **>(self + 0x94) + 0xbc) == GetInventoryCursorPage(*reinterpret_cast<void **>(self + 0x90)))
        {
            DrawRightInventorySlotCount(*reinterpret_cast<void **>(self + 0x7c), GetInventoryGridCellIndex(object, slot, 0), GetAmount__C9ToolStack(GetToolStackAt__9ToolChestUi(chest, chestCell)));
        }
        return result;
    }

    // Different tools: swap with the chest slot, animating both displays.
    u32 chestId = GetTool__C9ToolStack(chestTool);
    u32 equippedId = GetTool__C9ToolStack(equippedCopy2);
    u8 toolBuf2[4] = {};
    *reinterpret_cast<u8 *>(toolBuf2) = static_cast<u8>(func_0800E550(*reinterpret_cast<u8 **>(self + 8) + 0x1bd8, chestId));
    u32 icon = static_cast<u16>(GetIconId__C4Tool(*reinterpret_cast<u8 *>(toolBuf2)));
    InventoryMenu_SetAnimatedSpecialSlotEntry(*reinterpret_cast<void **>(self + 0x78), gUnk_086678A0, icon, GetAmount__C9ToolStack(chestTool));
    if (*reinterpret_cast<u32 *>(*reinterpret_cast<u8 **>(self + 0x94) + 0xbc) == GetInventoryCursorPage(*reinterpret_cast<void **>(self + 0x90)))
    {
        DrawRightInventorySlotCount(*reinterpret_cast<void **>(self + 0x7c), GetInventoryGridCellIndex(object, slot, 0), GetAmount__C9ToolStack(equippedCopy2));
    }
    u8 equippedSave2[4] = {};
    memcpy(equippedSave2, equipped, 2);
    memcpy(equipped, chestTool, 2);
    memcpy(GetToolStackAt__9ToolChestUi(chest, chestCell), equippedSave2, 2);
    return result;
}

#endif

#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_0808AC28 performs the toolbox interaction for one slot: equipping
// tools from the rucksack, merging same-tool stacks up to 99, swapping or
// placing tools, rejecting cursed tools, and moving rucksack items in the
// right panel. Returns nonzero while the menu continues.

EC u32 GetInventoryGridCellIndex(void *, u32, u32);
EC void *GetLeftInventoryUiEntry(void *, u32);
EC void *GetLeftInventorySpecialUiEntry(void *);
EC void *GetRightInventoryUiEntry(void *, u32);
EC void *GetRightInventorySpecialUiEntry(void *);
EC u32 GetUiEntryValue(void *);
EC void InventoryMenu_SetSpecialSlotEntry(void *, u32, u32, u32);
EC void InventoryMenu_SetSlotEntry(void *, u32, u32, u32, u32);
EC void InventoryMenu_SetResourceSpecialSlotEntry(void *, u32, u32, u32);
EC void InventoryMenu_SetResourceSlotEntry(void *, u32, u32, u32, u32);
EC void InventoryMenu_ClearLeftSpecialSlotCount(void *);
EC void InventoryMenu_ClearRightSpecialSlotCount(void *);
EC void ClearInventorySlotCount(void *, u32);
EC void ClearRightInventorySlotCount(void *, u32);
EC void DrawInventorySlotCount(void *, u32, u32);
EC void DrawInventorySpecialSlotCount(void *, u32);
EC u8 IsEmpty__C9ToolStack(void const *);
EC u32 GetTool__C9ToolStack(void const *);
EC u32 GetAmount__C9ToolStack(void const *);
EC void AddAmount__9ToolStackUi(void *, u32);
EC void SubtractAmount__9ToolStackUi(void *, u32);
EC void __9ToolStack(void *);
EC void ExtractToolAt__8RucksackUi(void *, void *, u32);
EC void ExtractItemAt__8RucksackUi(void *, void *, u32);
EC void *GetToolAt__8RucksackUi(void *, u32);
EC void *GetItemAt__8RucksackUi(void *, u32);
EC u8 IsCursedTool(void *, u32);
EC u32 GetId__C4Tool(u32);
EC u8 func_0800F190(void *);
EC u32 func_0800F204(void *);
EC void func_0800F294(void *, void *);
EC void func_0800F390(void *);
EC void func_0800F418(void *, u32);
EC void SetMessageWindowTextOptions(void *, u32, u32, u32);

EC u32 gUnk_08117B10[];

EC SECTION(".text.f3_0808AC28") u8 func_0808AC28(void * object, u32 slot)
{
    u8 * self = static_cast<u8 *>(object);
    u8 result = 1;

    if (slot == 9 || slot == 0)
    {
        return result;
    }

    u8 * equipped = *reinterpret_cast<u8 **>(self + 0xfc);
    u8 * held = *reinterpret_cast<u8 **>(self + 0x100);
    u8 * rucksack = *reinterpret_cast<u8 **>(self + 0x104);
    void * leftPanel = *reinterpret_cast<void **>(self + 0x78);
    void * rightPanel = *reinterpret_cast<void **>(self + 0x7c);

    if (slot <= 8)
    {
        if (IsEmpty__C9ToolStack(equipped) != 0)
        {
            // No tool equipped: pick up the slot tool.
            u32 entry[3];
            void * ui = GetLeftInventoryUiEntry(leftPanel, GetInventoryGridCellIndex(object, slot, 0));
            memcpy(entry, ui, sizeof(entry));
            bool blocked = entry[1] == 0 || entry[2] == 0;
            if (blocked)
            {
                return result;
            }
            InventoryMenu_SetSpecialSlotEntry(leftPanel, entry[1], entry[2], GetUiEntryValue(entry));
            ClearInventorySlotCount(leftPanel, GetInventoryGridCellIndex(object, slot, 0));
            u32 extracted[4] = {};
            ExtractToolAt__8RucksackUi(extracted, rucksack, GetInventoryGridCellIndex(object, slot, 0));
            memcpy(equipped, extracted, 2);
            return result;
        }

        u32 special[3];
        void * sp = GetLeftInventorySpecialUiEntry(leftPanel);
        memcpy(special, sp, sizeof(special));
        u32 entry[3];
        void * ui = GetLeftInventoryUiEntry(leftPanel, GetInventoryGridCellIndex(object, slot, 0));
        memcpy(entry, ui, sizeof(entry));

        u32 equippedCopy[2];
        memcpy(equippedCopy, equipped, 2);

        if (IsCursedTool(object, GetTool__C9ToolStack(equippedCopy)) != 0)
        {
            SetMessageWindowTextOptions(self + 0x80, gUnk_08117B10[0], 0, 0);
            *reinterpret_cast<u32 *>(self + 0x108) = 2;
            return 0;
        }

        bool blocked = entry[1] == 0 || entry[2] == 0;
        if (!blocked)
        {
            // Occupied slot: merge matching tools, otherwise swap.
            u32 slotTool[2];
            memcpy(slotTool, GetToolAt__8RucksackUi(rucksack, GetInventoryGridCellIndex(object, slot, 0)), 2);
            bool same = GetId__C4Tool(GetTool__C9ToolStack(equippedCopy)) == GetId__C4Tool(GetTool__C9ToolStack(slotTool));
            if (same)
            {
                u32 room = 0x63 - GetAmount__C9ToolStack(equippedCopy);
                if (room >= GetAmount__C9ToolStack(slotTool))
                {
                    AddAmount__9ToolStackUi(equipped, GetAmount__C9ToolStack(slotTool));
                    u32 extracted[4] = {};
                    ExtractToolAt__8RucksackUi(extracted, rucksack, GetInventoryGridCellIndex(object, slot, 0));
                    DrawInventorySpecialSlotCount(leftPanel, GetAmount__C9ToolStack(equipped));
                    ClearInventorySlotCount(leftPanel, GetInventoryGridCellIndex(object, slot, 0));
                    return result;
                }
                AddAmount__9ToolStackUi(equipped, room);
                SubtractAmount__9ToolStackUi(GetToolAt__8RucksackUi(rucksack, GetInventoryGridCellIndex(object, slot, 0)), room);
                DrawInventorySpecialSlotCount(leftPanel, GetAmount__C9ToolStack(equipped));
                DrawInventorySlotCount(leftPanel, GetInventoryGridCellIndex(object, slot, 0), GetAmount__C9ToolStack(GetToolAt__8RucksackUi(rucksack, GetInventoryGridCellIndex(object, slot, 0))));
                return result;
            }

            InventoryMenu_SetSpecialSlotEntry(leftPanel, entry[1], entry[2], GetUiEntryValue(slotTool));
            InventoryMenu_SetSlotEntry(leftPanel, GetInventoryGridCellIndex(object, slot, 0), special[0], special[1], GetUiEntryValue(entry));
            u32 extracted[4] = {};
            ExtractToolAt__8RucksackUi(extracted, rucksack, GetInventoryGridCellIndex(object, slot, 0));
            memcpy(equipped, extracted, 2);
            memcpy(GetToolAt__8RucksackUi(rucksack, GetInventoryGridCellIndex(object, slot, 0)), equippedCopy, 2);
            return result;
        }

        // Empty slot: place the equipped tool into it.
        InventoryMenu_ClearLeftSpecialSlotCount(leftPanel);
        InventoryMenu_SetSlotEntry(leftPanel, GetInventoryGridCellIndex(object, slot, 0), entry[1], entry[2], GetUiEntryValue(entry));
        memcpy(GetToolAt__8RucksackUi(rucksack, GetInventoryGridCellIndex(object, slot, 0)), equipped, 2);
        u32 reset[2];
        __9ToolStack(reset);
        memcpy(equipped, reset, 2);
        return result;
    }

    // Right panel: move rucksack items.
    if (func_0800F190(held) != 0)
    {
        u32 entry[3];
        void * ui = GetRightInventoryUiEntry(rightPanel, GetInventoryGridCellIndex(object, slot, 0));
        memcpy(entry, ui, sizeof(entry));
        bool blocked = entry[1] == 0 || entry[2] == 0;
        if (blocked)
        {
            return result;
        }
        InventoryMenu_SetResourceSpecialSlotEntry(rightPanel, entry[1], entry[2], 1);
        ClearRightInventorySlotCount(rightPanel, GetInventoryGridCellIndex(object, slot, 0));
        u32 extracted[4] = {};
        ExtractItemAt__8RucksackUi(extracted, rucksack, GetInventoryGridCellIndex(object, slot, 0));
        func_0800F418(held, extracted[0]);
        return result;
    }

    switch (func_0800F204(held))
    {
    case 0:
    case 1:
    {
        u32 entry[3];
        void * ui = GetRightInventoryUiEntry(rightPanel, GetInventoryGridCellIndex(object, slot, 0));
        memcpy(entry, ui, sizeof(entry));
        u32 special[3];
        void * sp = GetRightInventorySpecialUiEntry(rightPanel);
        memcpy(special, sp, sizeof(special));
        bool blocked = entry[1] == 0 || entry[2] == 0;
        if (!blocked)
        {
            InventoryMenu_SetResourceSpecialSlotEntry(rightPanel, entry[1], entry[2], 1);
            InventoryMenu_SetResourceSlotEntry(rightPanel, GetInventoryGridCellIndex(object, slot, 0), special[1], special[2], 1);
            u32 extracted[4] = {};
            func_0800F294(extracted, held);
            func_0800F390(held);
            u32 slotItem[4] = {};
            ExtractItemAt__8RucksackUi(slotItem, rucksack, GetInventoryGridCellIndex(object, slot, 0));
            void * target = GetItemAt__8RucksackUi(rucksack, GetInventoryGridCellIndex(object, slot, 0));
            *reinterpret_cast<u32 *>(target) = extracted[0];
            func_0800F418(held, slotItem[0]);
            return result;
        }
        InventoryMenu_ClearRightSpecialSlotCount(rightPanel);
        InventoryMenu_SetResourceSlotEntry(rightPanel, GetInventoryGridCellIndex(object, slot, 0), special[1], special[2], 1);
        u32 extracted[4] = {};
        func_0800F294(extracted, held);
        func_0800F390(held);
        void * target = GetItemAt__8RucksackUi(rucksack, GetInventoryGridCellIndex(object, slot, 0));
        *reinterpret_cast<u32 *>(target) = extracted[0];
        return result;
    }
    case 2:
    case 3:
    case 4:
        return 0;
    default:
        return result;
    }
}

#endif

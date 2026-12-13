#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_0808B16C handles inventory grid interactions: moving tools and items
// between the equipped slot, the rucksack grid and the side panels, with
// stack merging capped at 99 and cursed tools locked in place.

EC u8 IsEmpty__C9ToolStack(void const *);
EC u32 GetTool__C9ToolStack(void const *);
EC u32 GetId__C4Tool(u32);
EC u32 GetAmount__C9ToolStack(void const *);
EC void AddAmount__9ToolStackUi(void *, u32);
EC void SubtractAmount__9ToolStackUi(void *, u32);
EC void __9ToolStack(void *);
EC void __12RucksackItem(void *);
EC u8 IsEmpty__C12RucksackItem(void const *);
EC void *GetToolAt__8RucksackUi(void *, u32);
EC void *GetItemAt__8RucksackUi(void *, u32);
EC void *ExtractToolAt__8RucksackUi(void *, u32);
EC u32 GetInventoryGridCellIndex(void *, u32, u32);
EC void *GetLeftInventoryUiEntry(void *, u32);
EC void *GetRightInventoryUiEntry(void *, u32);
EC void *GetLeftInventorySpecialUiEntry(void *);
EC u32 GetUiEntryValue(void const *);
EC void InventoryMenu_SetSpecialSlotEntry(void *, u32);
EC void InventoryMenu_SetSlotEntry(void *, u32, u32);
EC void InventoryMenu_SetResourceSlotEntry(void *, u32, u32);
EC void ClearInventorySlotCount(void *, u32);
EC void ClearRightInventorySlotCount(void *, u32);
EC void DrawInventorySlotCount(void *, u32, u32);
EC void DrawInventorySpecialSlotCount(void *, u32);
EC void InventoryMenu_ClearLeftSpecialSlotCount(void *);
EC u32 IsCursedTool(u32);
EC void SetMessageWindowTextOptions(void *, u32);
EC u32 func_0808AC28(void *, u32, u32);

EC SECTION(".text.f3_0808B16C") u32 func_0808B16C(void * object, u32 slot, u32 panel)
{
    u8 * self = static_cast<u8 *>(object);
    u32 result = 1;
    u8 * gameState = *reinterpret_cast<u8 **>(self + 8);
    u8 * rucksack = gameState + 0x1c38;
    void * equipped = self + 0xfc;

    if (slot == 0 || slot == 9)
    {
        return func_0808AC28(object, slot, panel);
    }

    if (panel == 0)
    {
        // Left panel: the tool grid and the equipped slot.
        if (IsEmpty__C9ToolStack(equipped) != 0)
        {
            u8 * leftPanel = *reinterpret_cast<u8 **>(self + 0x78);
            u32 cell = GetInventoryGridCellIndex(object, slot, 0);
            void * entry = GetLeftInventoryUiEntry(leftPanel, cell);
            u32 entryBuf[3] = {};
            memcpy(entryBuf, entry, 12);
            if (entryBuf[1] == 0 || entryBuf[2] == 0)
            {
                return result;
            }
            InventoryMenu_SetSpecialSlotEntry(object, GetUiEntryValue(entry));
            u32 gridCell = GetInventoryGridCellIndex(object, slot, 0);
            ClearInventorySlotCount(object, gridCell);
            u32 rucksackCell = GetInventoryGridCellIndex(object, slot, 0x82);
            void * extracted = ExtractToolAt__8RucksackUi(rucksack, rucksackCell);
            memcpy(equipped, extracted, 4);
            return result;
        }

        void * specialEntry = GetLeftInventorySpecialUiEntry(*reinterpret_cast<u8 **>(self + 0x78));
        u32 cell = GetInventoryGridCellIndex(object, slot, 0);
        void * entry = GetLeftInventoryUiEntry(*reinterpret_cast<u8 **>(self + 0x78), cell);
        u32 entryBuf[3] = {};
        memcpy(entryBuf, entry, 12);
        u8 toolBuf[4] = {};
        *reinterpret_cast<u8 *>(toolBuf) = static_cast<u8>(GetTool__C9ToolStack(equipped));
        if (IsCursedTool(GetId__C4Tool(*reinterpret_cast<u8 *>(toolBuf))) != 0)
        {
            SetMessageWindowTextOptions(object, 0);
            return 0;
        }
        if (entryBuf[1] == 0 || entryBuf[2] == 0)
        {
            // Empty grid cell: move the equipped tool into it.
            InventoryMenu_ClearLeftSpecialSlotCount(object);
            u32 gridCell = GetInventoryGridCellIndex(object, slot, 0);
            InventoryMenu_SetSlotEntry(object, gridCell, GetUiEntryValue(entry));
            u32 rucksackCell = GetInventoryGridCellIndex(object, slot, 0x82);
            void * grid = GetToolAt__8RucksackUi(rucksack, rucksackCell);
            memcpy(grid, equipped, 4);
            __9ToolStack(equipped);
            return result;
        }

        u32 rucksackCell = GetInventoryGridCellIndex(object, slot, 0x82);
        void * grid = GetToolAt__8RucksackUi(rucksack, rucksackCell);
        u8 gridBuf[4] = {};
        memcpy(gridBuf, grid, 4);
        u8 gridTool[4] = {};
        *reinterpret_cast<u8 *>(gridTool) = static_cast<u8>(GetTool__C9ToolStack(gridBuf));
        u32 gridId = GetId__C4Tool(*reinterpret_cast<u8 *>(gridTool));
        u8 handTool[4] = {};
        *reinterpret_cast<u8 *>(handTool) = static_cast<u8>(GetTool__C9ToolStack(equipped));
        u32 handId = GetId__C4Tool(*reinterpret_cast<u8 *>(handTool));

        if (gridId == handId)
        {
            // Same tool: merge the stacks, capping at 99.
            u32 gridAmount = GetAmount__C9ToolStack(gridBuf);
            u32 handAmount = GetAmount__C9ToolStack(equipped);
            if (gridAmount + handAmount > 0x63)
            {
                u32 cell2 = GetInventoryGridCellIndex(object, slot, 0x82);
                void * grid2 = GetToolAt__8RucksackUi(rucksack, cell2);
                u32 space = 0x63 - GetAmount__C9ToolStack(grid2);
                AddAmount__9ToolStackUi(grid2, space);
                SubtractAmount__9ToolStackUi(equipped, space);
                DrawInventorySpecialSlotCount(object, GetAmount__C9ToolStack(equipped));
                u32 cell3 = GetInventoryGridCellIndex(object, slot, 0x82);
                void * grid3 = GetToolAt__8RucksackUi(rucksack, cell3);
                DrawInventorySlotCount(object, GetInventoryGridCellIndex(object, slot, 0), GetAmount__C9ToolStack(grid3));
            }
            else
            {
                u32 cell2 = GetInventoryGridCellIndex(object, slot, 0x82);
                void * grid2 = GetToolAt__8RucksackUi(rucksack, cell2);
                AddAmount__9ToolStackUi(grid2, GetAmount__C9ToolStack(equipped));
                __9ToolStack(equipped);
                memcpy(equipped, grid2, 0);
                u32 cell3 = GetInventoryGridCellIndex(object, slot, 0x82);
                void * grid3 = GetToolAt__8RucksackUi(rucksack, cell3);
                DrawInventorySlotCount(object, GetInventoryGridCellIndex(object, slot, 0), GetAmount__C9ToolStack(grid3));
                InventoryMenu_ClearLeftSpecialSlotCount(object);
            }
            return result;
        }

        // Different tools: swap equipped with the grid slot.
        InventoryMenu_SetSpecialSlotEntry(object, GetUiEntryValue(entry));
        u32 gridCell = GetInventoryGridCellIndex(object, slot, 0);
        InventoryMenu_SetSlotEntry(object, gridCell, GetUiEntryValue(specialEntry));
        u32 swapCell = GetInventoryGridCellIndex(object, slot, 0x82);
        void * gridSlot = ExtractToolAt__8RucksackUi(rucksack, swapCell);
        u8 swapBuf[4] = {};
        memcpy(swapBuf, gridSlot, 4);
        u32 finalCell = GetInventoryGridCellIndex(object, slot, 0x82);
        void * finalGrid = GetToolAt__8RucksackUi(rucksack, finalCell);
        memcpy(finalGrid, equipped, 4);
        memcpy(equipped, swapBuf, 4);
        return result;
    }

    if (slot == 9)
    {
        return func_0808AC28(object, slot, panel);
    }
    if (panel <= 8)
    {
        // Right panel: moving tools within the rucksack grid.
        u32 rucksackCell = GetInventoryGridCellIndex(object, slot, 0x82);
        void * grid = GetToolAt__8RucksackUi(rucksack, rucksackCell);
        u8 gridBuf[4] = {};
        memcpy(gridBuf, grid, 4);
        u32 cell = GetInventoryGridCellIndex(object, slot, 0x82);
        void * grid2 = GetToolAt__8RucksackUi(rucksack, cell);
        u8 gridBuf2[4] = {};
        memcpy(gridBuf2, grid2, 4);
        void * entry = GetLeftInventoryUiEntry(*reinterpret_cast<u8 **>(self + 0x78), GetInventoryGridCellIndex(object, slot, 0));
        void * entry2 = GetLeftInventoryUiEntry(*reinterpret_cast<u8 **>(self + 0x78), GetInventoryGridCellIndex(object, panel, 0));

        u8 srcEmpty = IsEmpty__C9ToolStack(gridBuf);
        u8 dstEmpty = IsEmpty__C9ToolStack(gridBuf2);
        if (srcEmpty != 0 && dstEmpty != 0)
        {
            return result;
        }
        if (dstEmpty != 0)
        {
            // Move the tool into the empty slot.
            memcpy(GetToolAt__8RucksackUi(rucksack, GetInventoryGridCellIndex(object, panel, 0x82)), gridBuf, 4);
            void * cleared = ExtractToolAt__8RucksackUi(rucksack, GetInventoryGridCellIndex(object, slot, 0x82));
            ClearInventorySlotCount(object, GetInventoryGridCellIndex(object, slot, 0));
            InventoryMenu_SetSlotEntry(object, GetInventoryGridCellIndex(object, panel, 0), GetUiEntryValue(entry));
            return result;
        }
        if (srcEmpty != 0)
        {
            memcpy(GetToolAt__8RucksackUi(rucksack, GetInventoryGridCellIndex(object, slot, 0x82)), gridBuf2, 4);
            void * cleared = ExtractToolAt__8RucksackUi(rucksack, GetInventoryGridCellIndex(object, panel, 0x82));
            ClearInventorySlotCount(object, GetInventoryGridCellIndex(object, panel, 0));
            InventoryMenu_SetSlotEntry(object, GetInventoryGridCellIndex(object, slot, 0), GetUiEntryValue(entry2));
            return result;
        }

        // Both occupied: merge identical tools or swap them.
        u8 toolA[4] = {};
        *reinterpret_cast<u8 *>(toolA) = static_cast<u8>(GetTool__C9ToolStack(gridBuf));
        u32 idA = GetId__C4Tool(*reinterpret_cast<u8 *>(toolA));
        u8 toolB[4] = {};
        *reinterpret_cast<u8 *>(toolB) = static_cast<u8>(GetTool__C9ToolStack(gridBuf2));
        u32 idB = GetId__C4Tool(*reinterpret_cast<u8 *>(toolB));
        if (idA == idB)
        {
            u32 amountA = GetAmount__C9ToolStack(gridBuf);
            u32 amountB = GetAmount__C9ToolStack(gridBuf2);
            if (amountA + amountB > 0x63)
            {
                void * g1 = GetToolAt__8RucksackUi(rucksack, GetInventoryGridCellIndex(object, panel, 0x82));
                u32 space = 0x63 - GetAmount__C9ToolStack(g1);
                AddAmount__9ToolStackUi(g1, space);
                void * g2 = GetToolAt__8RucksackUi(rucksack, GetInventoryGridCellIndex(object, slot, 0x82));
                SubtractAmount__9ToolStackUi(g2, space);
                void * g3 = GetToolAt__8RucksackUi(rucksack, GetInventoryGridCellIndex(object, slot, 0x82));
                DrawInventorySlotCount(object, GetInventoryGridCellIndex(object, slot, 0), GetAmount__C9ToolStack(g3));
                void * g4 = GetToolAt__8RucksackUi(rucksack, GetInventoryGridCellIndex(object, panel, 0x82));
                DrawInventorySlotCount(object, GetInventoryGridCellIndex(object, panel, 0), GetAmount__C9ToolStack(g4));
            }
            else
            {
                void * g1 = GetToolAt__8RucksackUi(rucksack, GetInventoryGridCellIndex(object, panel, 0x82));
                AddAmount__9ToolStackUi(g1, amountA);
                void * g2 = GetToolAt__8RucksackUi(rucksack, GetInventoryGridCellIndex(object, slot, 0x82));
                __9ToolStack(g2);
                u8 emptyTool[4] = {};
                memcpy(g2, emptyTool, 4);
                void * g3 = GetToolAt__8RucksackUi(rucksack, GetInventoryGridCellIndex(object, panel, 0x82));
                DrawInventorySlotCount(object, GetInventoryGridCellIndex(object, panel, 0), GetAmount__C9ToolStack(g3));
                ClearInventorySlotCount(object, GetInventoryGridCellIndex(object, slot, 0));
            }
            return result;
        }

        // Swap the two slots.
        memcpy(GetToolAt__8RucksackUi(rucksack, GetInventoryGridCellIndex(object, slot, 0x82)), gridBuf2, 4);
        memcpy(GetToolAt__8RucksackUi(rucksack, GetInventoryGridCellIndex(object, panel, 0x82)), gridBuf, 4);
        InventoryMenu_SetSlotEntry(object, GetInventoryGridCellIndex(object, slot, 0), GetUiEntryValue(entry2));
        InventoryMenu_SetSlotEntry(object, GetInventoryGridCellIndex(object, panel, 0), GetUiEntryValue(entry));
        return result;
    }

    // Item grid: rucksack items (not tools) moving between panels.
    {
        void * entryA = GetRightInventoryUiEntry(*reinterpret_cast<u8 **>(self + 0x7c), GetInventoryGridCellIndex(object, slot, 0));
        void * entryB = GetRightInventoryUiEntry(*reinterpret_cast<u8 **>(self + 0x7c), GetInventoryGridCellIndex(object, panel, 0));
        void * itemA = GetItemAt__8RucksackUi(rucksack, GetInventoryGridCellIndex(object, slot, 0x82));
        void * itemB = GetItemAt__8RucksackUi(rucksack, GetInventoryGridCellIndex(object, panel, 0x82));
        u8 bufA[4] = {};
        memcpy(bufA, itemA, 4);
        u8 bufB[4] = {};
        memcpy(bufB, itemB, 4);

        u8 emptyA = IsEmpty__C12RucksackItem(bufA);
        u8 emptyB = IsEmpty__C12RucksackItem(bufB);
        if (emptyA != 0 && emptyB != 0)
        {
            return result;
        }
        if (emptyB != 0)
        {
            memcpy(GetItemAt__8RucksackUi(rucksack, GetInventoryGridCellIndex(object, panel, 0x82)), bufA, 4);
            u8 emptyItem[4] = {};
            __12RucksackItem(emptyItem);
            memcpy(GetItemAt__8RucksackUi(rucksack, GetInventoryGridCellIndex(object, slot, 0x82)), emptyItem, 4);
            InventoryMenu_SetResourceSlotEntry(object, GetInventoryGridCellIndex(object, panel, 0), GetUiEntryValue(entryA));
            ClearRightInventorySlotCount(object, GetInventoryGridCellIndex(object, slot, 0));
            return result;
        }
        if (emptyA != 0)
        {
            memcpy(GetItemAt__8RucksackUi(rucksack, GetInventoryGridCellIndex(object, slot, 0x82)), bufB, 4);
            u8 emptyItem[4] = {};
            __12RucksackItem(emptyItem);
            memcpy(GetItemAt__8RucksackUi(rucksack, GetInventoryGridCellIndex(object, panel, 0x82)), emptyItem, 4);
            InventoryMenu_SetResourceSlotEntry(object, GetInventoryGridCellIndex(object, slot, 0), GetUiEntryValue(entryB));
            ClearRightInventorySlotCount(object, GetInventoryGridCellIndex(object, panel, 0));
            return result;
        }

        // Both occupied: swap the items.
        memcpy(GetItemAt__8RucksackUi(rucksack, GetInventoryGridCellIndex(object, slot, 0x82)), bufB, 4);
        memcpy(GetItemAt__8RucksackUi(rucksack, GetInventoryGridCellIndex(object, panel, 0x82)), bufA, 4);
        InventoryMenu_SetResourceSlotEntry(object, GetInventoryGridCellIndex(object, slot, 0), GetUiEntryValue(entryB));
        InventoryMenu_SetResourceSlotEntry(object, GetInventoryGridCellIndex(object, panel, 0), GetUiEntryValue(entryA));
        return result;
    }
}

#endif

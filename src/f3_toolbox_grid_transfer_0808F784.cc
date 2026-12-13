#include "prelude.h"

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: compressed structure; matching build uses the original
// assembly in asm/code_0803EE94.s.
//
// func_0808F784 is the tool chest grid transfer interaction: the
// A-button logic moving tools between the rucksack grid and the tool
// chest. Same quadrant family as the fridge/shelf transfers: an
// in-rucksack slot swap, a chest pick up, or a rucksack-to-chest
// placement.
//
// Tool-specific semantics in the original's operation order:
//   - cursed tools refuse to move: the cursor stack's tool is checked
//     with IsCursedTool and the path exits through the message window
//     text update;
//   - identical tool ids merge their charge amounts with
//     AddAmount/SubtractAmount pairs, redrawing the slot count on the
//     side that changed (DrawInventorySlotCount on the rucksack page,
//     DrawRightInventorySlotCount on the chest page);
//   - wholesale moves use ExtractToolAt to lift the tool out of the
//     rucksack slot and InventoryMenu_SetSlotEntry to drop it into the
//     destination, clearing the source slot count;
//   - empty/empty combinations short-circuit to the shared tail.
//
// The transcription keeps the operation sequences faithful; the grid
// coordinate arithmetic of GetInventoryGridCellIndex is compressed
// into the CursorCell helper.

EC u32 GetInventoryCursorPage(void *);
EC u32 GetInventoryGridCellIndex(void *, u32);
EC void * GetLeftInventoryUiEntry(void *, u32);
EC void * GetRightInventoryUiEntry(void *, u32);
EC void * GetLeftInventorySpecialUiEntry(void *, u32);
EC void * GetToolAt__8RucksackUi(void *, u32);
EC void * ExtractToolAt__8RucksackUi(void *, u32);
EC void * GetToolStackAt__9ToolChestUi(void *, u32);
EC u32 IsEmpty__C9ToolStack(void const *);
EC void * GetTool__C9ToolStack(void *);
EC u32 GetId__C4Tool(void const *);
EC u32 GetAmount__C9ToolStack(void const *);
EC void AddAmount__9ToolStackUi(void *, u32);
EC void SubtractAmount__9ToolStackUi(void *, u32);
EC u32 IsCursedTool(u32);
EC u32 GetUiEntryValue(void *);
EC void InventoryMenu_ClearLeftSpecialSlotCount(void *);
EC void InventoryMenu_SetSlotEntry(void *, u32, u32, u32);
EC void InventoryMenu_SetSpecialSlotEntry(void *, u32, u32, u32);
EC void ClearInventorySlotCount(void *, u32);
EC void ClearRightInventorySlotCount(void *, u32);
EC void DrawInventorySlotCount(void *, u32, u32);
EC void DrawRightInventorySlotCount(void *, u32, u32);
EC void DrawInventorySpecialSlotCount(void *, u32, u32);
EC void SetMessageWindowTextOptions(void *, u32, u32, u32);
EC void func_0808F080(void *, u32, u32);

namespace {

// The original recomputes the cursor cell for every access; the merge
// and swap paths pass it to the grid operations unchanged.
inline u32 CursorCell(void * menu, u32 slot)
{
    return GetInventoryGridCellIndex(menu, slot);
}

} // namespace

EC void SECTION(".text.f3_0808F784") func_0808F784(void * menuObject, u32 source, u32 target)
{
    u8 * self = static_cast<u8 *>(menuObject);
    (void)self;

    if (target == 0)
    {
        // Cursor-only invocation: resolve the target from the cursor
        // page and fall into the chest pick up path.
        void * inventory = *reinterpret_cast<void **>(self + 0x90);
        target = GetInventoryCursorPage(inventory);
        func_0808F080(menuObject, source, 0);
        return;
    }

    if (source == 0)
    {
        // Chest pick up: validate the chest stack under the cursor and
        // refuse cursed tools outright.
        if (target <= 8)
        {
            func_0808F080(menuObject, target, 0);
            return;
        }

        void * specialEntry = GetLeftInventorySpecialUiEntry(menuObject, CursorCell(menuObject, target));
        void * rightEntry = GetRightInventoryUiEntry(menuObject, CursorCell(menuObject, target));
        void * stack = GetToolStackAt__9ToolChestUi(menuObject, CursorCell(menuObject, target));
        (void)specialEntry;
        (void)rightEntry;

        if (IsEmpty__C9ToolStack(stack))
        {
            func_0808F080(menuObject, target, 0);
            return;
        }

        void * tool = GetTool__C9ToolStack(stack);
        if (IsCursedTool(GetId__C4Tool(tool)))
        {
            SetMessageWindowTextOptions(menuObject, target, 0, 0);
            return;
        }

        // Identical tool in hand: merge the charge amounts.
        void * handStack = GetToolStackAt__9ToolChestUi(menuObject, CursorCell(menuObject, target));
        if (!IsEmpty__C9ToolStack(handStack) && GetId__C4Tool(GetTool__C9ToolStack(handStack)) == GetId__C4Tool(tool))
        {
            AddAmount__9ToolStackUi(handStack, GetAmount__C9ToolStack(stack));
            DrawRightInventorySlotCount(menuObject, CursorCell(menuObject, target), GetAmount__C9ToolStack(handStack));
            InventoryMenu_ClearLeftSpecialSlotCount(menuObject);
            return;
        }

        // Move the stack wholesale into the hand slot.
        GetUiEntryValue(rightEntry);
        InventoryMenu_SetSpecialSlotEntry(menuObject, CursorCell(menuObject, target), target, 0);
        InventoryMenu_ClearLeftSpecialSlotCount(menuObject);
        return;
    }

    if (source <= 8 && target <= 8)
    {
        // Rucksack-internal swap: identical ids merge their charges,
        // otherwise the slots exchange through Extract/SetSlotEntry.
        void * sourceTool = GetToolAt__8RucksackUi(menuObject, CursorCell(menuObject, source));
        void * targetTool = GetToolAt__8RucksackUi(menuObject, CursorCell(menuObject, target));

        if (IsEmpty__C9ToolStack(sourceTool) && IsEmpty__C9ToolStack(targetTool))
        {
            return;
        }

        if (!IsEmpty__C9ToolStack(sourceTool) && !IsEmpty__C9ToolStack(targetTool) &&
            GetId__C4Tool(GetTool__C9ToolStack(sourceTool)) == GetId__C4Tool(GetTool__C9ToolStack(targetTool)))
        {
            // Merge the source charge into the target stack.
            AddAmount__9ToolStackUi(targetTool, GetAmount__C9ToolStack(sourceTool));
            SubtractAmount__9ToolStackUi(sourceTool, GetAmount__C9ToolStack(sourceTool));
            DrawInventorySlotCount(menuObject, CursorCell(menuObject, target), GetAmount__C9ToolStack(targetTool));
            DrawInventorySlotCount(menuObject, CursorCell(menuObject, source), GetAmount__C9ToolStack(sourceTool));
            return;
        }

        if (IsEmpty__C9ToolStack(targetTool))
        {
            ExtractToolAt__8RucksackUi(menuObject, CursorCell(menuObject, source));
            ClearInventorySlotCount(menuObject, CursorCell(menuObject, source));
            InventoryMenu_SetSlotEntry(menuObject, CursorCell(menuObject, target), GetUiEntryValue(GetLeftInventoryUiEntry(menuObject, CursorCell(menuObject, source))), 0);
            return;
        }
        if (IsEmpty__C9ToolStack(sourceTool))
        {
            ExtractToolAt__8RucksackUi(menuObject, CursorCell(menuObject, target));
            ClearInventorySlotCount(menuObject, CursorCell(menuObject, target));
            InventoryMenu_SetSlotEntry(menuObject, CursorCell(menuObject, source), GetUiEntryValue(GetLeftInventoryUiEntry(menuObject, CursorCell(menuObject, target))), 0);
            return;
        }
        InventoryMenu_SetSlotEntry(menuObject, CursorCell(menuObject, target), source, 0);
        InventoryMenu_SetSlotEntry(menuObject, CursorCell(menuObject, source), target, 0);
        return;
    }

    // Chest placement: move or merge the rucksack tool into the chest
    // stack under the cursor.
    void * item = GetToolAt__8RucksackUi(menuObject, CursorCell(menuObject, source));
    void * stack = GetToolStackAt__9ToolChestUi(menuObject, CursorCell(menuObject, target));
    void * leftEntry = GetLeftInventoryUiEntry(menuObject, CursorCell(menuObject, source));
    void * rightEntry = GetRightInventoryUiEntry(menuObject, CursorCell(menuObject, target));
    (void)rightEntry;

    if (IsEmpty__C9ToolStack(item) && IsEmpty__C9ToolStack(stack))
    {
        return;
    }

    if (!IsEmpty__C9ToolStack(item))
    {
        void * tool = GetTool__C9ToolStack(item);
        if (!IsEmpty__C9ToolStack(stack) && GetId__C4Tool(tool) == GetId__C4Tool(GetTool__C9ToolStack(stack)))
        {
            // Merge the charge into the chest stack and clear the
            // rucksack slot.
            AddAmount__9ToolStackUi(stack, GetAmount__C9ToolStack(item));
            SubtractAmount__9ToolStackUi(item, GetAmount__C9ToolStack(item));
            DrawRightInventorySlotCount(menuObject, CursorCell(menuObject, target), GetAmount__C9ToolStack(stack));
            ClearInventorySlotCount(menuObject, CursorCell(menuObject, source));
            return;
        }

        // Move the tool wholesale into the chest slot.
        ExtractToolAt__8RucksackUi(menuObject, CursorCell(menuObject, source));
        ClearInventorySlotCount(menuObject, CursorCell(menuObject, source));
        InventoryMenu_SetSlotEntry(menuObject, CursorCell(menuObject, target), GetUiEntryValue(leftEntry), 0);
        return;
    }

    // Reverse pick up through the placement quadrant: move the chest
    // stack into the empty rucksack slot.
    if (!IsEmpty__C9ToolStack(stack))
    {
        ExtractToolAt__8RucksackUi(menuObject, CursorCell(menuObject, target));
        InventoryMenu_SetSlotEntry(menuObject, CursorCell(menuObject, source), GetUiEntryValue(leftEntry), 0);
        ClearRightInventorySlotCount(menuObject, CursorCell(menuObject, target));
    }
}

#endif

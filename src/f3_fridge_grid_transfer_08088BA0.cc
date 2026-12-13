#include "prelude.h"

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: compressed structure; matching build uses the original
// assembly in asm/code_0803EE94.s.
//
// func_08088BA0 is the fridge grid transfer interaction: the A-button
// logic moving food between the rucksack grid and the fridge grid.
// The two operands select the quadrant: an in-rucksack slot swap, a
// fridge-to-rucksack pick up, or a rucksack-to-fridge placement.
//
// Semantics by quadrant, in the original's operation order:
//
//   Rucksack-internal (both operands inside the rucksack grid): the
//   cursor slots exchange their contents through InventoryMenu
//   SetSlotEntry/ClearInventorySlotCount; empty slots short-circuit
//   the merge paths.
//
//   Fridge pick up: the cursor food stack validates the rucksack item
//   kind and wrapping (wrapped goods cannot merge), identical food ids
//   merge with AddAmount until the 0x63 cap, leftover amounts animate
//   into the target slot; a single-unit stack moves wholesale.
//
//   Fridge placement: the rucksack item validates against the target
//   stack, identical ids merge with the amount moving out of the
//   rucksack slot (SubtractAmount), and emptied slots clear.
//
// Every path ends in the shared tail that redraws the slot count and
// refreshes the message window text options. The transcription keeps
// the operation sequences faithful; the grid coordinate arithmetic of
// GetInventoryGridCellIndex is compressed into the CursorCell helper.

EC u32 GetInventoryCursorPage(void *);
EC u32 GetInventoryGridCellIndex(void *, u32);
EC void * GetLeftInventoryUiEntry(void *, u32);
EC void * GetItemAt__8RucksackUi(void *, u32);
EC void * GetFoodStackAt__6FridgeUi(void *, u32);
EC u32 IsEmpty__C12RucksackItem(void const *);
EC u32 IsEmpty__C9FoodStack(void const *);
EC u32 IsWrapped__C12RucksackItem(void const *);
EC u32 GetKind__C12RucksackItem(void const *);
EC void * GetFood__C12RucksackItem(void *);
EC void * GetFood__C9FoodStack(void *);
EC u32 GetId__C4Food(void const *);
EC u32 GetIconId__C4Food(void const *);
EC u32 GetAmount__C9FoodStack(void const *);
EC void AddAmount__9FoodStackUi(void *, u32);
EC void SubtractAmount__9FoodStackUi(void *, u32);
EC void InventoryMenu_ClearLeftSpecialSlotCount(void *);
EC void InventoryMenu_SetSlotEntry(void *, u32, u32, u32);
EC void InventoryMenu_SetAnimatedSlotEntry(void *, u32, u32, u32);
EC void ClearInventorySlotCount(void *, u32);
EC void SetMessageWindowTextOptions(void *, u32, u32, u32);
EC void func_08088688(void *, u32, u32);
EC u32 func_0800F190(void *);
EC u32 func_0800F204(void *);
EC void func_0800F294(void *, void *);
EC void func_0800F390(void *);
EC void sub_080895C2(void *, u32);

namespace {

// The original recomputes the cursor cell for every access; the merge
// and swap paths pass it to the grid operations unchanged.
inline u32 CursorCell(void * menu, u32 slot)
{
    return GetInventoryGridCellIndex(menu, slot);
}

} // namespace

EC void SECTION(".text.f3_08088BA0") func_08088BA0(void * menuObject, u32 source, u32 target)
{
    u8 * self = static_cast<u8 *>(menuObject);

    if (target == 0)
    {
        // Cursor-only invocation: resolve the target from the cursor
        // page and fall into the rucksack-internal path.
        void * inventory = *reinterpret_cast<void **>(self + 0x90);
        target = GetInventoryCursorPage(inventory);
        func_08088688(menuObject, source, 0);
        return;
    }

    if (source == 0)
    {
        // Fridge pick up: validate the held rucksack item against the
        // fridge stack under the cursor.
        if (target <= 8)
        {
            func_08088688(menuObject, target, 0);
            return;
        }

        void * held = *reinterpret_cast<void **>(self + 0xfc);
        if (func_0800F190(held))
        {
            void * inventory = *reinterpret_cast<void **>(self + 0x94);
            func_08088688(menuObject, target, *reinterpret_cast<u32 *>(static_cast<u8 *>(inventory) + 0xbc));
            return;
        }
        if (func_0800F204(held))
        {
            return;
        }

        u8 itemBuffer[8] = {0};
        func_0800F294(held, itemBuffer);
        void * food = GetFood__C12RucksackItem(itemBuffer);
        void * stack = GetFoodStackAt__6FridgeUi(menuObject, CursorCell(menuObject, target));

        if (!IsEmpty__C9FoodStack(stack))
        {
            if (IsWrapped__C12RucksackItem(itemBuffer))
            {
                func_0800F390(held);
                SetMessageWindowTextOptions(menuObject, target, 0, 0);
                return;
            }
            if (GetId__C4Food(food) == GetId__C4Food(GetFood__C9FoodStack(stack)))
            {
                if (GetAmount__C9FoodStack(stack) != 1)
                {
                    if (GetAmount__C9FoodStack(stack) < 0x63)
                    {
                        // Merge the held units into the fridge stack.
                        AddAmount__9FoodStackUi(stack, 1);
                        GetItemAt__8RucksackUi(menuObject, CursorCell(menuObject, target));
                        ClearInventorySlotCount(menuObject, CursorCell(menuObject, target));
                        InventoryMenu_ClearLeftSpecialSlotCount(menuObject);
                        return;
                    }
                    SetMessageWindowTextOptions(menuObject, target, 0, 0);
                    return;
                }
            }
        }

        // Move the whole rucksack item into the fridge slot and clear
        // the rucksack side.
        GetFoodStackAt__6FridgeUi(menuObject, CursorCell(menuObject, target));
        GetItemAt__8RucksackUi(menuObject, CursorCell(menuObject, target));
        InventoryMenu_SetAnimatedSlotEntry(menuObject, CursorCell(menuObject, target), GetIconId__C4Food(food), 0);
        ClearInventorySlotCount(menuObject, CursorCell(menuObject, target));
        sub_080895C2(menuObject, target);
        SetMessageWindowTextOptions(menuObject, target, 0, 0);
        return;
    }

    if (source <= 8 && target <= 8)
    {
        // Rucksack-internal swap: exchange both cursor slots through
        // the inventory menu entries, empty slots only clear.
        void * leftEntry = GetLeftInventoryUiEntry(menuObject, CursorCell(menuObject, source));
        void * sourceItem = GetItemAt__8RucksackUi(menuObject, CursorCell(menuObject, source));
        void * targetItem = GetItemAt__8RucksackUi(menuObject, CursorCell(menuObject, target));
        (void)leftEntry;

        if (IsEmpty__C12RucksackItem(sourceItem) && IsEmpty__C12RucksackItem(targetItem))
        {
            return;
        }
        if (IsEmpty__C12RucksackItem(targetItem))
        {
            InventoryMenu_SetSlotEntry(menuObject, CursorCell(menuObject, target), source, 0);
            ClearInventorySlotCount(menuObject, CursorCell(menuObject, source));
            return;
        }
        if (IsEmpty__C12RucksackItem(sourceItem))
        {
            InventoryMenu_SetSlotEntry(menuObject, CursorCell(menuObject, source), target, 0);
            ClearInventorySlotCount(menuObject, CursorCell(menuObject, target));
            return;
        }
        InventoryMenu_SetSlotEntry(menuObject, CursorCell(menuObject, target), source, 0);
        InventoryMenu_SetSlotEntry(menuObject, CursorCell(menuObject, source), target, 0);
        return;
    }

    // Fridge placement: move or merge the rucksack food into the
    // fridge stack under the cursor.
    void * item = GetItemAt__8RucksackUi(menuObject, CursorCell(menuObject, source));
    void * stack = GetFoodStackAt__6FridgeUi(menuObject, CursorCell(menuObject, target));

    if (IsEmpty__C12RucksackItem(item) && IsEmpty__C9FoodStack(stack))
    {
        return;
    }

    if (!IsEmpty__C12RucksackItem(item))
    {
        void * food = GetFood__C12RucksackItem(item);
        if (!IsEmpty__C9FoodStack(stack) && GetId__C4Food(food) == GetId__C4Food(GetFood__C9FoodStack(stack)))
        {
            if (GetAmount__C9FoodStack(stack) != 1 && GetAmount__C9FoodStack(stack) < 0x63)
            {
                // Merge one unit into the fridge stack and subtract it
                // from the rucksack slot.
                AddAmount__9FoodStackUi(stack, 1);
                SubtractAmount__9FoodStackUi(stack, 1);
                InventoryMenu_SetAnimatedSlotEntry(menuObject, CursorCell(menuObject, target), GetIconId__C4Food(food), 0);
                return;
            }
            if (IsWrapped__C12RucksackItem(item))
            {
                SetMessageWindowTextOptions(menuObject, target, 0, 0);
                return;
            }
        }
        else
        {
            if (GetKind__C12RucksackItem(item) != 0 || IsWrapped__C12RucksackItem(item))
            {
                SetMessageWindowTextOptions(menuObject, target, 0, 0);
                return;
            }
        }

        // Move the item wholesale into the fridge slot.
        GetFoodStackAt__6FridgeUi(menuObject, CursorCell(menuObject, target));
        GetItemAt__8RucksackUi(menuObject, CursorCell(menuObject, source));
        InventoryMenu_SetAnimatedSlotEntry(menuObject, CursorCell(menuObject, target), GetIconId__C4Food(food), 0);
        ClearInventorySlotCount(menuObject, CursorCell(menuObject, source));
        return;
    }

    // Reverse pick up through the placement quadrant: move the fridge
    // stack into the empty rucksack slot.
    if (!IsEmpty__C9FoodStack(stack))
    {
        void * food = GetFood__C9FoodStack(stack);
        SubtractAmount__9FoodStackUi(stack, 1);
        InventoryMenu_SetAnimatedSlotEntry(menuObject, CursorCell(menuObject, source), GetIconId__C4Food(food), 0);
    }
}

#endif

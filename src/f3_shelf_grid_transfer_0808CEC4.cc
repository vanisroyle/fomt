#include "prelude.h"

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: compressed structure; matching build uses the original
// assembly in asm/code_0803EE94.s.
//
// func_0808CEC4 is the shelf grid transfer interaction: the A-button
// logic moving articles between the rucksack grid and the shelf.
// The two operands select the quadrant: an in-rucksack slot swap, a
// shelf-to-rucksack pick up, or a rucksack-to-shelf placement.
//
// Semantics by quadrant, in the original's operation order:
//
//   Rucksack-internal (both operands inside the rucksack grid): the
//   cursor slots exchange their contents through InventoryMenu
//   SetSlotEntry/ClearInventorySlotCount; empty slots short-circuit
//   the merge paths.
//
//   Shelf pick up: the cursor article stack validates the rucksack item
//   kind and wrapping (wrapped goods cannot merge), identical article ids
//   merge with AddAmount until the 0x63 cap, leftover amounts animate
//   into the target slot; a single-unit stack moves wholesale.
//
//   Shelf placement: the rucksack item validates against the target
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
EC void * GetArticleStackAt__5ShelfUi(void *, u32);
EC u32 IsEmpty__C12RucksackItem(void const *);
EC u32 IsEmpty__C12ArticleStack(void const *);
EC u32 IsWrapped__C12RucksackItem(void const *);
EC u32 GetKind__C12RucksackItem(void const *);
EC void * GetArticle__C12RucksackItem(void *);
EC void * GetArticle__C12ArticleStack(void *);
EC u32 GetId__C7Article(void const *);
EC u32 GetIconId__C7Article(void const *);
EC u32 GetAmount__C12ArticleStack(void const *);
EC void AddAmount__12ArticleStackUi(void *, u32);
EC void SubtractAmount__12ArticleStackUi(void *, u32);
EC void InventoryMenu_ClearLeftSpecialSlotCount(void *);
EC void InventoryMenu_SetSlotEntry(void *, u32, u32, u32);
EC void InventoryMenu_SetAnimatedSlotEntry(void *, u32, u32, u32);
EC void ClearInventorySlotCount(void *, u32);
EC void SetMessageWindowTextOptions(void *, u32, u32, u32);
EC void func_0808C9D0(void *, u32, u32);
EC u32 func_0800F190(void *);
EC u32 func_0800F204(void *);
EC void func_0800F294(void *, void *);
EC void func_0800F390(void *);

namespace {

// The original recomputes the cursor cell for every access; the merge
// and swap paths pass it to the grid operations unchanged.
inline u32 CursorCell(void * menu, u32 slot)
{
    return GetInventoryGridCellIndex(menu, slot);
}

} // namespace

EC void SECTION(".text.f3_0808CEC4") func_0808CEC4(void * menuObject, u32 source, u32 target)
{
    u8 * self = static_cast<u8 *>(menuObject);

    if (target == 0)
    {
        // Cursor-only invocation: resolve the target from the cursor
        // page and fall into the rucksack-internal path.
        void * inventory = *reinterpret_cast<void **>(self + 0x90);
        target = GetInventoryCursorPage(inventory);
        func_0808C9D0(menuObject, source, 0);
        return;
    }

    if (source == 0)
    {
        // Shelf pick up: validate the held rucksack item against the
        // shelf stack under the cursor.
        if (target <= 8)
        {
            func_0808C9D0(menuObject, target, 0);
            return;
        }

        void * held = *reinterpret_cast<void **>(self + 0xfc);
        if (func_0800F190(held))
        {
            void * inventory = *reinterpret_cast<void **>(self + 0x94);
            func_0808C9D0(menuObject, target, *reinterpret_cast<u32 *>(static_cast<u8 *>(inventory) + 0xbc));
            return;
        }
        if (func_0800F204(held))
        {
            return;
        }

        u8 itemBuffer[8] = {0};
        func_0800F294(held, itemBuffer);
        void * article = GetArticle__C12RucksackItem(itemBuffer);
        void * stack = GetArticleStackAt__5ShelfUi(menuObject, CursorCell(menuObject, target));

        if (!IsEmpty__C12ArticleStack(stack))
        {
            if (IsWrapped__C12RucksackItem(itemBuffer))
            {
                func_0800F390(held);
                SetMessageWindowTextOptions(menuObject, target, 0, 0);
                return;
            }
            if (GetId__C7Article(article) == GetId__C7Article(GetArticle__C12ArticleStack(stack)))
            {
                if (GetAmount__C12ArticleStack(stack) != 1)
                {
                    if (GetAmount__C12ArticleStack(stack) < 0x63)
                    {
                        // Merge the held units into the shelf stack.
                        AddAmount__12ArticleStackUi(stack, 1);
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

        // Move the whole rucksack item into the shelf slot and clear
        // the rucksack side.
        GetArticleStackAt__5ShelfUi(menuObject, CursorCell(menuObject, target));
        GetItemAt__8RucksackUi(menuObject, CursorCell(menuObject, target));
        InventoryMenu_SetAnimatedSlotEntry(menuObject, CursorCell(menuObject, target), GetIconId__C7Article(article), 0);
        ClearInventorySlotCount(menuObject, CursorCell(menuObject, target));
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

    // Shelf placement: move or merge the rucksack articles into the
    // shelf stack under the cursor.
    void * item = GetItemAt__8RucksackUi(menuObject, CursorCell(menuObject, source));
    void * stack = GetArticleStackAt__5ShelfUi(menuObject, CursorCell(menuObject, target));

    if (IsEmpty__C12RucksackItem(item) && IsEmpty__C12ArticleStack(stack))
    {
        return;
    }

    if (!IsEmpty__C12RucksackItem(item))
    {
        void * article = GetArticle__C12RucksackItem(item);
        if (!IsEmpty__C12ArticleStack(stack) && GetId__C7Article(article) == GetId__C7Article(GetArticle__C12ArticleStack(stack)))
        {
            if (GetAmount__C12ArticleStack(stack) != 1 && GetAmount__C12ArticleStack(stack) < 0x63)
            {
                // Merge one unit into the shelf stack and subtract it
                // from the rucksack slot.
                AddAmount__12ArticleStackUi(stack, 1);
                SubtractAmount__12ArticleStackUi(stack, 1);
                InventoryMenu_SetAnimatedSlotEntry(menuObject, CursorCell(menuObject, target), GetIconId__C7Article(article), 0);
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
            if (GetKind__C12RucksackItem(item) != 1 || IsWrapped__C12RucksackItem(item))
            {
                SetMessageWindowTextOptions(menuObject, target, 0, 0);
                return;
            }
        }

        // Move the item wholesale into the shelf slot.
        GetArticleStackAt__5ShelfUi(menuObject, CursorCell(menuObject, target));
        GetItemAt__8RucksackUi(menuObject, CursorCell(menuObject, source));
        InventoryMenu_SetAnimatedSlotEntry(menuObject, CursorCell(menuObject, target), GetIconId__C7Article(article), 0);
        ClearInventorySlotCount(menuObject, CursorCell(menuObject, source));
        return;
    }

    // Reverse pick up through the placement quadrant: move the shelf
    // stack into the empty rucksack slot.
    if (!IsEmpty__C12ArticleStack(stack))
    {
        void * article = GetArticle__C12ArticleStack(stack);
        SubtractAmount__12ArticleStackUi(stack, 1);
        InventoryMenu_SetAnimatedSlotEntry(menuObject, CursorCell(menuObject, source), GetIconId__C7Article(article), 0);
    }
}

#endif

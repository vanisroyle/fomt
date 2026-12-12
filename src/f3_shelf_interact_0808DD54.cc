#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_0808DD54 handles interacting with the storage shelf: moving articles
// between the held item, the rucksack grid and the shelf slots, merging
// stacks of the same article and swapping otherwise.

EC u8 IsEmpty__C12ArticleStack(void const *);
EC u32 GetArticle__C12ArticleStack(void const *);
EC u32 GetAmount__C12ArticleStack(void const *);
EC void AddAmount__12ArticleStackUi(void *, u32);
EC void __12ArticleStackG7ArticleUi(void *, u32, u32);
EC void __12RucksackItem(void *);
EC void __12RucksackItemG7Article(void *, u32);
EC u32 GetArticle__C12RucksackItem(void const *);
EC u32 GetId__C7Article(u32);
EC u32 GetIconId__C7Article(u32);
EC u32 GetInventoryGridCellIndex(void *, u32, u32);
EC void InventoryMenu_ClearLeftSpecialSlotCount(void *);
EC void InventoryMenu_SetAnimatedSpecialSlotEntry(void *, void const *, u32, u32);
EC void InventoryMenu_SetAnimatedSlotEntry(void *, u32, void const *, u32, u32);
EC void InventoryMenu_SetAnimatedResourceSlotEntry(void *, u32, void const *, u32, u32);
EC void ClearInventorySlotCount(void *, u32);
EC void DrawRightInventorySlotCount(void *, u32, u32);
EC void *GetArticleStackAt__5ShelfUi(void *, u32);
EC void *GetItemAt__8RucksackUi(void *, u32);
EC u32 func_0800F258(void *);
EC void func_0800F390(void *);
EC void func_0800F3E8(void *, u32);
EC u32 GetInventoryCursorPage(void *);

EC u8 gUnk_086678A0[];

EC SECTION(".text.f3_0808DD54") u32 func_0808DD54(void * object, u32 panel, u32 cell)
{
    u8 * self = static_cast<u8 *>(object);
    void * shelf = *reinterpret_cast<void **>(self + 0x104);
    void * leftPanel = *reinterpret_cast<void **>(self + 0x78);
    void * rightPanel = *reinterpret_cast<void **>(self + 0x7c);

    if (panel == 0)
    {
        // Held article against the shelf cell.
        u8 * heldObj = *reinterpret_cast<u8 **>(self + 0xfc);
        u8 heldArticle = static_cast<u8>(func_0800F258(heldObj));
        u32 shelfCell = GetInventoryGridCellIndex(object, cell, *reinterpret_cast<u32 *>(*reinterpret_cast<u8 **>(self + 0x94) + 0xbc));

        u8 stackCopy[4] = {};
        memcpy(stackCopy, GetArticleStackAt__5ShelfUi(shelf, shelfCell), 2);

        if (IsEmpty__C12ArticleStack(stackCopy) == 0)
        {
            u8 shelfArticle = static_cast<u8>(GetArticle__C12ArticleStack(stackCopy));
            if (GetId__C7Article(heldArticle) == GetId__C7Article(shelfArticle))
            {
                AddAmount__12ArticleStackUi(GetArticleStackAt__5ShelfUi(shelf, shelfCell), 1);
                func_0800F390(heldObj);
                InventoryMenu_ClearLeftSpecialSlotCount(leftPanel);
                DrawRightInventorySlotCount(rightPanel, GetInventoryGridCellIndex(object, cell, 0), GetAmount__C12ArticleStack(GetArticleStackAt__5ShelfUi(shelf, shelfCell)));
            }
            else
            {
                u8 newStack[4] = {};
                __12ArticleStackG7ArticleUi(newStack, heldArticle, 1);
                memcpy(GetArticleStackAt__5ShelfUi(shelf, shelfCell), newStack, 2);
                func_0800F390(heldObj);
                func_0800F3E8(heldObj, shelfArticle);
                InventoryMenu_SetAnimatedSpecialSlotEntry(leftPanel, gUnk_086678A0, static_cast<u16>(GetIconId__C7Article(shelfArticle)), 1);
                InventoryMenu_SetAnimatedResourceSlotEntry(rightPanel, GetInventoryGridCellIndex(object, cell, 0), gUnk_086678A0, static_cast<u16>(GetIconId__C7Article(heldArticle)), 1);
            }
        }
        else
        {
            u8 newStack[4] = {};
            __12ArticleStackG7ArticleUi(newStack, heldArticle, 1);
            memcpy(GetArticleStackAt__5ShelfUi(shelf, shelfCell), newStack, 2);
            func_0800F390(heldObj);
            InventoryMenu_ClearLeftSpecialSlotCount(leftPanel);
            InventoryMenu_SetAnimatedResourceSlotEntry(rightPanel, GetInventoryGridCellIndex(object, cell, 0), gUnk_086678A0, static_cast<u16>(GetIconId__C7Article(heldArticle)), 1);
        }
        return 1;
    }

    if (panel <= 8)
    {
        // Rucksack grid item against the shelf cell.
        void * rucksack = *reinterpret_cast<void **>(self + 0x100);
        u8 gridArticle = static_cast<u8>(GetArticle__C12RucksackItem(GetItemAt__8RucksackUi(rucksack, GetInventoryGridCellIndex(object, panel, 0))));
        u32 shelfCell = GetInventoryGridCellIndex(object, cell, *reinterpret_cast<u32 *>(*reinterpret_cast<u8 **>(self + 0x94) + 0xbc));

        u8 stackCopy[4] = {};
        memcpy(stackCopy, GetArticleStackAt__5ShelfUi(shelf, shelfCell), 2);

        if (IsEmpty__C12ArticleStack(stackCopy) == 0)
        {
            u8 shelfArticle = static_cast<u8>(GetArticle__C12ArticleStack(stackCopy));
            if (GetId__C7Article(gridArticle) == GetId__C7Article(shelfArticle))
            {
                AddAmount__12ArticleStackUi(GetArticleStackAt__5ShelfUi(shelf, shelfCell), 1);
                void * gridSlot = GetItemAt__8RucksackUi(rucksack, GetInventoryGridCellIndex(object, panel, 0));
                u8 emptyItem[4] = {};
                __12RucksackItem(emptyItem);
                memcpy(gridSlot, emptyItem, 4);
                ClearInventorySlotCount(leftPanel, GetInventoryGridCellIndex(object, panel, 0));
                DrawRightInventorySlotCount(rightPanel, GetInventoryGridCellIndex(object, cell, 0), GetAmount__C12ArticleStack(GetArticleStackAt__5ShelfUi(shelf, shelfCell)));
            }
            else
            {
                u8 newStack[4] = {};
                __12ArticleStackG7ArticleUi(newStack, gridArticle, 1);
                memcpy(GetArticleStackAt__5ShelfUi(shelf, shelfCell), newStack, 2);
                void * gridSlot = GetItemAt__8RucksackUi(rucksack, GetInventoryGridCellIndex(object, panel, 0));
                u8 newItem[4] = {};
                __12RucksackItemG7Article(newItem, shelfArticle);
                memcpy(gridSlot, newItem, 4);
                InventoryMenu_SetAnimatedSlotEntry(leftPanel, GetInventoryGridCellIndex(object, panel, 0), gUnk_086678A0, static_cast<u16>(GetIconId__C7Article(shelfArticle)), 1);
                InventoryMenu_SetAnimatedResourceSlotEntry(rightPanel, GetInventoryGridCellIndex(object, cell, 0), gUnk_086678A0, static_cast<u16>(GetIconId__C7Article(gridArticle)), 1);
            }
        }
        else
        {
            u8 newStack[4] = {};
            __12ArticleStackG7ArticleUi(newStack, gridArticle, 1);
            memcpy(GetArticleStackAt__5ShelfUi(shelf, shelfCell), newStack, 2);
            void * gridSlot = GetItemAt__8RucksackUi(rucksack, GetInventoryGridCellIndex(object, panel, 0));
            u8 emptyItem[4] = {};
            __12RucksackItem(emptyItem);
            memcpy(gridSlot, emptyItem, 4);
            ClearInventorySlotCount(leftPanel, GetInventoryGridCellIndex(object, panel, 0));
            InventoryMenu_SetAnimatedResourceSlotEntry(rightPanel, GetInventoryGridCellIndex(object, cell, 0), gUnk_086678A0, static_cast<u16>(GetIconId__C7Article(gridArticle)), 1);
        }
        return 1;
    }

    // Shelf cell interaction while another panel holds the source.
    u32 sourceCell = cell;
    if (panel == cell)
    {
        sourceCell = 0;
    }
    u32 targetCell = GetInventoryGridCellIndex(object, panel, GetInventoryCursorPage(*reinterpret_cast<void **>(self + 0x90)));
    u8 targetCopy[4] = {};
    memcpy(targetCopy, GetArticleStackAt__5ShelfUi(shelf, targetCell), 2);

    if (sourceCell == 0)
    {
        u8 * heldObj = *reinterpret_cast<u8 **>(self + 0xfc);
        u8 heldArticle = static_cast<u8>(func_0800F258(heldObj));

        if (IsEmpty__C12ArticleStack(targetCopy) == 0)
        {
            u8 shelfArticle = static_cast<u8>(GetArticle__C12ArticleStack(GetArticleStackAt__5ShelfUi(shelf, targetCell)));
            if (GetId__C7Article(shelfArticle) == GetId__C7Article(heldArticle))
            {
                return 1;
            }
            func_0800F390(heldObj);
            func_0800F3E8(heldObj, shelfArticle);
            u8 newStack[4] = {};
            __12ArticleStackG7ArticleUi(newStack, heldArticle, 1);
            memcpy(GetArticleStackAt__5ShelfUi(shelf, targetCell), newStack, 2);
            InventoryMenu_SetAnimatedSpecialSlotEntry(leftPanel, gUnk_086678A0, static_cast<u16>(GetIconId__C7Article(shelfArticle)), 1);
            if (*reinterpret_cast<u32 *>(*reinterpret_cast<u8 **>(self + 0x94) + 0xbc) == GetInventoryCursorPage(*reinterpret_cast<void **>(self + 0x90)))
            {
                InventoryMenu_SetAnimatedResourceSlotEntry(rightPanel, GetInventoryGridCellIndex(object, panel, 0), gUnk_086678A0, static_cast<u16>(GetIconId__C7Article(heldArticle)), 1);
            }
            return 1;
        }
        u8 newStack[4] = {};
        __12ArticleStackG7ArticleUi(newStack, heldArticle, 1);
        memcpy(GetArticleStackAt__5ShelfUi(shelf, targetCell), newStack, 2);
        func_0800F390(heldObj);
        InventoryMenu_ClearLeftSpecialSlotCount(leftPanel);
        if (*reinterpret_cast<u32 *>(*reinterpret_cast<u8 **>(self + 0x94) + 0xbc) == GetInventoryCursorPage(*reinterpret_cast<void **>(self + 0x90)))
        {
            InventoryMenu_SetAnimatedResourceSlotEntry(rightPanel, GetInventoryGridCellIndex(object, panel, 0), gUnk_086678A0, static_cast<u16>(GetIconId__C7Article(heldArticle)), 1);
        }
        return 1;
    }

    // Rucksack grid source against the shelf target cell.
    void * rucksack = *reinterpret_cast<void **>(self + 0x100);
    u8 gridArticle = static_cast<u8>(GetArticle__C12RucksackItem(GetItemAt__8RucksackUi(rucksack, GetInventoryGridCellIndex(object, sourceCell, 0))));

    if (IsEmpty__C12ArticleStack(targetCopy) == 0)
    {
        u8 shelfArticle = static_cast<u8>(GetArticle__C12ArticleStack(GetArticleStackAt__5ShelfUi(shelf, targetCell)));
        if (GetId__C7Article(shelfArticle) == GetId__C7Article(gridArticle))
        {
            return 1;
        }
        void * gridSlot = GetItemAt__8RucksackUi(rucksack, GetInventoryGridCellIndex(object, sourceCell, 0));
        u8 newItem[4] = {};
        __12RucksackItemG7Article(newItem, shelfArticle);
        memcpy(gridSlot, newItem, 4);
        u8 newStack[4] = {};
        __12ArticleStackG7ArticleUi(newStack, gridArticle, 1);
        memcpy(GetArticleStackAt__5ShelfUi(shelf, targetCell), newStack, 2);
        InventoryMenu_SetAnimatedSlotEntry(leftPanel, GetInventoryGridCellIndex(object, sourceCell, 0), gUnk_086678A0, static_cast<u16>(GetIconId__C7Article(shelfArticle)), 1);
        if (*reinterpret_cast<u32 *>(*reinterpret_cast<u8 **>(self + 0x94) + 0xbc) == GetInventoryCursorPage(*reinterpret_cast<void **>(self + 0x90)))
        {
            InventoryMenu_SetAnimatedResourceSlotEntry(rightPanel, GetInventoryGridCellIndex(object, panel, 0), gUnk_086678A0, static_cast<u16>(GetIconId__C7Article(gridArticle)), 1);
        }
        return 1;
    }
    u8 newStack[4] = {};
    __12ArticleStackG7ArticleUi(newStack, gridArticle, 1);
    memcpy(GetArticleStackAt__5ShelfUi(shelf, targetCell), newStack, 2);
    void * gridSlot = GetItemAt__8RucksackUi(rucksack, GetInventoryGridCellIndex(object, sourceCell, 0));
    u8 emptyItem[4] = {};
    __12RucksackItem(emptyItem);
    memcpy(gridSlot, emptyItem, 4);
    ClearInventorySlotCount(leftPanel, GetInventoryGridCellIndex(object, sourceCell, 0));
    if (*reinterpret_cast<u32 *>(*reinterpret_cast<u8 **>(self + 0x94) + 0xbc) == GetInventoryCursorPage(*reinterpret_cast<void **>(self + 0x90)))
    {
        InventoryMenu_SetAnimatedResourceSlotEntry(rightPanel, GetInventoryGridCellIndex(object, panel, 0), gUnk_086678A0, static_cast<u16>(GetIconId__C7Article(gridArticle)), 1);
    }
    return 1;
}

#endif

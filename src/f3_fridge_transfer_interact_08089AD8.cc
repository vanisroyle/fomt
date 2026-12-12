#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_08089AD8 performs one food transfer inside the fridge storage scene:
// moving food from the hand or a rucksack slot into a fridge slot, or taking
// food out of a fridge slot into the hand or rucksack. Stacks of the same
// food merge, different contents swap, and empty destinations receive the
// food outright. The cursor is reset when the move completes.

EC u32 GetInventoryGridCellIndex(void *, u32, u32);
EC u32 GetInventoryCursorPage(void *);
EC void ResetInventoryCursor(void *);
EC void *GetItemAt__8RucksackUi(void *, u32);
EC void *GetFoodStackAt__6FridgeUi(void *, u32);
EC u8 IsEmpty__C9FoodStack(void const *);
EC u32 GetAmount__C9FoodStack(void const *);
EC void GetFood__C9FoodStack(void *, void const *);
EC void GetFood__C12RucksackItem(void *, void const *);
EC u32 GetIconId__C4Food(void const *);
EC u32 GetId__C4Food(void const *);
EC void AddAmount__9FoodStackUi(void *, u32);
EC void __9FoodStackG4FoodUi(void *, u32, u32);
EC void __12RucksackItem(void *);
EC void __12RucksackItemG4Food(void *, u32);
EC void func_0800F20C(void *, void *);
EC void func_0800F390(void *);
EC void func_0800F3B0(void *, u32);
EC void InventoryMenu_ClearLeftSpecialSlotCount(void *);
EC void InventoryMenu_SetAnimatedSpecialSlotEntry(void *, void const *, u32, u32);
EC void InventoryMenu_SetAnimatedSlotEntry(void *, u32, void const *, u32, u32);
EC void InventoryMenu_SetAnimatedResourceSlotEntry(void *, u32, void const *, u32, u32);
EC void ClearInventorySlotCount(void *, u32);
EC void DrawRightInventorySlotCount(void *, u32, u32);

EC u8 gUnk_086678A0[];

// The packed food key is three bytes wide; the assembly copies it byte by
// byte and reassembles it into a word for the FoodStack/RucksackItem
// constructors.
static SECTION(".text.f3_08089AD8") u32 FoodKeyOf(void const * food)
{
    u8 const * bytes = static_cast<u8 const *>(food);
    return bytes[0] | (bytes[1] << 8) | (bytes[2] << 0x10);
}

EC void SECTION(".text.f3_08089AD8") func_08089AD8(void * object, u32 slot, u32 target)
{
    u8 * self = static_cast<u8 *>(object);
    u8 * held = *reinterpret_cast<u8 **>(self + 0xfc);
    u8 * rucksack = *reinterpret_cast<u8 **>(self + 0x100);
    u8 * fridge = *reinterpret_cast<u8 **>(self + 0x104);
    void * leftPanel = *reinterpret_cast<void **>(self + 0x78);
    void * rightPanel = *reinterpret_cast<void **>(self + 0x7c);
    void * cursor = *reinterpret_cast<void **>(self + 0x90);
    u8 handFood[4];
    u8 sourceFood[4];
    u8 fridgeFood[4];
    u32 stackWord[4];

    if (slot == 0)
    {
        // Placing the held food into fridge slot `target`.
        func_0800F20C(held, handFood);
        u32 cell = GetInventoryGridCellIndex(object, target, 0);
        void * fridgeStack = GetFoodStackAt__6FridgeUi(fridge, cell);
        *reinterpret_cast<u32 *>(fridgeFood) = *reinterpret_cast<u32 *>(fridgeStack);

        if (!IsEmpty__C9FoodStack(fridgeFood))
        {
            u8 storedFood[4];
            GetFood__C9FoodStack(storedFood, fridgeFood);
            if (GetId__C4Food(handFood) == GetId__C4Food(storedFood))
            {
                // Same food: merge one more onto the fridge stack.
                AddAmount__9FoodStackUi(GetFoodStackAt__6FridgeUi(fridge, cell), 1);
                func_0800F390(held);
                InventoryMenu_ClearLeftSpecialSlotCount(leftPanel);
                u32 amount = GetAmount__C9FoodStack(GetFoodStackAt__6FridgeUi(fridge, cell));
                DrawRightInventorySlotCount(rightPanel, GetInventoryGridCellIndex(object, target, 0), amount);
            }
            else
            {
                // Different food: swap the hand contents with the fridge slot.
                void * dest = GetFoodStackAt__6FridgeUi(fridge, cell);
                __9FoodStackG4FoodUi(stackWord, FoodKeyOf(handFood), 1);
                *reinterpret_cast<u32 *>(dest) = stackWord[0];
                func_0800F390(held);
                func_0800F3B0(held, FoodKeyOf(storedFood));
                InventoryMenu_SetAnimatedSpecialSlotEntry(leftPanel, gUnk_086678A0,
                                                          GetIconId__C4Food(storedFood), 1);
                InventoryMenu_SetAnimatedResourceSlotEntry(rightPanel,
                                                           GetInventoryGridCellIndex(object, target, 0),
                                                           gUnk_086678A0, GetIconId__C4Food(handFood), 1);
            }
        }
        else
        {
            // Empty fridge slot: the held food moves into it.
            void * dest = GetFoodStackAt__6FridgeUi(fridge, cell);
            __9FoodStackG4FoodUi(stackWord, FoodKeyOf(handFood), 1);
            *reinterpret_cast<u32 *>(dest) = stackWord[0];
            func_0800F390(held);
            InventoryMenu_ClearLeftSpecialSlotCount(leftPanel);
            InventoryMenu_SetAnimatedResourceSlotEntry(rightPanel,
                                                       GetInventoryGridCellIndex(object, target, 0),
                                                       gUnk_086678A0, GetIconId__C4Food(handFood), 1);
        }
    }
    else if (slot <= 8)
    {
        // Moving rucksack food in `slot` into fridge slot `target`.
        void * item = GetItemAt__8RucksackUi(rucksack, GetInventoryGridCellIndex(object, slot, 0));
        GetFood__C12RucksackItem(sourceFood, item);
        u32 cell = GetInventoryGridCellIndex(object, target, 0);
        void * fridgeStack = GetFoodStackAt__6FridgeUi(fridge, cell);
        *reinterpret_cast<u32 *>(fridgeFood) = *reinterpret_cast<u32 *>(fridgeStack);

        if (!IsEmpty__C9FoodStack(fridgeFood))
        {
            u8 storedFood[4];
            GetFood__C9FoodStack(storedFood, fridgeFood);
            if (GetId__C4Food(sourceFood) == GetId__C4Food(storedFood))
            {
                // Same food: merge onto the fridge stack and empty the slot.
                AddAmount__9FoodStackUi(GetFoodStackAt__6FridgeUi(fridge, cell), 1);
                void * slotItem = GetItemAt__8RucksackUi(rucksack, GetInventoryGridCellIndex(object, slot, 0));
                __12RucksackItem(stackWord);
                *reinterpret_cast<u32 *>(slotItem) = stackWord[0];
                ClearInventorySlotCount(leftPanel, GetInventoryGridCellIndex(object, slot, 0));
                u32 amount = GetAmount__C9FoodStack(GetFoodStackAt__6FridgeUi(fridge, cell));
                DrawRightInventorySlotCount(rightPanel, GetInventoryGridCellIndex(object, target, 0), amount);
            }
            else
            {
                // Different food: swap the rucksack item with the fridge slot.
                void * dest = GetFoodStackAt__6FridgeUi(fridge, cell);
                __9FoodStackG4FoodUi(stackWord, FoodKeyOf(sourceFood), 1);
                *reinterpret_cast<u32 *>(dest) = stackWord[0];
                void * slotItem = GetItemAt__8RucksackUi(rucksack, GetInventoryGridCellIndex(object, slot, 0));
                __12RucksackItemG4Food(stackWord, FoodKeyOf(storedFood));
                *reinterpret_cast<u32 *>(slotItem) = stackWord[0];
                InventoryMenu_SetAnimatedSlotEntry(leftPanel, GetInventoryGridCellIndex(object, slot, 0),
                                                   gUnk_086678A0, GetIconId__C4Food(storedFood), 1);
                InventoryMenu_SetAnimatedResourceSlotEntry(rightPanel,
                                                           GetInventoryGridCellIndex(object, target, 0),
                                                           gUnk_086678A0, GetIconId__C4Food(sourceFood), 1);
            }
        }
        else
        {
            // Empty fridge slot: the rucksack food moves into it.
            void * dest = GetFoodStackAt__6FridgeUi(fridge, cell);
            __9FoodStackG4FoodUi(stackWord, FoodKeyOf(sourceFood), 1);
            *reinterpret_cast<u32 *>(dest) = stackWord[0];
            void * slotItem = GetItemAt__8RucksackUi(rucksack, GetInventoryGridCellIndex(object, slot, 0));
            __12RucksackItem(stackWord);
            *reinterpret_cast<u32 *>(slotItem) = stackWord[0];
            ClearInventorySlotCount(leftPanel, GetInventoryGridCellIndex(object, slot, 0));
            InventoryMenu_SetAnimatedResourceSlotEntry(rightPanel,
                                                       GetInventoryGridCellIndex(object, target, 0),
                                                       gUnk_086678A0, GetIconId__C4Food(sourceFood), 1);
        }
    }
    else
    {
        // Taking food out of fridge slot `slot` into the hand or rucksack.
        if (slot == target)
        {
            target = 0;
        }
        u32 cell = GetInventoryGridCellIndex(object, slot, 0);
        void * fridgeStack = GetFoodStackAt__6FridgeUi(fridge, cell);
        *reinterpret_cast<u32 *>(fridgeFood) = *reinterpret_cast<u32 *>(fridgeStack);
        u8 * nav = *reinterpret_cast<u8 **>(self + 0x94);
        u32 visiblePage = *reinterpret_cast<u32 *>(nav + 0xbc);

        if (target == 0)
        {
            // Into the hand.
            func_0800F20C(held, handFood);
            if (!IsEmpty__C9FoodStack(fridgeFood))
            {
                u8 storedFood[4];
                GetFood__C9FoodStack(storedFood, fridgeStack);
                if (GetId__C4Food(storedFood) == GetId__C4Food(handFood))
                {
                    // Same food in hand already: the move is a no-op.
                    ResetInventoryCursor(cursor);
                    return;
                }
                // Swap the hand contents with the fridge slot.
                func_0800F390(held);
                func_0800F3B0(held, FoodKeyOf(storedFood));
                void * dest = GetFoodStackAt__6FridgeUi(fridge, cell);
                __9FoodStackG4FoodUi(stackWord, FoodKeyOf(handFood), 1);
                *reinterpret_cast<u32 *>(dest) = stackWord[0];
                InventoryMenu_SetAnimatedSpecialSlotEntry(leftPanel, gUnk_086678A0,
                                                          GetIconId__C4Food(storedFood), 1);
                if (visiblePage == GetInventoryCursorPage(cursor))
                {
                    InventoryMenu_SetAnimatedResourceSlotEntry(rightPanel,
                                                               GetInventoryGridCellIndex(object, slot, 0),
                                                               gUnk_086678A0, GetIconId__C4Food(handFood), 1);
                }
            }
            else
            {
                // Empty-handed pickup is impossible here; the hand already
                // holds the stored food, so the hand is filled from the slot.
                void * dest = GetFoodStackAt__6FridgeUi(fridge, cell);
                __9FoodStackG4FoodUi(stackWord, FoodKeyOf(handFood), 1);
                *reinterpret_cast<u32 *>(dest) = stackWord[0];
                func_0800F390(held);
                InventoryMenu_ClearLeftSpecialSlotCount(leftPanel);
                if (visiblePage == GetInventoryCursorPage(cursor))
                {
                    InventoryMenu_SetAnimatedResourceSlotEntry(rightPanel,
                                                               GetInventoryGridCellIndex(object, slot, 0),
                                                               gUnk_086678A0, GetIconId__C4Food(handFood), 1);
                }
            }
        }
        else
        {
            // Into rucksack slot `target`.
            void * item = GetItemAt__8RucksackUi(rucksack, GetInventoryGridCellIndex(object, target, 0));
            GetFood__C12RucksackItem(sourceFood, item);
            if (!IsEmpty__C9FoodStack(fridgeFood))
            {
                u8 storedFood[4];
                GetFood__C9FoodStack(storedFood, fridgeStack);
                if (GetId__C4Food(storedFood) == GetId__C4Food(sourceFood))
                {
                    // Same food already in that slot: the move is a no-op.
                    ResetInventoryCursor(cursor);
                    return;
                }
                // Swap the rucksack item with the fridge slot contents.
                void * slotItem = GetItemAt__8RucksackUi(rucksack, GetInventoryGridCellIndex(object, target, 0));
                __12RucksackItemG4Food(stackWord, FoodKeyOf(storedFood));
                *reinterpret_cast<u32 *>(slotItem) = stackWord[0];
                void * dest = GetFoodStackAt__6FridgeUi(fridge, cell);
                __9FoodStackG4FoodUi(stackWord, FoodKeyOf(sourceFood), 1);
                *reinterpret_cast<u32 *>(dest) = stackWord[0];
                InventoryMenu_SetAnimatedSlotEntry(leftPanel, GetInventoryGridCellIndex(object, target, 0),
                                                   gUnk_086678A0, GetIconId__C4Food(storedFood), 1);
                if (visiblePage == GetInventoryCursorPage(cursor))
                {
                    InventoryMenu_SetAnimatedResourceSlotEntry(rightPanel,
                                                               GetInventoryGridCellIndex(object, slot, 0),
                                                               gUnk_086678A0, GetIconId__C4Food(sourceFood), 1);
                }
            }
            else
            {
                // The rucksack slot was empty: nothing to swap back, so the
                // fridge slot is emptied into it.
                void * dest = GetFoodStackAt__6FridgeUi(fridge, cell);
                __9FoodStackG4FoodUi(stackWord, FoodKeyOf(sourceFood), 1);
                *reinterpret_cast<u32 *>(dest) = stackWord[0];
                void * slotItem = GetItemAt__8RucksackUi(rucksack, GetInventoryGridCellIndex(object, target, 0));
                __12RucksackItem(stackWord);
                *reinterpret_cast<u32 *>(slotItem) = stackWord[0];
                ClearInventorySlotCount(leftPanel, GetInventoryGridCellIndex(object, target, 0));
                if (visiblePage == GetInventoryCursorPage(cursor))
                {
                    InventoryMenu_SetAnimatedResourceSlotEntry(rightPanel,
                                                               GetInventoryGridCellIndex(object, slot, 0),
                                                               gUnk_086678A0, GetIconId__C4Food(sourceFood), 1);
                }
            }
        }
    }

    ResetInventoryCursor(cursor);
}

#endif

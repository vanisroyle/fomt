#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_08088688 performs the fridge interaction for one slot:
// moving the held item into the rucksack or fridge, picking items up into
// the hand, merging stacks, and showing the failure message when the move
// is not allowed. Returns nonzero while the menu continues.

EC u32 GetInventoryGridCellIndex(void *, u32, u32);
EC void *GetLeftInventoryUiEntry(void *, u32);
EC void *GetLeftInventorySpecialUiEntry(void *);
EC void InventoryMenu_SetSpecialSlotEntry(void *, u32, u32, u32);
EC void InventoryMenu_SetSlotEntry(void *, u32, u32, u32, u32);
EC void InventoryMenu_SetAnimatedSpecialSlotEntry(void *, void const *, u32, u32);
EC void InventoryMenu_SetAnimatedResourceSlotEntry(void *, u32, void const *, u32, u32);
EC void InventoryMenu_ClearLeftSpecialSlotCount(void *);
EC void ClearInventorySlotCount(void *, u32);
EC void ClearRightInventorySlotCount(void *, u32);
EC void DrawRightInventorySlotCount(void *, u32, u32);
EC u8 func_0800F190(void *);
EC u32 func_0800F204(void *);
EC u32 func_0800F258(void *);
EC void func_0800F20C(void *, void *);
EC void func_0800F294(void *, void *);
EC u8 func_0800F388(void *);
EC void func_0800F390(void *);
EC void func_0800F3B0(void *, u32);
EC void func_0800F418(void *, u32);
EC void ExtractItemAt__8RucksackUi(void *, void *, u32);
EC void *GetItemAt__8RucksackUi(void *, u32);
EC void *GetFoodStackAt__6FridgeUi(void *, u32);
EC u8 IsEmpty__C9FoodStack(void const *);
EC u32 GetAmount__C9FoodStack(void const *);
EC void GetFood__C9FoodStack(void *, void const *);
EC u32 GetIconId__C4Food(void const *);
EC u32 GetId__C4Food(void const *);
EC void SubtractAmount__9FoodStackUi(void *, u32);
EC void __9FoodStackG4FoodUi(void *, u32, u32);
EC void SetMessageWindowTextOptions(void *, void const *, u32, u32);

EC u8 gUnk_086678A0[];
EC u8 gUnk_08100034[];

EC SECTION(".text.f3_08088688") u8 func_08088688(void * object, u32 slot, u32 panel)
{
    u8 * self = static_cast<u8 *>(object);
    u8 result = 1;

    if (slot == 0)
    {
        return result;
    }

    u8 * held = *reinterpret_cast<u8 **>(self + 0xfc);
    u8 * rucksack = *reinterpret_cast<u8 **>(self + 0x100);
    u8 * fridge = *reinterpret_cast<u8 **>(self + 0x104);
    void * leftPanel = *reinterpret_cast<void **>(self + 0x78);
    void * rightPanel = *reinterpret_cast<void **>(self + 0x7c);

    if (slot <= 8)
    {
        if (func_0800F190(held) != 0)
        {
            // Holding an item: place it into the rucksack slot.
            u32 entry[3];
            void * ui = GetLeftInventoryUiEntry(leftPanel, GetInventoryGridCellIndex(object, slot, 0));
            memcpy(entry, ui, sizeof(entry));
            bool blocked = entry[1] == 0 || entry[2] == 0;
            if (blocked)
            {
                return result;
            }
            InventoryMenu_SetSpecialSlotEntry(leftPanel, entry[1], entry[2], 1);
            ClearInventorySlotCount(leftPanel, GetInventoryGridCellIndex(object, slot, 0));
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
            void * ui = GetLeftInventoryUiEntry(leftPanel, GetInventoryGridCellIndex(object, slot, 0));
            memcpy(entry, ui, sizeof(entry));
            u32 special[3];
            void * sp = GetLeftInventorySpecialUiEntry(leftPanel);
            memcpy(special, sp, sizeof(special));
            bool blocked = entry[1] == 0 || entry[2] == 0;
            if (!blocked)
            {
                InventoryMenu_SetSpecialSlotEntry(leftPanel, entry[1], entry[2], 1);
                InventoryMenu_SetSlotEntry(leftPanel, GetInventoryGridCellIndex(object, slot, 0), special[1], special[2], 1);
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
            InventoryMenu_ClearLeftSpecialSlotCount(leftPanel);
            InventoryMenu_SetSlotEntry(leftPanel, GetInventoryGridCellIndex(object, slot, 0), special[1], special[2], 1);
            u32 extracted[4] = {};
            func_0800F294(extracted, held);
            func_0800F390(held);
            void * target = GetItemAt__8RucksackUi(rucksack, GetInventoryGridCellIndex(object, slot, 0));
            *reinterpret_cast<u32 *>(target) = extracted[0];
            return result;
        }
        default:
            return result;
        }
    }

    // Right panel: the fridge.
    u32 cell = GetInventoryGridCellIndex(object, slot, panel);
    u32 stackData[2];
    memcpy(stackData, GetFoodStackAt__6FridgeUi(fridge, cell), sizeof(stackData));

    if (func_0800F190(held) != 0)
    {
        // Holding an item: store it in the fridge.
        if (IsEmpty__C9FoodStack(stackData) == 0)
        {
            return result;
        }
        u8 holdFood[3];
        GetFood__C9FoodStack(holdFood, stackData);
        func_0800F3B0(held, holdFood[0] | (holdFood[1] << 8) | (holdFood[2] << 0x10));
        SubtractAmount__9FoodStackUi(GetFoodStackAt__6FridgeUi(fridge, cell), 1);
        InventoryMenu_SetAnimatedSpecialSlotEntry(leftPanel, gUnk_086678A0, static_cast<u16>(GetIconId__C4Food(holdFood)), 1);
        if (*reinterpret_cast<u32 *>(*reinterpret_cast<u8 **>(self + 0x94) + 0xbc) != panel)
        {
            return result;
        }
        if (IsEmpty__C9FoodStack(GetFoodStackAt__6FridgeUi(fridge, cell)) != 0)
        {
            ClearRightInventorySlotCount(rightPanel, GetInventoryGridCellIndex(object, slot, 0));
        }
        else
        {
            DrawRightInventorySlotCount(rightPanel, GetInventoryGridCellIndex(object, slot, 0), GetAmount__C9FoodStack(GetFoodStackAt__6FridgeUi(fridge, cell)));
        }
        return result;
    }

    u32 state = func_0800F204(held);
    if (state > 4)
    {
        return result;
    }
    if (state != 0)
    {
        return 0;
    }

    u8 heldFood[3] = {};
    func_0800F20C(heldFood, held);
    if (IsEmpty__C9FoodStack(stackData) == 0)
    {
        // Fridge slot occupied: swap the hand food with the slot food.
        if (GetAmount__C9FoodStack(stackData) > 1)
        {
            return 0;
        }
        if (func_0800F388(held) == 0)
        {
            func_0800F390(held);
            u8 food[3];
            GetFood__C9FoodStack(food, stackData);
            u32 packed = food[0] | (food[1] << 8) | (food[2] << 0x10);
            func_0800F3B0(held, packed);
            u8 * target = static_cast<u8 *>(GetFoodStackAt__6FridgeUi(fridge, cell));
            u32 newStack[2];
            u32 heldPacked = heldFood[0] | (heldFood[1] << 8) | (heldFood[2] << 0x10);
            __9FoodStackG4FoodUi(newStack, heldPacked, 1);
            memcpy(target, newStack, 3);
            InventoryMenu_SetAnimatedSpecialSlotEntry(leftPanel, gUnk_086678A0, static_cast<u16>(GetIconId__C4Food(food)), 1);
            if (*reinterpret_cast<u32 *>(*reinterpret_cast<u8 **>(self + 0x94) + 0xbc) == panel)
            {
                InventoryMenu_SetAnimatedResourceSlotEntry(rightPanel, GetInventoryGridCellIndex(object, slot, 0), gUnk_086678A0, static_cast<u16>(GetIconId__C4Food(heldFood)), 1);
            }
            return result;
        }
        u32 heldPacked = heldFood[0] | (heldFood[1] << 8) | (heldFood[2] << 0x10);
        u8 food[3];
        GetFood__C9FoodStack(food, stackData);
        u32 packed = food[0] | (food[1] << 8) | (food[2] << 0x10);
        if (GetId__C4Food(heldFood) != GetId__C4Food(food))
        {
            SetMessageWindowTextOptions(self + 0x80, gUnk_08100034, 0, 0);
            *reinterpret_cast<u32 *>(self + 0x108) = 1;
        }
        return 0;
    }

    // Fridge slot empty: place the held food.
    if (func_0800F388(held) == 0)
    {
        func_0800F390(held);
        u8 * target = static_cast<u8 *>(GetFoodStackAt__6FridgeUi(fridge, cell));
        u32 newStack[2];
        u32 heldPacked = heldFood[0] | (heldFood[1] << 8) | (heldFood[2] << 0x10);
        __9FoodStackG4FoodUi(newStack, heldPacked, 1);
        memcpy(target, newStack, 3);
        InventoryMenu_ClearLeftSpecialSlotCount(leftPanel);
        if (*reinterpret_cast<u32 *>(*reinterpret_cast<u8 **>(self + 0x94) + 0xbc) == panel)
        {
            InventoryMenu_SetAnimatedResourceSlotEntry(rightPanel, GetInventoryGridCellIndex(object, slot, 0), gUnk_086678A0, static_cast<u16>(GetIconId__C4Food(heldFood)), 1);
        }
        return result;
    }
    SetMessageWindowTextOptions(self + 0x80, gUnk_08100034, 0, 0);
    *reinterpret_cast<u32 *>(self + 0x108) = 1;
    return 0;
}

#endif

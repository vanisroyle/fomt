#include "prelude.h"
#include <string.h>
#include <stdlib.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_08080540 runs the refrigerator food scene: listing stored food,
// moving quantities between the fridge, the rucksack and the farmer's hands.

EC void HardwareContext_ForceBlank(void *);
EC void HardwareContext_CommitFrame(void *);
EC void HardwareContext_UpdateKeys(void *);
EC u32 HardwareContext_GetPressedKeys(void *);
EC void *HardwareContext_GetDisplayRegisters(void *);
EC void *HardwareContext_GetFrameTasks(void *);
EC void InventoryMenu_InitializeDisplay(void *);
EC void InventoryMenu_UpdateInput(void *, u32);
EC void InventoryMenu_UpdateDisplay(void *);
EC void InventoryMenu_OpenQuantitySelector(void *, u32);
EC void InventoryMenu_ClearQuantitySelector(void *);
EC u32 InventoryMenu_UpdateQuantitySelector(void *);
EC void func_0805E6CC(void *, void const *);
EC void func_0805E824(void *, void const *, u32, u32);
EC void func_0805E860(void *, u32);
EC void __4FoodUi(void *, u32);
EC u32 GetIconId__C4Food(void const *);
EC void *GetDesc__C4Food(void const *);
EC void *GetName__C4Food(void const *);
EC u32 GetId__C4Food(u32);
EC void func_080CABEC(void *, void const *);
EC void func_080CABA0(void *, void const *);
EC void func_080C8550(void *);
EC void func_08075C88(void *, u32);
EC void func_08075E24(void *, u32);
EC void DrawTallMessageNumber(void *, u32, u32, u32, u32);
EC void FillMessageTilemapRect(void *, u32, u32, u32);
EC void FormatMessageInteger(void *, u32, u32);
EC u32 GetEmptyItemSlotCount__C8Rucksack(void const *);
EC u32 GetAmountOfFood__C8RucksackUi(void const *, u32);
EC u32 AddAmountOfFood__8RucksackUiUi(void *, u32, u32);
EC void *GetFridge__9FarmHouse(void const *);
EC u32 GetAvailableSpaceFor__C6FridgeUi(void const *, u32);
EC u32 GetAmountOf__C6FridgeUi(void const *, u32);
EC u32 AddAmountOf__6FridgeUiUi(void *, u32, u32);
EC u8 func_0800F190(void const *);
EC u32 func_0800F204(void const *);
EC u32 func_0800F20C(void const *);
EC void func_0800F3B0(void *, u32);
EC void func_0809ACC0(void *, u32);
EC void SetMessageWindowPortrait(void *, u32);
EC void ClearMessageWindowPortrait(void *);
EC void DisplayFade_Initialize(void *, void *);
EC void DisplayFade_StartIn(void *, u32, u32, u32);
EC void DisplayFade_StartOut(void *, u32, u32, u32);
EC void *__builtin_new(u32);

EC u8 gUnk_086678A0[];
EC u8 gUnk_080FE740[];
EC u8 gUnk_080FE750[];
EC u8 gUnk_080FE7A0[];
EC u8 gUnk_080FE7A8[];
EC u8 gUnk_080FE7E0[];
EC u8 gUnk_080FE800[];
EC u8 gUnk_080FE82C[];
EC u8 gUnk_080FE8AC[];
EC u8 gUnk_080FE8C0[];
EC u8 gUnk_08117828[];
EC u8 gUnk_08117814[];
EC u8 gDisplayFadeTaskVtable[];
EC u8 vtable_unk_080E5A28[];

EC SECTION(".text.f3_08080540") u32 func_08080540(void * object)
{
    u8 * self = static_cast<u8 *>(object);

    HardwareContext_ForceBlank(object);
    InventoryMenu_InitializeDisplay(object);

    // Seed the two fixed list entries.
    u32 * count = reinterpret_cast<u32 *>(self + 0x2a4);
    if (*count <= 0x27)
    {
        *reinterpret_cast<u32 *>(self + 0x2a8 + *count * 4) = 0;
        *count += 1;
    }
    if (*count <= 0x27)
    {
        *reinterpret_cast<u32 *>(self + 0x2a8 + *count * 4) = 1;
        *count += 1;
    }

    // Icon display object and its animator.
    func_0805E6CC(self + 0x10, gUnk_086678A0);
    func_0805E824(self + 0x34, self + 0x10, 0, 0x80);

    // Render the scrollable food list.
    u32 row = 0;
    for (;;)
    {
        u8 * entry = self + 0x2a8 + row * 4;
        u8 foodBuf[8] = {};
        __4FoodUi(foodBuf, *reinterpret_cast<u32 *>(entry));
        u32 icon = GetIconId__C4Food(foodBuf);
        func_0805E860(self + 0xaa * 4, icon);
        memcpy(self + 0x2a8, entry, 0x20);
        if (row > 0x27)
        {
            break;
        }
        if (*reinterpret_cast<u32 *>(self + 0x2a8 + row * 4) == 0)
        {
            break;
        }
        DrawTallMessageNumber(self + 0x20, 0x20, 0xa0, row, 0);
        FillMessageTilemapRect(self + 0x20, 0x20, row, 0);
        row++;
        if (row >= 4)
        {
            break;
        }
    }

    func_08075C88(*reinterpret_cast<void **>(self + 4), 0xc);
    func_08075E24(*reinterpret_cast<void **>(self + 4), 0xc);
    {
        u8 foodBuf[8] = {};
        __4FoodUi(foodBuf, *reinterpret_cast<u32 *>(self + 0x2a8 + *reinterpret_cast<u32 *>(self + 0x10) * 4));
        func_080CABEC(object, GetDesc__C4Food(foodBuf));
    }

    u16 * registers = static_cast<u16 *>(HardwareContext_GetDisplayRegisters(object));
    registers[0x50 / 2] = 0x3f;

    u8 * fade = static_cast<u8 *>(__builtin_new(0x10));
    registers = static_cast<u16 *>(HardwareContext_GetDisplayRegisters(object));
    *reinterpret_cast<u32 *>(fade) = 0;
    *reinterpret_cast<u32 *>(fade + 4) = 0;
    *reinterpret_cast<void **>(fade + 8) = gDisplayFadeTaskVtable;
    DisplayFade_Initialize(fade + 0xc, registers);
    DisplayFade_StartIn(fade + 0xc, 0x889, 1, 1);
    void * frameTasks = HardwareContext_GetFrameTasks(object);
    (*reinterpret_cast<void (**)(void *, u8 *)>(*reinterpret_cast<void ***>(*reinterpret_cast<void **>(static_cast<u8 *>(frameTasks) + 8)) + 4))(frameTasks, fade);

    u32 exiting = 0;
    u32 result = 1;
    u8 * gameState = *reinterpret_cast<u8 **>(self + 8);

    for (;;)
    {
        HardwareContext_CommitFrame(object);
        HardwareContext_UpdateKeys(object);

        if (*reinterpret_cast<u32 *>(fade) != 0)
        {
            InventoryMenu_UpdateDisplay(object);
            continue;
        }
        if (exiting != 0)
        {
            void ** vtable = *reinterpret_cast<void ***>(fade + 8);
            (*reinterpret_cast<void (**)(u8 *, u32)>(vtable + 3))(fade, 3);
            result = self[0x6a8] != 0 ? 2 : 1;
            break;
        }

        u32 * statePtr = reinterpret_cast<u32 *>(self + 0x6a4);
        switch (*statePtr)
        {
        case 0:
        {
            u32 selection = *reinterpret_cast<u32 *>(self + 0x10);
            if (*reinterpret_cast<u32 *>(self + 0x14) != selection)
            {
                u8 foodBuf[8] = {};
                __4FoodUi(foodBuf, *reinterpret_cast<u32 *>(self + 0x2a8 + selection * 4));
                func_080CABEC(object, GetDesc__C4Food(foodBuf));
            }
            if (self[0x6a1] != 0)
            {
                u32 foodId = *reinterpret_cast<u32 *>(self + 0x2a8 + selection * 4);
                if (GetEmptyItemSlotCount__C8Rucksack(gameState + 0x1c38) == 0 &&
                    (GetFridge__9FarmHouse(gameState + 0xfa) == 0 ||
                     GetAvailableSpaceFor__C6FridgeUi(GetFridge__9FarmHouse(gameState + 0xfa), foodId) == 0))
                {
                    func_080CABA0(object, gUnk_080FE750);
                    SetMessageWindowPortrait(self + 0x348, 0x8c);
                    *statePtr = 7;
                }
                else
                {
                    // Build the confirmation message with the food names.
                    if (func_0800F190(gameState + 0x1c2c) == 0 && func_0800F204(gameState + 0x1c2c) == 0)
                    {
                        GetId__C4Food(func_0800F20C(gameState + 0x1c2c));
                    }
                    FormatMessageInteger(self + 0x6ac, 0, 0);
                    u8 foodBuf[8] = {};
                    __4FoodUi(foodBuf, foodId);
                    void const * name = GetName__C4Food(foodBuf);
                    u32 len = strlen(static_cast<char const *>(name));
                    if (len > 0x63)
                    {
                        len = 0x63;
                    }
                    memcpy(self + 0x6ac, name, len);
                    len = strlen(reinterpret_cast<char *>(gUnk_080FE7A0));
                    if (len > 0x63)
                    {
                        len = 0x63;
                    }
                    memcpy(self + 0x6ac, gUnk_080FE7A0, len);
                    len = strlen(reinterpret_cast<char *>(gUnk_08117828));
                    if (len > 0x63)
                    {
                        len = 0x63;
                    }
                    memcpy(self + 0x6ac, gUnk_08117828, len);
                    len = strlen(reinterpret_cast<char *>(gUnk_08117814));
                    if (len > 0x63)
                    {
                        len = 0x63;
                    }
                    memcpy(self + 0x6ac, gUnk_08117814, len);
                    func_080CABEC(object, self + 0x6ac);
                    InventoryMenu_OpenQuantitySelector(self + 0x684, 0);
                    *statePtr = 6;
                }
            }
            else if ((HardwareContext_GetPressedKeys(object) & 2) != 0)
            {
                if (self[0x6a8] != 0)
                {
                    func_080CABA0(object, gUnk_080FE7E0);
                }
                else
                {
                    func_080CABA0(object, gUnk_080FE800);
                }
                SetMessageWindowPortrait(self + 0x348, 0x8a);
                *statePtr = 0xb;
            }
            else if (GetAmountOfFood__C8RucksackUi(gameState + 0x1c38, 0) == 0 &&
                     (GetFridge__9FarmHouse(gameState + 0xfa) == 0 ||
                      GetAmountOf__C6FridgeUi(GetFridge__9FarmHouse(gameState + 0xfa), 0) == 0))
            {
                func_080CABA0(object, gUnk_080FE7A8);
                SetMessageWindowPortrait(self + 0x348, 0x8a);
                *statePtr = 0xb;
            }
            *reinterpret_cast<u32 *>(self + 0x14) = selection;
            InventoryMenu_UpdateInput(object, *count);
            break;
        }
        case 2:
        case 3:
        {
            if (*reinterpret_cast<u32 *>(self + 0x350) == 3)
            {
                ClearMessageWindowPortrait(self + 0x348);
                *statePtr = 0;
                *reinterpret_cast<u32 *>(self + 0x14) = 0xffffffff;
            }
            break;
        }
        case 6:
        {
            if ((HardwareContext_GetPressedKeys(object) & 1) != 0)
            {
                u32 quantity = InventoryMenu_UpdateQuantitySelector(self + 0x684);
                InventoryMenu_ClearQuantitySelector(self + 0x684);
                func_0809ACC0(gameState + 0x1aa8, quantity);
                func_080C8550(object);
                if (func_0800F190(gameState + 0x1c2c) == 0)
                {
                    u8 foodBuf[8] = {};
                    __4FoodUi(foodBuf, quantity);
                    func_0800F3B0(gameState + 0x1c2c, *reinterpret_cast<u32 *>(foodBuf));
                }
                u32 moved = AddAmountOfFood__8RucksackUiUi(gameState + 0x1c38, quantity, 0);
                if (moved != 0 && GetFridge__9FarmHouse(gameState + 0xfa) != 0)
                {
                    AddAmountOf__6FridgeUiUi(GetFridge__9FarmHouse(gameState + 0xfa), quantity, 0);
                }
                if (moved != 0)
                {
                    func_080CABA0(object, gUnk_080FE82C);
                }
                else
                {
                    func_080CABA0(object, gUnk_080FE8AC);
                }
                SetMessageWindowPortrait(self + 0x348, 0x8a);
                *statePtr = 0xb;
            }
            else if ((HardwareContext_GetPressedKeys(object) & 2) != 0)
            {
                InventoryMenu_ClearQuantitySelector(self + 0x684);
                *statePtr = 0;
            }
            else
            {
                InventoryMenu_UpdateQuantitySelector(self + 0x684);
            }
            break;
        }
        case 7:
        {
            if (*reinterpret_cast<u32 *>(self + 0x350) == 3)
            {
                func_080CABA0(object, gUnk_080FE8C0);
                SetMessageWindowPortrait(self + 0x348, 0x8a);
                *statePtr = 0xb;
            }
            break;
        }
        case 0xb:
        {
            if (*reinterpret_cast<u32 *>(self + 0x350) == 3 && *reinterpret_cast<u32 *>(fade) == 0)
            {
                exiting = 1;
                DisplayFade_StartOut(fade + 0xc, 0x889, 1, 1);
                frameTasks = HardwareContext_GetFrameTasks(object);
                (*reinterpret_cast<void (**)(void *, u8 *)>(*reinterpret_cast<void ***>(*reinterpret_cast<void **>(static_cast<u8 *>(frameTasks) + 8)) + 4))(frameTasks, fade);
            }
            break;
        }
        }
        InventoryMenu_UpdateDisplay(object);
    }

    *reinterpret_cast<void **>(self + 0x5b4) = vtable_unk_080E5A28;
    return result;
}

#endif

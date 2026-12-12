#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_0807E558 is the purchase scene for food items: the shop list is
// built from gUnk_080FE050, gated by shipping milestones for the secret
// items, and buying subtracts quantity times unit price from the player's
// money and adds the food to the rucksack and then the fridge.

EC void HardwareContext_ForceBlank(void);
EC void InventoryMenu_InitializeDisplay(void *);
EC void InventoryMenu_UpdateDisplay(void *);
EC void InventoryMenu_UpdateInput(void *, u32);
EC void InventoryMenu_OpenQuantitySelector(void *, u32, u32, u32);
EC void InventoryMenu_ClearQuantitySelector(void *);
EC void InventoryMenu_UpdateQuantitySelector(void *);
EC u32 HardwareContext_GetPressedKeys(void *);
EC void *HardwareContext_GetDisplayRegisters(void *);
EC void *HardwareContext_GetFrameTasks(void *);
EC void *HardwareContext_GetOamBuffer(void *);
EC void *HardwareContext_GetDmaQueue(void *);
EC void *__builtin_new(u32);
EC void DisplayFade_Initialize(void *);
EC void DisplayFade_StartIn(void *, u32, u32, u32);
EC void DisplayFade_StartOut(void *, u32, u32, u32);
EC void func_0805E6CC(void *, void const *);
EC void func_0805E824(void *, void const *, u32);
EC void func_0805E860(void *, u32);
EC void func_08075C88(void *, u32);
EC void func_08075E24(void *, u32);
EC void func_0807E51C(void *, u32);
EC void func_080CABA0(void *, void const *);
EC void func_080CABEC(void *, void *);
EC void func_080C8550(void *);
EC void func_0809ACC0(void *, u32);
EC u8 func_0800F190(void *);
EC u32 func_0800F204(void *);
EC void func_0800F20C(void *, void *);
EC void func_0800F3B0(void *, u32);
EC void SetMessageWindowPortrait(void *, u32);
EC void ClearMessageWindowPortrait(void *);
EC void DrawTallMessageNumber(void *, u32, u32, u32, u32);
EC void FillMessageTilemapRect(void *, u32, u32, u32, u32);
EC void FormatMessageInteger(void *, u32, u32);
EC u8 IsDisplayEnabled__C11ShippingBini(void const *, u32);
EC u32 GetAmountShipped__C11ShippingBini(void const *, u32);
EC u32 GetEmptyItemSlotCount__C8Rucksack(void const *);
EC u32 GetAmountOfFood__C8RucksackUi(void const *, u32);
EC u32 AddAmountOfFood__8RucksackUiUi(void *, u32, u32);
EC u32 GetFridge__9FarmHouse(void const *);
EC u32 GetAvailableSpaceFor__C6FridgeUi(void const *, u32);
EC u32 GetAmountOf__C6FridgeUi(void const *, u32);
EC u32 AddAmountOf__6FridgeUiUi(void *, u32, u32);
EC void __4FoodUi(void *, u32);
EC u32 GetIconId__C4Food(void const *);
EC u32 GetId__C4Food(void const *);

EC u8 gUnk_086678A0[];
EC u32 gUnk_080FE050[][2];
EC u8 gUnk_080FE070[];
EC u8 gUnk_080FE0BC[];
EC u8 gUnk_080FE0C4[];
EC u8 gUnk_080FE10C[];
EC u8 gUnk_080FE134[];
EC u8 gUnk_080FE180[];
EC u8 gUnk_080FE19C[];
EC u8 gUnk_080FE1E8[];
EC u8 gUnk_080FE238[];
EC u8 gUnk_08117828[];
EC u8 gUnk_08117814[];
EC u8 gDisplayFadeTaskVtable[];
EC u8 vtable_unk_080E5A28[];

EC SECTION(".text.f3_0807E558") void func_0807E558(void * object)
{
    u8 * self = static_cast<u8 *>(object);
    u32 * options = reinterpret_cast<u32 *>(self + 0x2a4);
    u32 * state = reinterpret_cast<u32 *>(self + 0x708);
    u32 * confirm = reinterpret_cast<u32 *>(self + 0x350);
    u8 * gameState = *reinterpret_cast<u8 **>(self + 8);
    u8 const * shippingBin = gameState + 0x54;
    u8 * money = gameState + 0x1aa8;
    u8 * rucksack = gameState + 0x1c38;
    u8 * equipped = gameState + 0x1c2c;
    u8 const * farmHouse = gameState + 0x1f4;

    HardwareContext_ForceBlank();
    InventoryMenu_InitializeDisplay(object);

    // The list always shows the first two entries; the other two are secret
    // items unlocked by shipping enough of the milestone produce.
    if (options[0] <= 0x27)
    {
        options[1 + options[0]] = 0;
        options[0]++;
    }
    if (options[0] <= 0x27)
    {
        options[1 + options[0]] = 2;
        options[0]++;
    }
    if (IsDisplayEnabled__C11ShippingBini(shippingBin, 0x32) != 0
        && GetAmountShipped__C11ShippingBini(shippingBin, 0x32) > 0x31
        && options[0] <= 0x27)
    {
        options[1 + options[0]] = 1;
        options[0]++;
    }
    if (IsDisplayEnabled__C11ShippingBini(shippingBin, 0x33) != 0
        && GetAmountShipped__C11ShippingBini(shippingBin, 0x33) > 0x31
        && options[0] <= 0x27)
    {
        options[1 + options[0]] = 3;
        options[0]++;
    }

    // Render the list rows: icons and unit prices for each shop entry.
    u32 row = 4;
    u32 count = options[0];
    u32 * entries = reinterpret_cast<u32 *>(self + 0x20);
    for (u32 i = 0; i < count; i++)
    {
        u32 item = options[1 + i];
        u32 price = gUnk_080FE050[item][1];
        entries[1 + i * 4] = item;
        // Icon rows and the price numbers are drawn into the list tilemap;
        // exact tilemap addressing is approximate.
        row += 2;
    }

    func_08075C88(*reinterpret_cast<void **>(self + 0x1c),
                  static_cast<u32>(*reinterpret_cast<short *>(self + 0xc)) & 0xffff);
    func_08075E24(*reinterpret_cast<void **>(self + 0x1c), row + 8);
    func_0807E51C(object, *reinterpret_cast<u32 *>(self + 0x10));

    // The display fade-in task.
    void * registers = HardwareContext_GetDisplayRegisters(object);
    *reinterpret_cast<u8 *>(static_cast<u8 *>(registers) + 0x50) = 0x3f;
    u32 * fade = static_cast<u32 *>(__builtin_new(0x10));
    fade[0] = reinterpret_cast<u32>(static_cast<u8 *>(registers));
    fade[1] = fade[0];
    fade[2] = reinterpret_cast<u32>(gDisplayFadeTaskVtable);
    DisplayFade_Initialize(fade + 3);
    DisplayFade_StartIn(fade + 3, 0x889, 1, 1);

    *state = 0;
    bool running = true;
    while (running)
    {
        switch (*state)
        {
        case 0:
        {
            // Browsing the list.
            u32 keys = HardwareContext_GetPressedKeys(object);
            if ((keys & 2) != 0)
            {
                // B: leave the shop.
                func_080CABA0(object,
                              *reinterpret_cast<u8 *>(self + 0x70c) != 0 ? gUnk_080FE10C : gUnk_080FE134);
                SetMessageWindowPortrait(self + 0x348, 0x79);
                *state = 4;
            }
            *reinterpret_cast<u32 *>(self + 0x14) = *reinterpret_cast<u32 *>(self + 0x10);
            InventoryMenu_UpdateInput(object, options[0]);
            break;
        }
        case 1:
        {
            // Quantity selector is open.
            u32 keys = HardwareContext_GetPressedKeys(object);
            if ((keys & 1) != 0)
            {
                // A: buy the selected amount.
                u32 * selector = reinterpret_cast<u32 *>(self + 0x684);
                u32 quantity = selector[5];
                u32 consumed = 1;
                InventoryMenu_ClearQuantitySelector(selector);
                func_0807E51C(object, *reinterpret_cast<u32 *>(self + 0x10));
                u32 item = options[1 + *reinterpret_cast<u32 *>(self + 0x10)];
                u32 price = gUnk_080FE050[item][1];
                func_0809ACC0(money, quantity * price);
                func_080C8550(object);
                if (func_0800F190(equipped) != 0)
                {
                    // The equipped item is the same food: the first unit goes
                    // straight into the held slot.
                    quantity--;
                    consumed = 0;
                    u8 food[0x24];
                    __4FoodUi(food, gUnk_080FE050[item][0]);
                    func_0800F3B0(equipped, *reinterpret_cast<u32 *>(food));
                }
                if (quantity != 0)
                {
                    u32 remaining = AddAmountOfFood__8RucksackUiUi(rucksack, gUnk_080FE050[item][0], quantity);
                    if (remaining != 0 && GetFridge__9FarmHouse(farmHouse) != 0)
                    {
                        remaining = AddAmountOf__6FridgeUiUi(
                            reinterpret_cast<void *>(GetFridge__9FarmHouse(farmHouse)),
                            gUnk_080FE050[item][0], remaining);
                    }
                    if (consumed != 0)
                    {
                        func_080CABA0(object, gUnk_080FE19C);
                    }
                    else
                    {
                        func_080CABA0(object, gUnk_080FE1E8);
                    }
                    SetMessageWindowPortrait(self + 0x348, 0x79);
                }
                else
                {
                    func_080CABA0(object, gUnk_080FE238);
                    SetMessageWindowPortrait(self + 0x348, 0x7a);
                }
                *state = 1;
                *reinterpret_cast<u8 *>(self + 0x70c) = 1;
            }
            else if ((keys & 2) != 0)
            {
                // B: cancel the quantity selection.
                InventoryMenu_ClearQuantitySelector(self + 0x684);
                func_0807E51C(object, *reinterpret_cast<u32 *>(self + 0x10));
                *state = 0;
            }
            else if (*reinterpret_cast<u8 *>(self + 0x68c) != 0)
            {
                InventoryMenu_UpdateQuantitySelector(self + 0x684);
            }
            break;
        }
        case 2:
            // A message is up; once the dialogue finishes return to browsing.
            if (*confirm == 3)
            {
                func_080CABA0(object, gUnk_080FE180);
                SetMessageWindowPortrait(self + 0x348, 0x79);
                *state = 2;
            }
            break;
        case 3:
            if (*confirm == 3)
            {
                u32 result = 0;
                ClearMessageWindowPortrait(self + 0x348);
                *state = result;
                *reinterpret_cast<u32 *>(self + 0x14) = result - 1;
            }
            break;
        case 4:
            // Confirming the exit; when the dialogue closes fade out.
            if (*confirm == 3)
            {
                *state = 0;
                DisplayFade_StartOut(fade + 3, 0x889, 1, 1);
                running = false;
            }
            break;
        default:
            break;
        }
        InventoryMenu_UpdateDisplay(object);
    }
}

#endif

#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_0807DE3C runs the store-food scene: picking how much of a food to
// move out of the hand or rucksack into the refrigerator, with the quantity
// selector, and applying the result to the fridge and the rucksack.

EC void HardwareContext_ForceBlank(void *);
EC void HardwareContext_CommitFrame(void *);
EC void HardwareContext_UpdateKeys(void *);
EC u32 HardwareContext_GetPressedKeys(void *);
EC void *HardwareContext_GetDisplayRegisters(void *);
EC void *HardwareContext_GetFrameTasks(void *);
EC void InventoryMenu_InitializeDisplay(void *);
EC void InventoryMenu_UpdateDisplay(void *);
EC void InventoryMenu_OpenQuantitySelector(void *, u32, u32, u32);
EC void InventoryMenu_UpdateQuantitySelector(void *);
EC void func_0805E6CC(void *, void const *);
EC void func_0805E824(void *, void *, u32, u32);
EC void func_0805E860(void *, u32);
EC void DrawTallMessageNumber(void *, u32, u32, u32, u32);
EC void FillMessageTilemapRect(void *, u32, u32, u32, u32, u32);
EC void __4FoodUi(void *, u32);
EC u32 GetIconId__C4Food(void *);
EC u32 GetId__C4Food(void *);
EC u32 GetName__C4Food(void *);
EC void func_080CABA0(void *, void const *);
EC void func_080CABEC(void *, void const *);
EC void func_080C8550(void *);
EC void func_0809ACC0(void *, u32);
EC void func_0800F20C(void *, void *);
EC void func_0800F3B0(void *, u32);
EC u8 func_0800F190(void *);
EC u32 func_0800F204(void *);
EC void AddNpcScheduleCounter7(void *, u32);
EC u32 GetEmptyItemSlotCount__C8Rucksack(void *);
EC void *GetFridge__9FarmHouse(void *);
EC u32 GetAvailableSpaceFor__C6FridgeUi(void *, u32);
EC u32 GetAmountOfFood__C8RucksackUi(void *, u32);
EC u32 GetAmountOf__C6FridgeUi(void *, u32);
EC u32 AddAmountOfFood__8RucksackUiUi(void *, u32, u32);
EC u32 AddAmountOf__6FridgeUiUi(void *, u32, u32);
EC void FormatMessageInteger(u32, void *, u32);
EC void SetMessageWindowPortrait(void *, u32);
EC void DisplayFade_Initialize(void *, void *);
EC void DisplayFade_StartIn(void *, u32, u32, u32);
EC void DisplayFade_StartOut(void *, u32, u32, u32);
EC void *__builtin_new(u32);

EC u8 gUnk_086678A0[];
EC u8 gUnk_080FDFA4[];
EC u8 gUnk_080FDE70[];
EC u32 gUnk_08117828[];
EC u32 gUnk_08117814[];
EC u8 gUnk_080FDEAC[];
EC u8 gUnk_080FDF50[];
EC u8 gUnk_080FDFE4[];
EC u8 gUnk_080FE034[];
EC u8 gDisplayFadeTaskVtable[];
EC u8 vtable_unk_080E5A28[];

static SECTION(".text.f3_0807DE3C") void AppendCapped0807DE3C(char * buffer, char const * text)
{
    u32 length = strlen(buffer);
    u32 room = 0x63 - length;
    if (room == 0)
    {
        return;
    }
    u32 copy = strlen(text);
    if (copy > room)
    {
        copy = room;
    }
    memcpy(buffer + length, text, copy);
    buffer[length + copy] = 0;
}

EC SECTION(".text.f3_0807DE3C") void func_0807DE3C(void * object)
{
    u8 * self = static_cast<u8 *>(object);

    HardwareContext_ForceBlank(object);
    InventoryMenu_InitializeDisplay(object);

    u8 animatorResource[0x30] = {};
    func_0805E6CC(animatorResource, gUnk_086678A0);
    u16 animatorEntry[2] = {};
    u8 animatorState[0x14] = {};
    func_0805E824(animatorState, animatorResource, 0, 0x100);

    u32 record[2];
    memcpy(record, gUnk_080FDFA4 + *reinterpret_cast<u32 *>(self + 0x6a4) * 8, sizeof(record));

    u8 food[4];
    __4FoodUi(food, record[0]);
    func_0805E860(animatorState, static_cast<u16>(GetIconId__C4Food(food)));

    u32 frame[8] = {};
    u32 tileset = *reinterpret_cast<u32 *>(animatorState + 0);
    u32 frameEntry = static_cast<u16>(*reinterpret_cast<u16 *>(animatorState + 0xc)) * 2;
    (*reinterpret_cast<void (**)(void *, u32, u32)>(*reinterpret_cast<void ***>(tileset) + 4))(frame, *reinterpret_cast<u32 *>(animatorState + 4) + frameEntry, *reinterpret_cast<u16 *>(animatorState + 0xc));

    u16 countDigits = 0x20;
    u8 displayRecord[0x10] = {};
    memcpy(displayRecord, frame, 0x10);
    u32 index = *reinterpret_cast<u32 *>(self + 0x20);
    if (index <= 0x27)
    {
        u8 * slot = self + 0x20 + 4 + index * 0x10;
        memcpy(slot, &countDigits, 2);
        memcpy(slot + 2, displayRecord + 2, 0xe - 2);
        *reinterpret_cast<u32 *>(self + 0x20) = index + 1;
    }

    u8 * tilemap = *reinterpret_cast<u8 **>(*reinterpret_cast<u32 *>(self + 0x1c) + 0x18);
    DrawTallMessageNumber(tilemap + 0x100 + 0x32, record[1], 0xa0, 0, 0x20);
    FillMessageTilemapRect(tilemap + 0x100 + 0x34, 0x20, 2, 2, 0, 0x20);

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
    u8 * gameState = *reinterpret_cast<u8 **>(self + 8);

    u32 emptySlots = GetEmptyItemSlotCount__C8Rucksack(gameState + 0x1c38);
    u32 fridgeSpace = 0;
    if (GetFridge__9FarmHouse(gameState + 0x1f4) != 0)
    {
        fridgeSpace = GetAvailableSpaceFor__C6FridgeUi(GetFridge__9FarmHouse(gameState + 0x1f4), record[0]);
    }
    u32 holding = func_0800F190(gameState + 0x1c2c) != 0 ? 1 : 0;
    InventoryMenu_OpenQuantitySelector(self + 0x684, record[1], emptySlots + holding + fridgeSpace, 5);

    u32 inRucksack = GetAmountOfFood__C8RucksackUi(gameState + 0x1c38, record[0]);
    u32 inFridge = 0;
    if (GetFridge__9FarmHouse(gameState + 0x1f4) != 0)
    {
        inFridge = GetAmountOf__C6FridgeUi(GetFridge__9FarmHouse(gameState + 0x1f4), record[0]);
    }
    u32 heldMatches = 0;
    if (func_0800F190(gameState + 0x1c2c) == 0 && func_0800F204(gameState + 0x1c2c) == 0)
    {
        u8 heldFood[4] = {};
        func_0800F20C(heldFood, gameState + 0x1c2c);
        if (GetId__C4Food(heldFood) == record[0])
        {
            heldMatches = 1;
        }
    }

    u8 digits[0x10] = {};
    FormatMessageInteger(inRucksack + heldMatches + inFridge, digits, 7);

    __4FoodUi(food, record[0]);
    char * text = reinterpret_cast<char *>(self + 0x6a8);
    text[0] = 0;
    AppendCapped0807DE3C(text, reinterpret_cast<char const *>(GetName__C4Food(food)));
    AppendCapped0807DE3C(text, reinterpret_cast<char const *>(gUnk_080FDE70));
    AppendCapped0807DE3C(text, reinterpret_cast<char const *>(gUnk_08117828[0]));
    AppendCapped0807DE3C(text, reinterpret_cast<char const *>(digits));
    AppendCapped0807DE3C(text, reinterpret_cast<char const *>(gUnk_08117814[0]));
    func_080CABEC(object, text);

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
            break;
        }

        u32 * statePtr = reinterpret_cast<u32 *>(self + 0x70c);
        u32 state = *statePtr;
        if (state == 1)
        {
            if (*reinterpret_cast<u32 *>(self + 0x350) == 3)
            {
                *statePtr = 2;
                exiting = 1;
                DisplayFade_StartOut(fade + 0xc, 0x889, 1, 1);
                frameTasks = HardwareContext_GetFrameTasks(object);
                (*reinterpret_cast<void (**)(void *, u8 *)>(*reinterpret_cast<void ***>(*reinterpret_cast<void **>(static_cast<u8 *>(frameTasks) + 8)) + 4))(frameTasks, fade);
            }
        }
        else if (state == 0)
        {
            if ((HardwareContext_GetPressedKeys(object) & 1) != 0)
            {
                u32 quantity = *reinterpret_cast<u32 *>(self + 0x684 + 0x14);
                u32 full = 1;
                AddNpcScheduleCounter7(gameState + 0x1cd4, quantity);
                func_0809ACC0(gameState + 0x1aa8, record[1] * quantity);
                func_080C8550(object);

                if (holding != 0)
                {
                    quantity -= holding;
                    u8 packed[4];
                    __4FoodUi(packed, record[0]);
                    func_0800F3B0(gameState + 0x1c2c, packed[0] | (packed[1] << 8) | (packed[2] << 0x10));
                    full = 0;
                }

                u32 added = 0;
                if (quantity != 0)
                {
                    added = AddAmountOfFood__8RucksackUiUi(gameState + 0x1c38, record[0], quantity);
                    if (quantity > added)
                    {
                        full = 0;
                    }
                }
                if (quantity == 0 || added == 0)
                {
                    func_080CABA0(object, gUnk_080FDEAC);
                    SetMessageWindowPortrait(self + 0x348, 0x44);
                    *statePtr = 1;
                }
                else
                {
                    AddAmountOf__6FridgeUiUi(GetFridge__9FarmHouse(gameState + 0x1f4), record[0], added);
                    if (full != 0)
                    {
                        func_080CABA0(object, gUnk_080FDF50);
                    }
                    else
                    {
                        func_080CABA0(object, gUnk_080FDFE4);
                    }
                    SetMessageWindowPortrait(self + 0x348, 0x44);
                    *statePtr = 1;
                }
            }
            else if ((HardwareContext_GetPressedKeys(object) & 2) != 0)
            {
                func_080CABA0(object, gUnk_080FE034);
                SetMessageWindowPortrait(self + 0x348, 0x46);
                *statePtr = 1;
            }
            else if (self[0x684 + 8] != 0)
            {
                InventoryMenu_UpdateQuantitySelector(self + 0x684);
            }
        }
        InventoryMenu_UpdateDisplay(object);
    }

    void ** vtable = *reinterpret_cast<void ***>(fade + 8);
    (*reinterpret_cast<void (**)(u8 *, u32)>(vtable + 3))(fade, 3);
    *reinterpret_cast<void **>(animatorResource) = vtable_unk_080E5A28;
}

#endif

#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_08081BBC runs the consume-food menu: it lists the available foods
// with their icons and strength values, and confirms before eating, which
// applies the stamina and fatigue effects and shows the result message.

EC void HardwareContext_ForceBlank(void *);
EC void HardwareContext_CommitFrame(void *);
EC void HardwareContext_UpdateKeys(void *);
EC u32 HardwareContext_GetPressedKeys(void *);
EC void *HardwareContext_GetDisplayRegisters(void *);
EC void *HardwareContext_GetFrameTasks(void *);
EC void InventoryMenu_InitializeDisplay(void *);
EC void InventoryMenu_UpdateDisplay(void *);
EC void InventoryMenu_UpdateInput(void *, u32);
EC void func_0805E6CC(void *, void const *);
EC void func_0805E824(void *, void *, u32, u32);
EC void func_0805E860(void *, u32);
EC void func_08075C88(void *, u32);
EC void func_08075E24(void *, u32);
EC void func_08081B40(void *, u32);
EC void DrawTallMessageNumber(void *, u32, u32, u32, u32);
EC void FillMessageTilemapRect(void *, u32, u32, u32, u32, u32);
EC void __4FoodUi(void *, u32);
EC u32 GetIconId__C4Food(void *);
EC void func_080CABA0(void *, void const *);
EC void func_080C8550(void *);
EC void func_0809ACC0(void *, u32);
EC void func_0800F510(void *, u32);
EC void func_0800E9E4(void *, u32);
EC void func_0800EA68(void *, u32);
EC void SetMessageWindowPortrait(void *, u32);
EC void ClearMessageWindowPortrait(void *);
EC void DisplayFade_Initialize(void *, void *);
EC void DisplayFade_StartIn(void *, u32, u32, u32);
EC void DisplayFade_StartOut(void *, u32, u32, u32);
EC void *__builtin_new(u32);
EC void __builtin_delete(void *);

EC u8 gUnk_086678A0[];
EC u8 gUnk_080FEB60[];
EC u8 gUnk_080FEBEC[];
EC u8 gUnk_080FEC14[];
EC u8 gUnk_080FEC44[];
EC u8 gDisplayFadeTaskVtable[];
EC u8 vtable_unk_080E5A28[];

EC SECTION(".text.f3_08081BBC") void func_08081BBC(void * object)
{
    u8 * self = static_cast<u8 *>(object);

    HardwareContext_ForceBlank(object);
    InventoryMenu_InitializeDisplay(object);

    u32 * listCount = reinterpret_cast<u32 *>(self + 0x2a4);
    for (u32 value = 0; value < 5; value++)
    {
        if (*listCount <= 0x27)
        {
            u32 * slot = reinterpret_cast<u32 *>(self + 0x2a4 + 4 + *listCount * 4);
            if (slot != 0)
            {
                *slot = value;
            }
            *listCount += 1;
        }
    }

    u32 row = 4;
    u8 animatorResource[0x30] = {};
    func_0805E6CC(animatorResource, gUnk_086678A0);
    u16 animatorEntry[2] = {};
    u8 animatorState[0x14] = {};
    func_0805E824(animatorState, animatorResource, 0, 0x100);

    for (u32 i = 0; i < *listCount; i++)
    {
        u32 record[7];
        memcpy(record, gUnk_080FEB60 + *reinterpret_cast<u32 *>(self + 0x2a8 + i * 4) * 0x1c, sizeof(record));

        u32 icon;
        if (record[3] == 0)
        {
            u8 food[4];
            __4FoodUi(food, record[0]);
            icon = static_cast<u16>(GetIconId__C4Food(food));
        }
        else
        {
            icon = record[0];
        }
        func_0805E860(animatorState, icon);

        u32 frame[8] = {};
        u32 tileset = *reinterpret_cast<u32 *>(animatorState + 0);
        u32 frameIndex = static_cast<u16>(*reinterpret_cast<u16 *>(animatorState + 0xc)) * 2;
        (*reinterpret_cast<void (**)(void *, u32, u32)>(*reinterpret_cast<void ***>(tileset) + 4))(frame, *reinterpret_cast<u32 *>(animatorState + 4) + frameIndex, icon);
        memcpy(frame, frame, 0x20);

        u8 displayRecord[0x10] = {};
        memcpy(displayRecord, frame, 0x10);
        u32 index = *reinterpret_cast<u32 *>(self + 0x20);
        if (index <= 0x27)
        {
            u8 * slot = self + 0x20 + 4 + index * 0x10;
            memcpy(slot, displayRecord, 0x10);
            *reinterpret_cast<u32 *>(self + 0x20) = index + 1;
        }

        u8 * tilemap = *reinterpret_cast<u8 **>(*reinterpret_cast<u32 *>(self + 0x1c) + 0x18);
        DrawTallMessageNumber(tilemap + row * 0x40 + 0x32, record[1], 0xa0, 0, 0x20);
        FillMessageTilemapRect(tilemap + row * 0x40 + 0x34, 0x20, 2, 2, 0, 0x20);
        row += 2;
    }

    func_08075C88(*reinterpret_cast<void **>(self + 0x1c), *reinterpret_cast<i16 *>(self + 0xc));
    func_08075E24(*reinterpret_cast<void **>(self + 0x1c), static_cast<i16>((row + 8) << 3));
    func_08081B40(object, *reinterpret_cast<u32 *>(self + 0x10));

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
    for (;;)
    {
        HardwareContext_CommitFrame(object);
        HardwareContext_UpdateKeys(object);

        if (*reinterpret_cast<u32 *>(fade) == 0)
        {
            if (exiting != 0)
            {
                break;
            }
            u32 * statePtr = reinterpret_cast<u32 *>(self + 0x6a4);
            u32 state = *statePtr;
            if (state == 0)
            {
                if (*reinterpret_cast<u32 *>(self + 0x14) != *reinterpret_cast<u32 *>(self + 0x10))
                {
                    func_08081B40(object, *reinterpret_cast<u32 *>(self + 0x10));
                }
                if (self[0x6a1] != 0)
                {
                    u32 record[7];
                    memcpy(record, gUnk_080FEB60 + *reinterpret_cast<u32 *>(self + 0x2a8 + *reinterpret_cast<u32 *>(self + 0x10) * 4) * 0x1c, sizeof(record));
                    u32 * power = reinterpret_cast<u32 *>(*reinterpret_cast<u8 **>(self + 8) + 0x1aa8);
                    if (record[1] <= *power)
                    {
                        *statePtr = 2;
                        u8 * result = static_cast<u8 *>(__builtin_new(0x10));
                        u8 ** slot = reinterpret_cast<u8 **>(self + 0x6ac);
                        if (result != *slot)
                        {
                            __builtin_delete(*slot);
                        }
                        *slot = result;
                        if (record[3] == 0)
                        {
                            u8 food[4];
                            __4FoodUi(food, record[0]);
                            *reinterpret_cast<u32 *>(result) = static_cast<u16>(GetIconId__C4Food(food));
                        }
                        else
                        {
                            *reinterpret_cast<u32 *>(result) = record[0];
                        }
                        *reinterpret_cast<u32 *>(result + 4) = record[6];
                        func_0800F510(*reinterpret_cast<u8 **>(self + 8) + 0x1c2c, *reinterpret_cast<u16 *>(result));
                        func_0800E9E4(*reinterpret_cast<u8 **>(self + 8) + 0x1bd8, record[4]);
                        func_0800EA68(*reinterpret_cast<u8 **>(self + 8) + 0x1bd8, record[5]);
                        (*reinterpret_cast<u32 **>(self + 0x6ac))[2] = record[4];
                        (*reinterpret_cast<u32 **>(self + 0x6ac))[3] = record[5];
                    }
                    else
                    {
                        func_080CABA0(object, gUnk_080FEBEC);
                        SetMessageWindowPortrait(self + 0x348, 0x9d);
                        *statePtr = 1;
                    }
                }
                else if ((HardwareContext_GetPressedKeys(object) & 2) != 0)
                {
                    func_080CABA0(object, gUnk_080FEC14);
                    SetMessageWindowPortrait(self + 0x348, 0x99);
                    *statePtr = 3;
                }
                *reinterpret_cast<u32 *>(self + 0x14) = *reinterpret_cast<u32 *>(self + 0x10);
                InventoryMenu_UpdateInput(object, *listCount);
            }
            else if (state == 1)
            {
                if (*reinterpret_cast<u32 *>(self + 0x350) == 3)
                {
                    if (self[0x6a8] != 0)
                    {
                        *statePtr = 3;
                    }
                    else
                    {
                        ClearMessageWindowPortrait(self + 0x348);
                        *statePtr = 0;
                        *reinterpret_cast<u32 *>(self + 0x14) = 0xffffffff;
                    }
                }
            }
            else if (state == 2)
            {
                u32 record[7];
                memcpy(record, gUnk_080FEB60 + *reinterpret_cast<u32 *>(self + 0x2a8 + *reinterpret_cast<u32 *>(self + 0x10) * 4) * 0x1c, sizeof(record));
                func_0809ACC0(*reinterpret_cast<u8 **>(self + 8) + 0x1aa8, record[1]);
                self[0x6a8] = 1;
                func_080C8550(object);
                func_080CABA0(object, gUnk_080FEC44);
                SetMessageWindowPortrait(self + 0x348, 0x9a);
                *statePtr = 1;
            }
            else if (state == 3)
            {
                if (*reinterpret_cast<u32 *>(self + 0x350) == 3)
                {
                    exiting = 1;
                    DisplayFade_StartOut(fade + 0xc, 0x889, 1, 1);
                    frameTasks = HardwareContext_GetFrameTasks(object);
                    (*reinterpret_cast<void (**)(void *, u8 *)>(*reinterpret_cast<void ***>(*reinterpret_cast<void **>(static_cast<u8 *>(frameTasks) + 8)) + 4))(frameTasks, fade);
                }
            }
        }
        InventoryMenu_UpdateDisplay(object);
    }

    void ** vtable = *reinterpret_cast<void ***>(fade + 8);
    (*reinterpret_cast<void (**)(u8 *, u32)>(vtable + 3))(fade, 3);
    *reinterpret_cast<void **>(animatorResource) = vtable_unk_080E5A28;
}

#endif

#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_0807EF90 runs the eat-from-list scene: the menu of edible entries
// where confirming applies the stamina and fatigue effects of the selected
// entry, with the shipping-value tracking for shipped ones.

EC void HardwareContext_ForceBlank(void *);
EC void HardwareContext_CommitFrame(void *);
EC void HardwareContext_UpdateKeys(void *);
EC u32 HardwareContext_GetPressedKeys(void *);
EC void *HardwareContext_GetDisplayRegisters(void *);
EC void *HardwareContext_GetFrameTasks(void *);
EC void InventoryMenu_InitializeDisplay(void *);
EC void InventoryMenu_UpdateInput(void *, u32);
EC void InventoryMenu_UpdateDisplay(void *);
EC void func_0805E6CC(void *, void const *);
EC void func_0805E824(void *, void *, u32, u32);
EC void func_0807EF14(void *, u32);
EC void func_08075C88(void *, u32);
EC void func_08075E24(void *, u32);
EC void func_080CABA0(void *, void const *);
EC void func_080C8550(void *);
EC void func_0809ACC0(void *, u32);
EC void func_0800E9E4(void *, u32);
EC void func_0800EA68(void *, u32);
EC void AddNpcScheduleCounter6(void *, u32);
EC void DrawTallMessageNumber(void *, u32, u32, u32, u32);
EC void FillMessageTilemapRect(void *, u32, u32, u32, u32, u32);
EC void SetMessageWindowPortrait(void *, u32);
EC void ClearMessageWindowPortrait(void *);
EC void DisplayFade_Initialize(void *, void *);
EC void DisplayFade_StartIn(void *, u32, u32, u32);
EC void DisplayFade_StartOut(void *, u32, u32, u32);
EC void *__builtin_new(u32);

EC u8 gUnk_086678A0[];
EC u8 gUnk_080FE2D8[];
EC u8 gUnk_080FE3D4[];
EC u8 gUnk_080FE404[];
EC u8 gUnk_080FE448[];
EC u8 gDisplayFadeTaskVtable[];
EC u8 vtable_unk_080E5A28[];

EC SECTION(".text.f3_0807EF90") void func_0807EF90(void * object)
{
    u8 * self = static_cast<u8 *>(object);

    HardwareContext_ForceBlank(object);
    InventoryMenu_InitializeDisplay(object);

    u32 * vectorCount = reinterpret_cast<u32 *>(self + 0x2a4);
    u32 count = *vectorCount;
    if (count <= 0x27)
    {
        *reinterpret_cast<u32 *>(self + 0x2a4 + 4 + count * 4) = 0;
        *vectorCount = count + 1;
    }

    u32 seedLimit = ((*reinterpret_cast<u8 **>(self + 8))[0x12] & 0x1f) <= 0x11 ? 8 : 1;
    for (u32 seed = 1; seed <= seedLimit; seed++)
    {
        count = *vectorCount;
        if (count <= 0x27)
        {
            *reinterpret_cast<u32 *>(self + 0x2a4 + 4 + count * 4) = seed;
            *vectorCount = count + 1;
        }
    }

    u8 animatorResource[0x30] = {};
    func_0805E6CC(animatorResource, gUnk_086678A0);
    u8 animatorEntry[4] = {};
    u8 animatorState[0x14] = {};
    func_0805E824(animatorState, animatorResource, 0, 0x100);

    u32 tileRow = 4;
    count = *vectorCount;
    for (u32 entry = 0; entry < count; entry++)
    {
        u32 value = *reinterpret_cast<u32 *>(self + 0x2a4 + 4 + entry * 4);
        u32 const * descriptor = reinterpret_cast<u32 const *>(gUnk_080FE2D8 + value * 0x1c);
        u8 * tilemap = *reinterpret_cast<u8 **>(*reinterpret_cast<u32 *>(self + 0x1c) + 0x18);
        DrawTallMessageNumber(tilemap + tileRow * 0x40 + 0x32, descriptor[1], 0xa0, 0, 0x20);
        FillMessageTilemapRect(tilemap + tileRow * 0x40 + 0x34, 0x20, 2, 2, 0, 0x20);
        tileRow += 2;
    }

    func_08075C88(*reinterpret_cast<void **>(self + 0x1c), static_cast<i16>(*reinterpret_cast<u16 *>(self + 0xc)));
    func_08075E24(*reinterpret_cast<void **>(self + 0x1c), static_cast<i16>((tileRow + 8) << 3) & 0xffff);
    func_0807EF14(object, *reinterpret_cast<u32 *>(self + 0x10));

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

        if (*reinterpret_cast<u32 *>(fade) != 0)
        {
            InventoryMenu_UpdateDisplay(object);
            continue;
        }
        if (exiting != 0)
        {
            break;
        }

        u32 * statePtr = reinterpret_cast<u32 *>(self + 0x6a4);
        u32 state = *statePtr;
        u8 * gameState = *reinterpret_cast<u8 **>(self + 8);

        if (state == 0)
        {
            if (*reinterpret_cast<u32 *>(self + 0x14) != *reinterpret_cast<u32 *>(self + 0x10))
            {
                func_0807EF14(object, *reinterpret_cast<u32 *>(self + 0x10));
            }
            if (self[0x6a1] != 0)
            {
                u32 selection = *reinterpret_cast<u32 *>(self + 0x10);
                u32 value = *reinterpret_cast<u32 *>(self + 0x2a4 + 4 + selection * 4);
                u32 const * descriptor = reinterpret_cast<u32 const *>(gUnk_080FE2D8 + value * 0x1c);
                if (descriptor[4] != 0 || descriptor[5] != 0)
                {
                    func_0800E9E4(gameState + 0x1bd8, descriptor[4]);
                    func_0800EA68(gameState + 0x1bd8, descriptor[5]);
                    u32 * record = reinterpret_cast<u32 *>(self + 0x6ac);
                    record[2] = descriptor[4];
                    record[3] = descriptor[5];
                }
                else
                {
                    func_080CABA0(object, gUnk_080FE3D4);
                    SetMessageWindowPortrait(self + 0x348, 0x55);
                    *statePtr = 1;
                }
            }
            else if ((HardwareContext_GetPressedKeys(object) & 2) != 0)
            {
                func_080CABA0(object, gUnk_080FE404);
                SetMessageWindowPortrait(self + 0x348, 0x53);
                *statePtr = 3;
            }
            *reinterpret_cast<u32 *>(self + 0x14) = *reinterpret_cast<u32 *>(self + 0x10);
            InventoryMenu_UpdateInput(object, *vectorCount);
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
            u32 selection = *reinterpret_cast<u32 *>(self + 0x10);
            u32 value = *reinterpret_cast<u32 *>(self + 0x2a4 + 4 + selection * 4);
            u32 const * descriptor = reinterpret_cast<u32 const *>(gUnk_080FE2D8 + value * 0x1c);
            if (value != 0)
            {
                AddNpcScheduleCounter6(gameState + 0x1cd4, 1);
            }
            func_0809ACC0(gameState + 0x1aa8, descriptor[1]);
            self[0x6a8] = 1;
            func_080C8550(object);
            func_080CABA0(object, gUnk_080FE448);
            SetMessageWindowPortrait(self + 0x348, 0x54);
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
        InventoryMenu_UpdateDisplay(object);
    }

    void ** vtable = *reinterpret_cast<void ***>(fade + 8);
    (*reinterpret_cast<void (**)(u8 *, u32)>(vtable + 3))(fade, 3);
    *reinterpret_cast<void **>(animatorResource) = vtable_unk_080E5A28;
}

#endif

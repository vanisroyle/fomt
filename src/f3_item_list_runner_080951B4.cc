#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_080951B4 runs the item list scene: it reallocates the two palette
// handles, draws the list through func_0809800C and the rows through
// func_08095580, then loops on input. Left/right (or the shoulder buttons)
// scroll pages, up/down move the cursor (wrapping), A/start select the item
// under the cursor — records with flag bit 0x10 are copied to object+0x334
// and the scene returns 1, unknown items buzz — and B cancels with -1.

EC void HardwareContext_ForceBlank(void *);
EC void *HardwareContext_GetDisplayRegisters(void *);
EC void *HardwareContext_GetFrameTasks(void *);
EC void HardwareContext_CommitFrame(void *);
EC void HardwareContext_UpdateKeys(void *);
EC u32 HardwareContext_GetPressedKeys(void *);
EC u32 HardwareContext_GetRepeatedKeys(void *);
EC void ResourceHandle_Release(void *, void *);
EC void *ResourceHandle_Allocate(void *);
EC void func_0809800C(void *);
EC void func_08095580(void *);
EC void func_080983E8(void *);
EC void func_0809A970(void *, void *, u32);
EC void *__builtin_new(u32);
EC void DisplayFade_Initialize(void *, void *);
EC void DisplayFade_StartIn(void *, u32, u32, u32);
EC void DisplayFade_StartOut(void *, u32, u32, u32);
EC void AudioPlayer_StartSong(void *, u32);

EC u8 gDisplayFadeTaskVtable[];

EC SECTION(".text.f3_080951B4") u32 func_080951B4(void * object)
{
    u8 * self = static_cast<u8 *>(object);
    u32 result = 0;

    HardwareContext_ForceBlank(object);
    for (u32 slot = 0x2e8; ; slot = 0x308)
    {
        u8 * owner = self + slot;
        ResourceHandle_Release(owner, *reinterpret_cast<void **>(owner + 4));
        *reinterpret_cast<void **>(owner + 4) = ResourceHandle_Allocate(owner);
        if (slot == 0x308)
        {
            break;
        }
    }

    func_0809800C(object);
    u16 * displayRegisters = static_cast<u16 *>(HardwareContext_GetDisplayRegisters(object));
    displayRegisters[0x50 / 2] = 0x3f;

    u32 * fade = static_cast<u32 *>(__builtin_new(0x10));
    void * registers = HardwareContext_GetDisplayRegisters(object);
    fade[0] = 0;
    fade[1] = 0;
    *reinterpret_cast<void **>(fade + 2) = gDisplayFadeTaskVtable;
    DisplayFade_Initialize(fade + 3, registers);
    DisplayFade_StartIn(fade + 3, 0x889, 1, 1);
    void * tasks = HardwareContext_GetFrameTasks(object);
    void ** tasksVtable = *reinterpret_cast<void ***>(reinterpret_cast<u8 *>(tasks) + 8);
    (*reinterpret_cast<void (**)(void *, u32 *)>(tasksVtable + 4))(tasks, fade);

    func_08095580(object);

    u32 done = 0;
    u32 state = 0;
    while (done == 0)
    {
        HardwareContext_CommitFrame(object);
        HardwareContext_UpdateKeys(object);
        switch (state)
        {
        case 0:
            if ((fade[0] | -static_cast<i32>(fade[0])) >= 0)
            {
                state = 1;
            }
            break;
        case 1:
        {
            u32 oldPage = *reinterpret_cast<u8 *>(self + 0x366);
            u32 oldCursor = *reinterpret_cast<u8 *>(self + 0x364);

            u32 keys = HardwareContext_GetRepeatedKeys(object);
            if ((keys & 0x10) != 0 || ((HardwareContext_GetRepeatedKeys(object) >> 8) & 1) != 0)
            {
                // Page forward, wrapping at the last page.
                u8 * page = reinterpret_cast<u8 *>(self + 0x366);
                if (*page < *reinterpret_cast<u8 *>(self + 0x367))
                {
                    *page += 1;
                }
                else
                {
                    *page = 0;
                }
                state = 2;
            }
            else if ((keys & 0x20) != 0 || ((HardwareContext_GetRepeatedKeys(object) >> 8) & 2) != 0)
            {
                // Page back, wrapping to the last page.
                u8 * page = reinterpret_cast<u8 *>(self + 0x366);
                if (*page != 0)
                {
                    *page -= 1;
                }
                else
                {
                    *page = *reinterpret_cast<u8 *>(self + 0x367);
                }
                state = 2;
            }
            else
            {
                if ((HardwareContext_GetRepeatedKeys(object) & 0x80) != 0)
                {
                    u8 * cursor = reinterpret_cast<u8 *>(self + 0x364);
                    if (*cursor < *reinterpret_cast<u8 *>(self + 0x365))
                    {
                        *cursor += 1;
                    }
                    else
                    {
                        *cursor = 0;
                    }
                }
                else if ((HardwareContext_GetRepeatedKeys(object) & 0x40) != 0)
                {
                    u8 * cursor = reinterpret_cast<u8 *>(self + 0x364);
                    if (*cursor != 0)
                    {
                        *cursor -= 1;
                    }
                    else
                    {
                        *cursor = *reinterpret_cast<u8 *>(self + 0x365);
                    }
                }
            }

            if (oldPage != *reinterpret_cast<u8 *>(self + 0x366))
            {
                AudioPlayer_StartSong(self + 0x94, 0xca);
            }
            else if (oldCursor != *reinterpret_cast<u8 *>(self + 0x364))
            {
                AudioPlayer_StartSong(self + 0x94, 0xcb);
            }

            u32 pressed = HardwareContext_GetPressedKeys(object);
            if ((pressed & 1) != 0 || (HardwareContext_GetPressedKeys(object) & 8) != 0)
            {
                // Read the record under the cursor and take it when known.
                u8 record[0x14] = {};
                u32 index = (*reinterpret_cast<u8 *>(self + 0x366) << 3) + *reinterpret_cast<u8 *>(self + 0x364);
                func_0809A970(*reinterpret_cast<u8 **>(self + 0x8c) + 0x2214, record, index);
                if ((record[0x13] & 0x10) != 0)
                {
                    AudioPlayer_StartSong(self + 0x94, 0xc5);
                    memcpy(self + 0x334, record, 0x14);
                    result = 1;
                    state = 3;
                }
                else
                {
                    AudioPlayer_StartSong(self + 0x94, 0xc7);
                }
            }
            else if ((HardwareContext_GetPressedKeys(object) & 2) != 0)
            {
                AudioPlayer_StartSong(self + 0x94, 0xc6);
                result = static_cast<u32>(-1);
                state = 3;
            }
            break;
        }
        case 2:
            func_08095580(object);
            state = 1;
            break;
        case 3:
            DisplayFade_StartOut(fade + 3, 0x889, 1, 1);
            tasks = HardwareContext_GetFrameTasks(object);
            tasksVtable = *reinterpret_cast<void ***>(reinterpret_cast<u8 *>(tasks) + 8);
            (*reinterpret_cast<void (**)(void *, u32 *)>(tasksVtable + 4))(tasks, fade);
            state = 4;
            break;
        case 4:
            if ((fade[0] | -static_cast<i32>(fade[0])) >= 0)
            {
                done = 1;
            }
            break;
        }

        // Cursor strip positioning for the overlay redraw.
        *reinterpret_cast<u16 *>(self + 0x360) = 0x10;
        *reinterpret_cast<u16 *>(self + 0x362) = static_cast<u16>((*reinterpret_cast<u8 *>(self + 0x364) << 4) + 0x28);
        func_080983E8(object);
    }

    for (u32 slot = 0x2e8; ; slot = 0x308)
    {
        u8 * owner = self + slot;
        ResourceHandle_Release(owner, *reinterpret_cast<void **>(owner + 4));
        *reinterpret_cast<void **>(owner + 4) = 0;
        if (slot == 0x308)
        {
            break;
        }
    }

    if (fade != 0)
    {
        void ** vtable = reinterpret_cast<void **>(fade[2]);
        (*reinterpret_cast<void (**)(u32 *, u32)>(vtable + 3))(fade, 3);
    }
    return result;
}

#endif

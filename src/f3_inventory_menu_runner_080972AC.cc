#include "prelude.h"

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_080972AC runs the inventory menu scene: it forces blank, reallocates
// the menu palette handle, initializes the panels through func_080989DC,
// fades in, then runs the nine-state interaction loop. State 4 blanks the
// menu and destroys both panels behind a jingle before the result phase;
// the loop tail keeps the overlay, message window and choice flow
// (func_08097D38) updated every frame. Returns the menu result code.

EC void HardwareContext_ForceBlank(void *);
EC void *HardwareContext_GetDisplayRegisters(void *);
EC void *HardwareContext_GetFrameTasks(void *);
EC void HardwareContext_CommitFrame(void *);
EC void HardwareContext_UpdateKeys(void *);
EC void ResourceHandle_Release(void *, void *);
EC void *ResourceHandle_Allocate(void *);
EC void func_080989DC(void *, u16 *);
EC void *__builtin_new(u32);
EC void DisplayFade_Initialize(void *, void *);
EC void DisplayFade_StartIn(void *, u32, u32, u32);
EC void DisplayFade_StartOut(void *, u32, u32, u32);
EC void SetMessageWindowText(void *, void const *);
EC void AudioPlayer_StartSong(void *, u32);
EC i16 func_080975F4(void *);
EC void func_08099144(void *, u32, u32, u32);
EC void InventoryMenu_UpdateMessageWindow(void *);
EC void func_08097D38(void *);

EC u8 gDisplayFadeTaskVtable[];
EC u8 gUnk_08100AC0[];

EC SECTION(".text.f3_080972AC") u32 func_080972AC(void * object)
{
    u8 * self = static_cast<u8 *>(object);
    u32 result = 0;
    u32 overlayEnabled = 1;

    HardwareContext_ForceBlank(object);
    u8 * handleOwner = self + 0x320;
    ResourceHandle_Release(handleOwner, *reinterpret_cast<void **>(handleOwner + 4));
    *reinterpret_cast<void **>(handleOwner + 4) = ResourceHandle_Allocate(handleOwner);

    func_080989DC(object, reinterpret_cast<u16 *>(self + 0x348));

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

    *reinterpret_cast<u8 *>(self + 0x33d2) = 2;

    u32 done = 0;
    u32 state = 0;
    i32 delay = 0;
    while (done == 0)
    {
        HardwareContext_CommitFrame(object);
        HardwareContext_UpdateKeys(object);
        switch (state)
        {
        case 0:
            if ((fade[0] | -static_cast<i32>(fade[0])) >= 0)
            {
                *reinterpret_cast<u16 *>(self + 0x33d4) = 2;
                *reinterpret_cast<u8 *>(self + 0x33d2) = 0;
                state = 1;
            }
            break;
        case 1:
            if (*reinterpret_cast<i8 *>(self + 0x33d2) == 2)
            {
                i8 choice = *reinterpret_cast<i8 *>(self + 0x33d3);
                if (choice == 0)
                {
                    state = 2;
                }
                else if (choice >= 1 && choice <= 2)
                {
                    result = choice;
                    state = 7;
                }
                SetMessageWindowText(self + 0x80, gUnk_08100AC0);
            }
            break;
        case 2:
            DisplayFade_StartOut(fade + 3, 0x889, 2, 1);
            tasks = HardwareContext_GetFrameTasks(object);
            tasksVtable = *reinterpret_cast<void ***>(reinterpret_cast<u8 *>(tasks) + 8);
            (*reinterpret_cast<void (**)(void *, u32 *)>(tasksVtable + 4))(tasks, fade);
            state = 3;
            break;
        case 3:
            if ((fade[0] | -static_cast<i32>(fade[0])) >= 0)
            {
                AudioPlayer_StartSong(self + 0x94, 0xad);
                delay = 0x78;
                state = 4;
            }
            break;
        case 4:
            delay = static_cast<u16>(delay - 1);
            if (static_cast<i16>(delay) < 0)
            {
                u16 * regs = static_cast<u16 *>(HardwareContext_GetDisplayRegisters(object));
                regs[0] = 0x1040;
                for (u32 slot = 0x7c; ; slot = 0x78)
                {
                    void * panel = *reinterpret_cast<void **>(self + slot);
                    if (panel != 0)
                    {
                        void ** vtable = *reinterpret_cast<void ***>(reinterpret_cast<u8 *>(panel) + 0x210);
                        (*reinterpret_cast<void (**)(void *, u32)>(vtable + 2))(panel, 3);
                    }
                    *reinterpret_cast<void **>(self + slot) = 0;
                    if (slot == 0x78)
                    {
                        break;
                    }
                }
                *reinterpret_cast<u16 *>(0x05000000) = 0;
                overlayEnabled = 0;
                DisplayFade_StartIn(fade + 3, 0x889, 2, 1);
                tasks = HardwareContext_GetFrameTasks(object);
                tasksVtable = *reinterpret_cast<void ***>(reinterpret_cast<u8 *>(tasks) + 8);
                (*reinterpret_cast<void (**)(void *, u32 *)>(tasksVtable + 4))(tasks, fade);
                state = 5;
            }
            break;
        case 5:
            if ((fade[0] | -static_cast<i32>(fade[0])) >= 0)
            {
                result = 4;
                if (func_080975F4(object) != 3)
                {
                    result = 3;
                }
                state = 6;
            }
            break;
        case 6:
            if (*reinterpret_cast<i8 *>(self + 0x33d2) == 2)
            {
                SetMessageWindowText(self + 0x80, gUnk_08100AC0);
                state = 7;
            }
            break;
        case 7:
            DisplayFade_StartOut(fade + 3, 0x889, 1, 1);
            tasks = HardwareContext_GetFrameTasks(object);
            tasksVtable = *reinterpret_cast<void ***>(reinterpret_cast<u8 *>(tasks) + 8);
            (*reinterpret_cast<void (**)(void *, u32 *)>(tasksVtable + 4))(tasks, fade);
            state = 8;
            break;
        case 8:
            if ((fade[0] | -static_cast<i32>(fade[0])) >= 0)
            {
                done = 1;
            }
            break;
        }

        if (overlayEnabled != 0)
        {
            u32 bits = *reinterpret_cast<u16 *>(self + 0x35a) & 0xfff;
            u32 mask = *reinterpret_cast<u8 *>(self + 0x35c);
            func_08099144(object, bits, mask, 0);
        }
        InventoryMenu_UpdateMessageWindow(object);
        func_08097D38(object);
    }

    ResourceHandle_Release(handleOwner, *reinterpret_cast<void **>(handleOwner + 4));
    *reinterpret_cast<void **>(handleOwner + 4) = 0;

    if (fade != 0)
    {
        void ** vtable = reinterpret_cast<void **>(fade[2]);
        (*reinterpret_cast<void (**)(u32 *, u32)>(vtable + 3))(fade, 3);
    }
    return result;
}

#endif

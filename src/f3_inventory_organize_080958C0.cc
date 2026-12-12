#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_080958C0 runs the inventory organize/tidy machine: asks for
// confirmation, runs the interactive arrange sub-menu, compacts the item
// list by moving entries into the gaps, and fades back out. Returns the
// outcome code (0 arrange, 1 compacted, 2 declined, negative abort).

EC void HardwareContext_ForceBlank(void *);
EC void HardwareContext_CommitFrame(void *);
EC void HardwareContext_UpdateKeys(void *);
EC void *HardwareContext_GetDisplayRegisters(void *);
EC void *HardwareContext_GetFrameTasks(void *);
EC void ResourceHandle_Release(void *, u32);
EC u32 ResourceHandle_Allocate(void *);
EC void __12RucksackItem(void *);
EC void func_080989DC(void *, void *);
EC void func_080975F4(void *);
EC void func_08097D38(void *);
EC void func_08099144(void *, u32, u32, u32);
EC void InventoryMenu_UpdateMessageWindow(void *);
EC void SetMessageWindowText(void *, void const *);
EC void AudioPlayer_StartSong(void *, u32);
EC void DisplayFade_Initialize(void *, void *);
EC void DisplayFade_StartIn(void *, u32, u32, u32);
EC void DisplayFade_StartOut(void *, u32, u32, u32);
EC void *__builtin_new(u32);

EC u8 gUnk_08100AC0[];
EC u8 gDisplayFadeTaskVtable[];

EC SECTION(".text.f3_080958C0") u32 func_080958C0(void * object)
{
    u8 * self = static_cast<u8 *>(object);
    u32 result = 0;
    u32 state = 0;
    u32 updateSlots = 1;
    u32 exiting = 0;
    i32 timer = 0;

    HardwareContext_ForceBlank(object);

    u8 * handle = self + 0x320;
    ResourceHandle_Release(handle, *reinterpret_cast<u32 *>(handle + 4));
    *reinterpret_cast<u32 *>(handle + 4) = ResourceHandle_Allocate(handle);

    for (int i = 0; i < 8; i++)
    {
        __12RucksackItem(self + 0x2bb0 + i * 4);
    }
    memset(self + 0x2ba7, 0, 9);

    func_080989DC(object, self + 0x334);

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

    *reinterpret_cast<u8 *>(self + 0x33d2) = 2;

    for (;;)
    {
        HardwareContext_CommitFrame(object);
        HardwareContext_UpdateKeys(object);

        switch (state)
        {
        case 0:
            if (*reinterpret_cast<u32 *>(fade) != 0)
            {
                break;
            }
            if (self[0x35d] == 0)
            {
                *reinterpret_cast<u16 *>(self + 0x33d4) = 0;
                *reinterpret_cast<u8 *>(self + 0x33d2) = 0;
                state = 1;
            }
            else
            {
                *reinterpret_cast<u16 *>(self + 0x33d4) = 1;
                *reinterpret_cast<u8 *>(self + 0x33d2) = 0;
                state = 7;
            }
            break;
        case 1:
            if (*reinterpret_cast<i8 *>(self + 0x33d2) != 2)
            {
                break;
            }
            switch (*reinterpret_cast<i8 *>(self + 0x33d3))
            {
            case 0:
                SetMessageWindowText(self + 0x80, gUnk_08100AC0);
                state = 2;
                break;
            case 1:
                state = 8;
                break;
            case 2:
                result = 2;
                state = 9;
                break;
            }
            break;
        case 2:
            DisplayFade_StartOut(fade + 0xc, 0x889, 2, 1);
            frameTasks = HardwareContext_GetFrameTasks(object);
            (*reinterpret_cast<void (**)(void *, u8 *)>(*reinterpret_cast<void ***>(*reinterpret_cast<void **>(static_cast<u8 *>(frameTasks) + 8)) + 4))(frameTasks, fade);
            state = 3;
            break;
        case 3:
            if (*reinterpret_cast<u32 *>(fade) != 0)
            {
                break;
            }
            AudioPlayer_StartSong(self + 0x94, 0xad);
            timer = 0x78;
            state = 4;
            break;
        case 4:
            timer = static_cast<i16>(timer - 1);
            if (timer >= 0)
            {
                break;
            }
            registers = static_cast<u16 *>(HardwareContext_GetDisplayRegisters(object));
            registers[0] = 0x1040;
            for (u32 offset = 0x7c; ; offset = 0x78)
            {
                void * zero = 0;
                void * old = *reinterpret_cast<void **>(self + offset);
                if (zero != old && old != 0)
                {
                    void ** vtable = *reinterpret_cast<void ***>(static_cast<u8 *>(old) + 0x210);
                    (*reinterpret_cast<void (**)(void *, u32)>(vtable + 2))(old, 3);
                }
                *reinterpret_cast<void **>(self + offset) = zero;
                if (offset == 0x78)
                {
                    break;
                }
            }
            *reinterpret_cast<u16 *>(0x05000000) = 0;
            updateSlots = 0;
            DisplayFade_StartIn(fade + 0xc, 0x889, 2, 1);
            frameTasks = HardwareContext_GetFrameTasks(object);
            (*reinterpret_cast<void (**)(void *, u8 *)>(*reinterpret_cast<void ***>(*reinterpret_cast<void **>(static_cast<u8 *>(frameTasks) + 8)) + 4))(frameTasks, fade);
            state = 5;
            break;
        case 5:
            if (*reinterpret_cast<u32 *>(fade) != 0)
            {
                break;
            }
            memcpy(self + 0x348, self + 0x334, 0x14);
            func_080975F4(object);
            result = 0xffffffff;
            state = 6;
            break;
        case 6:
            if (*reinterpret_cast<i8 *>(self + 0x33d2) != 2)
            {
                break;
            }
            SetMessageWindowText(self + 0x80, gUnk_08100AC0);
            state = 9;
            break;
        case 7:
            if (*reinterpret_cast<i8 *>(self + 0x33d2) != 2)
            {
                break;
            }
            switch (*reinterpret_cast<i8 *>(self + 0x33d3))
            {
            case 0:
                state = 8;
                break;
            case 1:
                result = 2;
                state = 9;
                break;
            }
            break;
        case 8:
        {
            memcpy(self + 0x348, self + 0x334, 0x14);
            for (int i = 0; i < 8; i++)
            {
                if (((self[0x35c] >> i) & 1) == 0)
                {
                    *reinterpret_cast<u16 *>(self + 0x34a + i * 2) = 0;
                    __12RucksackItem(self + 0x2bb0 + i * 4);
                }
            }
            // Compact: move later entries into empty slots.
            for (int i = 0; i < 7; i++)
            {
                u16 * entries = reinterpret_cast<u16 *>(self + 0x34a);
                if (entries[i] != 0)
                {
                    continue;
                }
                for (int j = i + 1; j < 8; j++)
                {
                    if (entries[j] == 0)
                    {
                        continue;
                    }
                    entries[i] = entries[j];
                    u32 * items = reinterpret_cast<u32 *>(self + 0x2bb0);
                    items[i] = items[j];
                    entries[j] = 0;
                    __12RucksackItem(self + 0x2bb0 + j * 4);
                    break;
                }
            }
            result = 1;
            state = 9;
            break;
        }
        case 9:
            SetMessageWindowText(self + 0x80, gUnk_08100AC0);
            DisplayFade_StartOut(fade + 0xc, 0x889, 1, 1);
            frameTasks = HardwareContext_GetFrameTasks(object);
            (*reinterpret_cast<void (**)(void *, u8 *)>(*reinterpret_cast<void ***>(*reinterpret_cast<void **>(static_cast<u8 *>(frameTasks) + 8)) + 4))(frameTasks, fade);
            state = 0xa;
            break;
        case 0xa:
            if (*reinterpret_cast<u32 *>(fade) == 0)
            {
                exiting = 1;
            }
            break;
        }

        if (updateSlots != 0)
        {
            func_08099144(object, *reinterpret_cast<u16 *>(self + 0x346) & 0xfff, self[0x35c], 0);
        }
        InventoryMenu_UpdateMessageWindow(object);
        func_08097D38(object);

        if (exiting != 0)
        {
            break;
        }
    }

    ResourceHandle_Release(self + 0x320, *reinterpret_cast<u32 *>(self + 0x324));
    *reinterpret_cast<u32 *>(self + 0x324) = 0;

    if (fade != 0)
    {
        void ** vtable = *reinterpret_cast<void ***>(fade + 8);
        (*reinterpret_cast<void (**)(u8 *, u32)>(vtable + 3))(fade, 3);
    }
    return result;
}

#endif

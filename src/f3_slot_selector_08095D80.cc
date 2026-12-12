#include "prelude.h"

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_08095D80 runs the organize slot-selection screen: the player toggles
// which rucksack slots participate in the tidy-up (the bitmask in the
// object's hword at +0x35a), with a second row of five extra slots and a
// confirmation prompt. Returns 1 when confirmed, 2 when cancelled.

EC void HardwareContext_ForceBlank(void *);
EC void HardwareContext_CommitFrame(void *);
EC void HardwareContext_UpdateKeys(void *);
EC u32 HardwareContext_GetPressedKeys(void *);
EC u32 HardwareContext_GetRepeatedKeys(void *);
EC void *HardwareContext_GetDisplayRegisters(void *);
EC void *HardwareContext_GetFrameTasks(void *);
EC void ResourceHandle_Release(void *, u32);
EC u32 ResourceHandle_Allocate(void *);
EC void func_08098CE8(void *, void *);
EC void func_08099000(void *, u32);
EC void func_08099144(void *, u32, u32, u32);
EC void InventoryMenu_UpdateMessageWindow(void *);
EC void SetMessageWindowText(void *, void const *);
EC void SetMessageWindowTextOptions(void *, void const *, u32, u32);
EC void ClearMessageWindowButtonMask(void *, u32);
EC void AudioPlayer_StartSong(void *, u32);
EC void DisplayFade_Initialize(void *, void *);
EC void DisplayFade_StartIn(void *, u32, u32, u32);
EC void DisplayFade_StartOut(void *, u32, u32, u32);
EC void *__builtin_new(u32);

EC u8 gInventorySpecialSlotPosition[];
EC u8 gUnk_08101064[];
EC u8 gUnk_08100DE4[];
EC u8 gUnk_08100DF4[];
EC u8 gUnk_08100AC0[];
EC u8 gDisplayFadeTaskVtable[];

EC SECTION(".text.f3_08095D80") u32 func_08095D80(void * object)
{
    u8 * self = static_cast<u8 *>(object);
    u32 result = 0;

    HardwareContext_ForceBlank(object);

    u8 * handle = self + 0x320;
    ResourceHandle_Release(handle, *reinterpret_cast<u32 *>(handle + 4));
    *reinterpret_cast<u32 *>(handle + 4) = ResourceHandle_Allocate(handle);
    handle = self + 0x308;
    ResourceHandle_Release(handle, *reinterpret_cast<u32 *>(handle + 4));
    *reinterpret_cast<u32 *>(handle + 4) = ResourceHandle_Allocate(handle);

    func_08098CE8(object, self + 0x348);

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

    u32 state = 0;
    u32 row = 0;
    u32 pair = 0;
    u32 extraRow = 0;
    u32 allFlag = 0;
    i32 lastCursor = -1;
    u32 exiting = 0;

    *reinterpret_cast<u16 *>(self + 0x362) = 0xc8;

    for (;;)
    {
        HardwareContext_CommitFrame(object);
        HardwareContext_UpdateKeys(object);

        switch (state)
        {
        case 0:
            if (*reinterpret_cast<u32 *>(fade) == 0)
            {
                state = 1;
            }
            break;
        case 1:
        {
            u32 oldRow = row;
            u32 oldPair = pair;
            if ((HardwareContext_GetRepeatedKeys(object) & 0x10) != 0)
            {
                row = row <= 2 ? row + 1 : 0;
            }
            else if ((HardwareContext_GetRepeatedKeys(object) & 0x20) != 0)
            {
                row = row > 0 ? row - 1 : 3;
            }
            else if ((HardwareContext_GetRepeatedKeys(object) & 0xc0) != 0)
            {
                pair ^= 1;
            }
            if (oldRow != row || oldPair != pair)
            {
                AudioPlayer_StartSong(self + 0x94, 0xcb);
            }

            u32 cursor = pair * 4 + row;
            u8 const * position = gInventorySpecialSlotPosition + (cursor + 1) * 4;
            *reinterpret_cast<u16 *>(self + 0x360) = position[0];
            *reinterpret_cast<u16 *>(self + 0x362) = position[1];

            if (lastCursor != static_cast<i32>(cursor))
            {
                lastCursor = cursor;
                if (((*reinterpret_cast<u16 *>(self + 0x330) >> cursor) & 1) != 0)
                {
                    u8 const * text;
                    if (cursor != 7)
                    {
                        text = gUnk_08101064 + cursor * 0xb;
                    }
                    else
                    {
                        text = gUnk_08100DE4;
                    }
                    ClearMessageWindowButtonMask(self + 0x80, 4);
                    SetMessageWindowTextOptions(self + 0x80, text, 0, 0);
                }
                else
                {
                    SetMessageWindowText(self + 0x80, gUnk_08100AC0);
                }
            }

            if ((HardwareContext_GetPressedKeys(object) & 1) != 0)
            {
                if (((*reinterpret_cast<u16 *>(self + 0x330) >> cursor) & 1) == 0)
                {
                    AudioPlayer_StartSong(self + 0x94, 0xc7);
                    break;
                }
                if (cursor != 7)
                {
                    u16 flags = *reinterpret_cast<u16 *>(self + 0x35a);
                    u32 low = (flags & 0xfff) ^ (1 << cursor);
                    *reinterpret_cast<u16 *>(self + 0x35a) = static_cast<u16>((flags & 0xf000) | (low & 0xfff));
                    AudioPlayer_StartSong(self + 0x94, 0xc5);
                }
                else
                {
                    allFlag = 1;
                    state = 2;
                }
            }
            else if ((HardwareContext_GetPressedKeys(object) & 2) != 0)
            {
                u16 flags = *reinterpret_cast<u16 *>(self + 0x35a);
                if ((flags & 0xfff) == 0)
                {
                    AudioPlayer_StartSong(self + 0x94, 0xc6);
                    result = 2;
                    state = 5;
                    SetMessageWindowText(self + 0x80, gUnk_08100AC0);
                    break;
                }
                if (cursor == 7)
                {
                    AudioPlayer_StartSong(self + 0x94, 0xc7);
                    break;
                }
                u32 low = flags & 0xfff;
                if ((low & (1 << cursor)) != 0)
                {
                    low &= ~(1 << cursor);
                    low &= 0xfff;
                    *reinterpret_cast<u16 *>(self + 0x35a) = static_cast<u16>((flags & 0xf000) | low);
                }
                AudioPlayer_StartSong(self + 0x94, 0xc5);
            }
            else if ((HardwareContext_GetPressedKeys(object) & 8) != 0)
            {
                AudioPlayer_StartSong(self + 0x94, 0xc5);
                state = 3;
            }
            break;
        }
        case 2:
        {
            u32 oldExtra = extraRow;
            if ((HardwareContext_GetRepeatedKeys(object) & 0x80) != 0)
            {
                extraRow = extraRow <= 3 ? extraRow + 1 : 0;
            }
            else if ((HardwareContext_GetRepeatedKeys(object) & 0x40) != 0)
            {
                extraRow = extraRow > 0 ? extraRow - 1 : 4;
            }
            else if ((HardwareContext_GetRepeatedKeys(object) & 0x10) != 0)
            {
                extraRow += 2;
                if (static_cast<i32>(extraRow) > 4)
                {
                    extraRow -= 5;
                }
            }
            else if ((HardwareContext_GetRepeatedKeys(object) & 0x20) != 0)
            {
                extraRow -= 2;
                if (static_cast<i32>(extraRow) < 0)
                {
                    extraRow += 5;
                }
            }
            if (oldExtra != extraRow)
            {
                AudioPlayer_StartSong(self + 0x94, 0xcb);
            }
            *reinterpret_cast<u16 *>(self + 0x360) = 0x90;
            *reinterpret_cast<u16 *>(self + 0x362) = static_cast<u16>(extraRow * 0x10 + 0x18);

            if ((HardwareContext_GetPressedKeys(object) & 1) != 0)
            {
                u16 flags = *reinterpret_cast<u16 *>(self + 0x35a);
                u32 low = (flags & 0xfff) ^ (1 << (extraRow + 7));
                *reinterpret_cast<u16 *>(self + 0x35a) = static_cast<u16>((flags & 0xf000) | (low & 0xfff));
                AudioPlayer_StartSong(self + 0x94, 0xc5);
            }
            if ((HardwareContext_GetPressedKeys(object) & 2) != 0)
            {
                allFlag = 0;
                state = 1;
                AudioPlayer_StartSong(self + 0x94, 0xc6);
            }
            break;
        }
        case 3:
            ClearMessageWindowButtonMask(self + 0x80, 4);
            SetMessageWindowTextOptions(self + 0x80, gUnk_08100DF4, 0, 0);
            state = 4;
            break;
        case 4:
            if ((HardwareContext_GetPressedKeys(object) & 3) != 0)
            {
                AudioPlayer_StartSong(self + 0x94, 0xc5);
                SetMessageWindowText(self + 0x80, gUnk_08100AC0);
                result = 1;
                state = 5;
            }
            break;
        case 5:
            DisplayFade_StartOut(fade + 0xc, 0x889, 1, 1);
            frameTasks = HardwareContext_GetFrameTasks(object);
            (*reinterpret_cast<void (**)(void *, u8 *)>(*reinterpret_cast<void ***>(*reinterpret_cast<void **>(static_cast<u8 *>(frameTasks) + 8)) + 4))(frameTasks, fade);
            state = 6;
            break;
        case 6:
            if (*reinterpret_cast<u32 *>(fade) == 0)
            {
                exiting = 1;
            }
            break;
        }

        func_08099000(object, allFlag);
        func_08099144(object, *reinterpret_cast<u16 *>(self + 0x35a) & 0xfff, 0, allFlag);
        InventoryMenu_UpdateMessageWindow(object);

        if (exiting != 0)
        {
            break;
        }
    }

    ResourceHandle_Release(self + 0x320, *reinterpret_cast<u32 *>(self + 0x324));
    *reinterpret_cast<u32 *>(self + 0x324) = 0;
    ResourceHandle_Release(self + 0x308, *reinterpret_cast<u32 *>(self + 0x30c));
    *reinterpret_cast<u32 *>(self + 0x30c) = 0;

    if (fade != 0)
    {
        void ** vtable = *reinterpret_cast<void ***>(fade + 8);
        (*reinterpret_cast<void (**)(u8 *, u32)>(vtable + 3))(fade, 3);
    }
    return result;
}

#endif

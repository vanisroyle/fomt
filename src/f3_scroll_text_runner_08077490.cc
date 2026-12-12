#include "prelude.h"

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_08077490 runs the scrolling text scene: it fades in over the tilemap
// initialized by func_08077810/func_080779B4, scrolls the text upward in
// 16.16 fixed point at half a pixel per frame while func_08077A1C feeds in
// new centered rows, plays the scene transition behind a short fade when the
// text end passes, scrolls the second position to 0x20, waits 0x12c frames
// and fades out. Steals and clears the input pointer.

EC void HardwareContext_ForceBlank(void *);
EC void *HardwareContext_GetDisplayRegisters(void *);
EC void *HardwareContext_GetFrameTasks(void *);
EC void HardwareContext_CommitFrame(void *);
EC void HardwareContext_UpdateKeys(void *);
EC void *__builtin_new(u32);
EC void DisplayFade_Initialize(void *, void *);
EC void DisplayFade_StartIn(void *, u32, u32, u32);
EC void DisplayFade_StartOut(void *, u32, u32, u32);
EC void func_08077810(void *);
EC void func_080779B4(void *);
EC void func_08077A1C(void *);
EC void AudioPlayer_StartSong(void *, u32);

EC u8 gDisplayFadeTaskVtable[];

EC SECTION(".text.f3_08077490") void * func_08077490(void * input, void * hardware)
{
    u8 * self = static_cast<u8 *>(hardware);
    HardwareContext_ForceBlank(hardware);
    u16 * displayRegisters = static_cast<u16 *>(HardwareContext_GetDisplayRegisters(hardware));
    displayRegisters[0x50 / 2] = 0x3f;

    u32 * fade = static_cast<u32 *>(__builtin_new(0x10));
    void * registers = HardwareContext_GetDisplayRegisters(hardware);
    fade[0] = 0;
    fade[1] = 0;
    *reinterpret_cast<void **>(fade + 2) = gDisplayFadeTaskVtable;
    DisplayFade_Initialize(fade + 3, registers);

    func_08077810(hardware);
    func_080779B4(hardware);
    AudioPlayer_StartSong(self + 8, 0x24);

    DisplayFade_StartIn(fade + 3, 0x889, 1, 0);
    void * tasks = HardwareContext_GetFrameTasks(hardware);
    void ** tasksVtable = *reinterpret_cast<void ***>(reinterpret_cast<u8 *>(tasks) + 8);
    (*reinterpret_cast<void (**)(void *, u32 *)>(tasksVtable + 4))(tasks, fade);

    u32 done = 0;
    while (done == 0)
    {
        HardwareContext_CommitFrame(hardware);
        HardwareContext_UpdateKeys(hardware);
        switch (*reinterpret_cast<i16 *>(self + 0x72a))
        {
        case 0:
            *reinterpret_cast<u16 *>(self + 0x716) = 0;
            *reinterpret_cast<u16 *>(self + 0x718) = 0;
            *reinterpret_cast<u32 *>(self + 0x720) = static_cast<u32>(*reinterpret_cast<u16 *>(self + 0x716)) << 0x10;
            *reinterpret_cast<u16 *>(self + 0x72a) = 1;
            break;
        case 1:
            if ((fade[0] | -static_cast<i32>(fade[0])) >= 0)
            {
                *reinterpret_cast<u16 *>(self + 0x72a) = 2;
            }
            break;
        case 2:
        case 3:
        {
            // Scroll the text position in 16.16 fixed point and feed new
            // rows into the tilemap whenever a row boundary passes.
            u16 * position = reinterpret_cast<u16 *>(self + 0x716);
            u16 * snapped = reinterpret_cast<u16 *>(self + 0x718);
            u32 * fixedPoint = reinterpret_cast<u32 *>(self + 0x720);
            *snapped = *position & 0xfff0;
            *fixedPoint += 0x8000;
            *position = static_cast<u16>(static_cast<i32>(*fixedPoint) >> 0x10);
            if ((*snapped & 0xfff0) != (*position & 0xfff0))
            {
                func_08077A1C(hardware);
            }
            if (*reinterpret_cast<i16 *>(self + 0x72a) == 2)
            {
                if (*reinterpret_cast<u32 *>(self + 0x71c) > 0x8a)
                {
                    *reinterpret_cast<u32 *>(self + 0x724) = static_cast<u32>(*reinterpret_cast<u16 *>(self + 0x714)) << 0x10;
                    DisplayFade_StartOut(fade + 3, 0x889, 1, 0);
                    tasks = HardwareContext_GetFrameTasks(hardware);
                    tasksVtable = *reinterpret_cast<void ***>(reinterpret_cast<u8 *>(tasks) + 8);
                    (*reinterpret_cast<void (**)(void *, u32 *)>(tasksVtable + 4))(tasks, fade);
                    *reinterpret_cast<u16 *>(self + 0x72a) = 7;
                }
            }
            else
            {
                u32 * secondFixed = reinterpret_cast<u32 *>(self + 0x724);
                *secondFixed += 0x8000;
                i16 second = static_cast<i16>(static_cast<i32>(*secondFixed) >> 0x10);
                *reinterpret_cast<u16 *>(self + 0x714) = second;
                if (second == 0x20)
                {
                    *fixedPoint = 0x12c;
                    *reinterpret_cast<u16 *>(self + 0x72a) = 4;
                }
            }
            break;
        }
        case 7:
            if ((fade[0] | -static_cast<i32>(fade[0])) >= 0)
            {
                *reinterpret_cast<u16 *>(self + 0x72a) = 8;
                func_08077A1C(hardware);
                u16 * regs = static_cast<u16 *>(HardwareContext_GetDisplayRegisters(hardware));
                regs[0] = 0x640;
                DisplayFade_StartIn(fade + 3, 0x889, 1, 0);
                tasks = HardwareContext_GetFrameTasks(hardware);
                tasksVtable = *reinterpret_cast<void ***>(reinterpret_cast<u8 *>(tasks) + 8);
                (*reinterpret_cast<void (**)(void *, u32 *)>(tasksVtable + 4))(tasks, fade);
            }
            break;
        case 8:
            if ((fade[0] | -static_cast<i32>(fade[0])) >= 0)
            {
                *reinterpret_cast<u16 *>(self + 0x72a) = 3;
            }
            break;
        case 4:
        {
            u32 * delay = reinterpret_cast<u32 *>(self + 0x720);
            *delay -= 1;
            if (static_cast<i32>(*delay) < 0)
            {
                *reinterpret_cast<u16 *>(self + 0x72a) = 5;
            }
            break;
        }
        case 5:
            DisplayFade_StartOut(fade + 3, 0x889, 1, 0);
            tasks = HardwareContext_GetFrameTasks(hardware);
            tasksVtable = *reinterpret_cast<void ***>(reinterpret_cast<u8 *>(tasks) + 8);
            (*reinterpret_cast<void (**)(void *, u32 *)>(tasksVtable + 4))(tasks, fade);
            *reinterpret_cast<u16 *>(self + 0x72a) = 6;
            break;
        case 6:
            if ((fade[0] | -static_cast<i32>(fade[0])) >= 0)
            {
                done = 1;
            }
            break;
        }

        // Mirror the two scroll positions into the background registers.
        u16 * regs = static_cast<u16 *>(HardwareContext_GetDisplayRegisters(hardware));
        regs[0x16 / 2] = *reinterpret_cast<u16 *>(self + 0x716);
        regs = static_cast<u16 *>(HardwareContext_GetDisplayRegisters(hardware));
        regs[0x1a / 2] = *reinterpret_cast<u16 *>(self + 0x714);
    }

    // Steal the input pointer and tear down the fade task.
    *reinterpret_cast<u32 *>(input) = 0;
    if (fade != 0)
    {
        void ** vtable = reinterpret_cast<void **>(fade[2]);
        (*reinterpret_cast<void (**)(u32 *, u32)>(vtable + 3))(fade, 3);
    }
    return input;
}

#endif

#include "prelude.h"

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_0806DB38 is a message-list scene runner: it blanks the display, starts
// the fade-in task, initializes the glyph/tile graphics, then runs a 5-state
// machine (state at object+0x44c):
//   0: wait for fade-in to finish, set the object+0x44 flag, advance
//   1: run the list update helpers; when func_0806E164 reports the selection
//      is confirmed, zero the sub-state at object+0x44e and advance; otherwise
//      run func_0806E1E8 (input/cancel handling)
//   2: when sub-state reaches 2, either drop back to state 1 (object+0x450
//      nonzero) or compute the packed date byte at object+0x448 (table value
//      in bits 0-1 by object+0x449, day from object+0x44a in bits 2-6), clear
//      the object+0x44 flag and advance
//   3: start the fade-out and advance
//   4: wait for the fade-out task to finish, then leave the loop
// The packed byte layout matches the calendar date byte (season bits 0-1,
// day bits 2-6).

EC void HardwareContext_ForceBlank(u8 *);
EC void HardwareContext_CommitFrame(u8 *);
EC void HardwareContext_UpdateKeys(u8 *);
EC void * HardwareContext_GetDisplayRegisters(void *);
EC void * HardwareContext_GetFrameTasks(void *);
EC void func_0806E234(u8 *);
EC void func_0806E43C(u8 *);
EC void func_0806E578(u8 *);
EC void func_0806DEC0(u8 *);
EC void func_0806E02C(u8 *);
EC u32 func_0806E164(u8 *);
EC void func_0806E1E8(u8 *);
EC void func_0806DD9C(u8 *);
EC void func_0806E7E0(u8 *);
EC void DisplayFade_Initialize(void *, void *);
EC void DisplayFade_StartIn(void *, u32, u32, u32);
EC void DisplayFade_StartOut(void *, u32, u32, u32);
EC void * __builtin_new(size_t);
EC u32 gDisplayFadeTaskVtable[];

EC SECTION(".text.f3_0806DB38") void * func_0806DB38(void * owner, void * scene)
{
    u8 * hw = static_cast<u8 *>(scene);
    HardwareContext_ForceBlank(hw);
    u8 * display = static_cast<u8 *>(HardwareContext_GetDisplayRegisters(hw));
    *reinterpret_cast<u16 *>(display + 0x50) = 0x3f;
    u8 * task = static_cast<u8 *>(__builtin_new(0x10));
    display = static_cast<u8 *>(HardwareContext_GetDisplayRegisters(hw));
    *reinterpret_cast<u32 *>(task + 0) = 0;
    *reinterpret_cast<u32 *>(task + 4) = 0;
    *reinterpret_cast<u32 *>(task + 8) = reinterpret_cast<u32>(gDisplayFadeTaskVtable);
    DisplayFade_Initialize(task + 0xc, display);
    func_0806E234(hw);
    func_0806E43C(hw);
    func_0806E578(hw);
    DisplayFade_StartIn(task + 0xc, 0x889, 1, 1);
    {
        void * tasks = HardwareContext_GetFrameTasks(hw);
        typedef void (*TaskMethod)(void *, void *);
        u8 * taskObject = *reinterpret_cast<u8 **>(static_cast<u8 *>(tasks) + 8);
        TaskMethod method = *reinterpret_cast<TaskMethod *>(taskObject + 0x10);
        method(tasks, task);
    }

    bool done = false;
    while (!done)
    {
        HardwareContext_CommitFrame(hw);
        HardwareContext_UpdateKeys(hw);
        switch (*reinterpret_cast<i16 *>(hw + 0x44c))
        {
        case 0:
        {
            i32 active = *reinterpret_cast<i32 *>(task);
            if (active == 0)
            {
                hw[0x44] = 1;
                *reinterpret_cast<u16 *>(hw + 0x44c) += 1;
            }
            break;
        }
        case 1:
            func_0806DEC0(hw);
            func_0806E02C(hw);
            if (func_0806E164(hw) != 0)
            {
                *reinterpret_cast<u16 *>(hw + 0x44e) = 0;
                *reinterpret_cast<u16 *>(hw + 0x44c) += 1;
            }
            else
            {
                func_0806E1E8(hw);
            }
            break;
        case 2:
            if (*reinterpret_cast<i16 *>(hw + 0x44e) == 2)
            {
                if (*reinterpret_cast<i16 *>(hw + 0x450) != 0)
                {
                    *reinterpret_cast<u16 *>(hw + 0x44c) -= 1;
                    break;
                }
                u32 tableValue;
                i32 selector = static_cast<i8>(hw[0x449]);
                if (selector == 0)
                    tableValue = 0;
                else if (selector == 4)
                    tableValue = 1;
                else if (selector == 8)
                    tableValue = 2;
                else
                    tableValue = 3;
                i32 day = static_cast<i8>(hw[0x44a]) - 1;
                if (day > 0x1d)
                    day = day % 0x1e;
                hw[0x448] = tableValue | ((day & 0x1f) << 2);
                hw[0x44] = 0;
                *reinterpret_cast<u16 *>(hw + 0x44c) += 1;
            }
            break;
        case 3:
        {
            DisplayFade_StartOut(task + 0xc, 0x889, 1, 1);
            void * tasks = HardwareContext_GetFrameTasks(hw);
            typedef void (*TaskMethod)(void *, void *);
            u8 * taskObject = *reinterpret_cast<u8 **>(static_cast<u8 *>(tasks) + 8);
            TaskMethod method = *reinterpret_cast<TaskMethod *>(taskObject + 0x10);
            method(tasks, task);
            *reinterpret_cast<u16 *>(hw + 0x44c) += 1;
            break;
        }
        case 4:
        {
            i32 active = *reinterpret_cast<i32 *>(task);
            if (active == 0)
                done = true;
            break;
        }
        }
        func_0806DD9C(hw);
        func_0806E7E0(hw);
    }

    // Reset the owner reference and tear down the display fade task through
    // its vtable cleanup slot.
    *reinterpret_cast<u32 *>(owner) = 0;
    if (task != 0)
    {
        typedef void (*TaskCleanup)(void *, u32);
        u8 * vtable = *reinterpret_cast<u8 **>(task + 8);
        TaskCleanup cleanup = *reinterpret_cast<TaskCleanup *>(vtable + 0xc);
        cleanup(task, 3);
    }
    return owner;
}

#endif

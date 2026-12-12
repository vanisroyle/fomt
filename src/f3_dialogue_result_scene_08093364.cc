#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_08093364 runs a dialogue result scene: an NPC speaker reports the
// outcome of a transaction through the message window. The scene fills the
// tile maps, opens the message window with the speaker's name, and walks a
// nine-state machine driven by the message window phase: greeting, prompt
// with choices, running the transaction, reporting success or failure with
// the involved names copied into the roster record, and fading out.
//
// Object layout:
//   +0x1c4  result code written for the caller
//   +0x1c8  transaction object (the func_080948xx accessors read it)
//   +0x1cc  roster record receiving the copied names
//   +0x1d0  message window
//   +0x1d8  cached message window phase
//   +0x1dc  cached UpdateMessageWindow result
//   +0x3e8  scene state
//   +0x3ec  one-shot refresh flag byte

EC void HardwareContext_ForceBlank(void *);
EC void *HardwareContext_GetDisplayRegisters(void *);
EC void *HardwareContext_GetFrameTasks(void *);
EC void *HardwareContext_GetVBlankTasks(void *);
EC void *HardwareContext_GetOamBuffer(void *);
EC void *HardwareContext_GetState(void *);
EC void HardwareContext_CommitFrame(void *);
EC void HardwareContext_UpdateKeys(void *);
EC void Dma3_Copy(void const *, void *, u32);
EC void Dma3_Fill(u32, void *, u32);
EC void Irq_SetHandler(u32, void *);
EC void Irq_AcknowledgeAndEnable(u32);
EC void Irq_SetHandlerFlags(u32, u32);
EC u8 Joybus_HandleSerialInterrupt[];
EC void OpenMessageWindow(void *);
EC void SetMessageWindowPortrait(void *, u32);
EC void SetMessageWindowSpeakerName(void *, void const *);
EC void SetMessageWindowText(void *, void const *);
EC void ConfigureMessageWindowPromptChoices(void *, void const *, void const *, void const *, u32, u32, u32);
EC u32 GetMessageWindowPhase(void const *);
EC u32 GetMessageWindowSelection(void const *);
EC u32 UpdateMessageWindow(void *, void *, void *, void *, void *, void *, void *);
EC void *GetRosterNpcName(void *, u32);
EC void *__builtin_new(u32);
EC void DisplayFade_Initialize(void *);
EC void DisplayFade_StartIn(void *, u32, u32, u32);
EC void DisplayFade_StartOut(void *, u32, u32, u32);
EC void func_080D02EC(void);
EC void func_08094844(void *);
EC u32 func_080948E0(void *);
EC u32 func_080948EC(void *);
EC u32 func_080948FC(void *);
EC u32 func_08094900(void *);
EC u32 func_08094904(void *);
EC u32 func_08094908(void *);
EC u32 func_0809490C(void *);
EC u32 func_08094910(void *);
EC void *func_08094940(void *, void *);
EC void *func_0809494C(void *, void *);
EC void *func_0809495C(void *, void *);
EC u32 func_0809496C(void *);

EC u8 gDisplayFadeTaskVtable[];
EC u8 gUnk_080F9F70[];
EC u8 gUnk_080F9F74[];
EC u8 gUnk_080F9F78[];
EC u8 gUnk_0810058C[];
EC u8 gUnk_08100590[];
EC u8 gUnk_08100610[];
EC u8 gUnk_08100638[];
EC u8 gUnk_08100678[];
EC u8 gUnk_081006C4[];
EC u8 gUnk_0810073C[];
EC u8 gUnk_08100758[];
EC u8 gUnk_08100790[];

EC void SECTION(".text.f3_08093364") func_08093364(void * object)
{
    u8 * self = static_cast<u8 *>(object);
    void * window = self + (0xe8 << 1);
    u32 * state = reinterpret_cast<u32 *>(self + (0xfa << 2));
    u8 * refresh = self + (0xfb << 2);
    u32 * resultOut = reinterpret_cast<u32 *>(self + (0xe2 << 1));
    void * transaction = *reinterpret_cast<void **>(self + (0xe4 << 1));
    u8 * roster = *reinterpret_cast<u8 **>(self + (0xe6 << 1));

    HardwareContext_ForceBlank(object);

    // Background control registers: tile modes for the three text layers.
    void * regs = HardwareContext_GetDisplayRegisters(object);
    *reinterpret_cast<u16 *>(static_cast<u8 *>(regs) + 8) = 0x1d41 + 0x100;
    regs = HardwareContext_GetDisplayRegisters(object);
    *reinterpret_cast<u16 *>(static_cast<u8 *>(regs) + 0xa) = 0x00001E41;
    regs = HardwareContext_GetDisplayRegisters(object);
    *reinterpret_cast<u16 *>(static_cast<u8 *>(regs) + 0xc) = 0x00001F42;

    Dma3_Fill(0xffffffff, reinterpret_cast<void *>(0x0600F000), 0x800);
    Dma3_Fill(0xffffffff, reinterpret_cast<void *>(0x0600F800), 0x800);
    Dma3_Fill(0, reinterpret_cast<void *>(0x06007FE0), 0x8000);

    regs = HardwareContext_GetDisplayRegisters(object);
    *reinterpret_cast<u16 *>(regs) = 0xb2 << 5;
    Dma3_Copy(*reinterpret_cast<void **>(gUnk_080F9F70), reinterpret_cast<void *>(0x06000000),
              *reinterpret_cast<u32 *>(gUnk_080F9F74));
    Dma3_Fill(0x00030003, reinterpret_cast<void *>(0x0600F800), 0x800);
    Dma3_Copy(*reinterpret_cast<void **>(gUnk_080F9F78), reinterpret_cast<void *>(0x05000000), 0x20);
    Dma3_Fill(0x03FF03FF, reinterpret_cast<void *>(0x0600F000), 0x800);

    OpenMessageWindow(window);
    SetMessageWindowPortrait(window, 0x38);
    SetMessageWindowSpeakerName(window, GetRosterNpcName(roster + 0x00001CD4, 0x1f));

    Irq_SetHandler(7, reinterpret_cast<void *>(&Joybus_HandleSerialInterrupt[0]));
    Irq_AcknowledgeAndEnable(0x80);
    Irq_SetHandlerFlags(0, 0x80);

    regs = HardwareContext_GetDisplayRegisters(object);
    *reinterpret_cast<u16 *>(static_cast<u8 *>(regs) + 0x50) = 0x3f;

    u32 * fade = reinterpret_cast<u32 *>(__builtin_new(0x10));
    fade[0] = 0;
    fade[1] = reinterpret_cast<u32>(HardwareContext_GetDisplayRegisters(object));
    fade[2] = reinterpret_cast<u32>(gDisplayFadeTaskVtable);
    DisplayFade_Initialize(fade + 3);
    DisplayFade_StartIn(fade + 3, 0x889, 1, 1);
    void * frameTasks = HardwareContext_GetFrameTasks(object);
    void ** tasksVtable = *reinterpret_cast<void ***>(reinterpret_cast<u8 *>(frameTasks) + 8);
    (*reinterpret_cast<void (**)(void *, u32 *)>(tasksVtable + 4))(frameTasks, fade);

    u32 fading = 0;

    for (;;)
    {
        HardwareContext_CommitFrame(object);
        HardwareContext_UpdateKeys(object);

        void ** driverVtable = *reinterpret_cast<void ***>(self + 8);
        (*reinterpret_cast<void (**)(void *)>(driverVtable + 3))(self + 8);

        *reinterpret_cast<u32 *>(self + (0xec << 1)) = GetMessageWindowPhase(window);
        *reinterpret_cast<u32 *>(self + (0xee << 1)) = UpdateMessageWindow(
            window, HardwareContext_GetState(object), HardwareContext_GetOamBuffer(object),
            HardwareContext_GetDisplayRegisters(object), HardwareContext_GetFrameTasks(object),
            HardwareContext_GetVBlankTasks(object), self + (0xea << 1));

        if (*refresh != 0)
        {
            // One-shot text refresh after returning to a result state.
            *refresh = 0;
            if (*state == 6)
            {
                void ** codeVtable = *reinterpret_cast<void ***>(self + 8);
                u32 code = (*reinterpret_cast<u32 (**)(void *)>(codeVtable + 6))(self + 8);
                if (code == 1)
                {
                    SetMessageWindowText(window, gUnk_08100610);
                    SetMessageWindowPortrait(window, 0x38);
                }
                else if (code == 2)
                {
                    SetMessageWindowText(window, gUnk_08100638);
                    SetMessageWindowPortrait(window, 0x3a);
                }
                else if (code == 3)
                {
                    SetMessageWindowText(window, gUnk_08100678);
                    SetMessageWindowPortrait(window, 0x3a);
                }
            }
        }

        switch (*state)
        {
        case 0:
            SetMessageWindowText(window, gUnk_081006C4);
            SetMessageWindowPortrait(window, 0x38);
            *state = 1;
            *refresh = 1;
            break;

        case 1:
            if (*reinterpret_cast<u32 *>(self + (0xee << 1)) == 3)
            {
                *state = 2;
                *refresh = 1;
            }
            break;

        case 2:
            ConfigureMessageWindowPromptChoices(window, gUnk_0810073C, gUnk_0810058C, gUnk_08100590, 0, 0, 0);
            SetMessageWindowPortrait(window, 0x39);
            *state = 3;
            *refresh = 1;
            break;

        case 3:
            if (*reinterpret_cast<u32 *>(self + (0xee << 1)) == 3)
            {
                u32 selection = GetMessageWindowSelection(window);
                if (selection == 1)
                {
                    *state = 4;
                    *refresh = 1;
                }
                else if (selection == 2)
                {
                    SetMessageWindowText(window, gUnk_08100758);
                    SetMessageWindowPortrait(window, 0x3a);
                    *state = 7;
                    *refresh = 1;
                    *resultOut = 1;
                }
            }
            break;

        case 4:
        {
            // Run the transaction with the parameters read from its object.
            func_08094844(transaction);
            u32 arg1 = func_080948E0(transaction);
            u32 arg2 = func_080948EC(transaction);
            u32 arg3 = func_080948FC(transaction);
            u32 arg4 = func_08094900(transaction);
            u32 arg5 = func_08094904(transaction);
            u32 arg6 = func_08094908(transaction);
            u32 arg7 = func_0809490C(transaction);
            void ** transactVtable = *reinterpret_cast<void ***>(self + 8);
            (*reinterpret_cast<void (**)(void *, u32, u32, u32, u32, u32, u32, u32)>(transactVtable + 2))(
                self + 8, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
            *state = 5;
            *refresh = 1;
            break;
        }

        case 5:
        {
            *refresh = 1;
            void ** probeVtable = *reinterpret_cast<void ***>(self + 8);
            u8 ready = (*reinterpret_cast<u8 (**)(void *)>(probeVtable + 5))(self + 8);
            if (ready == 0)
            {
                break;
            }
            u32 result = (*reinterpret_cast<u32 (**)(void *)>(probeVtable + 6))(self + 8);
            if (result != 0)
            {
                *state = 6;
                *refresh = 1;
                break;
            }
            // Failure: report it and record the involved names.
            SetMessageWindowText(window, gUnk_08100790);
            SetMessageWindowPortrait(window, 0x39);
            *state = 7;
            *refresh = 1;
            *resultOut = 0;

            *reinterpret_cast<u32 *>(roster + 0x000021CC + 4) = func_08094910(transaction);
            u32 length = func_0809496C(transaction);
            u8 * tail = roster + 0x000021D4;
            memmove(tail, tail, 0);
            u8 span[8];
            memcpy(span, &length, sizeof(span));

            char text[16];
            char * built = static_cast<char *>(func_08094940(transaction, text));
            u32 size = strlen(built);
            if (size > 0xe)
            {
                size = 0xe;
            }
            memcpy(roster + 0x000021E0, built, size);
            roster[0x000021E0 + size] = 0;

            built = static_cast<char *>(func_0809494C(transaction, text));
            size = strlen(built);
            if (size > 0xe)
            {
                size = 0xe;
            }
            memcpy(roster + 0x000021F0, built, size);
            roster[0x000021F0 + size] = 0;

            built = static_cast<char *>(func_0809495C(transaction, text));
            size = strlen(built);
            if (size > 0xe)
            {
                size = 0xe;
            }
            memcpy(roster + (0x88 << 6), built, size);
            roster[(0x88 << 6) + size] = 0;
            break;
        }

        case 6:
            if (GetMessageWindowPhase(window) == 3)
            {
                void ** resultVtable = *reinterpret_cast<void ***>(self + 8);
                u32 result = (*reinterpret_cast<u32 (**)(void *)>(resultVtable + 6))(self + 8);
                if (result == 3)
                {
                    SetMessageWindowText(window, gUnk_08100610);
                    SetMessageWindowPortrait(window, 0x38);
                    *state = 7;
                    *refresh = 1;
                    *resultOut = 2;
                }
                else
                {
                    if (result == 2)
                    {
                        SetMessageWindowText(window, gUnk_08100610);
                        SetMessageWindowPortrait(window, 0x38);
                    }
                    *state = 7;
                    *refresh = 1;
                    *resultOut = 1;
                }
            }
            break;

        case 7:
            if (*reinterpret_cast<u32 *>(self + (0xee << 1)) == 3)
            {
                func_080D02EC();
                fading = 1;
                DisplayFade_StartOut(fade + 3, 0x889, 1, 1);
                void * tasks = HardwareContext_GetFrameTasks(object);
                void ** tasksVtable2 = *reinterpret_cast<void ***>(reinterpret_cast<u8 *>(tasks) + 8);
                (*reinterpret_cast<void (**)(void *, u32 *)>(tasksVtable2 + 4))(tasks, fade);
                *state = 8;
                *refresh = 1;
            }
            break;

        case 8:
        default:
            break;
        }

        (*reinterpret_cast<void (**)(void *)>(driverVtable + 4))(self + 8);

        i32 fadeActive = fade[0];
        u32 stillFading = (-fadeActive | fadeActive) >> 0x1f;
        if (fading != 0 && stillFading == 0)
        {
            break;
        }
    }

    void * tasks = HardwareContext_GetFrameTasks(object);
    void ** tasksVtable3 = *reinterpret_cast<void ***>(reinterpret_cast<u8 *>(tasks) + 8);
    (*reinterpret_cast<void (**)(void *, u32 *, u32)>(tasksVtable3 + 3))(tasks, fade, 3);
}

#endif

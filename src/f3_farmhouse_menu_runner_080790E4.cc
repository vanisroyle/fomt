#include "prelude.h"
#include <string.h>
#include <stdlib.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_080790E4 is the farmhouse menu hub runner: a two-level state machine
// that fades between the in-home sub menus (the list at gUnk_0810828C),
// playing the navigation sound effects as the cursor moves.  The outer
// machine picks the menu, the inner machine runs it; exact per-state
// transition details are approximate.

EC void HardwareContext_ForceBlank(void);
EC void HardwareContext_CommitFrame(void *);
EC void HardwareContext_UpdateKeys(void *);
EC u32 HardwareContext_GetPressedKeys(void *);
EC u32 HardwareContext_GetHeldKeys(void *);
EC u32 HardwareContext_GetRepeatedKeys(void *);
EC void *HardwareContext_GetDisplayRegisters(void *);
EC void *HardwareContext_GetFrameTasks(void *);
EC void *__builtin_new(u32);
EC void DisplayFade_Initialize(void *);
EC void DisplayFade_StartIn(void *, u32, u32, u32);
EC void DisplayFade_StartOut(void *, u32, u32, u32);
EC void AudioPlayer_StartSong(u32);
EC void func_08079860(void *);
EC void func_08079A64(void *);
EC void func_08079DC0(void *);
EC void func_08079F8C(void *);
EC void func_0807A878(void *);
EC void func_0807A98C(void *, u32);
EC void func_0807AF78(void *, u32);
EC void func_0807AFF4(void *, u32);

EC u8 gDisplayFadeTaskVtable[];
EC u8 gUnk_0810828C[];

EC SECTION(".text.f3_080790E4") void func_080790E4(void * object)
{
    u8 * self = static_cast<u8 *>(object);
    u32 * menuState = reinterpret_cast<u32 *>(self + 0xa58);
    u32 * subState = reinterpret_cast<u32 *>(self + 0xa5c);

    HardwareContext_ForceBlank();
    void * registers = HardwareContext_GetDisplayRegisters(object);
    u32 * fade = static_cast<u32 *>(__builtin_new(0x10));
    fade[0] = reinterpret_cast<u32>(static_cast<u8 *>(registers));
    fade[1] = fade[0];
    fade[2] = reinterpret_cast<u32>(gDisplayFadeTaskVtable);
    DisplayFade_Initialize(fade + 3);

    func_08079860(object);
    func_0807A878(object);

    *menuState = 0;
    bool running = true;
    while (running)
    {
        switch (*menuState)
        {
        case 0:
            // Entering a menu page: rebuild the display and fade in.
            HardwareContext_ForceBlank();
            func_08079A64(object);
            DisplayFade_StartIn(fade + 3, 0x889, 1, 1);
            *menuState = 1;
            break;
        case 1:
        case 2:
        {
            // The menu page input loop.
            HardwareContext_CommitFrame(object);
            HardwareContext_UpdateKeys(object);
            u32 keys = HardwareContext_GetRepeatedKeys(object);
            if ((keys & 0x40) != 0)
            {
                // Up: move the cursor with the tick sound.
                AudioPlayer_StartSong(0x84c);
                func_0807AF78(object, 0xfff0);
            }
            else if ((keys & 0x80) != 0)
            {
                // Down.
                AudioPlayer_StartSong(0x84c);
                func_0807AF78(object, 0x10);
            }
            u32 pressed = HardwareContext_GetPressedKeys(object);
            if ((pressed & 1) != 0)
            {
                // A: open the selected sub menu.
                AudioPlayer_StartSong(0x856);
                *menuState = 3;
            }
            else if ((pressed & 2) != 0)
            {
                // B: leave the menu hub.
                AudioPlayer_StartSong(0x84e);
                *menuState = 5;
            }
            break;
        }
        case 3:
        case 4:
        {
            // Inside a sub menu: run its input until it closes.
            HardwareContext_CommitFrame(object);
            HardwareContext_UpdateKeys(object);
            u32 pressed = HardwareContext_GetPressedKeys(object);
            if ((pressed & 1) != 0)
            {
                AudioPlayer_StartSong(0x842);
                func_08079DC0(object);
                *menuState = 4;
            }
            else if ((pressed & 2) != 0)
            {
                func_08079DC0(object);
                *menuState = 0;
            }
            func_0807AFF4(object, pressed);
            break;
        }
        case 5:
            // Closing: fade out and finish.
            DisplayFade_StartOut(fade + 3, 0x889, 1, 1);
            running = false;
            break;
        case 6:
        default:
            // Idle states used while the sub menu object is rebuilt.
            if (*subState == 1)
            {
                HardwareContext_GetDisplayRegisters(object);
                func_0807A98C(object, 0);
                HardwareContext_ForceBlank();
                func_08079F8C(object);
                DisplayFade_StartIn(fade + 3, 0x889, 1, 1);
                *menuState = 1;
            }
            break;
        }
    }
}

#endif

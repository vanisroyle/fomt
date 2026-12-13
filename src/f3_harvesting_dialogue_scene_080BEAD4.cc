#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_809E804.s.
//
// func_080BEAD4 runs the harvest sprite harvesting dialogue scene: the
// sprite explains the harvesting minigame through a choreographed
// message-window sequence with timed beats, prompt choices and song
// cues. Each frame the message window update produces the current phase;
// the scene step machine then advances the scripted beats, counting
// frames against 30/60/90/120/150 for the timed pauses, and the scene
// exits through the fade once the dialogue completes.
//
// Object layout:
//   +0x418     message window object (0x83 << 3)
//   +0x43c     display fade object pointer
//   +0x57c     message window update parameters
//   +0x5a0     exit-requested flag (0xb4 << 3)
//   +0x5ac     timed-beat frame counter
//   +0x609     sub-state byte
//   +0x60e     second frame counter
//   +0x611     instant-text-disabled byte
//   +0x612     choice result byte

EC void HardwareContext_CommitFrame(void *);
EC void HardwareContext_UpdateKeys(void *);
EC void *HardwareContext_GetDisplayRegisters(void *);
EC void *HardwareContext_GetState(void *);
EC void *HardwareContext_GetOamBuffer(void *);
EC void *HardwareContext_GetFrameTasks(void *);
EC void *HardwareContext_GetVBlankTasks(void *);
EC u32 UpdateMessageWindow(void *, void *, void *, void *, void *, void *, void *);
EC u32 GetSpriteHarvestingPortrait(void *);
EC void SetMessageWindowPortrait(void *, u32);
EC u32 GetMessageWindowPhase(void *);
EC void OpenMessageWindow(void *);
EC void CloseMessageWindow(void *);
EC void SetMessageWindowText(void *, void const *);
EC u32 GetMessageWindowSelection(void *);
EC void ConfigureMessageWindowPromptChoices(void *, void const *, void const *, void const *);
EC void DisableMessageWindowInstantText(void *);
EC void EnableMessageWindowInstantText(void *);
EC void DisplayFade_StartIn(void *, u32, u32, u32);
EC void DisplayFade_StartOut(void *, u32, u32, u32);
EC void AudioPlayer_StartSong(u32);
EC void AudioPlayer_StartSongIfStoppedOrChanged(u32);
EC void func_080BDF40(void *);

EC u8 gUnk_08107DD8[];
EC u8 gUnk_08107DF4[];
EC u8 gUnk_08107DF8[];
EC u8 gUnk_08107DFC[];
EC u8 gUnk_08107E24[];
EC u8 gUnk_08107E58[];
EC u8 gUnk_08107EC8[];
EC u8 gUnk_08107F18[];
EC u8 gUnk_08107F2C[];
EC u8 gUnk_08107F3C[];
EC u8 gUnk_08107F4C[];

EC void SECTION(".text.f3_080BEAD4") func_080BEAD4(void * object)
{
    u8 * self = static_cast<u8 *>(object);

    self[0x611] = 0;
    self[0x612] = 0;
    u32 beatCounter = 0;
    u32 exitPhase = 0x85 << 8;

    // Dialogue display mode.
    void * registers = HardwareContext_GetDisplayRegisters(object);
    *reinterpret_cast<u16 *>(registers) = 0xba << 5;

    void * messageWindow = *reinterpret_cast<void **>(self + (0x83 << 3));
    void * state = HardwareContext_GetState(object);
    void * oamBuffer = HardwareContext_GetOamBuffer(object);
    void * displayRegisters = HardwareContext_GetDisplayRegisters(object);
    void * frameTasks = HardwareContext_GetFrameTasks(object);
    void * vblankTasks = HardwareContext_GetVBlankTasks(object);
    UpdateMessageWindow(messageWindow, state, oamBuffer, displayRegisters, frameTasks, vblankTasks, self + 0x57c);

    u32 portrait = GetSpriteHarvestingPortrait(object);
    SetMessageWindowPortrait(messageWindow, static_cast<u16>(portrait));

    u32 sceneStep = 0;

    for (;;)
    {
        HardwareContext_CommitFrame(object);
        HardwareContext_UpdateKeys(object);

        // Refresh the message window with the current hardware state and
        // dispatch on the resulting phase.
        void * winState = HardwareContext_GetState(object);
        void * winOam = HardwareContext_GetOamBuffer(object);
        void * winRegisters = HardwareContext_GetDisplayRegisters(object);
        void * winFrameTasks = HardwareContext_GetFrameTasks(object);
        void * winVblankTasks = HardwareContext_GetVBlankTasks(object);
        u32 phase = UpdateMessageWindow(messageWindow, winState, winOam, winRegisters, winFrameTasks, winVblankTasks, self + 0x57c);

        if (phase == 0)
        {
            if (sceneStep == 8)
            {
                // Dialogue complete: request the scene exit.
                *reinterpret_cast<u32 *>(self + (0xb4 << 3)) = 1;
            }
            else
            {
                OpenMessageWindow(messageWindow);
                if (sceneStep == 5)
                {
                    // Mid-scene fade transition: fade out, wait for the
                    // fade to finish while the secondary renderer runs,
                    // then fade back in.
                    u32 * fade = *reinterpret_cast<u32 **>(self + 0x43c);
                    i32 fadeActive = fade[0];
                    if ((-fadeActive | fadeActive) >= 0)
                    {
                        DisplayFade_StartOut(reinterpret_cast<u8 *>(fade) + 0xc, 0x889, 1, 1);
                        void * tasks = HardwareContext_GetFrameTasks(object);
                        void ** tasksVtable = *reinterpret_cast<void ***>(reinterpret_cast<u8 *>(tasks) + 8);
                        (*reinterpret_cast<void (**)(void *, u32 *)>(tasksVtable + 4))(tasks, fade);
                    }
                    for (;;)
                    {
                        fadeActive = fade[0];
                        if ((-fadeActive | fadeActive) < 0)
                        {
                            HardwareContext_CommitFrame(object);
                            func_080BDF40(object);
                        }
                        else
                        {
                            break;
                        }
                    }
                    DisplayFade_StartIn(reinterpret_cast<u8 *>(fade) + 0xc, 0x889, 1, 1);
                    void * tasks = HardwareContext_GetFrameTasks(object);
                    void ** tasksVtable = *reinterpret_cast<void ***>(reinterpret_cast<u8 *>(tasks) + 8);
                    (*reinterpret_cast<void (**)(void *, u32 *)>(tasksVtable + 4))(tasks, fade);
                }
            }
        }
        else if (phase == 3)
        {
            // Text display phase: walk the scripted beats. Early beats
            // show the explanation lines; the timed beats count frames
            // and play the song cues.
            if (sceneStep == 0)
            {
                SetMessageWindowText(messageWindow, gUnk_08107DFC);
                sceneStep = 1;
            }
            else if (sceneStep == 1)
            {
                SetMessageWindowText(messageWindow, gUnk_08107E24);
                sceneStep = 2;
            }
            else if (sceneStep == 2)
            {
                SetMessageWindowText(messageWindow, gUnk_08107E58);
                sceneStep = 3;
            }
            else if (sceneStep == 3)
            {
                SetMessageWindowText(messageWindow, gUnk_08107EC8);
                DisableMessageWindowInstantText(messageWindow);
                self[0x611] = 1;
                sceneStep = 4;
            }
        }
        else if (phase == 4)
        {
            // Choice phase: read the selection and branch the script.
            u32 selection = GetMessageWindowSelection(messageWindow);
            if (selection == 1)
            {
                SetMessageWindowText(messageWindow, gUnk_08107F4C);
                sceneStep = 6;
            }
            else if (selection == 2)
            {
                sceneStep = 8;
            }
        }
        else
        {
            // Timed beats: count frames against the choreographed pauses
            // and fire the song cues.
            beatCounter++;
            if (beatCounter == 0x1e)
            {
                self[0x5ac] = 1;
            }
            else if (beatCounter == 0x3c)
            {
                self[0x5ac] = 2;
            }
            else if (beatCounter == 0x5a)
            {
                self[0x5ac] = 3;
            }
            else if (beatCounter == 0x78)
            {
                AudioPlayer_StartSong(0xc7);
            }
            else if (beatCounter == 0x96)
            {
                AudioPlayer_StartSongIfStoppedOrChanged(0xbd);
                beatCounter = 0;
            }
        }

        if (*reinterpret_cast<u32 *>(self + (0xb4 << 3)) != 0)
        {
            CloseMessageWindow(messageWindow);
            return;
        }
        (void)exitPhase;
    }
}

#endif

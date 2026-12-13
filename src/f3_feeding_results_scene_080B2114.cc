#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_809E804.s.
//
// func_080B2114 runs the chicken feeding scene. It sets the scene's byte
// flags, builds the feeding sprite animators and the message window,
// renders the feed count rows (integer fields formatted through
// FormatMessageInteger), then runs the feeding frame loop: the chicken,
// trough, effect and harvest sprite animations step through
// func_080AF814 while the message window phase machine drives the
// feeding dialogue, and the count rows are redrawn as feed is consumed.
// The feeding songs play on the action beats. gcc2's vector reallocation
// noise around the DMA queue is compressed, and the nested cmp-chain
// dispatch is transcribed as the phase switch it implements.
//
// Object layout:
//   +0x418   message window object pointer (0x83 << 3)
//   +0x5a0   scene phase byte (0xb4 << 3)

EC void HardwareContext_CommitFrame(void *);
EC void HardwareContext_UpdateKeys(void *);
EC void *HardwareContext_GetDisplayRegisters(void *);
EC void *HardwareContext_GetState(void *);
EC void *HardwareContext_GetOamBuffer(void *);
EC void *HardwareContext_GetFrameTasks(void *);
EC void *HardwareContext_GetVBlankTasks(void *);
EC void *HardwareContext_GetDmaQueue(void *);
EC void DmaCommand_InitializeCopy(void *, void const *, void *, u32);
EC u32 TileHandle_GetTileIndex(void *, u32);
EC u32 UpdateMessageWindow(void *, void *, void *, void *, void *, void *, void *);
EC u32 GetMessageWindowPhase(void *);
EC void OpenMessageWindow(void *);
EC void CloseMessageWindow(void *);
EC void SetMessageWindowText(void *, void const *);
EC void DisableMessageWindowInstantText(void *);
EC void EnableMessageWindowInstantText(void *);
EC void FillMessageTiles(void *, u32);
EC void DrawMessageTileStringWithColors(void *, void const *, u32, u32, u32);
EC void FormatMessageInteger(void *, u32, u32);
EC void AudioPlayer_StartSong(u32);
EC void func_080AF814(void *, u32);

EC u8 gUnk_08107E58[];

EC void SECTION(".text.f3_080B2114") func_080B2114(void * object)
{
    u8 * self = static_cast<u8 *>(object);

    // Scene byte flags.
    for (u32 index = 0; index < 5; index++)
    {
        self[0x28 + index * 4] = 1;
        self[0x64 + index * 4] = 1;
    }

    // Display mode.
    u16 * registers = static_cast<u16 *>(HardwareContext_GetDisplayRegisters(object));
    *registers = 0xba << 5;

    // Initial count rows.
    for (u32 row = 0; row < 3; row++)
    {
        FormatMessageInteger(self + 0x100 + row * 0x20, 0, 2);
        FillMessageTiles(self + 0x140 + row * 0x40, 0);
        DrawMessageTileStringWithColors(self + 0x180 + row * 0x40, gUnk_08107E58, 0, row, 0);
    }

    // Sprite tile DMA.
    void * dmaQueue = HardwareContext_GetDmaQueue(object);
    for (u32 index = 0; index < 4; index++)
    {
        u32 tileIndex = TileHandle_GetTileIndex(self + 0x780 + index * 0x40,
                                                *reinterpret_cast<u32 *>(self + 0x780 + index * 0x40 + 4));
        void const * tiles = *reinterpret_cast<void * const *>(self + 0x300 + index * 0x10);
        if (tiles != 0)
        {
            DmaCommand_InitializeCopy(dmaQueue, tiles,
                                      reinterpret_cast<void *>(0x06010000 + (tileIndex << 5)),
                                      0x100);
        }
    }

    // Feeding frame loop.
    void * window = reinterpret_cast<void *>(*reinterpret_cast<u32 *>(self + (0x83 << 3)));
    u32 sceneStep = 0;
    u32 beatCounter = 0;
    for (;;)
    {
        HardwareContext_CommitFrame(object);
        HardwareContext_UpdateKeys(object);
        func_080AF814(object, 0);

        u32 phase = GetMessageWindowPhase(window);
        void * winState = HardwareContext_GetState(object);
        void * winOam = HardwareContext_GetOamBuffer(object);
        void * winRegisters = HardwareContext_GetDisplayRegisters(object);
        void * winFrameTasks = HardwareContext_GetFrameTasks(object);
        void * winVblankTasks = HardwareContext_GetVBlankTasks(object);
        UpdateMessageWindow(window, winState, winOam, winRegisters, winFrameTasks, winVblankTasks, self + 0x100);

        if (sceneStep == 0)
        {
            if (phase == 6)
            {
                OpenMessageWindow(window);
                sceneStep = 1;
            }
        }
        else if (sceneStep == 1)
        {
            if (phase == 1)
            {
                SetMessageWindowText(window, gUnk_08107E58);
                DisableMessageWindowInstantText(window);
                sceneStep = 2;
            }
        }
        else if (sceneStep == 2)
        {
            // Feeding beats: the counters tick down as the chickens eat
            // and the rows redraw with the new counts.
            beatCounter++;
            if (beatCounter >= 0x3c)
            {
                beatCounter = 0;
                u8 * tally = self + (0xb5 << 3);
                if (*tally != 0)
                {
                    u32 row = *tally - 1;
                    AudioPlayer_StartSong(0x6a + row);
                    FormatMessageInteger(self + 0x100 + row * 0x20, row, 2);
                    FillMessageTiles(self + 0x140 + row * 0x40, 0);
                    DrawMessageTileStringWithColors(self + 0x180 + row * 0x40, gUnk_08107E58, 0, row, 0);
                    *tally = static_cast<u8>(row);
                }
                else
                {
                    sceneStep = 3;
                }
            }
        }
        else if (sceneStep == 3)
        {
            if (phase == 0)
            {
                EnableMessageWindowInstantText(window);
                CloseMessageWindow(window);
                break;
            }
        }
    }

    func_080AF814(object, 1);
}

#endif

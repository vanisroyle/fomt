#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_809E804.s.
//
// func_080C608C runs the watering minigame scene. The constructor part
// computes the starting water gauge from the scene's byte fields, builds
// the display and the sprite animators, and renders the gauge rows; the
// frame loop steps the watering sprite animations through func_080C2D54
// while the message window phase machine drives the scene dialogue, and
// the gauge rows are redrawn as water is used. The watering songs play
// on the action beats. gcc2's vector reallocation noise around the DMA
// queue is compressed, and the nested cmp-chain dispatch is transcribed
// as the phase switch it implements.
//
// Object layout:
//   +0x418   message window object pointer (0x83 << 3)
//   +0x970   water gauge byte fields (0x97 << 4 area)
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
EC void func_080C2D54(void *, u32);

EC u8 gUnk_08107E58[];

EC void SECTION(".text.f3_080C608C") func_080C608C(void * object)
{
    u8 * self = static_cast<u8 *>(object);

    // Starting water gauge: remaining water plus the can's contents,
    // clamped at zero.
    i32 gauge = self[0x970] - self[4];
    if (gauge < 0)
    {
        gauge = 0;
    }
    u32 starting = static_cast<u32>(gauge);
    if (starting >= self[4])
    {
        starting = 1;
    }

    // Display mode.
    u16 * registers = static_cast<u16 *>(HardwareContext_GetDisplayRegisters(object));
    *registers = 0xba << 5;

    // Initial gauge rows.
    for (u32 row = 0; row < 3; row++)
    {
        FormatMessageInteger(self + 0x100 + row * 0x20, starting, 2);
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

    // Watering frame loop.
    void * window = reinterpret_cast<void *>(*reinterpret_cast<u32 *>(self + (0x83 << 3)));
    u32 sceneStep = 0;
    u32 beatCounter = 0;
    for (;;)
    {
        HardwareContext_CommitFrame(object);
        HardwareContext_UpdateKeys(object);
        func_080C2D54(object, 0);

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
            // Watering beats: the gauge ticks down as water is used and
            // the rows redraw with the new values.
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

    func_080C2D54(object, 1);
}

#endif

#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_809E804.s.
//
// func_080BF764 runs the harvesting minigame results scene. It builds the
// message window and the result sprites, renders the score rows (each
// integer field formatted through FormatMessageInteger), then runs the
// results frame loop: the message window phase machine drives the result
// dialogue while the harvest sprite animations keep stepping through
// func_080BDF40, and the score rows are redrawn as the counters tick up
// to the final values. The fanfare song plays once the tally completes.
//
// Object layout:
//   +0x418   message window object pointer (0x83 << 3)
//   +0x440   OAM attribute template (0x88 << 3)
//   +0x568   score counter bytes (0xb5 << 3 area)
//   +0x5a0   scene phase byte (0xb4 << 3)

EC void HardwareContext_CommitFrame(void *);
EC void HardwareContext_UpdateKeys(void *);
EC u32 HardwareContext_GetRepeatedKeys(void *);
EC void *HardwareContext_GetDisplayRegisters(void *);
EC void *HardwareContext_GetState(void *);
EC void *HardwareContext_GetOamBuffer(void *);
EC void *HardwareContext_GetFrameTasks(void *);
EC void *HardwareContext_GetVBlankTasks(void *);
EC void *__builtin_new(u32);
EC void __builtin_delete(void *);
EC void TilePool_Initialize(void *);
EC void TilePool_Destroy(void *, u32);
EC void ResourcePool_Initialize(void *);
EC void ResourcePool_Destroy(void *, u32);
EC void *CreateMessageWindow(void *, u32, u32, u32, void *, void *, void *, void *);
EC void DestroyMessageWindow(void *, u32);
EC u32 UpdateMessageWindow(void *, void *, void *, void *, void *, void *, void *);
EC u32 GetMessageWindowPhase(void *);
EC void OpenMessageWindow(void *);
EC void CloseMessageWindow(void *);
EC void SetMessageWindowText(void *, void const *);
EC void SetMessageWindowPortrait(void *, u32);
EC void DisableMessageWindowInstantText(void *);
EC void EnableMessageWindowInstantText(void *);
EC void Dma3_Fill(void *, u32, u32);
EC void FillMessageTiles(void *, u32);
EC void DrawMessageTileStringWithColors(void *, void const *, u32, u32, u32);
EC void InitializeMessageSpriteAttributes(void *, u32, u32);
EC void FormatMessageInteger(void *, u32, u32);
EC void AudioPlayer_SetTrackVolume(u32, u32);
EC void AudioPlayer_StartSong(u32);
EC u32 func_080BDF40(void *, u32);

EC u8 gUnk_08107F84[];

EC void SECTION(".text.f3_080BF764") func_080BF764(void * object)
{
    u8 * self = static_cast<u8 *>(object);

    // Configuration tables into the object.
    memcpy(self + 0x20, self + 0x60, 0xc);
    memcpy(self + 0x2c, self + 0x6c, 0xc);

    // Display mode for the results screen.
    u16 * registers = static_cast<u16 *>(HardwareContext_GetDisplayRegisters(object));
    *registers = 0xba << 5;

    // Recreate the message window.
    u32 * windowSlot = reinterpret_cast<u32 *>(self + (0x83 << 3));
    if (*windowSlot != 0)
    {
        DestroyMessageWindow(reinterpret_cast<void *>(*windowSlot), 3);
    }
    *windowSlot = 0;

    u8 tilePool[8];
    u8 resourcePool[8];
    TilePool_Initialize(tilePool);
    ResourcePool_Initialize(resourcePool);
    void * window = CreateMessageWindow(0, 0, 0xf, 0, tilePool, resourcePool, 0, 0);
    if (*windowSlot != 0 && reinterpret_cast<void *>(*windowSlot) != window)
    {
        DestroyMessageWindow(reinterpret_cast<void *>(*windowSlot), 3);
    }
    *windowSlot = reinterpret_cast<u32>(window);
    ResourcePool_Destroy(resourcePool, 2);
    TilePool_Destroy(tilePool, 2);
    SetMessageWindowPortrait(window, 0);

    // Initial score rows: cleared tiles, formatted integers, labels.
    u16 * template_ = reinterpret_cast<u16 *>(self + (0x88 << 3));
    Dma3_Fill(template_, 0, 8);
    for (u32 row = 0; row < 3; row++)
    {
        FormatMessageInteger(self + 0x100 + row * 0x20, 0, 2);
        FillMessageTiles(self + 0x140 + row * 0x40, 0);
        DrawMessageTileStringWithColors(self + 0x180 + row * 0x40, gUnk_08107F84, 0, row, 0);
    }
    InitializeMessageSpriteAttributes(self + (0x88 << 3), 0, 0);
    InitializeMessageSpriteAttributes(self + (0x88 << 3) + 8, 0, 0);

    // Music quietens while the tally rolls.
    AudioPlayer_SetTrackVolume(0xaf, 0xcd);

    // Results frame loop.
    u32 sceneStep = 0;
    u32 beatCounter = 0;
    for (;;)
    {
        HardwareContext_CommitFrame(object);
        HardwareContext_UpdateKeys(object);
        func_080BDF40(object, 0x85);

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
                SetMessageWindowText(window, gUnk_08107F84);
                DisableMessageWindowInstantText(window);
                sceneStep = 2;
            }
        }
        else if (sceneStep == 2)
        {
            // Tally beats: the score counters tick up one row per beat
            // and the row is redrawn with the new value.
            beatCounter++;
            if (beatCounter >= 0x14)
            {
                beatCounter = 0;
                u8 * tally = self + (0xb5 << 3);
                if (*tally < 3)
                {
                    u32 row = *tally;
                    FormatMessageInteger(self + 0x100 + row * 0x20, row, 2);
                    FillMessageTiles(self + 0x140 + row * 0x40, 0);
                    DrawMessageTileStringWithColors(self + 0x180 + row * 0x40, gUnk_08107F84, 0, row, 0);
                    *tally = static_cast<u8>(row + 1);
                    if (row + 1 == 3)
                    {
                        AudioPlayer_StartSong(0x6a);
                        sceneStep = 3;
                    }
                }
            }
        }
        else if (sceneStep == 3)
        {
            if (phase == 0 || HardwareContext_GetRepeatedKeys(object) != 0)
            {
                EnableMessageWindowInstantText(window);
                CloseMessageWindow(window);
                break;
            }
        }
    }
}

#endif

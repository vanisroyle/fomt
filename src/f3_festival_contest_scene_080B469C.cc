#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_809E804.s.
//
// func_080B469C runs the chicken festival contest scene: it builds the
// message window and the chicken/crowd sprite animators, then drives the
// multi-page festival dialogue — the host's introduction, the per-entry
// presentation pages, the judge's verdict pages and the prize prompt —
// through the message window phase machine. The prompt branches on the
// player's selection, and the chicken and crowd animations keep stepping
// while the dialogue runs. When the conversation completes the scene
// fades back in and the resource objects are released in reverse order.
//
// The nested cmp-chain dispatch of the original is transcribed as the
// phase/selection switch it implements; gcc2's vector reallocation noise
// around the DMA queue is compressed into the plain command sequence.
//
// Object layout:
//   +0x718   message window object pointer (0xe3 << 3)
//   +0x8     scratch string for the host's text
//   +0xc4    sign flag selecting the contestant name buffer

EC void HardwareContext_CommitFrame(void *);
EC void HardwareContext_UpdateKeys(void *);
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
EC void TileHeapOwner_Initialize(void *);
EC void TileHeapOwner_Destroy(void *, u32);
EC void TileHandle_Release(void *, u32);
EC u32 TileHandle_Allocate(void *, u32);
EC u32 TileHandle_GetTileIndex(void *, u32);
EC void ResourceHandles_Initialize(void *);
EC void ResourceHandles_Destroy(void *, u32);
EC u32 ResourceHandle_Allocate(void *);
EC void ResourceHandle_Retain(void *, u32);
EC void ResourceHandle_Release(void *, u32);
EC u32 UpdateMessageWindow(void *, void *, void *, void *, void *, void *, void *);
EC u32 GetMessageWindowPhase(void *);
EC u32 GetMessageWindowSelection(void *);
EC void OpenMessageWindow(void *);
EC void CloseMessageWindow(void *);
EC void SetMessageWindowText(void *, void const *);
EC void SetMessageWindowPortrait(void *, u32);
EC void ConfigureMessageWindowPromptChoices(void *, void const *, u32, u32);
EC void DisableMessageWindowInstantText(void *);
EC void EnableMessageWindowInstantText(void *);
EC void DisplayFade_StartIn(void *, u32, u32, u32);
EC void func_080BC288(void *, u32);
EC void func_080BAC9C(void *);
EC void func_080BB8EC(void *);
EC void func_080B8EBC(void *, u32, u32);

EC u8 gUnk_081079C4[];
EC u8 gUnk_081079E0[];
EC u8 gUnk_08107A30[];
EC u8 gUnk_08107A4C[];
EC u8 gUnk_08107A58[];
EC u8 gUnk_08107A68[];
EC u8 gUnk_08107A80[];
EC u8 gUnk_08107A9C[];
EC u8 gUnk_08107AB4[];

EC void SECTION(".text.f3_080B469C") func_080B469C(void * object)
{
    u8 * self = static_cast<u8 *>(object);

    // Recreate the message window through the tile and resource pools.
    u32 * windowSlot = reinterpret_cast<u32 *>(self + (0xe3 << 3));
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

    // Tile heaps for the contest sprites.
    u8 heaps[5][8];
    for (u32 index = 0; index < 5; index++)
    {
        TileHeapOwner_Initialize(heaps[index]);
        *reinterpret_cast<u32 *>(heaps[index] + 4) = 0;
    }
    u32 handleSizes[5];
    handleSizes[0] = 3;
    handleSizes[1] = 7;
    handleSizes[2] = 5;
    handleSizes[3] = 3;
    handleSizes[4] = 3;
    for (u32 index = 0; index < 3; index++)
    {
        TileHandle_Release(heaps[index], *reinterpret_cast<u32 *>(heaps[index] + 4));
        *reinterpret_cast<u32 *>(heaps[index] + 4) = TileHandle_Allocate(heaps[index], handleSizes[index]);
    }
    u32 firstTiles = TileHandle_GetTileIndex(heaps[0], *reinterpret_cast<u32 *>(heaps[0] + 4));

    u8 resources[8];
    ResourceHandles_Initialize(resources);
    u32 resource = ResourceHandle_Allocate(resources);

    // Host greeting text into the scratch string.
    self[8] = 0;
    char * scratch = reinterpret_cast<char *>(self + 8);
    char const * speaker = reinterpret_cast<char const *>(self + (*reinterpret_cast<i32 *>(self + 0xc4) < 0 ? 0xde : 0x9e));
    u32 length = strlen(scratch);
    u32 room = 0x63 - length;
    if (room != 0)
    {
        u32 copy = strlen(speaker);
        if (copy > room)
        {
            copy = room;
        }
        memcpy(scratch + length, speaker, copy);
        scratch[length + copy] = 0;
    }

    // Chicken animators and the crowd.
    ResourceHandle_Retain(resources, resource);
    func_080BC288(object, firstTiles);
    func_080BAC9C(object);

    // Contest dialogue loop. The phase machine walks the introduction,
    // the presentation pages, the verdict and the prize prompt; the
    // sprite animations keep stepping on every frame.
    u32 sceneStep = 0;
    u32 promptResult = 0;
    for (;;)
    {
        HardwareContext_CommitFrame(object);
        HardwareContext_UpdateKeys(object);

        u32 phase = GetMessageWindowPhase(window);
        void * winState = HardwareContext_GetState(object);
        void * winOam = HardwareContext_GetOamBuffer(object);
        void * winRegisters = HardwareContext_GetDisplayRegisters(object);
        void * winFrameTasks = HardwareContext_GetFrameTasks(object);
        void * winVblankTasks = HardwareContext_GetVBlankTasks(object);
        UpdateMessageWindow(window, winState, winOam, winRegisters, winFrameTasks, winVblankTasks, self + 0x100);

        if (sceneStep == 0)
        {
            OpenMessageWindow(window);
            sceneStep = 1;
        }
        else if (sceneStep == 1)
        {
            if (phase == 1)
            {
                SetMessageWindowText(window, gUnk_081079C4);
                sceneStep = 2;
            }
        }
        else if (sceneStep == 2)
        {
            // Presentation pages: one text per contestant.
            if (phase == 1)
            {
                SetMessageWindowText(window, gUnk_081079E0);
            }
            else if (phase == 2)
            {
                SetMessageWindowText(window, gUnk_08107A30);
                sceneStep = 3;
            }
        }
        else if (sceneStep == 3)
        {
            // Verdict pages with per-step instant-text control.
            if (phase == 0)
            {
                ConfigureMessageWindowPromptChoices(window, gUnk_08107A4C, 2, 0);
                sceneStep = 4;
            }
            else if (phase == 1)
            {
                SetMessageWindowText(window, gUnk_08107A58);
            }
            else if (phase == 2)
            {
                SetMessageWindowText(window, gUnk_08107A68);
            }
        }
        else if (sceneStep == 4)
        {
            // Prize prompt: branch on the player's selection.
            u32 selection = GetMessageWindowSelection(window);
            if (selection == 1)
            {
                if (promptResult == 0)
                {
                    SetMessageWindowText(window, gUnk_08107A80);
                }
                else if (promptResult == 1)
                {
                    SetMessageWindowText(window, gUnk_08107A9C);
                }
                else
                {
                    SetMessageWindowText(window, gUnk_08107AB4);
                }
                DisableMessageWindowInstantText(window);
                promptResult = 0;
                sceneStep = 5;
            }
            else if (selection == 2)
            {
                SetMessageWindowText(window, gUnk_08107A9C);
                DisableMessageWindowInstantText(window);
                sceneStep = 5;
            }
        }
        else if (sceneStep == 5)
        {
            if (phase == 6)
            {
                CloseMessageWindow(window);
                break;
            }
            if (phase == 0)
            {
                EnableMessageWindowInstantText(window);
                SetMessageWindowText(window, gUnk_08107AB4);
                DisableMessageWindowInstantText(window);
            }
            else
            {
                EnableMessageWindowInstantText(window);
                CloseMessageWindow(window);
                break;
            }
        }

        // Keep the crowd and both chickens animating during the dialogue.
        func_080BB8EC(object);
        func_080B8EBC(object, 0, sceneStep);
        func_080B8EBC(object, 1, sceneStep);
    }

    // Fade the scene back in for the results and release the temporary
    // resource objects in reverse construction order.
    u32 * fade = *reinterpret_cast<u32 **>(self + 0x43c);
    DisplayFade_StartIn(reinterpret_cast<u8 *>(fade) + 0xc, 0x889, 1, 1);

    ResourceHandle_Release(resources, resource);
    ResourceHandles_Destroy(resources, 2);
    for (i32 index = 4; index >= 0; index--)
    {
        TileHandle_Release(heaps[index], *reinterpret_cast<u32 *>(heaps[index] + 4));
        TileHeapOwner_Destroy(heaps[index], 2);
    }
}

#endif

#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_809E804.s.
//
// func_080B888C runs the chicken festival scene: it builds the festival
// message window and the tile/resource heaps for the chicken sprites,
// updates the per-slot chicken animations, then runs the festival
// dialogue through the message window phase loop with the festival song
// playing. When the dialogue completes the scene fades out and the
// resource objects are released in reverse construction order.
//
// Object layout:
//   +0x718     message window object pointer (0xe3 << 3)
//   +0x9e/+0xde text buffers appended into the +0x8 scratch string
//   +0xc4      sign selects which text buffer is appended first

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
EC void OpenMessageWindow(void *);
EC void CloseMessageWindow(void *);
EC void SetMessageWindowText(void *, void const *);
EC void SetMessageWindowPortrait(void *, u32);
EC void DisableMessageWindowInstantText(void *);
EC void EnableMessageWindowInstantText(void *);
EC void DisplayFade_StartOut(void *, u32, u32, u32);
EC void AudioPlayer_Stop(void);
EC void AudioPlayer_StartOrResumeSong(u32);
EC void func_080B87C4(void *, u32);
EC void func_080B8EBC(void *, u32, u32);
EC void func_080BAC9C(void *);
EC void func_080BC288(void *, u32);

EC u8 gUnk_08107ABC[];
EC u8 gUnk_08107AC4[];

EC void SECTION(".text.f3_080B888C") func_080B888C(void * object)
{
    u8 * self = static_cast<u8 *>(object);

    // Recreate the message window: destroy the previous one if the slot
    // holds one, then build a fresh window through the tile and resource
    // pools.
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

    // Tile heaps for the chicken sprite graphics.
    u8 heaps[5][8];
    for (u32 index = 0; index < 5; index++)
    {
        TileHeapOwner_Initialize(heaps[index]);
        *reinterpret_cast<u32 *>(heaps[index] + 4) = 0;
    }
    TileHandle_Release(heaps[0], *reinterpret_cast<u32 *>(heaps[0] + 4));
    u32 firstHandle = TileHandle_Allocate(heaps[0], 3);
    *reinterpret_cast<u32 *>(heaps[0] + 4) = firstHandle;
    u32 firstTiles = TileHandle_GetTileIndex(heaps[0], firstHandle);
    TileHandle_Release(heaps[1], *reinterpret_cast<u32 *>(heaps[1] + 4));
    u32 secondHandle = TileHandle_Allocate(heaps[1], 7);
    *reinterpret_cast<u32 *>(heaps[1] + 4) = secondHandle;
    u32 secondTiles = TileHandle_GetTileIndex(heaps[1], secondHandle);
    TileHandle_Release(heaps[2], *reinterpret_cast<u32 *>(heaps[2] + 4));
    *reinterpret_cast<u32 *>(heaps[2] + 4) = TileHandle_Allocate(heaps[2], 5);

    u8 resources[8];
    ResourceHandles_Initialize(resources);
    u32 resource = ResourceHandle_Allocate(resources);

    // Festival greeting text into the scratch string.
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

    func_080B87C4(object, 0xb5);
    ResourceHandles_Initialize(resources);
    ResourceHandle_Retain(resources, resource);
    func_080BC288(object, firstTiles);
    func_080B8EBC(object, 0, 0);
    func_080B8EBC(object, 1, 0);
    func_080BAC9C(object);

    AudioPlayer_StartOrResumeSong(0xb4);

    // Festival dialogue loop: drive the message window through its
    // phases until the conversation completes.
    u32 exiting = 0;
    u32 phase = 0;
    for (;;)
    {
        HardwareContext_CommitFrame(object);
        HardwareContext_UpdateKeys(object);

        phase = GetMessageWindowPhase(window);
        void * winState = HardwareContext_GetState(object);
        void * winOam = HardwareContext_GetOamBuffer(object);
        void * winRegisters = HardwareContext_GetDisplayRegisters(object);
        void * winFrameTasks = HardwareContext_GetFrameTasks(object);
        void * winVblankTasks = HardwareContext_GetVBlankTasks(object);
        UpdateMessageWindow(window, winState, winOam, winRegisters, winFrameTasks, winVblankTasks, self + 0x100);

        if (phase == 0)
        {
            OpenMessageWindow(window);
        }
        else if (phase == 1)
        {
            SetMessageWindowText(window, gUnk_08107ABC);
        }
        else if (phase == 3)
        {
            if (exiting == 0)
            {
                SetMessageWindowText(window, gUnk_08107AC4);
                DisableMessageWindowInstantText(window);
                exiting = 1;
            }
            else
            {
                EnableMessageWindowInstantText(window);
                u32 * fade = *reinterpret_cast<u32 **>(self + 0x43c);
                DisplayFade_StartOut(reinterpret_cast<u8 *>(fade) + 0xc, 0x889, 1, 1);
                void * tasks = HardwareContext_GetFrameTasks(object);
                void ** tasksVtable = *reinterpret_cast<void ***>(reinterpret_cast<u8 *>(tasks) + 8);
                (*reinterpret_cast<void (**)(void *, u32 *)>(tasksVtable + 4))(tasks, fade);
                break;
            }
        }
    }

    AudioPlayer_Stop();
    CloseMessageWindow(window);

    // Release the resource objects in reverse construction order.
    ResourceHandle_Release(resources, resource);
    ResourceHandles_Destroy(resources, 2);
    for (i32 index = 4; index >= 0; index--)
    {
        TileHandle_Release(heaps[index], *reinterpret_cast<u32 *>(heaps[index] + 4));
        TileHeapOwner_Destroy(heaps[index], 2);
    }

    (void)secondTiles;
}

#endif

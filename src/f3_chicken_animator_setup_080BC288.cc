#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_809E804.s.
//
// func_080BC288 builds the festival chicken sprite animators: it allocates
// the tile heaps and resource handles for the chicken graphics, creates
// the two sprite animator objects with their animation clips, copies the
// frame configuration tables, queues the tile and palette DMA transfers,
// and writes the OAM entries for both chickens. The resource objects are
// released in reverse construction order on the way out. gcc2's inlined
// vector reallocation bookkeeping around the DMA queue is compressed into
// the plain command sequence here.

EC void *__builtin_new(u32);
EC void __builtin_delete(void *);
EC void TileHeapOwner_Initialize(void *);
EC void TileHeapOwner_Destroy(void *, u32);
EC void TileHandle_Release(void *, u32);
EC u32 TileHandle_Allocate(void *, u32);
EC u32 TileHandle_GetTileIndex(void *, u32);
EC void ResourceHandles_Initialize(void *);
EC void ResourceHandles_Destroy(void *, u32);
EC u32 ResourceHandle_Allocate(void *);
EC void ResourceHandle_Release(void *, u32);
EC u32 ResourceHandle_GetIndex(void *, u32);
EC void *func_0805E824(void *, u32, u32);
EC void SetSpriteAnimatorClip(void *, u32);
EC void *HardwareContext_GetDmaQueue(void *);
EC void *HardwareContext_GetOamBuffer(void *);
EC void DmaCommand_InitializeCopy(void *, void const *, void *, u32);
EC void func_0805E99C(void *, u32, u32, u32);

EC void SECTION(".text.f3_080BC288") func_080BC288(void * object, u32 tileBase)
{
    u8 * self = static_cast<u8 *>(object);

    // Tile heaps for the two chickens.
    u8 heaps[2][8];
    for (u32 index = 0; index < 2; index++)
    {
        TileHeapOwner_Initialize(heaps[index]);
        *reinterpret_cast<u32 *>(heaps[index] + 4) = 0;
    }
    TileHandle_Release(heaps[0], *reinterpret_cast<u32 *>(heaps[0] + 4));
    *reinterpret_cast<u32 *>(heaps[0] + 4) = TileHandle_Allocate(heaps[0], 2);
    TileHandle_Release(heaps[1], *reinterpret_cast<u32 *>(heaps[1] + 4));
    *reinterpret_cast<u32 *>(heaps[1] + 4) = TileHandle_Allocate(heaps[1], 3);

    // Animation frame configuration copied into the object.
    memcpy(self + 0x60, self + 0x20, 0x40);

    // The two chicken sprite animators.
    void * animators[2];
    for (u32 index = 0; index < 2; index++)
    {
        void * animator = __builtin_new(0x14);
        animator = func_0805E824(animator, index == 0 ? 0x100 : 0x80, 0);
        if (animator == 0)
        {
            __builtin_delete(animator);
        }
        animators[index] = animator;
        *reinterpret_cast<u32 *>(self + 0xa0 + index * 4) = reinterpret_cast<u32>(animator);
        SetSpriteAnimatorClip(animator, index);
    }

    // Copy the frame data through the animator vtable hooks.
    void * dmaQueue = HardwareContext_GetDmaQueue(object);
    for (u32 index = 0; index < 2; index++)
    {
        void * animator = animators[index];
        u16 * vtable = *reinterpret_cast<u16 **>(animator);
        u32 hookOffset = vtable[6];
        void (**hook)(void *, void *, u32) = reinterpret_cast<void (**)(void *, void *, u32)>(
            reinterpret_cast<u8 *>(vtable) + hookOffset);
        u8 frameData[0x20];
        (*hook)(animator, frameData, index);
        memcpy(self + 0xc0 + index * 0x20, frameData, 0x20);

        // Tile data into sprite VRAM at the heap's tile index.
        u32 tileIndex = TileHandle_GetTileIndex(heaps[index], *reinterpret_cast<u32 *>(heaps[index] + 4));
        DmaCommand_InitializeCopy(dmaQueue,
                                  *reinterpret_cast<void * const *>(self + 0x100 + index * 0x10),
                                  reinterpret_cast<void *>(0x06000000 + tileIndex * 0x20),
                                  0x100);
    }

    // Palette resource DMA.
    u8 resources[8];
    ResourceHandles_Initialize(resources);
    u32 resource = ResourceHandle_Allocate(resources);
    u32 paletteIndex = ResourceHandle_GetIndex(resources, resource);
    DmaCommand_InitializeCopy(dmaQueue,
                              *reinterpret_cast<void * const *>(self + 0x140),
                              reinterpret_cast<void *>(0x05000200 + paletteIndex * 0x20),
                              0x10);

    // OAM entries for both chickens.
    void * oam = HardwareContext_GetOamBuffer(object);
    for (u32 index = 0; index < 2; index++)
    {
        u32 tileIndex = TileHandle_GetTileIndex(heaps[index], *reinterpret_cast<u32 *>(heaps[index] + 4));
        u32 palette = ResourceHandle_GetIndex(resources, resource);
        func_0805E99C(oam, tileBase + tileIndex, index, palette);
    }

    // Reverse-order teardown of the temporary resource objects.
    TileHandle_Release(heaps[1], *reinterpret_cast<u32 *>(heaps[1] + 4));
    TileHeapOwner_Destroy(heaps[1], 2);
    TileHandle_Release(heaps[0], *reinterpret_cast<u32 *>(heaps[0] + 4));
    TileHeapOwner_Destroy(heaps[0], 2);
    ResourceHandle_Release(resources, resource);
    ResourceHandles_Destroy(resources, 2);
}

#endif

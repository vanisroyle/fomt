#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_809E804.s.
//
// func_080B5824 runs the festival match scene: it picks the opponent's
// name, sets up the festival dialogue renderer, allocates the six tile
// heaps for the ring, the chickens and the crowd, creates the six sprite
// animators with their initial clips, then fades the scene in and runs
// the match frames — both chicken animators stepping while the crowd and
// ring sprites refresh — until the match state settles, when the scene
// fades back out. gcc2's vector reallocation noise around the DMA queue
// is compressed, and the six spelled-out animator blocks are folded into
// the sprite loop.
//
// Object layout:
//   +0x30..  six tile heap owners, stride 8
//   +0x600.. animator slots, stride 0x40
//   +0x5a0   match state byte (0xb4 << 3 area)

EC void HardwareContext_CommitFrame(void *);
EC void HardwareContext_UpdateKeys(void *);
EC void *HardwareContext_GetOamBuffer(void *);
EC void *HardwareContext_GetDmaQueue(void *);
EC void DmaCommand_InitializeCopy(void *, void const *, void *, u32);
EC void Dma3_Fill(void *, u32, u32);
EC void func_0805E99C(void *, u32, u32, u32);
EC u32 func_0805E8F0(void *);
EC void *func_0805E824(void *, u32, u32);
EC void SetSpriteAnimatorClip(void *, u32);
EC void *__builtin_new(u32);
EC void __builtin_delete(void *);
EC void TileHeapOwner_Initialize(void *);
EC void TileHeapOwner_Destroy(void *, u32);
EC void TileHandle_Release(void *, u32);
EC u32 TileHandle_Allocate(void *, u32);
EC u32 TileHandle_GetTileIndex(void *, u32);
EC void DisplayFade_StartIn(void *, u32, u32, u32);
EC void DisplayFade_StartOut(void *, u32, u32, u32);
EC void ChooseFestivalOpponentName(void *);
EC void func_080B7164(void *, u32);

EC void SECTION(".text.f3_080B5824") func_080B5824(void * object)
{
    u8 * self = static_cast<u8 *>(object);

    // Opponent name and the dialogue renderer rows.
    ChooseFestivalOpponentName(object);
    func_080B7164(object, 0);

    // Tile heaps for the ring, chickens and crowd graphics.
    u8 heaps[6][8];
    for (u32 index = 0; index < 6; index++)
    {
        TileHeapOwner_Initialize(heaps[index]);
        *reinterpret_cast<u32 *>(heaps[index] + 4) = 0;
    }
    for (u32 index = 0; index < 6; index++)
    {
        TileHandle_Release(heaps[index], *reinterpret_cast<u32 *>(heaps[index] + 4));
        u32 size = index == 0 ? 6 : 3;
        *reinterpret_cast<u32 *>(heaps[index] + 4) = TileHandle_Allocate(heaps[index], size);
    }

    // Initial tile DMA for each heap.
    void * dmaQueue = HardwareContext_GetDmaQueue(object);
    for (u32 index = 0; index < 6; index++)
    {
        u32 tileIndex = TileHandle_GetTileIndex(heaps[index], *reinterpret_cast<u32 *>(heaps[index] + 4));
        void const * tiles = *reinterpret_cast<void * const *>(self + 0x100 + index * 0x10);
        if (tiles != 0)
        {
            DmaCommand_InitializeCopy(dmaQueue, tiles,
                                      reinterpret_cast<void *>(0x06010000 + (tileIndex << 5)),
                                      0x100);
        }
    }

    // The six sprite animators with their initial clips.
    for (u32 sprite = 0; sprite < 6; sprite++)
    {
        u32 slot = sprite * 0x40;
        void * animator = __builtin_new(0x14);
        animator = func_0805E824(animator, 0x80, 0);
        if (animator == 0)
        {
            __builtin_delete(animator);
        }
        *reinterpret_cast<u32 *>(self + 0x600 + slot) = reinterpret_cast<u32>(animator);
        SetSpriteAnimatorClip(animator, sprite);
    }

    // Cleared attribute template for the sprite entries.
    Dma3_Fill(self + (0x88 << 3), 0, 8);

    // Fade in, run the match frames, fade out.
    u32 * fade = *reinterpret_cast<u32 **>(self + 0x43c);
    DisplayFade_StartIn(reinterpret_cast<u8 *>(fade) + 0xc, 0x889, 1, 1);

    for (;;)
    {
        HardwareContext_CommitFrame(object);
        HardwareContext_UpdateKeys(object);

        // Step both chicken animators.
        for (u32 chicken = 0; chicken < 2; chicken++)
        {
            void * animator = reinterpret_cast<void *>(*reinterpret_cast<u32 *>(self + 0x600 + chicken * 0x40));
            if (animator != 0)
            {
                func_0805E8F0(animator);
            }
        }

        // Refresh the sprite entries.
        void * oam = HardwareContext_GetOamBuffer(object);
        for (u32 sprite = 0; sprite < 7; sprite++)
        {
            u16 * entry = reinterpret_cast<u16 *>(self + 0x440 + sprite * 8);
            if (entry[0] != 0)
            {
                func_0805E99C(oam, entry[2], sprite, entry[1]);
            }
        }

        u32 state = *reinterpret_cast<u32 *>(self + (0xb4 << 3));
        if (state != 0)
        {
            break;
        }
    }

    DisplayFade_StartOut(reinterpret_cast<u8 *>(fade) + 0xc, 0x889, 1, 1);

    // Reverse-order teardown of the tile heaps.
    for (i32 index = 5; index >= 0; index--)
    {
        TileHandle_Release(heaps[index], *reinterpret_cast<u32 *>(heaps[index] + 4));
        TileHeapOwner_Destroy(heaps[index], 2);
    }
}

#endif

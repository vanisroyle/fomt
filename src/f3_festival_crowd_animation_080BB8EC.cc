#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_809E804.s.
//
// func_080BB8EC advances the three festival crowd sprite animations. Each
// crowd member's animator is stepped; on a frame change the new frame
// data is pulled through the animator vtable hook, the tiles are DMAed
// into the member's sprite VRAM slot, the palette is refreshed through
// the resource handle, and the member's OAM entry is rewritten. When a
// member's state byte changes, the matching clip is selected through
// GetFestivalCrowdAnimation.
//
// The original spells the same block out three times, once per crowd
// member; the transcription folds the repetition into the member loop.
// gcc2's vector reallocation noise around the DMA queue is compressed
// into the plain command sequence.
//
// Per-member slots use stride 0x40 in the object's crowd array region.

EC void *HardwareContext_GetDmaQueue(void *);
EC void *HardwareContext_GetOamBuffer(void *);
EC void DmaCommand_InitializeCopy(void *, void const *, void *, u32);
EC void func_0805E99C(void *, u32, u32, u32);
EC u32 func_0805E8F0(void *);
EC u32 GetFestivalCrowdAnimation(u32);
EC void SetSpriteAnimatorClip(void *, u32);
EC u32 ResourceHandle_GetIndex(void *, u32);
EC u32 TileHandle_GetTileIndex(void *, u32);

EC void SECTION(".text.f3_080BB8EC") func_080BB8EC(void * object)
{
    u8 * self = static_cast<u8 *>(object);

    for (u32 member = 0; member < 3; member++)
    {
        u32 slot = member * 0x40;
        void ** animatorSlot = reinterpret_cast<void **>(self + 0x180 + slot);
        void * animator = *animatorSlot;
        if (animator == 0)
        {
            continue;
        }

        // State change first: pick the clip for the member's new state.
        u32 * stateSlot = reinterpret_cast<u32 *>(self + 0x1c0 + slot);
        if (*stateSlot != 0)
        {
            u32 clip = GetFestivalCrowdAnimation(*stateSlot);
            SetSpriteAnimatorClip(animator, clip);
        }

        // Advance the animator; on a frame step refresh tiles and palette.
        u32 advanced = func_0805E8F0(animator);
        if ((advanced << 0x1e) < 0)
        {
            u16 * vtable = *reinterpret_cast<u16 **>(animator);
            u32 hookOffset = vtable[6];
            void (**hook)(void *, void *) = reinterpret_cast<void (**)(void *, void *)>(
                reinterpret_cast<u8 *>(vtable) + hookOffset);
            u8 frameData[0x20];
            (*hook)(animator, frameData);
            memcpy(self + 0x240 + slot, frameData, 0x20);

            // Tiles into the member's sprite VRAM slot.
            void * dmaQueue = HardwareContext_GetDmaQueue(object);
            void const * tiles = *reinterpret_cast<void * const *>(frameData);
            u32 tileIndex = TileHandle_GetTileIndex(self + 0x2c0 + slot,
                                                    *reinterpret_cast<u32 *>(self + 0x2c0 + slot + 4));
            if (tiles != 0)
            {
                u16 flags = 0;
                if (*reinterpret_cast<u32 *>(self + 0x300 + slot) != 0)
                {
                    flags = *reinterpret_cast<u16 *>(self + 0x300 + slot + 0xc);
                }
                (void)flags;
                DmaCommand_InitializeCopy(dmaQueue, tiles,
                                          reinterpret_cast<void *>(0x06010000 + (tileIndex << 5)),
                                          0x100);
            }

            // Palette refresh through the member's resource handle.
            u32 palette = ResourceHandle_GetIndex(self + 0x340 + slot, member);
            void const * paletteData = *reinterpret_cast<void * const *>(self + 0x380 + slot);
            if (paletteData != 0)
            {
                DmaCommand_InitializeCopy(dmaQueue, paletteData,
                                          reinterpret_cast<void *>(0x05000200 + palette * 0x20),
                                          0x10);
            }
        }

        // Refresh the member's OAM entry.
        u16 * entry = reinterpret_cast<u16 *>(self + 0x120 + slot);
        if (entry[0] != 0)
        {
            void * oam = HardwareContext_GetOamBuffer(object);
            func_0805E99C(oam, entry[2], member, entry[1]);
        }
    }
}

#endif

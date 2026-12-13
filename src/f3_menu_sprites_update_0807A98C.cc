#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: compressed structure; matching build uses the original
// assembly in asm/code_0803EE94.s.
//
// func_0807A98C updates a menu scene's sprite triple. It builds the
// sprites' OAM attribute halfwords from the scene's flag bits — the
// priority field at bit 12 and the mosaic/palette bits at bit 15 are
// folded in with the per-sprite base attributes — then advances the
// three animators, refreshing the frame tiles through the DMA queue and
// rewriting the OAM entries on each frame step. gcc2's vector
// reallocation noise around the DMA queue is compressed, and the three
// spelled-out animator blocks are folded into the sprite loop.

EC void *HardwareContext_GetDmaQueue(void *);
EC void *HardwareContext_GetOamBuffer(void *);
EC void DmaCommand_InitializeCopy(void *, void const *, void *, u32);
EC void func_0805E99C(void *, u32, u32, u32);
EC u32 func_0805E8F0(void *);
EC u32 TileHandle_GetTileIndex(void *, u32);
EC u32 ResourceHandle_GetIndex(void *, u32);

EC void SECTION(".text.f3_0807A98C") func_0807A98C(void * object, u32 index)
{
    u8 * self = static_cast<u8 *>(object);

    // OAM entry template: zeroed attributes and mode bytes.
    u8 template_[0x1c];
    for (u32 halfword = 0; halfword < 5; halfword++)
    {
        *reinterpret_cast<u16 *>(template_ + halfword * 2) = 0;
    }
    template_[0x10] = 0;
    template_[0x11] = 0;
    template_[0x18] = 0;

    // Fold the scene's attribute flag bits into the template: priority
    // at bit 12, the mosaic bit at bit 15.
    u32 flags = *reinterpret_cast<u32 *>(self + 8);
    u16 attributes = 0;
    attributes |= static_cast<u16>((flags & 1) << 12);
    attributes |= static_cast<u16>((flags & 2) << 15);
    *reinterpret_cast<u16 *>(template_ + 4) = attributes;

    // The three sprite animators.
    for (u32 sprite = 0; sprite < 3; sprite++)
    {
        u32 slot = sprite * 0x40;
        void ** animatorSlot = reinterpret_cast<void **>(self + 0x100 + slot);
        void * animator = *animatorSlot;
        if (animator == 0)
        {
            continue;
        }

        u32 advanced = func_0805E8F0(animator);
        if ((advanced << 0x1e) < 0)
        {
            // Frame step: refresh tiles and palette.
            u16 * vtable = *reinterpret_cast<u16 **>(animator);
            u32 hookOffset = vtable[6];
            void (**hook)(void *, void *) = reinterpret_cast<void (**)(void *, void *)>(
                reinterpret_cast<u8 *>(vtable) + hookOffset);
            u8 frameData[0x20];
            (*hook)(animator, frameData);
            memcpy(self + 0x180 + slot, frameData, 0x20);

            void * dmaQueue = HardwareContext_GetDmaQueue(object);
            void const * tiles = *reinterpret_cast<void * const *>(frameData);
            u32 tileIndex = TileHandle_GetTileIndex(self + 0x200 + slot,
                                                    *reinterpret_cast<u32 *>(self + 0x200 + slot + 4));
            if (tiles != 0)
            {
                DmaCommand_InitializeCopy(dmaQueue, tiles,
                                          reinterpret_cast<void *>(0x06010000 + (tileIndex << 5)),
                                          0x100);
            }

            u32 palette = ResourceHandle_GetIndex(self + 0x280 + slot, sprite);
            void const * paletteData = *reinterpret_cast<void * const *>(self + 0x2c0 + slot);
            if (paletteData != 0)
            {
                DmaCommand_InitializeCopy(dmaQueue, paletteData,
                                          reinterpret_cast<void *>(0x05000200 + palette * 0x20),
                                          0x10);
            }
        }

        // Rewrite the sprite's OAM entry with the folded attributes.
        u16 * entry = reinterpret_cast<u16 *>(self + 0x80 + slot);
        if (entry[0] != 0)
        {
            void * oam = HardwareContext_GetOamBuffer(object);
            func_0805E99C(oam, entry[2] | attributes, sprite, entry[1]);
        }
    }
}

#endif

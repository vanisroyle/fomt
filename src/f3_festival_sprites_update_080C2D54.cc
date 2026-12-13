#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_809E804.s.
//
// func_080C2D54 is the per-frame sprite update for the festival scene's
// sprite set. While the scene's visibility flag is set it rewrites the
// OAM attributes of the static sprite entries, then advances the three
// animated sprite slots: on each animator's frame step the frame data is
// refreshed through the vtable hook and the tiles DMAed into sprite VRAM,
// with the sprite's OAM entry rewritten from the new frame. gcc2's vector
// reallocation noise around the DMA queue is compressed, and the three
// spelled-out animator blocks are folded into the slot loop.
//
// Object layout (all offsets in bytes):
//   +0x7a0..  static sprite entries written while visible (0xf4<<3 etc.)
//   +0x758    animator state slots, stride 0x40 per animated sprite
//   +0x878    tile heap owners for the animated sprites

EC void *HardwareContext_GetDmaQueue(void *);
EC void *HardwareContext_GetOamBuffer(void *);
EC void DmaCommand_InitializeCopy(void *, void const *, void *, u32);
EC void func_0805E99C(void *, u32, u32, u32);
EC u32 func_0805E8F0(void *);
EC u32 TileHandle_GetTileIndex(void *, u32);

EC void SECTION(".text.f3_080C2D54") func_080C2D54(void * object, u32 index)
{
    u8 * self = static_cast<u8 *>(object);

    // Static sprite entries: rewritten only while the scene is visible.
    if (self[index] != 0)
    {
        u32 const stride = 8;
        u32 base = 0xf4 << 3;
        for (u32 entry = 0; entry < 3; entry++)
        {
            void * oam = HardwareContext_GetOamBuffer(object);
            u16 * source = reinterpret_cast<u16 *>(self + base + entry * 5 * stride);
            u16 attributes = 0;
            if (*reinterpret_cast<u32 *>(source) != 0)
            {
                attributes = source[2];
            }
            func_0805E99C(oam, attributes, entry, static_cast<u16>(base >> 3));
        }
    }

    // The three animated sprite slots.
    for (u32 sprite = 0; sprite < 3; sprite++)
    {
        u32 slot = sprite * 0x40;
        void ** animatorSlot = reinterpret_cast<void **>(self + 0x758 + slot);
        void * animator = *animatorSlot;
        if (animator == 0)
        {
            continue;
        }

        u32 advanced = func_0805E8F0(animator);
        if ((advanced << 0x1e) < 0)
        {
            // Frame step: refresh the frame data and DMA the tiles.
            u16 * vtable = *reinterpret_cast<u16 **>(animator);
            u32 hookOffset = vtable[6];
            void (**hook)(void *, void *) = reinterpret_cast<void (**)(void *, void *)>(
                reinterpret_cast<u8 *>(vtable) + hookOffset);
            u8 frameData[0x20];
            (*hook)(animator, frameData);
            memcpy(self + 0x878 + slot, frameData, 0x20);

            void * dmaQueue = HardwareContext_GetDmaQueue(object);
            void const * tiles = *reinterpret_cast<void * const *>(frameData);
            u32 tileIndex = TileHandle_GetTileIndex(self + 0x8b8 + slot,
                                                    *reinterpret_cast<u32 *>(self + 0x8b8 + slot + 4));
            if (tiles != 0)
            {
                DmaCommand_InitializeCopy(dmaQueue, tiles,
                                          reinterpret_cast<void *>(0x06010000 + (tileIndex << 5)),
                                          0x100);
            }
        }

        // OAM entry from the sprite's current attributes.
        u16 * entry = reinterpret_cast<u16 *>(self + 0x718 + slot);
        if (entry[0] != 0)
        {
            void * oam = HardwareContext_GetOamBuffer(object);
            func_0805E99C(oam, entry[2], sprite, entry[1]);
        }
    }
}

#endif

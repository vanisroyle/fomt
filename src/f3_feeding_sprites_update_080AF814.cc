#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_809E804.s.
//
// func_080AF814 is the per-frame sprite update for the chicken feeding
// scene. It pushes the affine parameter slots into OAM, rewrites the
// static sprite entries, then advances the four feeding animators — the
// harvest sprite carrying feed, the feeding effect, the chicken and the
// trough — each with its own clip selector. On a frame step the frame
// data is refreshed through the animator vtable hook and the tiles are
// DMAed into the sprite's VRAM slot. gcc2's vector reallocation noise
// around the DMA queue is compressed, and the four spelled-out animator
// blocks are folded into the type loop.
//
// Object layout:
//   +0x448..  affine parameter entries, stride 8 (0x89 << 3)
//   +0x440    static sprite attribute entry (0x88 << 3)
//   +0x600..  per-type animator slots, stride 0x40

EC void *HardwareContext_GetDmaQueue(void *);
EC void *HardwareContext_GetOamBuffer(void *);
EC void DmaCommand_InitializeCopy(void *, void const *, void *, u32);
EC void func_0805E99C(void *, u32, u32, u32);
EC u32 func_0805E8F0(void *);
EC void SetSpriteAnimatorClip(void *, u32);
EC u32 GetFeedingSpriteAnimation(u32);
EC u32 GetFeedingEffectAnimation(u32);
EC u32 GetFeedingChickenAnimation(u32);
EC u32 GetFeedingTroughAnimation(u32);
EC u32 TileHandle_GetTileIndex(void *, u32);
EC u32 ResourceHandle_GetIndex(void *, u32);

EC void SECTION(".text.f3_080AF814") func_080AF814(void * object, u32 index)
{
    u8 * self = static_cast<u8 *>(object);

    // Affine parameter slots while the visibility flag is set.
    if (self[index] != 0)
    {
        u8 * affine = self + (0x89 << 3);
        for (i32 slot = 2; slot >= 0; slot--, affine += 8)
        {
            u8 * oam = static_cast<u8 *>(HardwareContext_GetOamBuffer(object));
            u32 count = oam[0];
            if (count <= 0x7f)
            {
                u16 * entry = reinterpret_cast<u16 *>(oam + count * 8 + 4);
                entry[2] = *reinterpret_cast<u16 *>(affine + 4);
                oam[0] = static_cast<u8>(count + 1);
            }
        }
    }

    // Static sprite entries.
    for (u32 entry = 0; entry < 4; entry++)
    {
        void * oam = HardwareContext_GetOamBuffer(object);
        u16 * source = reinterpret_cast<u16 *>(self + (0x88 << 3) + entry * 8);
        func_0805E99C(oam, source[2], entry, source[1]);
    }

    // The four feeding animators: sprite, effect, chicken, trough.
    for (u32 type = 0; type < 4; type++)
    {
        u32 slot = type * 0x40;
        void ** animatorSlot = reinterpret_cast<void **>(self + 0x600 + slot);
        void * animator = *animatorSlot;
        if (animator == 0)
        {
            continue;
        }

        // State change: pick the clip for the animator's new state
        // through the type's own selector.
        u32 * stateSlot = reinterpret_cast<u32 *>(self + 0x680 + slot);
        if (*stateSlot != 0)
        {
            u32 state = *stateSlot;
            u32 clip;
            if (type == 0)
            {
                clip = GetFeedingSpriteAnimation(state);
            }
            else if (type == 1)
            {
                clip = GetFeedingEffectAnimation(state);
            }
            else if (type == 2)
            {
                clip = GetFeedingChickenAnimation(state);
            }
            else
            {
                clip = GetFeedingTroughAnimation(state);
            }
            SetSpriteAnimatorClip(animator, clip);
            *stateSlot = 0;
        }

        // Advance; on a frame step refresh tiles and rewrite the entry.
        u32 advanced = func_0805E8F0(animator);
        if ((advanced << 0x1e) < 0)
        {
            u16 * vtable = *reinterpret_cast<u16 **>(animator);
            u32 hookOffset = vtable[6];
            void (**hook)(void *, void *) = reinterpret_cast<void (**)(void *, void *)>(
                reinterpret_cast<u8 *>(vtable) + hookOffset);
            u8 frameData[0x20];
            (*hook)(animator, frameData);
            memcpy(self + 0x700 + slot, frameData, 0x20);

            void * dmaQueue = HardwareContext_GetDmaQueue(object);
            void const * tiles = *reinterpret_cast<void * const *>(frameData);
            u32 tileIndex = TileHandle_GetTileIndex(self + 0x780 + slot,
                                                    *reinterpret_cast<u32 *>(self + 0x780 + slot + 4));
            if (tiles != 0)
            {
                DmaCommand_InitializeCopy(dmaQueue, tiles,
                                          reinterpret_cast<void *>(0x06010000 + (tileIndex << 5)),
                                          0x100);
            }
        }

        u16 * entry = reinterpret_cast<u16 *>(self + 0x5c0 + slot);
        if (entry[0] != 0)
        {
            void * oam = HardwareContext_GetOamBuffer(object);
            func_0805E99C(oam, entry[2], type, entry[1]);
        }
    }
}

#endif

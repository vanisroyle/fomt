#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_809E804.s.
//
// func_080BDF40 is the per-frame update for the harvest sprites' sprite
// animations during the harvesting scene. It pushes the affine parameter
// slots into OAM, advances both sprite animators, and whenever an
// animator reports a frame step it copies the new frame data into the
// object and queues the tile DMA into sprite VRAM. State changes pick the
// matching animation clip through GetSpriteHarvestingAnimation. The
// trailing OAM writes refresh each sprite's on-screen attributes.
//
// gcc2's inlined vector reallocation noise around every DMA queue push is
// compressed into the plain command sequence here, and the per-sprite
// blocks (which repeat identically for each sprite slot in the original)
// are folded into loops.
//
// Object layout:
//   +0x440      first OAM attribute entry source (0x88 << 3)
//   +0x448..    three affine parameter entries, stride 8 (0x89 << 3)
//   +0x528      first sprite animator pointer (0xa5 << 3)
//   +0x530      first sprite frame data copy, 0x20 bytes (0xa6 << 3)
//   +0x538      first sprite tile handle (0xa7 << 3)
//   +0x5d8      first sprite tile heap owner (0xbb << 3)

EC void *HardwareContext_GetDmaQueue(void *);
EC void *HardwareContext_GetOamBuffer(void *);
EC void DmaCommand_InitializeCopy(void *, void const *, void *, u32);
EC void func_0805E99C(void *, u32, u32, u32);
EC u32 func_0805E8F0(void *);
EC u32 GetSpriteHarvestingAnimation(u32);
EC void SetSpriteAnimatorClip(void *, u32);
EC u32 TileHandle_GetTileIndex(void *, u32);

EC void SECTION(".text.f3_080BDF40") func_080BDF40(void * object, u32 index)
{
    u8 * self = static_cast<u8 *>(object);

    // Affine parameter slots: while the flag byte is set, copy the three
    // rotation/scale entries plus the sprite attribute entry into the
    // OAM buffer's free slots.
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

    // The sprite attribute entry.
    {
        u8 * oam = static_cast<u8 *>(HardwareContext_GetOamBuffer(object));
        u32 count = oam[0];
        if (count <= 0x7f)
        {
            u16 * source = reinterpret_cast<u16 *>(self + (0x88 << 3) + index);
            u16 * entry = reinterpret_cast<u16 *>(oam + count * 8 + 4);
            entry[0] = *source;
            oam[0] = static_cast<u8>(count + 1);
        }
    }

    // Advance both sprite animators; on a frame step copy the frame data
    // and DMA the new tiles into sprite VRAM.
    for (u32 sprite = 0; sprite < 2; sprite++)
    {
        void ** animatorSlot = reinterpret_cast<void **>(self + (0xa5 << 3) + sprite * 0x40);
        void * animator = *animatorSlot;
        if (animator == 0)
        {
            continue;
        }

        u32 advanced = func_0805E8F0(animator);
        if ((advanced << 0x1e) < 0)
        {
            // Frame step: pull the new frame data through the vtable hook.
            u16 * vtable = *reinterpret_cast<u16 **>(animator);
            u32 hookOffset = vtable[6];
            void (**hook)(void *, void *) = reinterpret_cast<void (**)(void *, void *)>(
                reinterpret_cast<u8 *>(vtable) + hookOffset);
            u8 frameData[0x20];
            (*hook)(animator, frameData);
            memcpy(self + (0xa6 << 3) + sprite * 0x40, frameData, 0x20);

            // DMA the frame tiles into the sprite's VRAM slot.
            void * dmaQueue = HardwareContext_GetDmaQueue(object);
            void ** handleSlot = reinterpret_cast<void **>(self + (0xa7 << 3) + sprite * 0x40);
            void const * tiles = *reinterpret_cast<void * const *>(frameData);
            void * heapOwner = self + (0xbb << 3) + sprite * 0x40;
            u32 tileIndex = TileHandle_GetTileIndex(heapOwner, *reinterpret_cast<u32 *>(reinterpret_cast<u8 *>(heapOwner) + 4));
            u16 flags = 0;
            if (*handleSlot != 0)
            {
                flags = *reinterpret_cast<u16 *>(reinterpret_cast<u8 *>(handleSlot) + 4);
            }
            (void)flags;
            if (tiles != 0)
            {
                DmaCommand_InitializeCopy(dmaQueue, tiles,
                                          reinterpret_cast<void *>(0x06010000 + (tileIndex << 5)),
                                          0x100);
            }
        }

        // State change: pick the animation clip for the new state.
        u32 * stateSlot = reinterpret_cast<u32 *>(self + (0x9c << 3) + sprite * 0x40 + index);
        u32 state = *stateSlot;
        if (state != 0)
        {
            u32 clip = GetSpriteHarvestingAnimation(state);
            SetSpriteAnimatorClip(animator, clip);
            *stateSlot = 0;
        }
    }

    // Refresh the on-screen OAM attributes for each sprite.
    for (u32 sprite = 0; sprite < 3; sprite++)
    {
        u16 * entry = reinterpret_cast<u16 *>(self + (0x88 << 3) + sprite * 8);
        if (entry[0] != 0)
        {
            void * oam = HardwareContext_GetOamBuffer(object);
            func_0805E99C(oam, entry[2], sprite, entry[1]);
        }
    }
}

#endif

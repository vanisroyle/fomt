#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_809E804.s.
//
// func_080BAC9C builds the festival crowd sprite objects. For each of the
// three crowd members it creates the sprite animator and the OAM entry
// object, picks the member's initial animation clip, allocates the tile
// heap and palette resource, queues the tile and palette DMA transfers,
// and writes the member's initial OAM attributes. The original spells
// the per-member blocks out in full; the transcription folds them into
// the member loop, and gcc2's vector reallocation noise around the DMA
// queue is compressed into the plain command sequence.
//
// Object layout:
//   +0x7c8..  member OAM entry object pointers, stride 4 (0xf9 << 3)
//   +0x180..  member animator pointers, stride 0x40 per member
//   +0x2c0..  member tile heap owners
//   +0x340..  member resource handles

EC void *__builtin_new(u32);
EC void __builtin_delete(void *);
EC void *func_0805E824(void *, u32, u32);
EC void SetSpriteAnimatorClip(void *, u32);
EC u32 GetFestivalCrowdAnimation(u32);
EC void *HardwareContext_GetDmaQueue(void *);
EC void *HardwareContext_GetOamBuffer(void *);
EC void DmaCommand_InitializeCopy(void *, void const *, void *, u32);
EC void func_0805E99C(void *, u32, u32, u32);
EC u32 TileHandle_GetTileIndex(void *, u32);
EC u32 ResourceHandle_GetIndex(void *, u32);

EC void SECTION(".text.f3_080BAC9C") func_080BAC9C(void * object)
{
    u8 * self = static_cast<u8 *>(object);

    // Shared animation configuration block.
    memcpy(self + 0x20, self + 0x60, 0x40);

    for (u32 member = 0; member < 3; member++)
    {
        u32 slot = member * 0x40;

        // Sprite animator for the crowd member.
        void * animator = __builtin_new(0x14);
        animator = func_0805E824(animator, 0x100, 0);
        if (animator == 0)
        {
            __builtin_delete(animator);
        }
        *reinterpret_cast<u32 *>(self + 0x180 + slot) = reinterpret_cast<u32>(animator);

        // OAM entry object: zeroed attribute halfwords and mode bytes.
        u8 * oamEntry = static_cast<u8 *>(__builtin_new(0x1c));
        for (u32 halfword = 0; halfword < 5; halfword++)
        {
            *reinterpret_cast<u16 *>(oamEntry + halfword * 2) = 0;
        }
        oamEntry[0x10] = 0;
        oamEntry[0x11] = 0;
        oamEntry[0x18] = 0;
        if (oamEntry == 0)
        {
            __builtin_delete(oamEntry);
        }
        *reinterpret_cast<u32 *>(self + (0xf9 << 3) + member * 4) = reinterpret_cast<u32>(oamEntry);

        // Initial clip from the member's resting state.
        u32 clip = GetFestivalCrowdAnimation(0);
        SetSpriteAnimatorClip(animator, clip & 0xffff);

        // Initial tile DMA into the member's sprite VRAM slot.
        void * dmaQueue = HardwareContext_GetDmaQueue(object);
        u32 tileIndex = TileHandle_GetTileIndex(self + 0x2c0 + slot,
                                                *reinterpret_cast<u32 *>(self + 0x2c0 + slot + 4));
        void const * tiles = *reinterpret_cast<void * const *>(self + 0x3c0 + slot);
        if (tiles != 0)
        {
            DmaCommand_InitializeCopy(dmaQueue, tiles,
                                      reinterpret_cast<void *>(0x06010000 + (tileIndex << 5)),
                                      0x100);
        }

        // Palette DMA through the member's resource handle.
        u32 palette = ResourceHandle_GetIndex(self + 0x340 + slot, member);
        void const * paletteData = *reinterpret_cast<void * const *>(self + 0x400 + slot);
        if (paletteData != 0)
        {
            DmaCommand_InitializeCopy(dmaQueue, paletteData,
                                      reinterpret_cast<void *>(0x05000200 + palette * 0x20),
                                      0x10);
        }

        // Initial OAM attributes for the member.
        u16 * entry = reinterpret_cast<u16 *>(self + 0x120 + slot);
        void * oam = HardwareContext_GetOamBuffer(object);
        func_0805E99C(oam, entry[2], member, tileIndex);
    }
}

#endif

#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_809E804.s.
//
// func_080BD064 renders the harvesting minigame results display: it fills
// the message tile rows with the score labels (the integer fields are
// formatted through FormatMessageInteger), allocates the harvest sprite
// resources, creates the four sprite animators with their OAM entry
// objects, and queues the sprite tile DMA into VRAM. The original spells
// the four sprite blocks out in full; the transcription folds them into
// the sprite loop, and gcc2's vector reallocation noise around the DMA
// queue is compressed into the plain command sequence.
//
// Object layout:
//   +0x440   OAM attribute template halfwords (0x88 << 3)
//   +0x460   first sprite animator slot (0x8c << 3)
//   +0x5b0   tile heap owner for the sprite tiles (0xb6 << 3)

EC void *__builtin_new(u32);
EC void __builtin_delete(void *);
EC void *func_0805E824(void *, u32, u32);
EC void SetSpriteAnimatorClip(void *, u32);
EC void *HardwareContext_GetDmaQueue(void *);
EC void DmaCommand_InitializeCopy(void *, void const *, void *, u32);
EC void Dma3_Copy(void const *, void *, u32);
EC void Dma3_Fill(void *, u32, u32);
EC u32 TileHandle_GetTileIndex(void *, u32);
EC void FillMessageTiles(void *, u32);
EC void DrawMessageTileStringWithColors(void *, void const *, u32, u32, u32);
EC void InitializeMessageSpriteAttributes(void *, u32, u32);
EC void FormatMessageInteger(void *, u32, u32);
EC void AllocateSpriteHarvestingResources(void *);
EC u8 gUnk_08107E58[];

EC void SECTION(".text.f3_080BD064") func_080BD064(void * object, u32 index)
{
    u8 * self = static_cast<u8 *>(object);

    // Message tile rows: attribute template, then the score labels with
    // their formatted integer fields.
    u16 * template_ = reinterpret_cast<u16 *>(self + (0x88 << 3));
    Dma3_Fill(template_, 0, 8);
    u8 * source = *reinterpret_cast<u8 **>(self + 4);
    template_[0] = *reinterpret_cast<u16 *>(source);
    template_[1] = *reinterpret_cast<u16 *>(source + 2);
    template_[2] = 0x1f;
    template_[3] = 0;

    AllocateSpriteHarvestingResources(object);

    FormatMessageInteger(self + 0x100, index, 2);
    FillMessageTiles(self + 0x140, 0);
    template_[0] = 0;
    template_[1] = 0;
    DrawMessageTileStringWithColors(self + 0x180, gUnk_08107E58, 0, 0, 0);

    // Sprite tiles into VRAM.
    void * dmaQueue = HardwareContext_GetDmaQueue(object);
    u32 tileIndex = TileHandle_GetTileIndex(self + (0xb6 << 3),
                                            *reinterpret_cast<u32 *>(self + (0xb6 << 3) + 4));
    void const * tiles = *reinterpret_cast<void * const *>(self + 0x1c0);
    if (tiles != 0)
    {
        DmaCommand_InitializeCopy(dmaQueue, tiles,
                                  reinterpret_cast<void *>(0x06010000 + (tileIndex << 5)),
                                  0x100);
    }

    // The four result sprites: animator plus zeroed OAM entry object.
    InitializeMessageSpriteAttributes(self + (0x88 << 3), tileIndex, 0xd0);
    for (u32 sprite = 0; sprite < 4; sprite++)
    {
        u32 slot = sprite * 0x40;

        void * animator = __builtin_new(0x14);
        animator = func_0805E824(animator, 0x80, 0);
        if (animator == 0)
        {
            __builtin_delete(animator);
        }
        *reinterpret_cast<u32 *>(self + (0x8c << 3) + slot) = reinterpret_cast<u32>(animator);
        SetSpriteAnimatorClip(animator, sprite);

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
        *reinterpret_cast<u32 *>(self + 0x200 + sprite * 4) = reinterpret_cast<u32>(oamEntry);
    }
}

#endif

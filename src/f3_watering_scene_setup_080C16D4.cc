#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_809E804.s.
//
// func_080C16D4 builds the watering minigame scene display: it allocates
// the harvest sprite watering resources, fills the message tile rows with
// the water gauge labels, then creates the seven watering sprite
// animators — harvest sprite, watering can, water stream, crop rows and
// effect sprites — each with its zeroed OAM entry object, and queues the
// initial tile DMA into sprite VRAM. The original spells the seven
// sprite blocks out in full; the transcription folds them into the
// sprite loop, and gcc2's vector reallocation noise around the DMA queue
// is compressed into the plain command sequence.
//
// Object layout:
//   +0x548   OAM attribute template halfwords (0xa9 << 3)
//   +0x600.. per-sprite animator slots, stride 0x40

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
EC void AllocateSpriteWateringResources(void *);
EC u8 gUnk_08107E58[];

EC void SECTION(".text.f3_080C16D4") func_080C16D4(void * object, u32 index)
{
    u8 * self = static_cast<u8 *>(object);

    // OAM attribute template.
    u16 * template_ = reinterpret_cast<u16 *>(self + (0xa9 << 3));
    Dma3_Fill(template_, 0, 8);
    u8 * source = *reinterpret_cast<u8 **>(self + 4);
    template_[0] = *reinterpret_cast<u16 *>(source);
    template_[1] = *reinterpret_cast<u16 *>(source + 2);
    template_[2] = 0x1f;
    template_[3] = 0xf8 << 2;

    AllocateSpriteWateringResources(object);

    // Water gauge rows.
    FormatMessageInteger(self + 0x100, index, 2);
    FillMessageTiles(self + 0x140, 0);
    template_[0] = 0;
    template_[1] = 0;
    DrawMessageTileStringWithColors(self + 0x180, gUnk_08107E58, 0, 0, 0);

    // Initial sprite tile DMA.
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

    // The seven watering sprites: animator plus zeroed OAM entry object.
    InitializeMessageSpriteAttributes(self + (0xa9 << 3), tileIndex, 0xd0);
    for (u32 sprite = 0; sprite < 7; sprite++)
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

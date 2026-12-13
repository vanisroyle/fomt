#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_809E804.s.
//
// func_080BF348 is the harvesting minigame scene runner. It constructs the
// harvest sprite animators, queues the initial tile DMA, then runs the
// minigame frame loop: each frame toggles the pause state, updates the
// player's input and the round timer, keeps the minigame song playing,
// and steps the sprite animations through func_080BDF40. The loop runs
// while the scene phase byte at obj+(0xb4 << 3) reads 3; once the phase
// advances the runner returns and the caller tears the scene down.
//
// Object layout:
//   +0x420   sprite animator object slot (0x84 << 3)
//   +0x460   frame data copy, 0x20 bytes (0x8c << 3)
//   +0x468   second animator frame data (0x8d << 3)
//   +0x470   tile handle slot (0x8e << 3)
//   +0x478   second tile handle slot (0x8f << 3)
//   +0x5a0   scene phase byte (0xb4 << 3)

EC void *__builtin_new(u32);
EC void __builtin_delete(void *);
EC void *func_0805E824(void *, u32, u32);
EC void SetSpriteAnimatorClip(void *, u32);
EC void *HardwareContext_GetDmaQueue(void *);
EC void HardwareContext_CommitFrame(void *);
EC void HardwareContext_UpdateKeys(void *);
EC u32 HardwareContext_GetPressedKeys(void *);
EC void DmaCommand_InitializeCopy(void *, void const *, void *, u32);
EC u32 TileHandle_GetTileIndex(void *, u32);
EC void ToggleSpriteHarvestingPause(void *);
EC void UpdateSpriteHarvestingInput(void *);
EC void UpdateSpriteHarvestingTimer(void *);
EC void AudioPlayer_StartSongIfStoppedOrChanged(u32);
EC u32 func_080BDF40(void *, u32);

EC void SECTION(".text.f3_080BF348") func_080BF348(void * object)
{
    u8 * self = static_cast<u8 *>(object);

    // Construct the sprite animator for the harvest sprites.
    void * animator = __builtin_new(0x14);
    animator = func_0805E824(animator, 0x100, 0);
    if (animator == 0)
    {
        __builtin_delete(animator);
    }
    *reinterpret_cast<u32 *>(self + (0x84 << 3)) = reinterpret_cast<u32>(animator);
    SetSpriteAnimatorClip(animator, 0);

    // Pull the initial frame data through the animator vtable hook.
    u16 * vtable = *reinterpret_cast<u16 **>(animator);
    u32 hookOffset = vtable[6];
    void (**hook)(void *, void *) = reinterpret_cast<void (**)(void *, void *)>(
        reinterpret_cast<u8 *>(vtable) + hookOffset);
    u8 frameData[0x20];
    (*hook)(animator, frameData);
    memcpy(self + (0x8d << 3), frameData, 0x20);

    // Queue the initial tile DMA into sprite VRAM.
    void * dmaQueue = HardwareContext_GetDmaQueue(object);
    u32 tileIndex = TileHandle_GetTileIndex(self + (0xb7 << 3), *reinterpret_cast<u32 *>(self + (0x8e << 3)));
    void const * tiles = *reinterpret_cast<void * const *>(frameData);
    if (tiles != 0)
    {
        DmaCommand_InitializeCopy(dmaQueue, tiles,
                                  reinterpret_cast<void *>(0x06010000 + (tileIndex << 5)),
                                  0x100);
    }
    u32 secondIndex = *reinterpret_cast<u32 *>(self + (0x8f << 3));
    void const * secondTiles = *reinterpret_cast<void * const *>(self + (0x8f << 3) + 8);
    if (secondTiles != 0)
    {
        DmaCommand_InitializeCopy(dmaQueue, secondTiles,
                                  reinterpret_cast<void *>(0x06010000 + (secondIndex << 5)),
                                  0x100);
    }

    // Minigame frame loop.
    for (;;)
    {
        HardwareContext_CommitFrame(object);
        HardwareContext_UpdateKeys(object);

        ToggleSpriteHarvestingPause(object);
        UpdateSpriteHarvestingInput(object);

        // Once per second of round time re-check the pause state and
        // the start button, then tick the timer again.
        UpdateSpriteHarvestingTimer(object);
        u32 timer = *reinterpret_cast<u32 *>(self + (0xb0 << 3));
        if (timer == 0x3c)
        {
            u8 * paused = self + (0xc1);
            if (*paused == 0)
            {
                AudioPlayer_StartSongIfStoppedOrChanged(0xbd);
            }
            ToggleSpriteHarvestingPause(object);
            if (HardwareContext_GetPressedKeys(object) == 0)
            {
                UpdateSpriteHarvestingTimer(object);
            }
        }

        func_080BDF40(object, 0x85);

        u32 phase = *reinterpret_cast<u32 *>(self + (0xb4 << 3));
        if (phase != 3)
        {
            break;
        }
    }
}

#endif

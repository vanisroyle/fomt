#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_809E804.s.
//
// func_080B7648 runs the chicken festival sumo match. The constructor part
// allocates the tile heaps for the ring and the two chickens and queues
// the initial graphics DMA; the frame update drives the match itself:
// the rival chicken's AI picks its action, both chickens act and turn
// toward each other, the ring-out check decides the round, and the
// movement, OAM attributes and sprite animations are advanced while the
// festival song keeps playing. gcc2's vector reallocation noise around
// the DMA queue is compressed into the plain command sequence.
//
// Object layout:
//   +0x30..  six tile heap owners, stride 8
//   +0x5a0   match state bytes (0xb4 << 3 area)

EC void HardwareContext_CommitFrame(void *);
EC void HardwareContext_UpdateKeys(void *);
EC void *HardwareContext_GetOamBuffer(void *);
EC void *HardwareContext_GetDmaQueue(void *);
EC void DmaCommand_InitializeCopy(void *, void const *, void *, u32);
EC void func_0805E99C(void *, u32, u32, u32);
EC u32 func_0805E8F0(void *);
EC void TileHeapOwner_Initialize(void *);
EC void TileHeapOwner_Destroy(void *, u32);
EC void TileHandle_Release(void *, u32);
EC u32 TileHandle_Allocate(void *, u32);
EC u32 TileHandle_GetTileIndex(void *, u32);
EC void AudioPlayer_StartSongIfStoppedOrChanged(u32);
EC void UpdateFestivalRivalDecision(void *);
EC void BeginFestivalChickenAction2(void *);
EC void BeginFestivalChickenAction4(void *);
EC void TurnFestivalChickenTowardRival(void *);
EC u32 CheckFestivalRingOut(void *);
EC void UpdateFestivalChickenMovement(void *);
EC void func_080B8EBC(void *, u32, u32);
EC void func_080BA7E4(void *, u32);
EC void func_080BB8EC(void *);

EC void SECTION(".text.f3_080B7648") func_080B7648(void * object)
{
    u8 * self = static_cast<u8 *>(object);

    // Tile heaps for the ring graphics and the two chickens.
    u8 heaps[6][8];
    for (u32 index = 0; index < 6; index++)
    {
        TileHeapOwner_Initialize(heaps[index]);
        *reinterpret_cast<u32 *>(heaps[index] + 4) = 0;
    }
    u32 sizes[6];
    sizes[0] = 6;
    sizes[1] = 3;
    sizes[2] = 3;
    sizes[3] = 2;
    sizes[4] = 2;
    sizes[5] = 2;
    for (u32 index = 0; index < 6; index++)
    {
        TileHandle_Release(heaps[index], *reinterpret_cast<u32 *>(heaps[index] + 4));
        *reinterpret_cast<u32 *>(heaps[index] + 4) = TileHandle_Allocate(heaps[index], sizes[index]);
    }

    // Initial tile DMA for the ring and sprite graphics.
    void * dmaQueue = HardwareContext_GetDmaQueue(object);
    for (u32 index = 0; index < 4; index++)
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

    // Initial OAM attributes.
    void * oam = HardwareContext_GetOamBuffer(object);
    func_0805E99C(oam, 0, 0, 0);
    func_0805E99C(oam, 0, 1, 0);

    // Match frame loop.
    for (;;)
    {
        HardwareContext_CommitFrame(object);
        HardwareContext_UpdateKeys(object);

        AudioPlayer_StartSongIfStoppedOrChanged(0xb4);

        // Rival AI and both chickens' actions for this frame.
        UpdateFestivalRivalDecision(object);
        BeginFestivalChickenAction2(object);
        BeginFestivalChickenAction4(object);
        TurnFestivalChickenTowardRival(object);

        // Ring-out decides the round; movement and sprites advance either
        // way so the losing chicken finishes its fall.
        u32 ringOut = CheckFestivalRingOut(object);
        UpdateFestivalChickenMovement(object);

        void * oamFrame = HardwareContext_GetOamBuffer(object);
        for (u32 sprite = 0; sprite < 2; sprite++)
        {
            u16 * entry = reinterpret_cast<u16 *>(self + 0x440 + sprite * 8);
            if (entry[0] != 0)
            {
                func_0805E99C(oamFrame, entry[2], sprite, entry[1]);
            }
        }

        // Step both chickens' animations and the crowd.
        func_080B8EBC(object, 0, ringOut);
        func_080B8EBC(object, 1, ringOut);
        func_080BB8EC(object);
        func_080BA7E4(object, 0);

        // The match ends when the ring-out state settles.
        u32 state = *reinterpret_cast<u32 *>(self + (0xb4 << 3));
        if (state != 0)
        {
            break;
        }
    }

    // Reverse-order teardown of the tile heaps.
    for (i32 index = 5; index >= 0; index--)
    {
        TileHandle_Release(heaps[index], *reinterpret_cast<u32 *>(heaps[index] + 4));
        TileHeapOwner_Destroy(heaps[index], 2);
    }
}

#endif

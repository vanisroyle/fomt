#include "prelude.h"

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_809E804.s.
//
// func_080B8EBC advances one festival chicken's sprite animation. When the
// chicken's state changed since the last frame it picks the matching
// animation clip; it then steps the animator, refreshes the OAM entry with
// the current frame's tile and palette, and queues the DMA copy of the new
// frame's tiles into sprite VRAM. The obj+0x9d byte records whether the
// chicken still has pending animation work. gcc2's vector reallocation
// noise around the DMA queue is compressed here.
//
// Per-chicken slots use stride 0x40: animator at obj+0x78, state bytes at
// obj+0x6c, busy flag at obj+0x9d.

EC void *HardwareContext_GetDmaQueue(void *);
EC void *HardwareContext_GetOamBuffer(void *);
EC void DmaCommand_InitializeCopy(void *, void const *, void *, u32);
EC void func_0805E99C(void *, u32, u32, u32);
EC u32 func_0805E8F0(void *);
EC u32 GetFestivalChickenAnimation(u32);
EC void SetSpriteAnimatorClip(void *, u32);
EC u32 ResourceHandle_GetIndex(void *, u32);
EC u32 TileHandle_GetTileIndex(void *, u32);

EC void SECTION(".text.f3_080B8EBC") func_080B8EBC(void * object, u32 index, u32 state)
{
    u8 * self = static_cast<u8 *>(object);
    u32 slot = (index & 0xff) * 0x40;

    u32 * animatorSlot = reinterpret_cast<u32 *>(self + 0x78 + slot);
    u32 * stateSlot = reinterpret_cast<u32 *>(self + 0x6c + slot);
    void * animator = reinterpret_cast<void *>(*animatorSlot);

    if (*stateSlot != state)
    {
        u32 clip = GetFestivalChickenAnimation(state);
        SetSpriteAnimatorClip(animator, clip & 0xffff);
        *stateSlot = state;
    }

    // Advance the animation frame; the busy flag stays set while either
    // the chicken has pending state or the animator reports a frame step.
    u8 * busy = self + 0x9d + slot;
    u32 advanced = func_0805E8F0(animator);
    u32 pending = (*busy != 0) | ((advanced >> 1) & 1);
    *busy = static_cast<u8>(pending);

    // Fetch the current frame data through the animator vtable hook.
    u16 * vtable = *reinterpret_cast<u16 **>(animator);
    u32 hookOffset = vtable[6];
    void (**hook)(void *) = reinterpret_cast<void (**)(void *)>(
        reinterpret_cast<u8 *>(vtable) + hookOffset);
    (*hook)(animator);

    // OAM entry: tile index plus palette for the current frame.
    u16 * frame = reinterpret_cast<u16 *>(*animatorSlot + slot + self - self);
    void * oam = HardwareContext_GetOamBuffer(object);
    u16 frameTile = frame[2];
    if (frameTile != 0)
    {
        u8 * entry = reinterpret_cast<u8 *>(oam) + index * 8;
        entry[0x18] = static_cast<u8>(index + slot);
        func_0805E99C(oam, frameTile, index, 0);
    }

    // DMA the frame tiles into sprite VRAM.
    void * dmaQueue = HardwareContext_GetDmaQueue(object);
    u32 tileIndex = *reinterpret_cast<u32 *>(self + 0x30 + index * 4);
    void const * tiles = *reinterpret_cast<void * const *>(self + 0x100 + index * 0x10);
    if (tiles != 0)
    {
        DmaCommand_InitializeCopy(dmaQueue, tiles,
                                  reinterpret_cast<void *>(0x06000000 + tileIndex * 0x20),
                                  0x100);
    }

    // Palette refresh for the chicken's palette slot.
    u32 palette = ResourceHandle_GetIndex(self + 0x120, index);
    void const * paletteData = *reinterpret_cast<void * const *>(self + 0x140 + index * 4);
    if (paletteData != 0)
    {
        DmaCommand_InitializeCopy(dmaQueue, paletteData,
                                  reinterpret_cast<void *>(0x05000200 + palette * 0x20),
                                  0x10);
    }
}

#endif

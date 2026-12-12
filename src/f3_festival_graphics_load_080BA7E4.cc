#include "prelude.h"

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_809E804.s.
//
// func_080BA7E4 loads the festival scene sprite graphics: it assigns the
// OAM tile indices for the scene's sprite entries and DMAs the tile data
// for each graphics bank into sprite VRAM. The original body interleaves
// gcc2's inlined std::vector push_back reallocation (malloc/copy/free)
// around every DMA command and OAM write; that bookkeeping is compressed
// into simple loops here.
//
// Object layout:
//   +0x7c8..+0x7d8  five OAM entries, stride 4 (tile indices written
//                   into attribute 2 starting from the parameter)
//   +0x7dc/0x7e4    per-bank tile data sources, stride 0x20
//   +0x884/+0x88c/+0x894/+0x8d4/+0x8dc  further sprite/animation entries
//   +0x8d0          single large sprite entry

EC void *HardwareContext_GetDmaQueue(void *);
EC void *HardwareContext_GetOamBuffer(void *);
EC void DmaCommand_InitializeCopy(void *, void const *, void *, u32);
EC void func_0805E99C(void *, u32, u32, u32);

EC void SECTION(".text.f3_080BA7E4") func_080BA7E4(void * object, u32 tileBase)
{
    u8 * self = static_cast<u8 *>(object);

    // OAM tile indices for the five small sprites.
    u32 tile = tileBase;
    for (u32 index = 0; index < 5; index++)
    {
        u16 * entry = *reinterpret_cast<u16 **>(self + (0xf9 << 3) + index * 4);
        entry[3] = static_cast<u16>(tile);
        tile += 0xf;
    }

    // Two entries of the second sprite row.
    u32 secondTile = tileBase + 0x4b;
    for (u32 index = 0; index < 2; index++)
    {
        u16 * entry = *reinterpret_cast<u16 **>(self + 0x884 + index * 4);
        entry[3] = static_cast<u16>(secondTile);
        secondTile += 0xf;
    }

    // The single large sprite.
    u16 * bigEntry = *reinterpret_cast<u16 **>(self + (0x8d << 4));
    bigEntry[3] = static_cast<u16>(tileBase + 0x69);

    // Tile data banks: DMA each bank's tiles into its sprite VRAM
    // destination. Bank sources live at obj+0x7dc/0x7e4/... with stride
    // 0x20 per bank; destinations step through the sprite tile area.
    for (u32 bank = 0; bank < 3; bank++)
    {
        // gcc2 has no usable .rodata in nonmatching TUs, so the bank
        // tables are computed rather than kept in a const array.
        u32 vramTarget = 0x06010000 + bank * 0x960;
        u32 bankOffset = bank == 0 ? 0x7dc : (bank == 1 ? 0x894 : 0x8d4);
        void * dmaQueue = HardwareContext_GetDmaQueue(object);
        u8 * sourceBase = self + bankOffset;
        for (u32 slot = 0; slot < 4; slot++)
        {
            void const * tiles = *reinterpret_cast<void * const *>(sourceBase + slot * 0x20 + 8);
            if (tiles != 0)
            {
                DmaCommand_InitializeCopy(dmaQueue, tiles,
                                          reinterpret_cast<void *>(vramTarget + slot * 0x200),
                                          0x200 >> 1);
            }
        }
    }

    // OAM attribute writes for the animated entries.
    void * oam = HardwareContext_GetOamBuffer(object);
    for (u32 index = 0; index < 5; index++)
    {
        func_0805E99C(oam, 0xf9, index, tileBase + index * 0xf);
    }
}

#endif

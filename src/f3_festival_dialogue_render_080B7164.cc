#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_809E804.s.
//
// func_080B7164 renders the festival dialogue background: unpacks the
// dialogue frame graphics into VRAM, fills the palette, configures the
// display registers for the dialogue video mode, then draws the three
// text rows through the festival dialogue span copier and copies each
// row line to its VRAM target.
//
// The original interleaves gcc2-inlined vector reallocation noise around
// the DMA queue append; the structure here keeps the observable
// operations.

EC void HardwareContext_ForceBlank(void *);
EC void *HardwareContext_GetDisplayRegisters(void *);
EC void *HardwareContext_GetDmaQueue(void *);
EC void Unpack(void const *, void *);
EC void Dma3_Fill(void *, u32, u32);
EC void Dma3_Copy(void const *, void *, u32);
EC void FillMessageTiles(u32, void *, u32, u32);
EC u32 CopyFestivalDialogueSpan(void *, u32, u32, void *);
EC void DrawMessageTileStringWithColors(u32, void *, u32, u32, u32, u32, void const *, u32, u32);
EC void DmaCommand_InitializeCopy(void *, void *, void const *, void *, u32);

EC u8 gUnk_0872D5CC[];
EC u8 gUnk_0872D630[];
EC u8 gUnk_0872D6D8[];
EC u8 gUnk_0872DDE4[];

EC void SECTION(".text.f3_080B7164") func_080B7164(void * object, u32 rowBase)
{
    u8 * self = static_cast<u8 *>(object);

    HardwareContext_ForceBlank(object);

    // Dialogue frame graphics and tilemap.
    Unpack(gUnk_0872D5CC, reinterpret_cast<void *>(0x0600f000));
    Unpack(gUnk_0872D630, reinterpret_cast<void *>(0x0600f800));
    Unpack(gUnk_0872D6D8, reinterpret_cast<void *>(0xc0 << 0x13));
    Dma3_Fill(reinterpret_cast<void *>(0x0600bfe0), 0, 0x20);
    Dma3_Copy(gUnk_0872DDE4, reinterpret_cast<void *>(0xa0 << 0x13), 0x80 << 2);

    // Dialogue video mode and background configuration.
    void * registers = HardwareContext_GetDisplayRegisters(object);
    *reinterpret_cast<u16 *>(registers) = 0xb2 << 5;
    registers = HardwareContext_GetDisplayRegisters(object);
    *reinterpret_cast<u16 *>(static_cast<u8 *>(registers) + 0xa) = 0x1f41;
    registers = HardwareContext_GetDisplayRegisters(object);
    *reinterpret_cast<u16 *>(static_cast<u8 *>(registers) + 0xc) = 0x1e42;
    registers = HardwareContext_GetDisplayRegisters(object);
    *reinterpret_cast<u16 *>(static_cast<u8 *>(registers) + 0x14) = 0;
    registers = HardwareContext_GetDisplayRegisters(object);
    *reinterpret_cast<u16 *>(static_cast<u8 *>(registers) + 0x16) = 0;

    // Fixed sprite palette entries for the dialogue frame.
    *reinterpret_cast<u16 *>(0x05000200) = 0xf8 << 2;
    *reinterpret_cast<u16 *>(0x05000202) = 0xfffe;
    *reinterpret_cast<u16 *>(0x05000204) = 0x7f34;

    // Three dialogue rows: fill the line tiles, copy the festival
    // dialogue span with its color parameters, then copy the rendered
    // line into VRAM.
    for (u32 row = 0; row <= 2; row++)
    {
        u32 lineOffset = (row * 0x40 + row) * 4;
        FillMessageTiles(*reinterpret_cast<u32 *>(self + lineOffset + 0xf0), self + lineOffset + 0xf0, 4, 2);
        u32 span = CopyFestivalDialogueSpan(object, 2, row * 2, self + 0x9e);
        DrawMessageTileStringWithColors(*reinterpret_cast<u32 *>(self + lineOffset + 0xf0), self + lineOffset + 0xf0, 4, 2, 0, 1, 0, 0, span);
        void * queue = HardwareContext_GetDmaQueue(object);
        u32 vramOffset = (row * 8 + rowBase) << 5;
        DmaCommand_InitializeCopy(queue, reinterpret_cast<void *>(0x06010000 + vramOffset), self + lineOffset + 0xf0, self + lineOffset + 0xf0, 0x80 << 1);
    }
}

#endif

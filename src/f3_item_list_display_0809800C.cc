#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_0809800C initializes the item list display: clears the scroll
// registers and VRAM banks, programs the BG control registers, draws the
// window frame, builds the two-row tile pattern tilemap at object+0x2bd0
// and uploads it, copies the glyph tileset, renders the animator frames
// into the resource-handle palettes and tile slots, draws the gUnk_08101008
// glyph strip, and writes the fixed highlight palette entries.

EC void *HardwareContext_GetDisplayRegisters(void *);
EC void Dma3_Copy(void const *, void const *, u32);
EC void Dma3_Fill(u32, void const *, u32);
EC void DrawMessageFrame(void *, u32, u32, u32, u32, u32, u32);
EC u32 ResourceHandle_GetIndex(void *);
EC u32 TileHandle_GetTileIndex(void *);
EC void func_0805E790(void *, void *, u32);
EC void FillMessageTiles(u32, void *, u32);
EC void DrawMessageGlyphWithColors(u32, void *, u32, u32, u32, u32, u32);

EC u8 gUnk_080F9F70[];
EC u8 gUnk_080F9F74[];
EC u8 gUnk_080F9F78[];
EC u8 gUnk_08750C8C[];
EC u8 gUnk_08101008[];

EC SECTION(".text.f3_0809800C") void func_0809800C(void * object)
{
    u8 * self = static_cast<u8 *>(object);

    for (u32 reg = 0x14; reg <= 0x1e; reg += 2)
    {
        u16 * registers = static_cast<u16 *>(HardwareContext_GetDisplayRegisters(object));
        registers[reg / 2] = 0;
    }

    Dma3_Fill(0, reinterpret_cast<const void *>(0x06000000), 0x8000);
    Dma3_Fill(0xffffffff, reinterpret_cast<const void *>(0x0600e000), 0x800);
    Dma3_Fill(0xffffffff, reinterpret_cast<const void *>(0x0600f800), 0x800);
    Dma3_Fill(0xffffffff, reinterpret_cast<const void *>(0x0600f000), 0x800);

    u16 * registers = static_cast<u16 *>(HardwareContext_GetDisplayRegisters(object));
    registers[0] = 0x1e40;
    registers = static_cast<u16 *>(HardwareContext_GetDisplayRegisters(object));
    registers[0xe / 2] = 0x1c43;
    registers = static_cast<u16 *>(HardwareContext_GetDisplayRegisters(object));
    registers[0xc / 2] = 0x1f41;
    registers = static_cast<u16 *>(HardwareContext_GetDisplayRegisters(object));
    registers[0xa / 2] = 0x1e42;

    Dma3_Copy(*reinterpret_cast<void **>(gUnk_080F9F70), reinterpret_cast<const void *>(0x06000000), *reinterpret_cast<u32 *>(gUnk_080F9F74));
    Dma3_Fill(0x00030003, reinterpret_cast<const void *>(0x0600e000), 0x800);
    DrawMessageFrame(reinterpret_cast<void *>(0x0600f800), 0, 0, 0x20, 3, 0, 0);
    Dma3_Copy(*reinterpret_cast<void **>(gUnk_080F9F78), reinterpret_cast<const void *>(0x05000000), 0x20);
    *reinterpret_cast<u16 *>(0x05000040) = 0x3e0;
    *reinterpret_cast<u16 *>(0x05000042) = 0;
    *reinterpret_cast<u16 *>(0x05000044) = 0x4218;

    // Build the tilemap: each text row is two tile rows — the base tiles on
    // even rows and the continuation tiles 0x14 ahead on odd rows.
    Dma3_Fill(0xffffffff, self + 0x2bd0, 0x800);
    u16 tileBase = 0x2100;
    for (u32 row = 0; row <= 7; row++)
    {
        u16 * evenRow = reinterpret_cast<u16 *>(self + 0x2bd4 + ((row * 2 + 4) << 6));
        u16 * oddRow = reinterpret_cast<u16 *>(self + 0x2bd4 + ((row * 2 + 5) << 6));
        u16 upper = static_cast<u16>(tileBase + 0x14);
        for (u32 col = 0; col <= 0x13; col++)
        {
            evenRow[col] = static_cast<u16>(tileBase + col);
            oddRow[col] = upper;
            upper += 1;
        }
        tileBase += 0x28;
    }
    Dma3_Copy(self + 0x2bd0, reinterpret_cast<const void *>(0x0600f000), 0x800);

    u32 tileIndex = TileHandle_GetTileIndex(*reinterpret_cast<void **>(self + 0x314));
    Dma3_Copy(gUnk_08750C8C, reinterpret_cast<const void *>(tileIndex * 0x20 + 0x06010000), 0x1c0);

    // Render the first animator frame and upload its palette.
    u8 rendered[0x20] = {};
    u8 ** instance = *reinterpret_cast<u8 ***>(self + 0x158);
    void ** vtable = *reinterpret_cast<void ***>(instance);
    u16 frame = reinterpret_cast<u16 *>(*reinterpret_cast<u8 **>(self + 0x15c))[*reinterpret_cast<u16 *>(self + 0x164) * 2];
    (*reinterpret_cast<void (**)(u8 *, u8 **, u16)>(vtable + 4))(rendered, instance, frame);

    u32 data = *reinterpret_cast<u32 *>(rendered + 0x10);
    u32 length = 0;
    if (data != 0)
    {
        length = *reinterpret_cast<u16 *>(rendered + 0x14);
    }
    u32 index = ResourceHandle_GetIndex(*reinterpret_cast<void **>(self + 0x2ec));
    Dma3_Copy(reinterpret_cast<const void *>(data), reinterpret_cast<const void *>(index * 0x20 + 0x05000200), length);

    // Second animator render for the other palette slot.
    u8 rendered2[0x20] = {};
    func_0805E790(rendered2, self + 0xc8, 0);
    u32 data2 = *reinterpret_cast<u32 *>(rendered2 + 0x10);
    u32 length2 = 0;
    if (data2 != 0)
    {
        length2 = *reinterpret_cast<u16 *>(rendered2 + 0x14);
    }
    index = ResourceHandle_GetIndex(*reinterpret_cast<void **>(self + 0x2fc));
    Dma3_Copy(reinterpret_cast<const void *>(data2), reinterpret_cast<const void *>(index * 0x20 + 0x05000200), length2);

    u32 tiles = *reinterpret_cast<u32 *>(rendered + 8);
    u32 tileLength = 0;
    if (tiles != 0)
    {
        tileLength = *reinterpret_cast<u16 *>(rendered + 0xc);
    }
    tileIndex = TileHandle_GetTileIndex(*reinterpret_cast<void **>(self + 0x2f4));
    Dma3_Copy(reinterpret_cast<const void *>(tiles), reinterpret_cast<const void *>(tileIndex * 0x20 + 0x06010000), tileLength);

    tileIndex = TileHandle_GetTileIndex(*reinterpret_cast<void **>(self + 0x304));
    Dma3_Fill(0, reinterpret_cast<const void *>(tileIndex * 0x20 + 0x06010000), 0x700);

    // Glyph strip; zero entries are skipped.
    u8 glyphTiles[0x40] = {};
    for (u32 slot = 0; slot <= 0x15; slot++)
    {
        u32 glyph = gUnk_08101008[slot];
        if (glyph == 0)
        {
            continue;
        }
        FillMessageTiles(0x00020001, glyphTiles, 0);
        DrawMessageGlyphWithColors(0x00020001, glyphTiles, 0, 0, glyph, 0, 1);
        tileIndex = TileHandle_GetTileIndex(*reinterpret_cast<void **>(self + 0x304));
        Dma3_Copy(glyphTiles, reinterpret_cast<const void *>((tileIndex + slot * 2) * 0x20 + 0x06010000), 0x40);
    }

    u8 * handleOwner = self + 0x308;
    index = ResourceHandle_GetIndex(*reinterpret_cast<void **>(handleOwner + 4));
    *reinterpret_cast<u16 *>(index * 0x20 + 0x05000200) = 0x3e0;
    index = ResourceHandle_GetIndex(*reinterpret_cast<void **>(handleOwner + 4));
    *reinterpret_cast<u16 *>(index * 0x20 + 0x05000202) = 0;
    index = ResourceHandle_GetIndex(*reinterpret_cast<void **>(handleOwner + 4));
    *reinterpret_cast<u16 *>(index * 0x20 + 0x05000204) = 0x4218;
}

#endif

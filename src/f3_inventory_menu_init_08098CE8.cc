#include "prelude.h"

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_08098CE8 is the sibling inventory menu initializer used when the item
// list is not converted: it replaces the left slot panel, clears the right
// panel, uploads the animator frame palettes, renders the 5x10 glyph table
// gUnk_08101059 into the menu tile area, and writes the three fixed palette
// entries.

EC void InventoryMenu_InitializeMessageDisplay(void *);
EC void *HardwareContext_GetDmaQueue(void *);
EC void *HardwareContext_GetFrameTasks(void *);
EC void *__builtin_new(u32);
EC void *InventoryMenu_InitializeSlotPanel(void *, void *, void *, u32, void const *, u8);
EC void InventoryMenu_RedrawLeftSlotPanel(void *);
EC void InventoryMenu_SetAnimatedSlotEntry(void *, u32, void const *, u32, u32);
EC void func_0805E790(void *, void *, u32);
EC u32 ResourceHandle_GetIndex(void *);
EC u32 TileHandle_GetTileIndex(void *);
EC void Dma3_Copy(void const *, void const *, u32);
EC void Dma3_Fill(u32, void const *, u32);
EC void FillMessageTiles(u32, void *, u32);
EC void DrawMessageGlyphWithColors(void *, u32, u32, u32, u32, u32, u32);

EC u8 gUnk_08101020[];
EC u8 gUnk_08100AC2[];
EC u8 gUnk_086678A0[];
EC u8 gUnk_08101059[];

EC SECTION(".text.f3_08098CE8") void func_08098CE8(void * object)
{
    u8 * self = static_cast<u8 *>(object);
    InventoryMenu_InitializeMessageDisplay(object);

    // Left slot panel replacement (see func_080989DC for the shape).
    void * old = *reinterpret_cast<void **>(self + 0x78);
    if (old != 0)
    {
        void ** vtable = *reinterpret_cast<void ***>(reinterpret_cast<u8 *>(old) + 0x210);
        (*reinterpret_cast<void (**)(void *, u32)>(vtable + 2))(old, 3);
    }
    *reinterpret_cast<void **>(self + 0x78) = 0;
    void * memory = __builtin_new(0x29c);
    void * dmaQueue = HardwareContext_GetDmaQueue(object);
    void * frameTasks = HardwareContext_GetFrameTasks(object);
    void * panel = InventoryMenu_InitializeSlotPanel(memory, dmaQueue, frameTasks, 8, gUnk_08101020, 0);
    old = *reinterpret_cast<void **>(self + 0x78);
    if (panel != old && old != 0)
    {
        void ** vtable = *reinterpret_cast<void ***>(reinterpret_cast<u8 *>(old) + 0x210);
        (*reinterpret_cast<void (**)(void *, u32)>(vtable + 2))(old, 3);
    }
    *reinterpret_cast<void **>(self + 0x78) = panel;
    InventoryMenu_RedrawLeftSlotPanel(panel);

    for (u32 i = 0; i <= 7; i++)
    {
        if (((*reinterpret_cast<u16 *>(self + 0x330) >> i) & 1) != 0)
        {
            InventoryMenu_SetAnimatedSlotEntry(panel, i, gUnk_086678A0, reinterpret_cast<u16 *>(gUnk_08100AC2)[i], 1);
        }
    }

    // This variant only clears the right slot panel.
    old = *reinterpret_cast<void **>(self + 0x7c);
    if (old != 0)
    {
        void ** vtable = *reinterpret_cast<void ***>(reinterpret_cast<u8 *>(old) + 0x210);
        (*reinterpret_cast<void (**)(void *, u32)>(vtable + 2))(old, 3);
    }
    *reinterpret_cast<void **>(self + 0x7c) = 0;

    // Render the first animator frame and upload its palette.
    u8 rendered[0x20] = {};
    u8 ** instance = *reinterpret_cast<u8 ***>(self + 0xf8);
    void ** vtable = *reinterpret_cast<void ***>(instance);
    u32 frameInfo = 0;
    (*reinterpret_cast<void (**)(u32 *, u8 **, u32)>(vtable + 3))(&frameInfo, instance, 1);
    u16 frame = *reinterpret_cast<u16 *>(frameInfo);
    (*reinterpret_cast<void (**)(u8 *, u8 **, u16)>(vtable + 4))(rendered, instance, frame);

    u32 data = *reinterpret_cast<u32 *>(rendered + 0x10);
    u32 length = 0;
    if (data != 0)
    {
        length = *reinterpret_cast<u16 *>(rendered + 0x14);
    }
    u32 index = ResourceHandle_GetIndex(*reinterpret_cast<void **>(self + 0x324));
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

    // Tile upload and glyph area clear.
    u32 tiles = *reinterpret_cast<u32 *>(rendered + 8);
    u32 tileLength = 0;
    if (tiles != 0)
    {
        tileLength = *reinterpret_cast<u16 *>(rendered + 0xc);
    }
    index = TileHandle_GetTileIndex(*reinterpret_cast<void **>(self + 0x2f4));
    Dma3_Copy(reinterpret_cast<const void *>(tiles), reinterpret_cast<const void *>(index * 0x20 + 0x06010000), tileLength);

    index = TileHandle_GetTileIndex(*reinterpret_cast<void **>(self + 0x304));
    Dma3_Fill(0, reinterpret_cast<const void *>(index * 0x20 + 0x06010000), 0x700);

    // Render the 5-row glyph table; each row is an 11-byte string and the
    // visible glyphs occupy the first 10 columns.
    u8 glyphTiles[0x50] = {};
    for (u32 row = 0; row <= 4; row++)
    {
        u8 const * text = gUnk_08101059 + (row + 8) * 0xb;
        for (u32 col = 0; col <= 9; col++)
        {
            u32 glyph = text[col];
            FillMessageTiles(1, glyphTiles, 0);
            DrawMessageGlyphWithColors(glyphTiles, 0, 0, 1, glyph, 0, 1);
            u32 tileIndex = TileHandle_GetTileIndex(*reinterpret_cast<void **>(self + 0x304));
            u32 address = (tileIndex + row * 20 + col * 2) * 0x20 + 0x06010000;
            Dma3_Copy(glyphTiles, reinterpret_cast<const void *>(address), 0x40);
        }
    }

    // Fixed palette entries for the menu highlight colors.
    u8 * handleOwner = self + 0x308;
    index = ResourceHandle_GetIndex(*reinterpret_cast<void **>(handleOwner + 4));
    *reinterpret_cast<u16 *>(index * 0x20 + 0x05000200) = 0x3e0;
    index = ResourceHandle_GetIndex(*reinterpret_cast<void **>(handleOwner + 4));
    *reinterpret_cast<u16 *>(index * 0x20 + 0x05000202) = 0;
    index = ResourceHandle_GetIndex(*reinterpret_cast<void **>(handleOwner + 4));
    *reinterpret_cast<u16 *>(index * 0x20 + 0x05000204) = 0x4218;
}

#endif

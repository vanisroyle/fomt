#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_0809964C initializes the inventory screen: rebuilds both slot
// panels, fills the left panel's animated entries from the rucksack items,
// copies the glyph tileset, renders the animator frames into the resource
// handle palettes and tile slots, draws the gUnk_08101048 glyph strip,
// writes the fixed highlight palette entries, and fills the slot count
// tile positions.

EC void InventoryMenu_InitializeMessageDisplay(void *);
EC void *InventoryMenu_InitializeSlotPanel(void *, void *, void *, u32, void const *, u32);
EC void *InventoryMenu_InitializeResourceSlotPanel(void *, void *, void *, u32, void const *, u32);
EC void InventoryMenu_RedrawLeftSlotPanel(void *);
EC void InventoryMenu_RedrawRightSlotPanel(void *);
EC void InventoryMenu_SetAnimatedSlotEntry(void *, u32, void const *, u32, u32);
EC void *HardwareContext_GetDmaQueue(void *);
EC void *HardwareContext_GetFrameTasks(void *);
EC u8 IsEmpty__C12RucksackItem(void *);
EC u32 GetKind__C12RucksackItem(void *);
EC void GetFood__C12RucksackItem(void *, void *);
EC u32 GetIconId__C4Food(void *);
EC u32 GetArticle__C12RucksackItem(void *);
EC u32 GetIconId__C7Article(u32);
EC void func_0805E790(void *, void *, u32);
EC void Dma3_Copy(void const *, void const *, u32);
EC void Dma3_Fill(u32, void const *, u32);
EC u32 ResourceHandle_GetIndex(void *);
EC u32 TileHandle_GetTileIndex(void *);
EC void FillMessageTiles(u32, void *, u32);
EC void DrawMessageGlyphWithColors(u32, void *, u32, u32, u32, u32, u32);
EC void *__builtin_new(u32);

EC u8 gUnk_08101038[];
EC u8 gUnk_08101044[];
EC u8 gUnk_086678A0[];
EC u8 gUnk_08750C8C[];
EC u8 gUnk_08101048[];
EC u8 gInventorySpecialSlotCountPosition[];

EC SECTION(".text.f3_0809964C") void func_0809964C(void * object)
{
    u8 * self = static_cast<u8 *>(object);

    InventoryMenu_InitializeMessageDisplay(object);

    // Left slot panel.
    void * old = *reinterpret_cast<void **>(self + 0x78);
    if (old != 0)
    {
        void ** vtable = *reinterpret_cast<void ***>(static_cast<u8 *>(old) + 0x210);
        (*reinterpret_cast<void (**)(void *, u32)>(vtable + 2))(old, 3);
    }
    *reinterpret_cast<void **>(self + 0x78) = 0;

    void * memory = __builtin_new(0x29c);
    void * dma = HardwareContext_GetDmaQueue(object);
    void * tasks = HardwareContext_GetFrameTasks(object);
    void * panel = InventoryMenu_InitializeSlotPanel(memory, dma, tasks, 8, gUnk_08101038, 0);
    old = *reinterpret_cast<void **>(self + 0x78);
    if (panel != old && old != 0)
    {
        void ** vtable = *reinterpret_cast<void ***>(static_cast<u8 *>(old) + 0x210);
        (*reinterpret_cast<void (**)(void *, u32)>(vtable + 2))(old, 3);
    }
    *reinterpret_cast<void **>(self + 0x78) = panel;
    InventoryMenu_RedrawLeftSlotPanel(*reinterpret_cast<void **>(self + 0x78));

    // Animated entries for the eight rucksack items.
    for (u32 slot = 0; slot <= 7; slot++)
    {
        u8 * item = self + 0x2bb0 + slot * 4;
        if (IsEmpty__C12RucksackItem(item) != 0)
        {
            continue;
        }
        u32 iconId;
        if (GetKind__C12RucksackItem(item) == 0)
        {
            u8 food[0x10];
            GetFood__C12RucksackItem(food, item);
            iconId = GetIconId__C4Food(food);
        }
        else
        {
            iconId = GetIconId__C7Article(GetArticle__C12RucksackItem(item));
        }
        InventoryMenu_SetAnimatedSlotEntry(*reinterpret_cast<void **>(self + 0x78), slot, gUnk_086678A0, iconId, 1);
    }

    // Right resource slot panel.
    old = *reinterpret_cast<void **>(self + 0x7c);
    if (old != 0)
    {
        void ** vtable = *reinterpret_cast<void ***>(static_cast<u8 *>(old) + 0x210);
        (*reinterpret_cast<void (**)(void *, u32)>(vtable + 2))(old, 3);
    }
    *reinterpret_cast<void **>(self + 0x7c) = 0;

    memory = __builtin_new(0x32c);
    dma = HardwareContext_GetDmaQueue(object);
    tasks = HardwareContext_GetFrameTasks(object);
    panel = InventoryMenu_InitializeResourceSlotPanel(memory, dma, tasks, 8, gUnk_08101044, 0);
    old = *reinterpret_cast<void **>(self + 0x7c);
    if (panel != old && old != 0)
    {
        void ** vtable = *reinterpret_cast<void ***>(static_cast<u8 *>(old) + 0x210);
        (*reinterpret_cast<void (**)(void *, u32)>(vtable + 2))(old, 3);
    }
    *reinterpret_cast<void **>(self + 0x7c) = panel;
    InventoryMenu_RedrawRightSlotPanel(*reinterpret_cast<void **>(self + 0x7c));

    u32 tileIndex = TileHandle_GetTileIndex(*reinterpret_cast<void **>(self + 0x314));
    Dma3_Copy(gUnk_08750C8C, reinterpret_cast<const void *>(tileIndex * 0x20 + 0x06010000), 0x1c0);

    // First animator frame render and palette upload.
    u8 rendered[0x20] = {};
    u8 * owner = self + 0x1c8;
    u8 ** instance = *reinterpret_cast<u8 ***>(owner);
    void ** vtable = *reinterpret_cast<void ***>(instance);
    u16 frame = reinterpret_cast<u16 *>(*reinterpret_cast<u8 **>(owner + 4))[*reinterpret_cast<u16 *>(owner + 0xc) * 2];
    (*reinterpret_cast<void (**)(u8 *, u8 **, u16)>(vtable + 4))(rendered, instance, frame);

    u32 data = *reinterpret_cast<u32 *>(rendered + 0x10);
    u32 length = 0;
    if (data != 0)
    {
        length = *reinterpret_cast<u16 *>(rendered + 0x14);
    }
    u32 index = ResourceHandle_GetIndex(*reinterpret_cast<void **>(self + 0x2ec));
    Dma3_Copy(reinterpret_cast<const void *>(data), reinterpret_cast<const void *>(index * 0x20 + 0x05000200), length);

    // Second animator (object+0xf8) frame render.
    u8 rendered2[0x20] = {};
    u8 * owner2 = self + 0xf8;
    u8 ** instance2 = *reinterpret_cast<u8 ***>(owner2);
    void ** vtable2 = *reinterpret_cast<void ***>(instance2);
    (*reinterpret_cast<void (**)(u8 **, u32)>(vtable2 + 3))(instance2, 1);
    frame = **reinterpret_cast<u16 **>(rendered + 0x18);
    (*reinterpret_cast<void (**)(u8 *, u8 **, u16)>(vtable2 + 4))(rendered2, instance2, frame);

    u32 data2 = *reinterpret_cast<u32 *>(rendered2 + 0x10);
    u32 length2 = 0;
    if (data2 != 0)
    {
        length2 = *reinterpret_cast<u16 *>(rendered2 + 0x14);
    }
    index = ResourceHandle_GetIndex(*reinterpret_cast<void **>(self + 0x324));
    Dma3_Copy(reinterpret_cast<const void *>(data2), reinterpret_cast<const void *>(index * 0x20 + 0x05000200), length2);

    // Third render through func_0805E790.
    u8 rendered3[0x20] = {};
    func_0805E790(rendered3, self + 0xc8, 0);
    u32 data3 = *reinterpret_cast<u32 *>(rendered3 + 0x10);
    u32 length3 = 0;
    if (data3 != 0)
    {
        length3 = *reinterpret_cast<u16 *>(rendered3 + 0x14);
    }
    index = ResourceHandle_GetIndex(*reinterpret_cast<void **>(self + 0x2fc));
    Dma3_Copy(reinterpret_cast<const void *>(data3), reinterpret_cast<const void *>(index * 0x20 + 0x05000200), length3);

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
    for (u32 slot = 0; slot <= 0x10; slot++)
    {
        u32 glyph = gUnk_08101048[slot];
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

    Dma3_Fill(0x00030003, self + 0x2bd0, 0x300);
    for (u32 slot = 1; slot <= 8; slot++)
    {
        u8 const * position = gInventorySpecialSlotCountPosition + slot * 4;
        u32 x = position[0];
        u32 y = position[1];
        u16 * first = reinterpret_cast<u16 *>(self + y * 0x40 + (x + 1) * 2 + 0x2bd0);
        u16 * second = reinterpret_cast<u16 *>(self + y * 0x40 + x * 2 + 0x2bd0);
        for (i32 row = 1; row >= 0; row--)
        {
            second[0] = 0x101c;
            first[0] = 0x101c;
            first += 0x20;
            second += 0x20;
        }
    }

    for (i32 row = 0xb; row >= 0; row--)
    {
        u16 * tiles2 = reinterpret_cast<u16 *>(self + 0x2bec + (0xb - row) * 0x40);
        tiles2[0] = 8;
        tiles2[1] = 2;
    }
}

#endif

#include "prelude.h"

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_08079A64 builds and renders the farmhouse action menu. The entry id
// list at object+0x858 starts with the eight default actions, then gains an
// entry for each furniture upgrade the farmhouse has (vase, fridge, shelf,
// kitchen, bathroom, record player). In the alternate mode (byte at
// object+0xa57 nonzero) the ids 0x4d-0x88 are scanned through func_0800BD40
// instead. Rows are rendered through the message tile helpers and copied
// into the tilemap, then the small glyph strip is drawn and uploaded.

EC u32 HasVase__C9FarmHouse(void *);
EC u32 GetFridge__9FarmHouse(void *);
EC u32 GetShelf__9FarmHouse(void *);
EC u32 HasKitchen__C9FarmHouse(void *);
EC u32 HasBathroom__C9FarmHouse(void *);
EC u32 GetRecordPlayer__9FarmHouse(void *);
EC u32 func_0800BD40(void *, u32);
EC void FillMessageTiles(u32, void *, u32);
EC void func_0807A708(void *, u32, void *);
EC void DrawMessageTileStringWithColors(u32, void *, u32, u32, u32, u32, u32);
EC void DrawMessageGlyphWithColors(u32, void *, u32, u32, u32, u32, u32);
EC void Dma3_Copy(void const *, void const *, u32);
EC void Dma3_Fill(u32, void const *, u32);
EC u32 TileHandle_GetTileIndex(void *);
EC void *HardwareContext_GetDisplayRegisters(void *);

EC u8 gUnk_080FD920[];
EC u8 gUnk_080FD940[];
EC u8 gUnk_0810828C[];

EC SECTION(".text.f3_08079A64") void func_08079A64(void * object)
{
    u8 * self = static_cast<u8 *>(object);
    u16 * count = reinterpret_cast<u16 *>(self + 0x850);
    u16 * entries = reinterpret_cast<u16 *>(self + 0x858);
    u8 * farmhouse = *reinterpret_cast<u8 **>(self + 8) + 0x1f4;
    *count = 0;

    if (*reinterpret_cast<u8 *>(self + 0xa57) == 0)
    {
        u16 const * defaults = reinterpret_cast<u16 const *>(gUnk_080FD920);
        for (u32 i = 0; i <= 7; i++)
        {
            entries[static_cast<i16>(*count)] = defaults[i];
            *count += 1;
        }
        if (HasVase__C9FarmHouse(farmhouse) != 0)
        {
            entries[static_cast<i16>(*count)] = 0x4a;
            *count += 1;
        }
        if (GetFridge__9FarmHouse(farmhouse) != 0)
        {
            entries[static_cast<i16>(*count)] = 0x4b;
            *count += 1;
        }
        if (GetShelf__9FarmHouse(farmhouse) != 0)
        {
            entries[static_cast<i16>(*count)] = 0x4c;
            *count += 1;
        }
        if (HasKitchen__C9FarmHouse(farmhouse) != 0)
        {
            entries[static_cast<i16>(*count)] = 0xc;
            *count += 1;
        }
        if (HasBathroom__C9FarmHouse(farmhouse) != 0)
        {
            entries[static_cast<i16>(*count)] = 0x49;
            *count += 1;
        }
        if (GetRecordPlayer__9FarmHouse(farmhouse) != 0)
        {
            entries[static_cast<i16>(*count)] = 0x48;
            *count += 1;
        }
    }
    else
    {
        u8 * storage = *reinterpret_cast<u8 **>(self + 8) + 0x400;
        for (u32 id = 0x4d; id <= 0x88; id++)
        {
            if (func_0800BD40(storage, id) != 0)
            {
                entries[static_cast<i16>(*count)] = static_cast<u16>(id);
                *count += 1;
            }
        }
    }

    // Scroll offset once the list outgrows the visible rows.
    u32 total = static_cast<i16>(*count) + 2;
    if (total > 0xa)
    {
        *reinterpret_cast<u32 *>(self + 0x848) = (total - 0xa) << 0x14;
    }
    else
    {
        *reinterpret_cast<u32 *>(self + 0x848) = 0;
    }

    for (u32 row = 0; row <= 0xa; row++)
    {
        FillMessageTiles(0x0002001c, self + 0x14, 0);
        i32 visible = static_cast<i16>(*reinterpret_cast<u16 *>(self + 0x84e)) + row;
        if (visible > 1 && visible < static_cast<i16>(*count) + 2)
        {
            u32 id = entries[visible - 2];
            u32 entry = reinterpret_cast<u32 const *>(gUnk_0810828C)[id];
            *reinterpret_cast<u32 *>(self + 0xa5c) = entry;
            u32 string = *reinterpret_cast<u32 *>(entry);
            if (string != 0)
            {
                u8 text[0x24] = {};
                func_0807A708(object, string, text);
                DrawMessageTileStringWithColors(0x0002001c, self + 0x14, 0, 0, reinterpret_cast<u32>(text), 0, 1);
            }
        }
        u32 tileRow = ((*reinterpret_cast<u16 *>(self + 0x840) >> 4) + row) & 0xf;
        Dma3_Copy(self + 0x14, reinterpret_cast<const void *>(0x06000c00 + tileRow * 0x700), 0x700);
    }

    u32 tileIndex = TileHandle_GetTileIndex(*reinterpret_cast<void **>(self + 0x824));
    Dma3_Fill(0, reinterpret_cast<const void *>(tileIndex * 0x20 + 0x06010000), 0x700);

    // Small glyph strip; the table has two 12-byte pages selected by the
    // low bit of the mode byte.
    u8 glyphTiles[0x40] = {};
    for (u32 slot = 0; slot <= 0xb; slot++)
    {
        u32 page = *reinterpret_cast<u8 *>(self + 0xa57) & 1;
        u32 glyph = gUnk_080FD940[slot + page * 0xc];
        if (glyph == 0)
        {
            break;
        }
        FillMessageTiles(0x00020001, glyphTiles, 0);
        DrawMessageGlyphWithColors(0x00020001, glyphTiles, 0, 0, glyph, 0, 1);
        tileIndex = TileHandle_GetTileIndex(*reinterpret_cast<void **>(self + 0x824));
        Dma3_Copy(glyphTiles, reinterpret_cast<const void *>((tileIndex + slot * 2) * 0x20 + 0x06010000), 0x40);
    }

    u16 * registers = static_cast<u16 *>(HardwareContext_GetDisplayRegisters(object));
    registers[0] = 0x1e40;
}

#endif

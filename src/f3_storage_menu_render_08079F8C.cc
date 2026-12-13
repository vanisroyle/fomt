#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_08079F8C renders the storage menu list.  It scans the string table
// at object+0xa5c for entries starting with a '<' followed by three digits
// and checks each number with func_0807A2AC, computes the scroll offset at
// object+0x848, records the indices of entries beginning with the two-byte
// marker 0x819a into the vector at object+0xa60, redraws the nine visible
// rows into the tilemap, and uploads the leading glyphs of the first entry
// into the sprite tiles.

EC u32 func_0807A2AC(void *, u32);
EC void func_0807A708(void *, void const *, u8 *);
EC void *HardwareContext_GetDisplayRegisters(void *);
EC void Dma3_Copy(void const *, void const *, u32);
EC void Dma3_Fill(u32, void const *, u32);
EC u32 TileHandle_GetTileIndex(void *);
EC void FillMessageTiles(u32, void *, u32);
EC void DrawMessageTileStringWithColors(u32, void *, u32, u32, u32, u32, u32);
EC void DrawMessageGlyphWithColors(u32, void *, u32, u32, u32, u32, u32);
EC void func_080D3BC0(u32);
EC void *malloc(u32);
EC void free(void *);

static SECTION(".text.f3_08079F8C") void PushIndex08079F8C(u8 * vectorOwner, u32 value)
{
    u8 ** vector = reinterpret_cast<u8 **>(vectorOwner);
    u8 * finish = vector[1];
    if (finish != vector[3])
    {
        if (finish != 0)
        {
            *reinterpret_cast<u32 *>(finish) = value;
        }
        vector[1] = finish + 4;
        return;
    }

    u32 count = (finish - vector[0]) / 4;
    u32 grow = count >= 1 ? count : 1;
    u32 newCount = count + grow;
    u8 * storage = 0;
    u32 bytes = 0;
    if (newCount != 0)
    {
        bytes = newCount * 4;
        storage = static_cast<u8 *>(malloc(bytes));
        if (storage == 0)
        {
            func_080D3BC0(bytes);
        }
    }

    u8 * dst = storage;
    if (finish != vector[0])
    {
        u32 size = finish - vector[0];
        memmove(dst, vector[0], size);
        dst += size;
    }
    for (u32 i = 0; i < grow; i++)
    {
        *reinterpret_cast<u32 *>(dst) = value;
        dst += 4;
    }

    if (vector[0] != 0)
    {
        free(vector[0]);
    }
    vector[0] = storage;
    vector[1] = dst;
    vector[3] = storage + bytes;
}

EC SECTION(".text.f3_08079F8C") void func_08079F8C(void * object)
{
    u8 * self = static_cast<u8 *>(object);
    u8 const *const * strings = *reinterpret_cast<u8 const *const **>(self + 0xa5c);

    // Scan the entries for a '<ddd' numeric escape and test each number.
    u32 scan = 0;
    if (strings[scan] != 0)
    {
        for (;;)
        {
            u8 const * entry = strings[scan];
            if (entry[0] == 0x3c)
            {
                u8 first = entry[1] - 0x30;
                if (first <= 9)
                {
                    u8 digits[3] = {};
                    for (u32 i = 0; i <= 2; i++)
                    {
                        digits[i] = entry[1 + i] - 0x30;
                    }
                    u32 number = digits[0] * 100 + digits[1] * 10 + digits[2];
                    if (func_0807A2AC(object, number) == 1)
                    {
                        break;
                    }
                }
            }
            scan = static_cast<u16>(scan + 1);
            if (strings[scan] == 0)
            {
                break;
            }
        }
    }

    i16 count = static_cast<u16>(scan) - 1;
    if (count + 2 <= 0xa)
    {
        *reinterpret_cast<u32 *>(self + 0x848) = 0;
    }
    else
    {
        *reinterpret_cast<u32 *>(self + 0x848) = static_cast<u32>(count + 2 - 0xa) << 0x14;
    }

    // Reset the index vector and record entries with the 0x819a marker.
    u8 * vector = self + 0xa60;
    *reinterpret_cast<u32 *>(vector + 4) = *reinterpret_cast<u32 *>(vector);
    for (i32 row = 0; row < count; row++)
    {
        u8 const * entry = strings[row + 1];
        u32 marker = (entry[0] << 8) | entry[1];
        if (marker == 0x819a)
        {
            PushIndex08079F8C(vector, row);
        }
    }

    // Redraw the nine visible rows.
    Dma3_Fill(0, reinterpret_cast<const void *>(0x06000c00), 0xe00);
    u8 text[0x20];
    for (u32 row = 0; row <= 8; row++)
    {
        FillMessageTiles(0x0002001c, self + 0x14, 0);
        if (static_cast<i32>(row) < count)
        {
            u8 const * entry = strings[row + 1];
            if (entry != 0)
            {
                func_0807A708(object, entry, text);
                DrawMessageTileStringWithColors(0x0002001c, self + 0x14, 0, 0, reinterpret_cast<u32>(text), 0, 1);
            }
        }
        Dma3_Copy(self + 0x14, reinterpret_cast<const void *>(0x06001a00 + row * 0x700), 0x700);
    }

    // Upload the leading glyphs of the first entry as sprite tiles.
    u8 * handleOwner = self + 0x820;
    u32 tileIndex = TileHandle_GetTileIndex(*reinterpret_cast<void **>(handleOwner + 4));
    Dma3_Fill(0, reinterpret_cast<const void *>(tileIndex * 0x20 + 0x06010000), 0x700);

    u8 const * first = strings[0];
    if (first != 0)
    {
        func_0807A708(object, first, text);
        u8 glyphTiles[0x40] = {};
        for (u32 slot = 0; slot <= 0x1b; slot++)
        {
            u8 glyph = text[slot];
            if (glyph == 0)
            {
                break;
            }
            FillMessageTiles(0x00020001, glyphTiles, 0);
            DrawMessageGlyphWithColors(0x00020001, glyphTiles, 0, 0, glyph, 0, 1);
            tileIndex = TileHandle_GetTileIndex(*reinterpret_cast<void **>(handleOwner + 4));
            Dma3_Copy(glyphTiles, reinterpret_cast<const void *>((tileIndex + slot * 2) * 0x20 + 0x06010000), 0x40);
        }
    }

    u16 * registers = static_cast<u16 *>(HardwareContext_GetDisplayRegisters(object));
    registers[0] = 0x1e40;
}

#endif

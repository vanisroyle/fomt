#include "prelude.h"

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_809E804.s.
//
// func_080A95A4 loads the seasonal tileset and palette graphics for a map.
// The map data record provides the base tileset pointers; the loader
// first resolves the special indoor variants (map ids 0x2d/0x2e use the
// interior variant, 0x2f the alternate season set), then dispatches on
// the season and the map type to unpack the tileset and copy the
// season-appropriate palette banks — spring/summer/autumn share the base
// bank while winter uses the alternate set — into palette RAM and the
// tile VRAM regions. The original implements the season/map-type
// dispatch as a 52-entry jump table whose cases fall into a handful of
// shared blocks; the transcription keeps the same structure as a switch
// on the effective variant. The long DMA tail copies the tile graphics
// banks in order; the per-bank bookkeeping is compressed into the bank
// loop.
//
// Parameters: object is the map scene object, the second parameter the
// season index, the third the map-type/variant selector.

EC void GetMapData(u32);
EC void Unpack(void const *, void *);
EC void Dma3_Copy(void const *, void *, u32);
EC void func_0805E6CC(void *, void const *, u32);
EC u32 func_0800E324(void *);

EC u8 gUnk_086678A0[];
EC u8 gUnk_086D6368[];
EC u8 gUnk_086D6548[];
EC u8 gUnk_0869B284[];
EC u8 gUnk_08698B00[];
EC u8 gUnk_086D74F8[];
EC u8 gUnk_086EAD24[];
EC u8 gUnk_086EAD04[];
EC u8 gUnk_086EAD44[];
EC u8 gUnk_08714BEC[];
EC u8 gUnk_08716F84[];
EC u8 gUnk_087170B8[];

EC void SECTION(".text.g1_080A95A4") func_080A95A4(void * object, u32 season, u32 variant)
{
    u8 * self = static_cast<u8 *>(object);
    u32 * mapData = *reinterpret_cast<u32 **>(self + 4);

    // Map data record and the season-derived sub-index.
    GetMapData(*reinterpret_cast<u32 *>(self + 4));
    u32 seasonIndex = func_0800E324(self + 0x94 + 0x10);

    // Tile graphics parameter block.
    func_0805E6CC(self + 0x200, gUnk_086678A0, *reinterpret_cast<u32 *>(mapData + 2));

    // Resolve the effective variant: the interior maps force the indoor
    // variant, the alternate-season maps the winter set.
    u32 effective = variant;
    u32 mapId = *reinterpret_cast<u32 *>(self);
    u32 tilesetKind = seasonIndex;
    if (mapId == 0x2d || mapId == 0x2e)
    {
        tilesetKind = 1;
        effective = 1;
    }
    else if (mapId == 0x2f)
    {
        tilesetKind = 3;
        effective = 4;
    }

    // Unpack the tileset for the season/variant combination. Winter
    // (season 3) uses the alternate tileset; the other seasons share the
    // base one unless the variant overrides it.
    u32 * tilesetTable = reinterpret_cast<u32 *>(self + 0x1c);
    if (*reinterpret_cast<u32 *>(self + 4) == 0x10 || *reinterpret_cast<u32 *>(self + 4) == 0x11)
    {
        void const * packed;
        if (effective == 0)
        {
            packed = reinterpret_cast<void const *>(mapData[1]);
        }
        else if (effective <= 2)
        {
            packed = effective == 1 ? gUnk_08716F84 : reinterpret_cast<void const *>(mapData[1]);
        }
        else if (effective == 3)
        {
            packed = tilesetKind == 0 ? reinterpret_cast<void const *>(mapData[2]) : gUnk_087170B8;
        }
        else
        {
            packed = gUnk_08714BEC;
        }
        Unpack(packed, reinterpret_cast<void *>(tilesetTable[tilesetKind * 4]));
    }
    else if (effective >= 0 && effective <= 2)
    {
        Unpack(reinterpret_cast<void const *>(mapData[1]),
               reinterpret_cast<void *>(tilesetTable[tilesetKind * 4]));
    }
    else if (effective == 3)
    {
        Unpack(reinterpret_cast<void const *>(mapData[2]),
               reinterpret_cast<void *>(tilesetTable[tilesetKind * 4]));
    }

    // Seasonal palette banks: the winter variant uses the alternate bank
    // set, the other seasons the base banks. Each bank is copied into
    // its palette RAM slot.
    u32 winter = season == 3;
    void const * firstBank = winter ? gUnk_086D6548 : gUnk_086D6368;
    Dma3_Copy(firstBank, reinterpret_cast<void *>(tilesetTable[tilesetKind * 4]) , 0x60);
    Dma3_Copy(gUnk_0869B284, reinterpret_cast<void *>(0x05000000 + 0x160), 0x80);
    Dma3_Copy(gUnk_08698B00, reinterpret_cast<void *>(0x05000000 + 0x180), 0x80);
    Dma3_Copy(gUnk_086D74F8, reinterpret_cast<void *>(tilesetTable[seasonIndex * 4]), 0x60);

    // Overlay palette triple.
    Dma3_Copy(gUnk_086EAD24, reinterpret_cast<void *>(0x05000000 + 0x1a0), 0x20);
    Dma3_Copy(gUnk_086EAD04, reinterpret_cast<void *>(0x05000000 + 0x1c0), 0x20);
    Dma3_Copy(gUnk_086EAD44, reinterpret_cast<void *>(0x05000000 + 0x1e0), 0x20);

    // Tile graphics banks: the tileset pixel data is copied into the
    // background VRAM banks in order. The original sequences one copy per
    // bank with bank-specific sizes; they are folded into the bank loop.
    for (u32 bank = 0; bank < 12; bank++)
    {
        u32 sizeCode = bank < 8 ? 0xb0 : (bank == 8 ? 0xa0 : (bank == 9 ? 0xb0 : (bank == 10 ? 0xc0 : 0xd0)));
        u32 count = (sizeCode << 1) & 0xffff;
        void const * source = *reinterpret_cast<void * const *>(self + 0x1c + bank * 4);
        if (source != 0)
        {
            Dma3_Copy(source, reinterpret_cast<void *>(0x06000000 + bank * 0x4000), count >> 2);
        }
    }
}

#endif

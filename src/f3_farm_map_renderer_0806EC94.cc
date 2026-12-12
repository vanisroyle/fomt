#include "prelude.h"

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_0806EC94 renders the farm map: it picks the normal or winter graphic
// set by season, unpacks the tileset, draws the ground tilemap entries for
// the 25x43 tile area (type 1/2 obstacle tiles and the grass/flower overlay
// table), then overlays the farmhouse, coop and barn building graphics
// selected by their upgrade levels, and finally the doghouse, mailbox and
// window style tiles.

EC u32 func_0800E324(void *);
EC void Unpack(void const *, void const *);
EC void Dma3_Copy(void const *, void const *, u32);
EC void func_0806EB70(void *, u32, void const *);
EC void func_0806EC28(void *, u32, u32, u32, u32, u32, u32);
EC void func_080700B8(void *, u32, u32, u32, u32, u32, u32);
EC u32 GetUpgradeLevel__C9FarmHouse(void *);
EC u32 GetUpgradeLevel__C4Coop(void *);
EC u32 GetUpgradeLevel__C4Barn(void *);
EC u32 GetDoghouseStyle__C9FarmHouse(void *);
EC u32 GetMailboxStyle__C9FarmHouse(void *);
EC u32 GetWindowStyle__C9FarmHouse(void *);

EC u8 gUnk_085275D0[];
EC u8 gUnk_0852AA6C[];
EC u8 gUnk_08529794[];
EC u8 gUnk_0852CA40[];
EC u8 gUnk_08527238[];
EC u8 gUnk_0852A6D8[];
EC u8 gUnk_08527348[];
EC u8 gUnk_0852A7EC[];
EC u8 gUnk_08527520[];
EC u8 gUnk_0852A9BC[];
EC u16 gUnk_080FBDA4[];
EC u8 gUnk_080FBDF4[];
EC u8 gUnk_080FBE24[];
EC u8 gUnk_080FBE44[];
EC u8 gUnk_08529994[];
EC u8 gUnk_0852CC40[];
EC u8 gUnk_080FBE64[];
EC u8 gUnk_08529BA8[];
EC u8 gUnk_0852CE54[];
EC u8 gUnk_080FBE67[];
EC u8 gUnk_08529DA4[];
EC u8 gUnk_0852D050[];

EC SECTION(".text.f3_0806EC94") void func_0806EC94(void * object)
{
    u8 * self = static_cast<u8 *>(object);
    u8 * gameState = *reinterpret_cast<u8 **>(self + 8);
    u32 winter = func_0800E324(gameState + 0x10) == 3 ? 1 : 0;

    const void * tiles = winter != 0 ? static_cast<const void *>(gUnk_0852AA6C) : static_cast<const void *>(gUnk_085275D0);
    Unpack(tiles, reinterpret_cast<const void *>(0x06000000));
    const void * palette = winter != 0 ? static_cast<const void *>(gUnk_0852CA40) : static_cast<const void *>(gUnk_08529794);
    Dma3_Copy(palette, reinterpret_cast<const void *>(0x05000000), 0x200);
    const void * table1 = winter != 0 ? static_cast<const void *>(gUnk_0852A6D8) : static_cast<const void *>(gUnk_08527238);
    func_0806EB70(object, 0x1c, table1);
    const void * table2 = winter != 0 ? static_cast<const void *>(gUnk_0852A7EC) : static_cast<const void *>(gUnk_08527348);
    func_0806EB70(object, 0x18, table2);
    const void * table3 = winter != 0 ? static_cast<const void *>(gUnk_0852A9BC) : static_cast<const void *>(gUnk_08527520);
    func_0806EB70(object, 0x14, table3);

    // Ground tilemap: 25 rows of 43 packed u32 entries at object+8+0x9dc.
    u32 * rows = reinterpret_cast<u32 *>(gameState + 0x9dc);
    for (u32 row = 0; row <= 0x18; row++)
    {
        u32 tileRow = row + 0xb;
        u32 blockPair = (tileRow >> 5) * 2;
        u32 rowBase = ((tileRow & 0x1f) << 6) + 0x06000000;
        u32 * entry = rows + row * 0x2b;
        for (u32 col = 0; col <= 0x2a; col++)
        {
            u32 tileCol = col + 0x11;
            u32 packed = entry[0];
            u32 type = (packed << 0x1e) >> 0x1e;
            if (type == 1 || type == 2)
            {
                u32 address = (((tileCol >> 5) + blockPair + 0x1c) << 0xb) + rowBase + ((tileCol & 0x1f) << 1);
                *reinterpret_cast<u16 *>(address) = type == 1 ? 0x9186 : 0x9187;
            }
            u32 grassKind = (packed << 0x14) >> 0x1c;
            if (grassKind >= 1 && grassKind <= 8)
            {
                u32 index = (packed << 0x18) >> 0x1a;
                if (index <= 0x26)
                {
                    u32 address = (((tileCol >> 5) + blockPair + 0x18) << 0xb) + rowBase + ((tileCol & 0x1f) << 1);
                    *reinterpret_cast<u16 *>(address) = gUnk_080FBDA4[index];
                }
            }
            entry++;
        }
    }

    // Building overlays selected by upgrade level; each 16-byte table entry
    // holds the normal/winter tile words, position hwords and size bytes.
    u8 * farmhouse = reinterpret_cast<u8 *>(gameState + 0x1f4);
    u32 level = GetUpgradeLevel__C9FarmHouse(farmhouse);
    u8 const * info = gUnk_080FBDF4 + level * 0x10;
    func_0806EC28(object, 0x18, *reinterpret_cast<const u16 *>(info + 8), *reinterpret_cast<const u16 *>(info + 0xa), info[0xc], info[0xd], *reinterpret_cast<const u32 *>(info + winter * 4));

    u8 * coop = reinterpret_cast<u8 *>(gameState + 0x410);
    level = GetUpgradeLevel__C4Coop(coop);
    info = gUnk_080FBE24 + level * 0x10;
    func_0806EC28(object, 0x18, *reinterpret_cast<const u16 *>(info + 8), *reinterpret_cast<const u16 *>(info + 0xa), info[0xc], info[0xd], *reinterpret_cast<const u32 *>(info + winter * 4));

    u8 * barn = reinterpret_cast<u8 *>(gameState + 0x5f0);
    level = GetUpgradeLevel__C4Barn(barn);
    info = gUnk_080FBE44 + level * 0x10;
    func_0806EC28(object, 0x18, *reinterpret_cast<const u16 *>(info + 8), *reinterpret_cast<const u16 *>(info + 0xa), info[0xc], info[0xd], *reinterpret_cast<const u32 *>(info + winter * 4));

    // Doghouse, mailbox and window style tiles.
    u32 style = GetDoghouseStyle__C9FarmHouse(farmhouse);
    u8 const * sheet = winter != 0 ? gUnk_0852CC40 : gUnk_08529994;
    u32 count = *reinterpret_cast<const u16 *>(sheet);
    Dma3_Copy(sheet + 4 + count * style * 0x20, reinterpret_cast<const void *>(0x060002c0), count * 0x20);
    func_080700B8(object, 0x14, 0x18, 3, 2, 2, gUnk_080FBE64[style]);

    style = GetMailboxStyle__C9FarmHouse(farmhouse);
    sheet = winter != 0 ? gUnk_0852CE54 : gUnk_08529BA8;
    count = *reinterpret_cast<const u16 *>(sheet);
    Dma3_Copy(sheet + 4 + count * style * 0x20, reinterpret_cast<const void *>(0x06000340), count * 0x20);
    func_080700B8(object, 0x14, 0x11, 3, 1, 2, gUnk_080FBE67[style + winter * 3]);

    sheet = winter != 0 ? gUnk_0852D050 : gUnk_08529DA4;
    style = GetWindowStyle__C9FarmHouse(farmhouse);
    count = *reinterpret_cast<const u16 *>(sheet);
    Dma3_Copy(sheet + 4 + count * style * 0x20, reinterpret_cast<const void *>(0x06000000), count * 0x20);
}

#endif

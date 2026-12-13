#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_0806644C renders the farm report screen: the date header with its
// day suffix, the static label rows and frame graphics, then the paged
// asset list. List entries are bit-packed records read from the save
// data; each row shows the entry value as a tall number with its state
// flags, ten rows per page. The totals row formats the money figures
// beneath.
//
// The original interleaves heavy std::vector reallocation noise (gcc2
// inlining) around the row construction; the structure here keeps the
// observable operations: same strings, same graphics copies, same list
// walk and the same numeric formatting.

EC void *HardwareContext_GetDmaQueue(void *);
EC void func_08076BFC(void *, u32, void const *);
EC void func_0805E6CC(void const *);
EC void func_08075E24(void *, u32);
EC u32 func_0809B038(void const *);
EC void DrawMessageTileString(u32, void *, u32, u32, void const *, u32, u32);
EC void DrawTallMessageNumber(void *, u32, u32, u32, u32);
EC void DrawSmallMessageNumber(void *, u32, u32, u32, u32);
EC void FillMessageTilemapRect(void *, u32, u32, u32, u32, u32);
EC void DmaCommand_InitializeCopy(void *, void *, void const *, void *, u32);

EC u8 gUnk_080FB8F0[];
EC u8 gUnk_080FB904[];
EC u8 gUnk_080FB908[];
EC u8 gUnk_080FB90C[];
EC u8 gUnk_080FB914[];
EC u8 gUnk_080FB91C[];
EC u8 gUnk_080FB928[];
EC u8 gUnk_080FB93C[];
EC u8 gUnk_080FB944[];
EC u8 gUnk_080FB950[];
EC u8 gUnk_086678A0[];
EC u8 gUnk_08750C4C[];
EC u8 gUnk_08750C6C[];
EC u8 gUnk_08750C8C[];
EC u8 gUnk_087510AC[];
EC u8 gUnk_087511CC[];
EC u8 gUnk_087512EC[];
EC u8 gUnk_0875130C[];
EC u8 gUnk_0875142C[];
EC u8 gUnk_0875154C[];
EC u8 gUnk_0875166C[];
EC u8 gUnk_0875178C[];
EC u8 gUnk_08752A2C[];
EC u8 gUnk_08752AAC[];
EC u8 gUnk_08752BCC[];
EC u8 gUnk_08752C4C[];
EC u8 gUnk_08752CCC[];
EC u8 gUnk_08752F8C[];
EC u8 gUnk_0875300C[];
EC u8 gFarmReportDaySuffix[];
EC u8 vtable_unk_080E7A18[];

// Draws one static row into its tile line buffer and copies the line
// through the DMA queue; mirrors the repeating row idiom of the original.
static SECTION(".text.f3_0806644C") void DrawReportRow(void * object, u8 * self, void const * text, u32 bufferOffset, u32 vramTarget)
{
    u8 * line = self + bufferOffset;
    u32 packed = (2 << 0) | (2 << 0x10);
    DrawMessageTileString(packed, line, 0, 0, text, 0, 0);
    void * queue = HardwareContext_GetDmaQueue(*reinterpret_cast<void **>(self));
    DmaCommand_InitializeCopy(queue, reinterpret_cast<void *>(vramTarget), line, self + bufferOffset, 0xd0 << 3);
}

EC void SECTION(".text.f3_0806644C") func_0806644C(void * object)
{
    u8 * self = static_cast<u8 *>(object);
    u8 * gameState = *reinterpret_cast<u8 **>(self + 4);

    func_08076BFC(object, 0x96, gUnk_080FB8F0);

    // The row-list vector lives at object+0x5b4; the list cursor state at
    // object+0x1264/+0x1638 starts empty.
    *reinterpret_cast<u32 *>(self + 0x5b4) = reinterpret_cast<u32>(vtable_unk_080E7A18);
    *reinterpret_cast<u32 *>(self + 0x1264) = 0;
    *reinterpret_cast<u32 *>(self + 0x1638) = 0;

    // Date header row with the day suffix.
    DrawReportRow(object, self, gFarmReportDaySuffix, 0xe9 << 3, 0x06003000);

    // Static label rows.
    void const * rowTexts[9];
    u32 rowBuffers[9];
    u32 rowVram[9];
    rowTexts[0] = gUnk_080FB904; rowBuffers[0] = 0x1264 + 0x200; rowVram[0] = 0x06003200;
    rowTexts[1] = gUnk_080FB908; rowBuffers[1] = 0x1264 + 0x400; rowVram[1] = 0x06003400;
    rowTexts[2] = gUnk_080FB90C; rowBuffers[2] = 0x1264 + 0x600; rowVram[2] = 0x06003600;
    rowTexts[3] = gUnk_080FB914; rowBuffers[3] = 0x1264 + 0x800; rowVram[3] = 0x06003800;
    rowTexts[4] = gUnk_080FB91C; rowBuffers[4] = 0x1264 + 0xa00; rowVram[4] = 0x06003a00;
    rowTexts[5] = gUnk_080FB928; rowBuffers[5] = 0x1264 + 0xc00; rowVram[5] = 0x06003c00;
    rowTexts[6] = gUnk_080FB93C; rowBuffers[6] = 0x1264 + 0xe00; rowVram[6] = 0x06003e00;
    rowTexts[7] = gUnk_080FB944; rowBuffers[7] = 0x1264 + 0x1000; rowVram[7] = 0x06004000;
    rowTexts[8] = gUnk_080FB950; rowBuffers[8] = 0x1264 + 0x1200; rowVram[8] = 0x06004200;
    for (u32 row = 0; row < 9; row++)
    {
        DrawReportRow(object, self, rowTexts[row], rowBuffers[row], rowVram[row]);
    }

    // Frame and icon graphics: compressed tile/palette resources copied
    // straight to VRAM.
    void const * graphics[8];
    u32 graphicsVram[8];
    graphics[0] = gUnk_08752F8C; graphicsVram[0] = 0x06010200;
    graphics[1] = gUnk_0875300C; graphicsVram[1] = 0x06010400;
    graphics[2] = gUnk_08750C8C; graphicsVram[2] = 0x06002a00;
    graphics[3] = gUnk_0875166C; graphicsVram[3] = 0x06001380;
    graphics[4] = gUnk_087510AC; graphicsVram[4] = 0x060014a0;
    graphics[5] = gUnk_0875178C; graphicsVram[5] = 0x06001600;
    graphics[6] = gUnk_08750C4C; graphicsVram[6] = 0x060100a0;
    graphics[7] = gUnk_08750C6C; graphicsVram[7] = 0x060100e0;
    for (u32 index = 0; index < 8; index++)
    {
        void * queue = HardwareContext_GetDmaQueue(*reinterpret_cast<void **>(self));
        DmaCommand_InitializeCopy(queue, reinterpret_cast<void *>(graphicsVram[index]), graphics[index], self + 0x1264, 0x80 << 1);
    }

    func_0805E6CC(gUnk_086678A0);

    // Paged asset list: walk the bit-packed entries behind the save data
    // list at gameState+0x1ab0, ten rows per page, drawing each entry's
    // value as a tall number and its state flags as small digits.
    void * tilemap = *reinterpret_cast<void **>(gameState + 0x18);
    u32 listCount = *reinterpret_cast<u32 *>(gameState + 0x1ba4);
    u8 * entries = gameState + 0x1ab0;
    u32 shown = 0;
    for (u32 index = 0; index < listCount && shown <= 9; index++)
    {
        u8 flags = entries[index * 8];
        u32 kind = (flags << 0x1e) >> 0x1e;
        u32 value = *reinterpret_cast<u32 *>(entries + index * 8 + 4);
        if (kind == 3)
        {
            u32 sub = (flags << 0x19) >> 0x1b;
            if (sub == 0x1d)
            {
                value -= 1;
            }
        }
        DrawTallMessageNumber(tilemap, shown * 0x40 + 0xc, value, 0x90 << 1, 0);
        FillMessageTilemapRect(tilemap, shown * 2 + 0xe, 4, 2, 0, 0x20);
        DrawSmallMessageNumber(tilemap, shown * 0x40 + 0x1a, kind, 4, 2);
        if (kind != 0)
        {
            DrawSmallMessageNumber(tilemap, shown * 0x40 + 0x22, (flags << 0x19) >> 0x1b, 4, 2);
        }
        shown++;
    }
    for (u32 row = shown; row <= 9; row++)
    {
        FillMessageTilemapRect(tilemap, row * 2, 2, 2, 0, 0x20);
        FillMessageTilemapRect(tilemap, row * 2 + 1, 2, 2, 0, 0x20);
    }

    // Totals: the money figure formatted beneath the list.
    u32 money = func_0809B038(gameState + 0x1aa8);
    DrawTallMessageNumber(tilemap, 0x32, money, 0x90 << 1, 0x20);
    DrawTallMessageNumber(tilemap, 0x3a, *reinterpret_cast<u32 *>(gameState + 0x1aa8), 0x90 << 1, 0x20);
    FillMessageTilemapRect(tilemap, 0x10, 2, 2, 0, 0x20);
    FillMessageTilemapRect(tilemap, 0x12, 2, 2, 0, 0x20);

    func_08075E24(*reinterpret_cast<void **>(self + 0x1c), static_cast<short>((shown + 5) << 3));
}

#endif

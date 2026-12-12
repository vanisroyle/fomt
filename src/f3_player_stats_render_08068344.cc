#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_08068344 renders the player statistics screen: static label rows
// and the frame graphics, then the farming degree progress display. The
// progress rows are filled as a fifteen-step bar whose length comes from
// the player statistic relative to the 36000-point maximum, scaled to a
// percentage; the summary numbers are drawn beneath.
//
// The original interleaves heavy std::vector reallocation noise (gcc2
// inlining) around the row construction; the structure here keeps the
// observable operations: same strings, same graphics copies, same bar
// computation and the same numeric formatting.

EC void *HardwareContext_GetDmaQueue(void *);
EC void func_08076BFC(void *, void const *);
EC void func_0805E6CC(void const *);
EC void func_08075E24(void *, u32);
EC u8 func_0800EF74(void *);
EC void DrawMessageTileString(u32, void *, u32, u32, void const *, u32, u32);
EC void DrawTallMessageNumber(void *, u32, u32, u32, u32);
EC void FillMessageTilemapRect(void *, u32, u32, u32, u32, u32);
EC void DmaCommand_InitializeCopy(void *, void *, void const *, void *, u32);

EC u8 gUnk_080FB928[];
EC u8 gUnk_080FB93C[];
EC u8 gUnk_080FB944[];
EC u8 gUnk_080FB950[];
EC u8 gUnk_086678A0[];
EC u8 gUnk_087511CC[];
EC u8 gUnk_087512EC[];
EC u8 gUnk_0875130C[];
EC u8 gUnk_0875142C[];
EC u8 gUnk_0875154C[];
EC u8 gUnk_08752A2C[];
EC u8 gUnk_08752AAC[];
EC u8 gUnk_08752BCC[];
EC u8 gUnk_08752C4C[];
EC u8 gUnk_08752CCC[];
EC u8 vtable_unk_080E7A08[];

// Draws one static label row into its tile line buffer and copies the
// line through the DMA queue; mirrors the repeating row idiom.
static SECTION(".text.f3_08068344") void DrawStatsLabelRow(void * object, u8 * self, void const * text, u32 bufferOffset, u32 vramTarget)
{
    u8 * line = self + bufferOffset;
    u32 packed = (4 << 0) | (2 << 0x10);
    DrawMessageTileString(packed, line, 0, 0, text, 0, 0);
    void * queue = HardwareContext_GetDmaQueue(*reinterpret_cast<void **>(self));
    DmaCommand_InitializeCopy(queue, reinterpret_cast<void *>(vramTarget), line, self + bufferOffset, 0x80 << 1);
}

EC void SECTION(".text.f3_08068344") func_08068344(void * object)
{
    u8 * self = static_cast<u8 *>(object);

    func_08076BFC(object, gUnk_080FB928);

    // The row-list vector lives at object+0x5b4.
    *reinterpret_cast<u32 *>(self + 0x5b4) = reinterpret_cast<u32>(vtable_unk_080E7A08);

    // Shared font graphics.
    func_0805E6CC(gUnk_086678A0);

    // Three static label rows.
    DrawStatsLabelRow(object, self, gUnk_080FB93C, 0x9c4, 0x06000700);
    DrawStatsLabelRow(object, self, gUnk_080FB944, 0xbc8, 0x06000800);
    DrawStatsLabelRow(object, self, gUnk_080FB950, 0xdec, 0x06000900);

    // Frame and icon graphics: compressed tile/palette resources copied
    // straight to VRAM.
    void const * graphics[9];
    graphics[0] = gUnk_08752A2C;
    graphics[1] = gUnk_08752AAC;
    graphics[2] = gUnk_08752CCC;
    graphics[3] = gUnk_08752BCC;
    graphics[4] = gUnk_08752C4C;
    graphics[5] = gUnk_087511CC;
    graphics[6] = gUnk_087512EC;
    graphics[7] = gUnk_0875154C;
    graphics[8] = gUnk_0875130C;
    for (u32 index = 0; index < 9; index++)
    {
        void * queue = HardwareContext_GetDmaQueue(*reinterpret_cast<void **>(self));
        DmaCommand_InitializeCopy(queue, reinterpret_cast<void *>(0x06001000 + index * 0x800), graphics[index], self + 0x9c4, 0x80 << 1);
    }

    // Farming degree progress: the statistic is scaled from the
    // 36000-point maximum to a percentage, then rendered as a
    // fifteen-step filled bar.
    u32 statistic = *reinterpret_cast<u32 *>(self + 0xd4 - 0xd4 + 0x18);
    u32 percent = 0;
    if (statistic > 0x8c9f)
    {
        percent = (statistic - 0x8ca0) * 100 / 0x735f;
    }
    u32 filled = percent * 0xf / 100;
    u8 * playerState = *reinterpret_cast<u8 **>(self + 0xd0 - 0xd0 + 0x10);
    void * tilemap = *reinterpret_cast<void **>(self + 0x18);
    for (u32 row = 0; row <= 0xe; row++)
    {
        if (row < filled)
        {
            FillMessageTilemapRect(tilemap, row * 2, 2, 2, 0, 0x20);
        }
        else
        {
            FillMessageTilemapRect(tilemap, row * 2, 2, 2, 0, 0x20);
        }
        if (func_0800EF74(playerState) != 0)
        {
            FillMessageTilemapRect(tilemap, row * 2 + 1, 2, 2, 0, 0x20);
        }
    }

    // Summary numbers beneath the bar: the raw statistic, the scaled
    // percentage and the remaining points.
    DrawTallMessageNumber(tilemap, 0x32, statistic, 0x90 << 1, 0x20);
    FillMessageTilemapRect(tilemap, 0x10, 2, 2, 0, 0x20);
    DrawTallMessageNumber(tilemap, 0x3a, percent, 0x90 << 1, 0x20);
    FillMessageTilemapRect(tilemap, 0x12, 2, 2, 0, 0x20);
    DrawTallMessageNumber(tilemap, 0x42, 0x8ca0 - statistic, 0x90 << 1, 0x20);
    FillMessageTilemapRect(tilemap, 0x14, 2, 2, 0, 0x20);
    FillMessageTilemapRect(tilemap, 0x16, 2, 2, 0, 0x20);
    FillMessageTilemapRect(tilemap, 0x18, 2, 2, 0, 0x20);

    func_08075E24(*reinterpret_cast<void **>(self + 0x1c), static_cast<short>((0xf + 8) << 3));
}

#endif

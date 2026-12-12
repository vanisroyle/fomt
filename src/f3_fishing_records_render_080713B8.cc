#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_080713B8 renders the fishing records screen: seven static column
// header rows drawn into the tile line buffers and copied to VRAM, then
// the caught-fish list. Each caught fish row shows the king-fish icon
// when the record qualifies, the fish name, the longest length split
// into tens and ones digits, and the total catch count. Fish with a zero
// catch count are skipped.
//
// The original interleaves heavy std::vector reallocation noise (gcc2
// inlining) around the row construction; the structure here keeps the
// observable operations: same strings, same tile buffers, same DMA
// copies, same numeric formatting.

EC void *HardwareContext_GetDmaQueue(void *);
EC void func_08070C24(void *, u32, void const *);
EC void func_0805E6CC(void const *);
EC void DrawMessageTileString(u32, void *, u32, u32, void const *, u32, u32);
EC void DrawTallMessageNumber(void *, u32, u32, u32, u32);
EC void FillMessageTilemapRect(void *, u32, u32, u32, u32, u32);
EC void DmaCommand_InitializeCopy(void *, void *, void const *, void *, u32);
EC u32 GetFishingCatchCount(void const *, u32);
EC u32 GetKingFishIconId(void const *, u32);
EC u16 GetFishingCatchName(void const *, u32);
EC u32 GetLongestFishLength(void const *, u32);

EC u8 gUnk_080FBE8C[];
EC u8 gUnk_080FBE90[];
EC u8 gUnk_080FBE9C[];
EC u8 gUnk_080FBEA4[];
EC u8 gUnk_080FBEB4[];
EC u8 gUnk_080FBEC0[];
EC u8 gUnk_080FBEC8[];
EC u8 gUnk_080FBECC[];
EC u8 gUnk_080FBED4[];
EC u8 gUnk_086678A0[];
EC u8 vtable_unk_080E7B0C[];

EC void SECTION(".text.f3_080713B8") func_080713B8(void * object)
{
    u8 * self = static_cast<u8 *>(object);

    func_08070C24(object, 0x1a1, gUnk_080FBE90);

    // The catch-list vector lives at object+0x5b4.
    *reinterpret_cast<u32 *>(self + 0x5b4) = reinterpret_cast<u32>(vtable_unk_080E7B0C);

    // Seven static column header rows: draw the label into its tile line
    // buffer and copy the line to its VRAM target.
    void const * headerTexts[7];
    u32 headerBuffers[7];
    u32 headerVram[7];
    headerTexts[0] = gUnk_080FBE9C; headerBuffers[0] = 0x427c; headerVram[0] = 0x06000700;
    headerTexts[1] = gUnk_080FBEA4; headerBuffers[1] = 0x4684; headerVram[1] = 0x06000800;
    headerTexts[2] = gUnk_080FBEB4; headerBuffers[2] = 0x4888; headerVram[2] = 0x06000b00;
    headerTexts[3] = gUnk_080FBEC0; headerBuffers[3] = 0x498c; headerVram[3] = 0x06000d00;
    headerTexts[4] = gUnk_080FBEC8; headerBuffers[4] = 0x4a10; headerVram[4] = 0x06000e00;
    headerTexts[5] = gUnk_080FBECC; headerBuffers[5] = 0x4b14; headerVram[5] = 0x06000e80;
    headerTexts[6] = gUnk_080FBE8C; headerBuffers[6] = 0x427c + 6 * 0x98; headerVram[6] = 0x06000f80;
    for (u32 row = 0; row < 7; row++)
    {
        u8 * line = self + headerBuffers[row];
        u32 packed = (4 << 0) | (2 << 0x10);
        DrawMessageTileString(packed, line, 0, 0, headerTexts[row], 0, 0);
        void * queue = HardwareContext_GetDmaQueue(*reinterpret_cast<void **>(self));
        DmaCommand_InitializeCopy(queue, reinterpret_cast<void *>(headerVram[row]), line, self + headerBuffers[row], 0x80 << 1);
    }

    // Load the shared font/icon graphics resource.
    func_0805E6CC(gUnk_086678A0);

    // Caught-fish rows: walk the catch records, skip species never
    // caught, and render up to 0x3a rows of name, longest length and
    // catch count.
    void * records = *reinterpret_cast<void **>(self + 0x594);
    u32 drawn = 0;
    for (u32 fish = 0; fish <= 0x34; fish++)
    {
        if (GetFishingCatchCount(records, fish) == 0)
        {
            continue;
        }
        if (drawn > 0x3a)
        {
            break;
        }

        u8 * rowBase = self + 0x1a5c + drawn * 0x84;

        // King-fish icon for qualifying records.
        u32 icon = GetKingFishIconId(records, fish);
        if (icon != 0xffff)
        {
            *reinterpret_cast<u16 *>(rowBase) = static_cast<u16>(icon);
        }

        // Fish name into the row text buffer.
        u16 nameId = GetFishingCatchName(records, fish);
        strcpy(reinterpret_cast<char *>(rowBase + 4), reinterpret_cast<char const *>(gUnk_080FBED4) + nameId);

        FillMessageTilemapRect(*reinterpret_cast<void **>(self + 0x5a4), drawn * 2, 2, 2, 0, 0x20);

        // Longest length: ones digit then tens digit.
        u32 length = GetLongestFishLength(records, fish);
        u32 ones = length % 10;
        u32 tens = length / 10;
        DrawTallMessageNumber(*reinterpret_cast<void **>(self + 0x5a4), drawn * 0x40 + 0x32, ones, 0xa0, 0x20);
        FillMessageTilemapRect(*reinterpret_cast<void **>(self + 0x5a4), drawn * 2 + 1, 2, 2, 0, 0x20);
        DrawTallMessageNumber(*reinterpret_cast<void **>(self + 0x5a4), drawn * 0x40 + 0x2c, tens, 0xa0, 0x20);
        FillMessageTilemapRect(*reinterpret_cast<void **>(self + 0x5a4), drawn * 2, 2, 2, 0, 0x20);

        // Total catch count.
        u32 count = GetFishingCatchCount(records, fish);
        DrawTallMessageNumber(*reinterpret_cast<void **>(self + 0x5a4), drawn * 0x40 + 0x3a, count, 0xa0, 0x20);
        FillMessageTilemapRect(*reinterpret_cast<void **>(self + 0x5a4), drawn * 2, 2, 2, 0, 0x20);

        drawn++;
    }
}

#endif

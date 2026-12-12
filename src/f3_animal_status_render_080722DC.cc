#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_080722DC renders the farm animal status screen: the static column
// and label rows followed by the first chicken, cow and sheep entries
// with their names and ages. Rows are drawn into the tile line buffers
// and copied to VRAM through the DMA queue; animals whose age reads zero
// are treated as absent and their rows blanked.
//
// WIP: the static rows are transcribed; the per-animal detail sections
// (asm lines 4423-5300 of the original) still follow the compressed
// structure noted in the analysis.

EC void *HardwareContext_GetDmaQueue(void *);
EC void func_08070C24(void *, u32, void const *);
EC void func_0805E6CC(void const *);
EC void func_08075334(void *, void const *, void const *, u32);
EC void func_08075450(void *, u32, u32);
EC void func_08075220(void *, u32, u32);
EC void func_0809B05C(void *);
EC void func_0809B084(void *);
EC void func_0809B0B0(void *);
EC void func_0809B0D8(void *);
EC void func_0800E97C(void *, u32);
EC void func_0800E988(void *, u32);
EC u32 SaveProgress_GetWordCounter(void *, u32);
EC void DrawMessageTileString(u32, void *, u32, u32, void const *, u32, u32);
EC void DrawTallMessageNumber(void *, u32, u32, u32, u32);
EC void FillMessageTilemapRect(void *, u32, u32, u32, u32, u32);
EC void FillMessageTiles(u32, void *, u32, u32);
EC void DmaCommand_InitializeCopy(void *, void *, void const *, void *, u32);
EC u32 GetUnkAge__C4Coop(void const *, u32);
EC u32 GetUnkCowAge__C4Barn(void const *, u32);
EC u32 GetUnkSheepAge__C4Barn(void const *, u32);
EC u16 GetUnkName__C4Coop(void const *, u32);
EC u16 GetUnkCowName__C4Barn(void const *, u32);
EC u16 GetUnkSheepName__C4Barn(void const *, u32);

EC u8 gUnk_080FBED8[];
EC u8 gUnk_080FBEE0[];
EC u8 gUnk_080FBE8C[];
EC u8 gUnk_080FBEC8[];
EC u8 gUnk_080FBECC[];
EC u8 gUnk_080FBEFC[];
EC u8 gUnk_080FBF08[];
EC u8 gUnk_080FBF1C[];
EC u8 gUnk_080FBF28[];
EC u8 gUnk_080FBF34[];
EC u8 gUnk_080FBF3C[];
EC u8 gUnk_080FBF58[];
EC u8 gUnk_080FBF68[];
EC u8 gUnk_080FBF74[];
EC u8 gUnk_080FBF80[];
EC u8 gUnk_080FBF84[];
EC u8 gUnk_080FBFA0[];
EC u8 gUnk_080FBFAC[];
EC u8 gUnk_080FBFB4[];
EC u8 gUnk_080FBFBC[];
EC u8 gUnk_080FBFC4[];
EC u8 gUnk_080FBFC8[];
EC u8 gUnk_080FC024[];
EC u8 gUnk_0858BA28[];
EC u8 gUnk_086678A0[];
EC u8 gUnk_08751B4C[];
EC u8 gUnk_08751BCC[];
EC u8 gUnk_08751E6C[];
EC u8 gUnk_08751EEC[];
EC u8 gUnk_0875268C[];
EC u8 gUnk_0875270C[];
EC u8 vtable_unk_080E7AFC[];

// Draws one static label row into its tile line buffer and copies the
// line to its VRAM target through the DMA queue; mirrors the repeating
// row idiom of the original.
static SECTION(".text.f3_080722DC") void DrawStatusLabelRow(void * object, u8 * self, void const * text, u32 bufferOffset, u32 vramTarget)
{
    u8 * line = self + bufferOffset;
    u32 packed = (0x1a << 0) | (2 << 0x10);
    DrawMessageTileString(packed, line, 0, 0, text, 0, 0);
    void * queue = HardwareContext_GetDmaQueue(*reinterpret_cast<void **>(self));
    DmaCommand_InitializeCopy(queue, reinterpret_cast<void *>(vramTarget), line, self + bufferOffset, 0xd0 << 3);
}

EC void SECTION(".text.f3_080722DC") func_080722DC(void * object)
{
    u8 * self = static_cast<u8 *>(object);
    u8 * gameState = *reinterpret_cast<u8 **>(self + 4);

    func_08070C24(object, 0x78, gUnk_080FBED8);

    // The row-list vector lives at object+0x5b4.
    *reinterpret_cast<u32 *>(self + 0x5b4) = reinterpret_cast<u32>(vtable_unk_080E7AFC);

    // Title row into the first line buffer.
    DrawStatusLabelRow(object, self, gUnk_080FBEE0, 0x427c, 0x06003000);

    // Static label rows, in original order: text constant, line buffer
    // offset, VRAM target.
    void const * rowTexts[21];
    u32 rowBuffers[21];
    u32 rowVram[21];
    rowTexts[0] = gUnk_080FBEFC; rowBuffers[0] = 0x4b04; rowVram[0] = 0x06003980;
    rowTexts[1] = gUnk_080FBF08; rowBuffers[1] = 0x4f08; rowVram[1] = 0x06003b80;
    rowTexts[2] = gUnk_080FBF1C; rowBuffers[2] = 0x510c; rowVram[2] = 0x06003f80;
    rowTexts[3] = gUnk_080FBF28; rowBuffers[3] = 0x5310; rowVram[3] = 0x06004180;
    rowTexts[4] = gUnk_080FBE8C; rowBuffers[4] = 0x5394; rowVram[4] = 0x06000700;
    rowTexts[5] = gUnk_080FBEC8; rowBuffers[5] = 0x5418; rowVram[5] = 0x06000780;
    rowTexts[6] = gUnk_080FBECC; rowBuffers[6] = 0x551c; rowVram[6] = 0x06000800;
    rowTexts[7] = gUnk_080FBF34; rowBuffers[7] = 0x5620; rowVram[7] = 0x06000900;
    rowTexts[8] = gUnk_080FBF3C; rowBuffers[8] = 0x5ca4; rowVram[8] = 0x06004380;
    rowTexts[9] = gUnk_080FBF58; rowBuffers[9] = 0x6028; rowVram[9] = 0x06004a00;
    rowTexts[10] = gUnk_080FBF68; rowBuffers[10] = 0x622c; rowVram[10] = 0x06004d80;
    rowTexts[11] = gUnk_080FBF74; rowBuffers[11] = 0x6430; rowVram[11] = 0x06004f80;
    rowTexts[12] = gUnk_080FBF80; rowBuffers[12] = 0x64b4; rowVram[12] = 0x06000a00;
    rowTexts[13] = gUnk_080FBF84; rowBuffers[13] = 0x6b38; rowVram[13] = 0x06005180;
    rowTexts[14] = gUnk_080FBFA0; rowBuffers[14] = 0x6d3c; rowVram[14] = 0x06000a80;
    rowTexts[15] = gUnk_080FBFAC; rowBuffers[15] = 0x6e40; rowVram[15] = 0x06000c80;
    rowTexts[16] = gUnk_080FBFB4; rowBuffers[16] = 0x6fc4; rowVram[16] = 0x06000d80;
    rowTexts[17] = gUnk_080FBFBC; rowBuffers[17] = 0x7148; rowVram[17] = 0x06000f00;
    rowTexts[18] = gUnk_080FBFC4; rowBuffers[18] = 0x71cc; rowVram[18] = 0x06001080;
    rowTexts[19] = gUnk_080FBFC8; rowBuffers[19] = 0x7250; rowVram[19] = 0x06001100;
    rowTexts[20] = gUnk_080FC024; rowBuffers[20] = 0x78d4; rowVram[20] = 0x06001300;

    // Icon and font graphics shared by the rows.
    func_0805E6CC(gUnk_0858BA28);
    func_0805E6CC(gUnk_086678A0);

    for (u32 row = 0; row < 21; row++)
    {
        DrawStatusLabelRow(object, self, rowTexts[row], rowBuffers[row], rowVram[row]);
    }

    // Animal entries: chicken, cow and sheep blocks in order. Each block
    // blanks its rows when the first animal of the species has no age
    // recorded, otherwise draws the animal name and its age digits.
    u8 * coop = gameState + (0x82 << 3);
    u8 * barn = gameState + (0xbe << 3);

    // Chicken block.
    if (GetUnkAge__C4Coop(coop, 0) == 0)
    {
        FillMessageTilemapRect(*reinterpret_cast<void **>(self + 0x5a4), 0x10, 2, 2, 0, 0x20);
    }
    else
    {
        func_08075334(self + 0x8564, gUnk_0875268C, gUnk_0875270C, 0);
        FillMessageTiles(0xc, self + 0x8564, 0xc, 2);
        u16 nameId = GetUnkName__C4Coop(coop, 0);
        u32 packed = (0x1a << 0) | (2 << 0x10);
        DrawMessageTileString(packed, self + 0x8564, 0, 0, reinterpret_cast<void const *>(nameId), 0, 0);
        void * queue = HardwareContext_GetDmaQueue(*reinterpret_cast<void **>(self));
        DmaCommand_InitializeCopy(queue, reinterpret_cast<void *>(0x06006480), self + 0x8564, self + 0x8564, 0xd0 << 3);
        u32 age = GetUnkAge__C4Coop(coop, 0);
        DrawTallMessageNumber(*reinterpret_cast<void **>(self + 0x5a4), 0x32, age, 0xa0, 0x20);
    }

    // Cow block.
    if (GetUnkCowAge__C4Barn(barn, 0) == 0)
    {
        FillMessageTilemapRect(*reinterpret_cast<void **>(self + 0x5a4), 0x12, 2, 2, 0, 0x20);
    }
    else
    {
        func_08075334(self + 0x8564 + 0x500, gUnk_08751B4C, gUnk_08751BCC, 0);
        FillMessageTiles(0xc, self + 0x8564 + 0x500, 0xc, 2);
        u16 nameId = GetUnkCowName__C4Barn(barn, 0);
        u32 packed = (0x1a << 0) | (2 << 0x10);
        DrawMessageTileString(packed, self + 0x8564 + 0x500, 0, 0, reinterpret_cast<void const *>(nameId), 0, 0);
        void * queue = HardwareContext_GetDmaQueue(*reinterpret_cast<void **>(self));
        DmaCommand_InitializeCopy(queue, reinterpret_cast<void *>(0x06006580), self + 0x8564 + 0x500, self + 0x8564 + 0x500, 0xd0 << 3);
        u32 age = GetUnkCowAge__C4Barn(barn, 0);
        DrawTallMessageNumber(*reinterpret_cast<void **>(self + 0x5a4), 0x72, age, 0xa0, 0x20);
    }

    // Sheep block.
    if (GetUnkSheepAge__C4Barn(barn, 0) == 0)
    {
        FillMessageTilemapRect(*reinterpret_cast<void **>(self + 0x5a4), 0x14, 2, 2, 0, 0x20);
    }
    else
    {
        func_08075334(self + 0x8564 + 0xa00, gUnk_08751E6C, gUnk_08751EEC, 0);
        FillMessageTiles(0xc, self + 0x8564 + 0xa00, 0xc, 2);
        u16 nameId = GetUnkSheepName__C4Barn(barn, 0);
        u32 packed = (0x1a << 0) | (2 << 0x10);
        DrawMessageTileString(packed, self + 0x8564 + 0xa00, 0, 0, reinterpret_cast<void const *>(nameId), 0, 0);
        void * queue = HardwareContext_GetDmaQueue(*reinterpret_cast<void **>(self));
        DmaCommand_InitializeCopy(queue, reinterpret_cast<void *>(0x06006680), self + 0x8564 + 0xa00, self + 0x8564 + 0xa00, 0xd0 << 3);
        u32 age = GetUnkSheepAge__C4Barn(barn, 0);
        DrawTallMessageNumber(*reinterpret_cast<void **>(self + 0x5a4), 0xb2, age, 0xa0, 0x20);
    }
}

#endif

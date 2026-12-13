#include "prelude.h"

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: compressed structure; matching build uses the original
// assembly in asm/new_game.s.
//
// func_08005278 initializes the new-game name-entry screen: it uploads
// the glyph graphics, configures the two background control registers,
// draws the message frame, fills the tile planes for the four text rows
// and the four alphabet rows, draws the row caption strings, queues the
// per-row DMA uploads of the rendered tile planes into VRAM, programs
// the letter-grid tilemap in the message window plane, and finishes by
// updating the message window. The gcc2 vector reallocation noise in
// each DMA-queue push is folded into direct queue pushes.

EC void * HardwareContext_GetDisplayRegisters(void *);
EC void * HardwareContext_GetDmaQueue(void *);
EC void * HardwareContext_GetState(void *);
EC void * HardwareContext_GetOamBuffer(void *);
EC void * HardwareContext_GetFrameTasks(void *);
EC void * HardwareContext_GetVBlankTasks(void *);
EC void Dma3_Copy(void const *, void *, u32);
EC void Dma3_Fill(u32, void *, u32);
EC void DrawMessageFrame(void *, u32, u32, u32, u32, u32, u32);
EC void FillMessageTiles(u32, void *, u32);
EC void DrawMessageTileString(u32, void *, u32, u32, void const *);
EC void DmaCommand_InitializeCopy(void *, void const *, void *, u32);
EC void UpdateMessageWindow(void *, void *, void *, void *, void *, void *, void const *);
EC void func_080D3BC0(u32);

EC void const * const gUnk_080F9F70;
EC void const * const gUnk_080F9F74;
EC void const * const gUnk_080F9F78;
EC char const gUnk_080E8958[];
EC char const gUnk_080E8968[];
EC char const gUnk_080E8978[];
EC char const gUnk_080E8988[];

EC void SECTION(".text.g1_08005278") func_08005278(void * hardware)
{
    u8 * self = static_cast<u8 *>(hardware);
    u32 i;
    u32 row;

    Dma3_Copy(gUnk_080F9F70, reinterpret_cast<void *>(0x06004B00), reinterpret_cast<u32>(gUnk_080F9F74));
    Dma3_Copy(gUnk_080F9F78, reinterpret_cast<void *>(0x06004B00), reinterpret_cast<u32>(gUnk_080F9F74));

    // Background control: both text planes enabled with the message
    // window priority arrangement used by every menu screen.
    u16 * registers = static_cast<u16 *>(HardwareContext_GetDisplayRegisters(hardware));
    registers[5] = 0x1841; // bg1 control at +0xa
    registers[6] = 0x1f01; // bg2 control at +0xc

    DrawMessageFrame(reinterpret_cast<void *>(0x0600F800), 0, 0, 0x1e, 0x14, 0x258, 0);
    Dma3_Fill(0x06FFC000, 0, 0x20);

    // Render the four caption rows and the four alphabet rows into the
    // object's tile planes: caption glyphs live at obj+0xc stepping
    // 0x304 per row, alphabet glyphs at obj+0xc1c stepping 0x384.
    for (row = 0; row < 4; row++)
    {
        FillMessageTiles((12 << 16) | 2, self + 0xc + row * 0x304, 0);
    }
    for (row = 0; row < 4; row++)
    {
        FillMessageTiles((14 << 16) | 2, self + 0xc1c + row * 0x384, 0);
    }

    // Row captions: the prompt strings above each alphabet row.
    for (row = 0; row < 4; row++)
    {
        DrawMessageTileString((12 << 16) | 2, self + 0xc + row * 0x304, 0, 0, self + 0x1a34 + row * 0x10);
    }
    DrawMessageTileString((14 << 16) | 2, self + 0xc1c, 0, 0, gUnk_080E8958);
    DrawMessageTileString((14 << 16) | 2, self + 0xfa0, 0, 0, gUnk_080E8968);
    DrawMessageTileString((14 << 16) | 2, self + 0x1324, 0, 0, gUnk_080E8978);
    DrawMessageTileString((14 << 16) | 2, self + 0x16a8, 0, 0, gUnk_080E8988);

    // Queue the rendered planes for upload: caption rows land at
    // VRAM 0x06000000 stepping 0x300 per row, alphabet rows follow at
    // the 0x380 stride band above them.
    for (row = 0; row < 4; row++)
    {
        u8 command[0x10];
        void * queue = HardwareContext_GetDmaQueue(hardware);
        DmaCommand_InitializeCopy(command, self + 0xc + row * 0x304, reinterpret_cast<void *>(0x06000000 + row * 0x300), 0x300);
        u32 * queueWords = static_cast<u32 *>(queue);
        u8 * slot = reinterpret_cast<u8 *>(queueWords[1]);
        for (i = 0; i < 0x10; i++)
        {
            slot[i] = command[i];
        }
        queueWords[1] = queueWords[1] + 4;
    }
    for (row = 0; row < 4; row++)
    {
        u8 command[0x10];
        void * queue = HardwareContext_GetDmaQueue(hardware);
        DmaCommand_InitializeCopy(command, self + 0xc1c + row * 0x384, reinterpret_cast<void *>(0x06001800 + row * 0x380), 0x380);
        u32 * queueWords = static_cast<u32 *>(queue);
        u8 * slot = reinterpret_cast<u8 *>(queueWords[1]);
        for (i = 0; i < 0x10; i++)
        {
            slot[i] = command[i];
        }
        queueWords[1] = queueWords[1] + 4;
    }

    // Program the letter-grid tilemap: clear the window plane, paint
    // the 30x20 grid background tile, then the alphabet glyph entries
    // row-major in both glyph planes.
    Dma3_Fill(0xffffffff, reinterpret_cast<void *>(0x0600C000), 0x800);
    u16 * plane = reinterpret_cast<u16 *>(0x0600C000);
    u32 x;
    u32 y;
    for (y = 0; y < 20; y++)
    {
        for (x = 0; x < 30; x++)
        {
            plane[y * 32 + x] = 0x64;
        }
    }
    for (row = 2; row < 16; row++)
    {
        u32 glyph = row + 0x5e;
        u32 glyphHigh = row + 0x6c;
        for (y = 0; y < 4; y++)
        {
            plane[y * 32 + row] = glyph + y * 0x1c;
            reinterpret_cast<u16 *>(0x0600C040)[y * 32 + row] = glyph + y * 0x1c;
            reinterpret_cast<u16 *>(0x0600C080)[y * 32 + row] = glyphHigh + y * 0x1c;
        }
    }
    for (row = 16; row < 28; row++)
    {
        u32 glyph = row - 0x10;
        u32 glyphHigh = row + 0xc - 0x10;
        for (y = 0; y < 4; y++)
        {
            reinterpret_cast<u16 *>(0x0600C040)[y * 32 + row] = glyph + y * 0x18;
            reinterpret_cast<u16 *>(0x0600C080)[y * 32 + row] = glyphHigh + y * 0x18;
        }
    }

    UpdateMessageWindow(*reinterpret_cast<void **>(self + 0x1a2c),
                        HardwareContext_GetState(hardware),
                        HardwareContext_GetOamBuffer(hardware),
                        HardwareContext_GetDisplayRegisters(hardware),
                        HardwareContext_GetFrameTasks(hardware),
                        HardwareContext_GetVBlankTasks(hardware),
                        self + 0x1a30);
}

#endif

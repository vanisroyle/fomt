#include "prelude.h"

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: compressed structure; matching build uses the original
// assembly in asm/new_game.s.
//
// func_08005CDC initializes the name-entry keyboard screen used when
// naming the farmer, animals and the farm: glyph and palette upload,
// background control registers, message frame, the keyboard tilemap
// (grid background, the hex digit row, the alphabet rows and the
// conditional extra row), caption plane rendering, DMA queueing of the
// rendered planes, the keyboard label pass and the final message
// window update. The gcc2 vector reallocation noise in each DMA-queue
// push is folded into direct queue pushes.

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
EC void NameEntryScene_DrawKeyboardLabels(void *);

EC void const * const gUnk_080F9F70;
EC void const * const gUnk_080F9F74;
EC void const * const gUnk_080F9F78;
EC char const gUnk_080E8BF4[];

EC void SECTION(".text.g1_08005CDC") func_08005CDC(void * hardware)
{
    u8 * self = static_cast<u8 *>(hardware);
    u32 x;
    u32 y;

    Dma3_Copy(*reinterpret_cast<void const * const *>(gUnk_080F9F70), reinterpret_cast<void *>(0x06004B00), reinterpret_cast<u32>(*reinterpret_cast<void const * const *>(gUnk_080F9F74)));
    Dma3_Copy(*reinterpret_cast<void const * const *>(gUnk_080F9F78), reinterpret_cast<void *>(0x050000A0), 0x20);

    u16 * registers = static_cast<u16 *>(HardwareContext_GetDisplayRegisters(hardware));
    registers[0] = 0x1740;
    registers[5] = 0x1841; // bg1 control at +0xa
    registers[6] = 0x1f02; // bg2 control at +0xc

    DrawMessageFrame(reinterpret_cast<void *>(0x0600F800), 0, 0, 0x1e, 0x14, 0x258, 0);
    Dma3_Fill(0xffffffff, reinterpret_cast<void *>(0x0600C000), 0x800);

    // Keyboard tilemap: grid background tile 0x1a2 across the whole
    // 30x20 plane.
    u16 * plane = reinterpret_cast<u16 *>(0x0600C000);
    for (y = 0; y < 20; y++)
    {
        for (x = 0; x < 30; x++)
        {
            plane[y * 32 + x] = 0x1a2;
        }
    }

    // Hex digit row at the top of the keyboard.
    for (x = 0; x < 6; x++)
    {
        u16 * low = reinterpret_cast<u16 *>(0x0600C054) + x;
        u16 * high = reinterpret_cast<u16 *>(0x0600C094) + x;
        low[0] = 0xa + x;
        high[0] = 0xa + x + 0x1e;
    }

    // Alphabet rows: lowercase entries in the first glyph plane,
    // uppercase entries in the second.
    for (x = 3; x < 0x1b; x++)
    {
        reinterpret_cast<u16 *>(0x0600C446)[x] = x + 0x1a4;
        reinterpret_cast<u16 *>(0x0600C486)[x] = x + 0x1c2;
    }
    for (y = 4; y < 8; y++)
    {
        for (x = 0; x < 30; x++)
        {
            plane[y * 32 + x] = (y - 2) * 15 + x;
        }
    }
    for (x = 0; x < 30; x++)
    {
        reinterpret_cast<u16 *>(0x0600C064)[x] = x + 0x12d;
        reinterpret_cast<u16 *>(0x0600C0A4)[x] = x + 0x1fe;
    }

    // Conditional extra row, only when the screen state requests it.
    if (*reinterpret_cast<u32 *>(self + 0x45fc) != 0)
    {
        for (x = 1; x < 10; x++)
        {
            reinterpret_cast<u16 *>(0x0600C042)[x] = x + 0x21b;
            reinterpret_cast<u16 *>(0x0600C082)[x] = x + 0x224;
        }
    }

    Dma3_Fill(0x06FFC000, 0, 0x20);
    FillMessageTiles((30 << 16) | 2, self + 0xc, 0);
    DrawMessageTileString((30 << 16) | 2, self + 0xc, 0x58, 0, gUnk_080E8BF4);

    // Queue the caption plane upload at VRAM 0x06000000.
    {
        u8 command[0x10];
        void * queue = HardwareContext_GetDmaQueue(hardware);
        DmaCommand_InitializeCopy(command, self + 0xc, reinterpret_cast<void *>(0x06000000), 0x780);
        u32 * queueWords = static_cast<u32 *>(queue);
        u8 * slot = reinterpret_cast<u8 *>(queueWords[1]);
        u32 i;
        for (i = 0; i < 0x10; i++)
        {
            slot[i] = command[i];
        }
        queueWords[1] = queueWords[1] + 4;
    }

    *reinterpret_cast<u32 *>(self + 0x4600) = 0;
    self[0x4637] = 1;
    NameEntryScene_DrawKeyboardLabels(hardware);

    FillMessageTiles((9 << 16) | 2, self + 0x43b0 + 0xc, 0);
    if (*reinterpret_cast<u32 *>(self + 0x45fc) != 0)
    {
        DrawMessageTileString((9 << 16) | 2, self + 0x43b0 + 0xc, 0, 0, reinterpret_cast<void *>(*reinterpret_cast<u32 *>(self + 0x45fc)));
    }

    // Queue the keyboard plane upload at VRAM 0x06000780.
    {
        u8 command[0x10];
        void * queue = HardwareContext_GetDmaQueue(hardware);
        DmaCommand_InitializeCopy(command, self + 0x43b0, reinterpret_cast<void *>(0x06000780), 0x240);
        u32 * queueWords = static_cast<u32 *>(queue);
        u8 * slot = reinterpret_cast<u8 *>(queueWords[1]);
        u32 i;
        for (i = 0; i < 0x10; i++)
        {
            slot[i] = command[i];
        }
        queueWords[1] = queueWords[1] + 4;
    }

    UpdateMessageWindow(*reinterpret_cast<void **>(self + 0x45f8),
                        HardwareContext_GetState(hardware),
                        HardwareContext_GetOamBuffer(hardware),
                        HardwareContext_GetDisplayRegisters(hardware),
                        HardwareContext_GetFrameTasks(hardware),
                        HardwareContext_GetVBlankTasks(hardware),
                        self + 0x45f0);
}

#endif

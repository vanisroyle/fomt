#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_08075E7C constructs a four-animator scene: initializes the hardware
// context, sets up the animator slots at object+0x40/+0x78/+0xb0/+0xe8 with
// their positions, programs the BG control registers, clears the tilemap
// banks, draws the window frame, copies the shared tileset and palettes,
// uploads ten glyphs from gUnk_080FC082, renders the fourth animator's
// frame palette, and queues its DMA copy.

EC void HardwareContext_Initialize(void *);
EC void HardwareContext_ForceBlank(void *);
EC void *HardwareContext_GetDisplayRegisters(void *);
EC void *HardwareContext_GetDmaQueue(void *);
EC void func_0805E6CC(void *, void const *);
EC void func_0805E824(void *, void *, u32, u32);
EC void Dma3_Copy(void const *, void const *, u32);
EC void Dma3_Fill(u32, void const *, u32);
EC void DrawMessageFrame(void *, u32, u32, u32, u32, u32, u32);
EC void FillMessageTilemapRect(void *, u32, u32, u32, u32, u32);
EC void DrawMessageGlyph(u32, void *, u32, u32, u32);
EC void DmaCommand_InitializeCopy(void *, void const *, void const *, u32);
EC void func_080D3BC0(u32);
EC void *malloc(u32);
EC void free(void *);

EC u8 vtable_unk_080E7B78[];
EC u8 gUnk_08527094[];
EC u8 gUnk_080F9F70[];
EC u8 gUnk_080F9F74[];
EC u8 gUnk_080F9F78[];
EC u16 gUnk_080FC082[];

static SECTION(".text.f3_08075E7C") void PushDmaCommand08075E7C(u8 * vectorOwner, u32 const * command)
{
    u8 ** vector = reinterpret_cast<u8 **>(vectorOwner);
    u8 * finish = vector[1];
    if (finish != vector[3])
    {
        if (finish != 0)
        {
            memcpy(finish, command, 0x10);
        }
        vector[1] = finish + 0x10;
        return;
    }

    u32 count = (finish - vector[0]) / 0x10;
    u32 grow = count >= 1 ? count : 1;
    u32 newCount = count + grow;
    u8 * storage = 0;
    u32 bytes = 0;
    if (newCount != 0)
    {
        bytes = newCount * 0x10;
        storage = static_cast<u8 *>(malloc(bytes));
        if (storage == 0)
        {
            func_080D3BC0(bytes);
        }
    }

    u8 * src = vector[0];
    u8 * dst = storage;
    while (src != finish)
    {
        if (dst != 0)
        {
            memcpy(dst, src, 0x10);
        }
        src += 0x10;
        dst += 0x10;
    }
    if (grow == 1)
    {
        if (dst != 0)
        {
            memcpy(dst, command, 0x10);
        }
        dst += 0x10;
    }
    else
    {
        for (u32 i = 0; i < grow; i++)
        {
            if (dst != 0)
            {
                memcpy(dst, command, 0x10);
            }
            dst += 0x10;
        }
    }

    if (vector[0] != 0)
    {
        free(vector[0]);
    }
    vector[0] = storage;
    vector[1] = dst;
    vector[3] = storage + bytes;
}

static SECTION(".text.f3_08075E7C") void ZeroAnimatorState08075E7C(u8 * slot)
{
    for (u32 i = 0; i < 5; i++)
    {
        reinterpret_cast<u16 *>(slot)[i] = 0;
    }
    *reinterpret_cast<u32 *>(slot + 0xc) = 0;
    slot[0x10] = 0;
    slot[0x11] = 0;
    *reinterpret_cast<u32 *>(slot + 0x14) = 0;
    slot[0x18] = 0;
    slot[0x1c] = 0;
}

EC SECTION(".text.f3_08075E7C") void * func_08075E7C(void * object, u8 mode)
{
    u8 * self = static_cast<u8 *>(object);

    HardwareContext_Initialize(object);
    *reinterpret_cast<void **>(self + 4) = vtable_unk_080E7B78;
    *reinterpret_cast<u32 *>(self + 8) = 0;
    func_0805E6CC(self + 0xc, gUnk_08527094);

    *reinterpret_cast<u16 *>(self + 0x3c) = 0xe8;
    *reinterpret_cast<u16 *>(self + 0x3e) = 0x18;
    func_0805E824(self + 0x40, self + 0xc, 0, 0x100);
    ZeroAnimatorState08075E7C(self + 0x54);
    *reinterpret_cast<u16 *>(self + 0x74) = 0xe8;
    *reinterpret_cast<u16 *>(self + 0x76) = 0x98;
    func_0805E824(self + 0x78, self + 0xc, 1, 0x100);
    ZeroAnimatorState08075E7C(self + 0x8c);
    *reinterpret_cast<u16 *>(self + 0xac) = 0xe8;
    *reinterpret_cast<u16 *>(self + 0xae) = 8;
    func_0805E824(self + 0xb0, self + 0xc, 2, 0x100);
    ZeroAnimatorState08075E7C(self + 0xc4);
    *reinterpret_cast<u16 *>(self + 0xe4) = 0;
    *reinterpret_cast<u16 *>(self + 0xe6) = 8;
    func_0805E824(self + 0xe8, self + 0xc, 3, 0x100);
    ZeroAnimatorState08075E7C(self + 0xfc);
    self[0x11c] = mode;

    HardwareContext_ForceBlank(object);

    u16 * registers = static_cast<u16 *>(HardwareContext_GetDisplayRegisters(object));
    registers[0xa / 2] = 0x1e41;
    registers = static_cast<u16 *>(HardwareContext_GetDisplayRegisters(object));
    registers[0xc / 2] = 0x1d40;
    registers = static_cast<u16 *>(HardwareContext_GetDisplayRegisters(object));
    registers[0xe / 2] = 0x3f42;
    registers = static_cast<u16 *>(HardwareContext_GetDisplayRegisters(object));
    registers[8 / 2] = 0x1c48;

    Dma3_Fill(0xffffffff, reinterpret_cast<const void *>(0x0600e000), 0x2000);
    Dma3_Fill(0, reinterpret_cast<const void *>(0x06007fe0), 0x20);

    registers = static_cast<u16 *>(HardwareContext_GetDisplayRegisters(object));
    registers[0] = 0x1f40;

    Dma3_Copy(*reinterpret_cast<void **>(gUnk_080F9F70), reinterpret_cast<const void *>(0x06000000), *reinterpret_cast<u32 *>(gUnk_080F9F74));
    Dma3_Fill(0x00030003, reinterpret_cast<const void *>(0x0600f800), 0x800);

    registers = static_cast<u16 *>(HardwareContext_GetDisplayRegisters(object));
    registers[0x1e / 2] = 0;
    DrawMessageFrame(reinterpret_cast<void *>(0x0600e800), 0, 0x1d, 0x1e, 3, 0, 0);

    registers = static_cast<u16 *>(HardwareContext_GetDisplayRegisters(object));
    registers[0x1a / 2] = 0x1e8;

    Dma3_Fill(0, reinterpret_cast<const void *>(0x06008000), 0x20);
    Dma3_Fill(0, reinterpret_cast<const void *>(0x0600e000), 0x800);
    FillMessageTilemapRect(reinterpret_cast<void *>(0x0600e008), 1, 0x16, 2, 0, 0x20);

    registers = static_cast<u16 *>(HardwareContext_GetDisplayRegisters(object));
    registers[0x12 / 2] = 0xfffc;

    void const * palette = *reinterpret_cast<void **>(gUnk_080F9F78);
    Dma3_Copy(palette, reinterpret_cast<const void *>(0x05000000), 0x20);
    Dma3_Copy(palette, reinterpret_cast<const void *>(0x05000200), 0x20);

    u8 glyphTiles[0x40] = {};
    for (u32 i = 0; i <= 9; i++)
    {
        DrawMessageGlyph(0x00020001, glyphTiles, 0, 0, gUnk_080FC082[i]);
        Dma3_Copy(glyphTiles, reinterpret_cast<const void *>(0x06002400 + i * 0x40), 0x40);
    }

    // Render the fourth animator's current frame and queue its palette copy.
    u8 rendered[0x20] = {};
    u8 * slot = self + 0xe8;
    u8 ** instance = *reinterpret_cast<u8 ***>(slot);
    void ** vtable = *reinterpret_cast<void ***>(instance);
    u16 frame = reinterpret_cast<u16 *>(*reinterpret_cast<u8 **>(slot + 4))[*reinterpret_cast<u16 *>(slot + 0xc) * 2];
    (*reinterpret_cast<void (**)(u8 *, u8 **, u16)>(vtable + 4))(rendered, instance, frame);

    u32 data = *reinterpret_cast<u32 *>(rendered + 0x10);
    u32 length = 0;
    if (data != 0)
    {
        length = *reinterpret_cast<u16 *>(rendered + 0x14);
    }
    u32 command[4];
    DmaCommand_InitializeCopy(command, reinterpret_cast<const void *>(data), reinterpret_cast<const void *>(0x05000200), length);
    PushDmaCommand08075E7C(static_cast<u8 *>(HardwareContext_GetDmaQueue(object)), command);

    return object;
}

#endif

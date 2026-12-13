#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_0808234C renders a tool icon into a menu tilemap slot: builds the
// Tool object to resolve its icon id, renders the animator frame, queues
// the tile copy into the per-slot VRAM tiles and the palette copy into the
// slot's palette bank, then draws the 2x2 tilemap rect.

EC void func_0805E6CC(void *, void const *);
EC void func_0805E824(void *, void *, u32, u32);
EC void func_0805E860(void *, u32);
EC void __4ToolUi(void *, u32);
EC u32 GetIconId__C4Tool(void *);
EC void *HardwareContext_GetDmaQueue(void *);
EC void DmaCommand_InitializeCopy(void *, void const *, void const *, u32);
EC void FillMessageTilemapRect(void *, u32, u32, u32, u32, u32);
EC void func_080D3BC0(u32);
EC void *malloc(u32);
EC void free(void *);

EC u8 gUnk_086678A0[];
EC u8 vtable_unk_080E5A28[];

static SECTION(".text.f3_0808234C") void PushDmaCommand0808234C(u8 * vectorOwner, u32 const * command)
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

EC SECTION(".text.f3_0808234C") void func_0808234C(void * object, u32 toolId, u32 slot, u32 tileRow)
{
    u8 resource[0x30] = {};
    func_0805E6CC(resource, gUnk_086678A0);

    u8 animator[0x38] = {};
    func_0805E824(animator, resource, 0, 0x100);

    u8 tool[0x20];
    __4ToolUi(tool, toolId);
    u32 iconId = GetIconId__C4Tool(tool);
    func_0805E860(animator, iconId);

    u8 rendered[0x20] = {};
    u8 ** instance = *reinterpret_cast<u8 ***>(animator);
    void ** vtable = *reinterpret_cast<void ***>(instance);
    u16 frame = reinterpret_cast<u16 *>(*reinterpret_cast<u8 **>(animator + 4))[*reinterpret_cast<u16 *>(animator + 0xc) * 2];
    (*reinterpret_cast<void (**)(u8 *, u8 **, u16)>(vtable + 4))(rendered, instance, frame);

    u32 tileIndex = 0x30c + slot * 2;
    void * queue = HardwareContext_GetDmaQueue(object);

    u32 command[4];
    u32 tiles = *reinterpret_cast<u32 *>(rendered + 8);
    DmaCommand_InitializeCopy(command, reinterpret_cast<const void *>(tiles), reinterpret_cast<const void *>(tileIndex * 0x20 + 0x06000000), 0x80);
    PushDmaCommand0808234C(static_cast<u8 *>(queue), command);

    u32 palette = *reinterpret_cast<u32 *>(rendered + 0x10);
    u32 bank = slot >> 1;
    DmaCommand_InitializeCopy(command, reinterpret_cast<const void *>(palette), reinterpret_cast<const void *>(bank * 0x20 + 0x05000020), 0x20);
    PushDmaCommand0808234C(static_cast<u8 *>(queue), command);

    u8 * tilemapOwner = *reinterpret_cast<u8 **>(static_cast<u8 *>(object) + 0x1c);
    u8 * tilemap = *reinterpret_cast<u8 **>(tilemapOwner + 0x18) + tileRow * 0x40 + slot * 2;
    FillMessageTilemapRect(tilemap, tileIndex, 2, 2, bank + 1, 0x20);
}

#endif

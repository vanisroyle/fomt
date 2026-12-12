#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_0808268C renders one page of the tool menu: clears the rendered
// entry vector, then for each entry id at object+0x2a8 copies its five-word
// descriptor from gUnk_080FED8C and either draws the quantity number
// (type 1) or renders the entry name into the per-entry tile buffer at
// object+0x6ac stride 0x604 and queues its DMA copy.  Type 0 additionally
// draws the six belt tool icons through func_0808234C, types 1/2 the
// tool/article icons, and type 3 the special static icons.

EC void func_08075DB8(void *, u32);
EC void func_08075DD4(void *);
EC void func_08075E24(void *, u32);
EC void func_08082264(void *, u32, u32, u32, void const *);
EC void func_0808234C(void *, u32, u32, u32);
EC void __4ToolUi(void *, u32);
EC u32 GetIconId__C4Tool(void *);
EC void __7ArticleUi(void *, u32);
EC u32 GetIconId__C7Article(void *);
EC void *HardwareContext_GetDmaQueue(void *);
EC void DmaCommand_InitializeCopy(void *, void const *, void const *, u32);
EC void FillMessageTiles(u32, void *, u32);
EC void DrawMessageTileStringWithColors(u32, void *, u32, u32, u32, u32, u32);
EC void DrawTallMessageNumber(void *, u32, u32, u32, u32);
EC void FillMessageTilemapRect(void *, u32, u32, u32, u32, u32);
EC void func_080D3BC0(u32);
EC void *malloc(u32);
EC void free(void *);

EC u8 gUnk_080FED8C[];
EC u8 gUnk_086678A0[];
EC u8 gUnk_0875352C[];
EC u8 gUnk_0874EE38[];
EC u8 gUnk_08755154[];

static SECTION(".text.f3_0808268C") void PushDmaCommand0808268C(u8 * vectorOwner, u32 const * command)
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

EC SECTION(".text.f3_0808268C") void func_0808268C(void * object)
{
    u8 * self = static_cast<u8 *>(object);

    func_08075DD4(*reinterpret_cast<void **>(self + 0x1c));
    *reinterpret_cast<u32 *>(self + 0x20) = 0;

    u32 row = 4;
    u32 count = *reinterpret_cast<u32 *>(self + 0x2a4);
    for (u32 index = 0; index < count; index++)
    {
        u32 id = *reinterpret_cast<u32 *>(self + 0x2a8 + index * 4);

        u32 descriptor[5];
        memcpy(descriptor, gUnk_080FED8C + id * 0x14, sizeof(descriptor));
        u32 tileBase = id * 0x30 + 0xd0;

        u8 * tilemap = *reinterpret_cast<u8 **>(*reinterpret_cast<u8 **>(self + 0x1c) + 0x18);
        if (descriptor[3] == 1)
        {
            DrawTallMessageNumber(tilemap + row * 0x40 + 0x32, descriptor[2], 0xa0, 0, 0x20);
            FillMessageTilemapRect(tilemap + row * 0x40 + 0x34, 0x20, 2, 2, 0, 0x20);
        }
        else
        {
            u8 * entryBuffer = self + 0x6ac + id * 0x604;
            FillMessageTiles(0x00020018, entryBuffer + 4, 0);
            DrawMessageTileStringWithColors(0x00020018, entryBuffer + 4, 0, 0, descriptor[1], 0, 1);

            u32 command[4];
            void * queue = HardwareContext_GetDmaQueue(object);
            DmaCommand_InitializeCopy(command, entryBuffer + 4, reinterpret_cast<const void *>(tileBase * 0x20 + 0x06000000), 0x600);
            PushDmaCommand0808268C(static_cast<u8 *>(queue), command);

            if (descriptor[3] == 0)
            {
                FillMessageTilemapRect(tilemap + row * 0x40 + 4, tileBase, 0x18, 2, 0, 0x20);
            }
            else
            {
                FillMessageTilemapRect(tilemap + row * 0x40 + 8, tileBase, 0x18, 2, 0, 0x20);
            }
        }

        switch (descriptor[3])
        {
        case 0:
            func_0808234C(object, 0, 2, row);
            func_0808234C(object, 8, 4, row);
            func_0808234C(object, 0x10, 6, row);
            func_0808234C(object, 0x18, 8, row);
            func_0808234C(object, 0x20, 0xa, row);
            func_0808234C(object, 0x28, 0xc, row);
            break;
        case 1:
        {
            u8 tool[0x10];
            __4ToolUi(tool, descriptor[0]);
            func_08082264(object, GetIconId__C4Tool(tool), 0x10, row * 8, gUnk_086678A0);
            break;
        }
        case 2:
        {
            u8 article[0x10];
            __7ArticleUi(article, descriptor[0]);
            func_08082264(object, GetIconId__C7Article(article), 0x10, row * 8, gUnk_086678A0);
            break;
        }
        case 3:
            if (descriptor[0] == 4)
            {
                func_08082264(object, 0, 0x10, row * 8, gUnk_0875352C);
            }
            if (descriptor[0] == 5)
            {
                func_08082264(object, 0, 0x10, row * 8, gUnk_0874EE38);
            }
            if (descriptor[0] == 6)
            {
                func_08082264(object, 0, 0x10, row * 8, gUnk_08755154);
            }
            break;
        }

        row += 2;
    }

    *reinterpret_cast<u16 *>(self + 0xc) = 0;
    *reinterpret_cast<u32 *>(self + 0x648) = 0x28;
    func_08075DB8(*reinterpret_cast<void **>(self + 0x1c), *reinterpret_cast<i16 *>(self + 0xc));
    func_08075E24(*reinterpret_cast<void **>(self + 0x1c), static_cast<i16>((row + 8) << 3));
}

#endif

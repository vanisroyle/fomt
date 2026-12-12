#include "prelude.h"
#include <string.h>
#include <stdlib.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_08070DE4 builds the shipped-items list of the shipping bin summary:
// for every product with its display enabled it queues the icon, copies the
// name row and draws the amount shipped.

EC void *HardwareContext_GetDmaQueue(void *);
EC void func_08070C24(void *, u32, void const *);
EC void func_0805E6CC(void *, void const *);
EC void DrawMessageTileString(u32, void *, u32, u32, u32);
EC void FillMessageTilemapRect(void *, u32, u32, u32, u32, u32);
EC void DrawTallMessageNumber(void *, u32, u32, u32, u32);
EC void DmaCommand_InitializeCopy(void *, u32, u32, u32);
EC void __7ProductUi(void *, u32);
EC u32 GetIconId__C7Product(void *);
EC u32 GetName__C7Product(void *);
EC u8 IsDisplayEnabled__C11ShippingBini(void *, u32);
EC u32 GetAmountShipped__C11ShippingBini(void *, u32);
EC void func_08075E24(void *, u32);
EC void func_080D3BC0(u32);

EC u8 gUnk_080FBE7C[];
EC u8 gUnk_080FBE8C[];
EC u8 gUnk_086678A0[];
EC u8 vtable_unk_080E7B1C[];
EC u8 vtable_unk_080E5A28[];

static SECTION(".text.f3_08070DE4") void PushDmaCommand08070DE4(u8 * queue, u32 const * command)
{
    u8 * tail = *reinterpret_cast<u8 **>(queue + 4);
    if (tail != *reinterpret_cast<u8 **>(queue + 0xc))
    {
        if (tail != 0)
        {
            memcpy(tail, command, 0x10);
        }
        *reinterpret_cast<u8 **>(queue + 4) = tail + 0x10;
        return;
    }

    u8 * end = tail;
    u32 capacity = 1;
    u32 count = (end - *reinterpret_cast<u8 **>(queue)) / 0x10;
    u32 total = count + (count < 1 ? capacity : count);
    u32 bytes = 0;
    u8 * buffer = 0;
    if (total != 0)
    {
        bytes = total * 0x10;
        buffer = static_cast<u8 *>(malloc(bytes));
        if (buffer == 0)
        {
            func_080D3BC0(bytes);
        }
    }
    u8 * out = buffer;
    u8 * in = *reinterpret_cast<u8 **>(queue);
    while (in != end)
    {
        if (out != 0)
        {
            memcpy(out, in, 0x10);
        }
        in += 0x10;
        out += 0x10;
    }
    if (capacity == 1)
    {
        if (out != 0)
        {
            memcpy(out, command, 0x10);
        }
        out += 0x10;
    }
    else
    {
        u32 n = capacity;
        u8 * at = out;
        while (n != 0)
        {
            if (at != 0)
            {
                memcpy(at, command, 0x10);
            }
            n -= 1;
            at += 0x10;
        }
        out = at;
    }
    u8 * head = *reinterpret_cast<u8 **>(queue);
    if (head != 0)
    {
        free(head);
    }
    *reinterpret_cast<u8 **>(queue) = buffer;
    *reinterpret_cast<u8 **>(queue + 4) = out;
    *reinterpret_cast<u8 **>(queue + 0xc) = buffer + bytes;
}

EC SECTION(".text.f3_08070DE4") void func_08070DE4(void * object)
{
    u8 * self = static_cast<u8 *>(object);

    func_08070C24(object, 0x1a0, gUnk_080FBE7C);
    *reinterpret_cast<void **>(self + 0x5b4) = vtable_unk_080E7B1C;

    u16 tileEntry[2] = {};
    tileEntry[0] = 2;
    tileEntry[1] = 2;
    DrawMessageTileString(*reinterpret_cast<u32 *>(tileEntry), self + 0x427c, 0, 0, reinterpret_cast<u32>(gUnk_080FBE8C));

    u32 command[4];
    u8 * queue = static_cast<u8 *>(HardwareContext_GetDmaQueue(*reinterpret_cast<void **>(self)));
    DmaCommand_InitializeCopy(command, reinterpret_cast<u32>(self + 0x427c), 0x06000700, 0x80);
    PushDmaCommand08070DE4(queue, command);

    u8 animatorResource[0x30] = {};
    func_0805E6CC(animatorResource, gUnk_086678A0);

    void * display = *reinterpret_cast<void **>(self + 4);
    u32 tileRow = 4;
    u32 count = 0;

    for (u32 index = 0; index <= 0x66; index++)
    {
        u8 * shippingBin = *reinterpret_cast<u8 **>(self + 0x58c) + 0x54;
        if (IsDisplayEnabled__C11ShippingBini(shippingBin, index) == 0)
        {
            continue;
        }

        u32 record[4] = {};
        *reinterpret_cast<u16 *>(record) = static_cast<u16>(tileRow * 8);
        record[1] = 8;

        u8 product[4] = {};
        __7ProductUi(product, index);
        u32 icon = static_cast<u16>(GetIconId__C7Product(product));

        u32 tileset = *reinterpret_cast<u32 *>(animatorResource);
        u32 frameOut[8] = {};
        u32 frameWord[2] = {};
        (*reinterpret_cast<void (**)(void *, u8 *, u32)>(*reinterpret_cast<void ***>(tileset) + 3))(frameOut, animatorResource, icon);
        u32 frame = *reinterpret_cast<u32 *>(frameOut);
        (*reinterpret_cast<void (**)(void *, u8 *, u32)>(*reinterpret_cast<void ***>(tileset) + 4))(frameWord, animatorResource, *reinterpret_cast<u16 *>(frame));

        record[2] = frameOut[2];
        record[3] = frameOut[4];
        PushDmaCommand08070DE4(self + 0x594, record);

        // Name row: copied into the per-slot string entry.
        u32 column = count & 7;
        u8 name[0x24] = {};
        u32 icon2 = 0xffff;
        u32 extra[2] = {};
        __7ProductUi(product, index);
        char const * text = reinterpret_cast<char const *>(GetName__C7Product(product));
        u32 length = strlen(text);
        if (length > 0x1c)
        {
            length = 0x1c;
        }
        memcpy(name, text, length);
        name[length] = 0;

        u8 * entry = self + 0x5b8 + count * 0x2c;
        *reinterpret_cast<u16 *>(entry) = static_cast<u16>(icon2);
        strcpy(reinterpret_cast<char *>(entry + 4), reinterpret_cast<char const *>(name));
        *reinterpret_cast<u32 *>(entry + 0x24) = column;
        entry[0x28] = 0;

        u32 rowOffset = column * 0x504;
        u32 dmaRecord[4] = {};
        *reinterpret_cast<u16 *>(dmaRecord) = static_cast<u16>(*reinterpret_cast<u16 *>(record));
        dmaRecord[1] = reinterpret_cast<u32>(self + 0x1a5c + rowOffset);

        u8 * tilemap = *reinterpret_cast<u8 **>(*reinterpret_cast<u32 *>(display) + 0x18);
        FillMessageTilemapRect(tilemap + tileRow * 0x40 + 8, column * 0x28 + 0xc0, 0x14, 2, 0, 0x20);
        dmaRecord[2] = 0x06000000 + (column * 0x28 + 0xc0) * 0x20;
        dmaRecord[3] = 0x500;
        PushDmaCommand08070DE4(self + 0x5a4, dmaRecord);

        u32 amount = 0;
        if (IsDisplayEnabled__C11ShippingBini(shippingBin, index) != 0)
        {
            amount = GetAmountShipped__C11ShippingBini(shippingBin, index);
        }
        DrawTallMessageNumber(tilemap + (tileRow + 2) * 0x40 + 0x32, amount, 0x120, 0, 0x20);
        FillMessageTilemapRect(tilemap + (tileRow + 2) * 0x40 + 0x34, 0x38, 2, 2, 0, 0x20);

        tileRow += 4;
        count++;
    }

    func_08075E24(display, static_cast<i16>(tileRow << 3) & 0xffff);
    *reinterpret_cast<void **>(animatorResource) = vtable_unk_080E5A28;
}

#endif

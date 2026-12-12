#include "prelude.h"
#include <string.h>
#include <stdlib.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_0807B3B0 renders the chicken section of the animal status screen:
// one row per coop chicken with its name, friendship hearts and the festival
// winner crown. Returns the next free tilemap row.

EC void *HardwareContext_GetDmaQueue(void *);
EC void FillMessageTiles(u32, void *, u32, u32);
EC void FillMessageTilemapRect(void *, u32, u32, u32, u32, u32);
EC void DrawMessageTileStringWithColors(u32, void *, u32, u32, u32, u32, u32);
EC void DmaCommand_InitializeCopy(void *, u32, u32, u32);
EC void *GetChicken__4CoopUi(void *, u32);
EC u32 GetCapacity__C4Coop(void *);
EC u32 GetName__C6Animal(void *);
EC u8 IsFestivalWinner__C6Animal(void *);
EC u32 func_0807B8F4(void *, void *);
EC void func_080D3BC0(u32);

EC u8 gUnk_0875268C[];
EC u8 gUnk_0875270C[];
EC u8 gUnk_0875196C[];
EC u8 gUnk_087519EC[];
EC u8 gUnk_0875254C[];
EC u8 gUnk_087525CC[];

static SECTION(".text.f3_0807B3B0") void PushDmaCommand0807B3B0(u8 * queue, u32 const * command)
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

EC SECTION(".text.f3_0807B3B0") u32 func_0807B3B0(void * object)
{
    u8 * self = static_cast<u8 *>(object);
    u8 * gameState = *reinterpret_cast<u8 **>(self + 8);

    u32 tileRow = 4;
    *reinterpret_cast<u32 *>(self + 0x20) = 0;

    u32 row = 0;
    while (row < GetCapacity__C4Coop(gameState + 0x410) && *reinterpret_cast<u32 *>(self + 0x6ac + row * 8) != 0xffffffff)
    {
        void * chicken = GetChicken__4CoopUi(gameState + 0x410, row);

        u32 record[4] = {};
        *reinterpret_cast<u16 *>(record) = static_cast<u16>(tileRow * 8);
        record[1] = 0x10;
        record[2] = reinterpret_cast<u32>(gUnk_0875268C);
        record[3] = reinterpret_cast<u32>(gUnk_0875270C);
        u32 count = *reinterpret_cast<u32 *>(self + 0x20);
        if (count <= 0x27)
        {
            memcpy(self + 0x24 + count * 0x10, record, 0x10);
            *reinterpret_cast<u32 *>(self + 0x20) = count + 1;
        }

        if (IsFestivalWinner__C6Animal(chicken) != 0)
        {
            record[1] = 0x20;
            record[2] = reinterpret_cast<u32>(gUnk_0875196C);
            record[3] = reinterpret_cast<u32>(gUnk_087519EC);
            count = *reinterpret_cast<u32 *>(self + 0x20);
            if (count <= 0x27)
            {
                memcpy(self + 0x24 + count * 0x10, record, 0x10);
                *reinterpret_cast<u32 *>(self + 0x20) = count + 1;
            }
        }

        u32 rowOffset = row * 0x304;
        u8 entry[8] = {};
        *reinterpret_cast<u16 *>(entry) = 0xc;
        *reinterpret_cast<u16 *>(entry + 2) = 2;
        FillMessageTiles(*reinterpret_cast<u32 *>(entry), self + rowOffset + 0x714, 0, 0);
        DrawMessageTileStringWithColors(*reinterpret_cast<u32 *>(entry), self + rowOffset + 0x714, 0, 0, GetName__C6Animal(chicken), 0, 1);

        u32 command[4];
        u8 * queue = static_cast<u8 *>(HardwareContext_GetDmaQueue(object));
        u32 tileIndex = (row + 4) * 0x18 + 0xd0;
        DmaCommand_InitializeCopy(command, reinterpret_cast<u32>(self + rowOffset + 0x714), 0x06000000 + tileIndex * 0x20, 0x300);
        PushDmaCommand0807B3B0(queue, command);

        u8 * tilemap = *reinterpret_cast<u8 **>(*reinterpret_cast<u32 *>(self + 0x1c) + 0x18);
        FillMessageTilemapRect(tilemap + tileRow * 0x40 + 0xc, tileIndex & 0xffff, 0xc, 2, 0, 0x20);

        queue = static_cast<u8 *>(HardwareContext_GetDmaQueue(object));
        DmaCommand_InitializeCopy(command, reinterpret_cast<u32>(gUnk_0875254C), 0x06000000 + 0x1f0 * 0x20, 0x80);
        PushDmaCommand0807B3B0(queue, command);

        queue = static_cast<u8 *>(HardwareContext_GetDmaQueue(object));
        DmaCommand_InitializeCopy(command, reinterpret_cast<u32>(gUnk_087525CC), 0x05000020, 0x20);
        PushDmaCommand0807B3B0(queue, command);

        u32 hearts = func_0807B8F4(object, chicken);
        for (u32 heart = 0; heart < hearts; heart++)
        {
            FillMessageTilemapRect(tilemap + (tileRow + 1) * 0x40 + 0x26 + heart * 2, 0x1f0, 1, 1, 1, 0x20);
        }

        tileRow += 2;
        row++;
    }

    return tileRow;
}

#endif

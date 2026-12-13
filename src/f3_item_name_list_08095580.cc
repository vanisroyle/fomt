#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_08095580 renders the eight visible rows of the item name list. Row
// tiles live at object+0x374 with a 0x504-byte stride; the first visible
// index is the scroll byte at object+0x366 times eight. Records flagged
// with bit 0x10 are drawn by name, everything else is hidden behind one
// '?' (0x3f) per name character. Each row queues a DMA copy of its tiles
// to 0x06002000 + row*0x500. The tail recomputes the row count and the
// page-number digit bytes.

EC void FillMessageTiles(u32, void *, u32);
EC void DrawMessageTileStringWithColors(u32, void *, u32, u32, u32, u32, u32);
EC void func_0809A970(void *, void *, u32);
EC void __4FoodUi(u8 *, u32);
EC u8 *GetName__C4Food(u8 *);
EC void __7ArticleUi(u8 *, u32);
EC u8 *GetName__C7Article(u8 *);
EC void *HardwareContext_GetDmaQueue(void *);
EC void DmaCommand_InitializeCopy(void *, void const *, void const *, u32);
EC void *malloc(u32);
EC void *func_080D3BC0(u32);
EC void free(void *);
EC int __divsi3(int, int);
EC int __modsi3(int, int);

// gcc2 DMA-command vector push_back (same shape as func_0807A554's helper):
// copy the command into the end slot when capacity remains, otherwise grow.
static SECTION(".text.f3_08095580") void PushDmaCommand08095580(u32 * queue, void const * command)
{
    u8 * end = reinterpret_cast<u8 *>(queue[1]);
    if (end != reinterpret_cast<u8 *>(queue[3]))
    {
        if (end != 0)
        {
            memcpy(end, command, 0x10);
        }
        queue[1] += 4;
        return;
    }
    u32 size = (end - reinterpret_cast<u8 *>(queue[0])) >> 4;
    u32 extra = 1;
    u32 grow = size >= 1 ? size : 1;
    u32 total = size + grow;
    u8 * memory = 0;
    u32 bytes = 0;
    if (total != 0)
    {
        bytes = total << 4;
        memory = static_cast<u8 *>(malloc(bytes));
        if (memory == 0)
        {
            memory = static_cast<u8 *>(func_080D3BC0(bytes));
        }
    }
    u8 * write = memory;
    u8 * read = reinterpret_cast<u8 *>(queue[0]);
    if (read != end)
    {
        u32 count = (end - read) >> 4;
        write = static_cast<u8 *>(memmove(memory, read, count << 4)) + (count << 4);
    }
    if (write != 0)
    {
        memcpy(write, command, 0x10);
    }
    write += 0x10;
    if (read != 0)
    {
        free(read);
    }
    queue[0] = reinterpret_cast<u32>(memory);
    queue[1] = reinterpret_cast<u32>(write);
    queue[3] = reinterpret_cast<u32>(memory + bytes);
}

EC SECTION(".text.f3_08095580") void func_08095580(void * object)
{
    u8 * self = static_cast<u8 *>(object);

    *reinterpret_cast<u8 *>(self + 0x365) = 0;
    u32 scrollBase = *reinterpret_cast<u8 *>(self + 0x366) << 3;

    for (u32 row = 0; row <= 7; row++)
    {
        u8 * tiles = self + 0x374 + row * 0x504;
        FillMessageTiles(0x00020014, tiles, 0);

        u32 index = scrollBase + row;
        if (index < *reinterpret_cast<u8 *>(self + 0x368))
        {
            u8 record[0x14] = {};
            func_0809A970(*reinterpret_cast<u8 **>(self + 0x8c) + 0x2214, record, index);

            u32 id = *reinterpret_cast<u16 *>(record);
            u8 * name;
            if (id <= 0xab)
            {
                u8 food[8] = {};
                __4FoodUi(food, id - 1);
                name = GetName__C4Food(food);
            }
            else
            {
                u8 article[8] = {};
                __7ArticleUi(article, id - 0xac);
                name = GetName__C7Article(article);
            }

            if ((record[0x13] & 0x10) != 0)
            {
                DrawMessageTileStringWithColors(0x00020014, tiles, 0, 0, reinterpret_cast<u32>(name), 0, 1);
            }
            else
            {
                // Unknown item: mask the name behind one '?' per character.
                u8 hidden[0x20];
                u32 length = 0;
                while (name[length] != 0)
                {
                    hidden[length] = 0x3f;
                    length++;
                }
                hidden[length] = 0;
                DrawMessageTileStringWithColors(0x00020014, tiles, 0, 0, reinterpret_cast<u32>(hidden), 0, 1);
            }
            *reinterpret_cast<u8 *>(self + 0x365) += 1;
        }

        u8 command[0x10];
        void * queue = HardwareContext_GetDmaQueue(object);
        DmaCommand_InitializeCopy(command, tiles, reinterpret_cast<const void *>(0x06002000 + row * 0x500), 0x500);
        PushDmaCommand08095580(static_cast<u32 *>(queue), command);
    }

    // Recompute the row count, clamp the cursor and split the page numbers
    // into tens/ones digit bytes.
    u8 * drawn = reinterpret_cast<u8 *>(self + 0x365);
    *drawn -= 1;
    if (*reinterpret_cast<u8 *>(self + 0x364) > *drawn)
    {
        *reinterpret_cast<u8 *>(self + 0x364) = *drawn;
    }
    int page = *reinterpret_cast<u8 *>(self + 0x366) + 1;
    *reinterpret_cast<u8 *>(self + 0x369) = static_cast<u8>(__divsi3(page, 0xa));
    *reinterpret_cast<u8 *>(self + 0x36a) = static_cast<u8>(__modsi3(page, 0xa));
    *reinterpret_cast<u8 *>(self + 0x36b) = 0xd;
    int total = *reinterpret_cast<u8 *>(self + 0x367) + 1;
    *reinterpret_cast<u8 *>(self + 0x36c) = static_cast<u8>(__divsi3(total, 0xa));
    *reinterpret_cast<u8 *>(self + 0x36d) = static_cast<u8>(__modsi3(total, 0xa));
}

#endif

#include "prelude.h"

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_0807A554 redraws one row of a scrolling menu message area: it clears
// the tile buffer, optionally draws the row's formatted string, and pushes a
// DMA copy command for the row onto the hardware DMA queue. The queue is a
// manually grown vector of 16-byte DmaCommand elements (begin/end/capacity
// pointers at offsets 0/4/0xc), so the push_back reallocation is spelled out.

EC void FillMessageTiles(u32, void *, u32);
EC void func_0807A708(void *, u32, void *);
EC void DrawMessageTileStringWithColors(u32, void *, u32, u32, void *, u32, u32);
EC void * HardwareContext_GetDmaQueue(void *);
EC void DmaCommand_InitializeCopy(void *, void const *, void const *, u32);
EC void * malloc(u32);
EC void free(void *);
EC void * func_080D3BC0(u32);

// Append one 16-byte command to the vector at `queue`, growing it when full.
static SECTION(".text.f3_0807A554") void PushDmaCommand(u32 * queue, u8 const * command)
{
    u32 begin = queue[0];
    u32 end = queue[1];
    u32 capacity = queue[3];
    if (end != capacity)
    {
        if (end != 0)
            memcpy(reinterpret_cast<void *>(end), command, 0x10);
        queue[1] = end + 0x10;
        return;
    }

    u32 size = static_cast<i32>(end - begin) >> 4;
    u32 extra = 1;
    u32 count = size + (size >= 1 ? size : extra);
    u8 * storage = 0;
    u32 bytes = 0;
    if (count != 0)
    {
        bytes = count << 4;
        storage = static_cast<u8 *>(malloc(bytes));
        if (storage == 0)
            storage = static_cast<u8 *>(func_080D3BC0(bytes));
    }

    // Copy the live elements into the new storage.
    u8 * out = storage;
    u32 scan = begin;
    while (scan != end)
    {
        if (out != 0)
            memcpy(out, reinterpret_cast<void *>(scan), 0x10);
        scan += 0x10;
        out += 0x10;
    }

    // Append the new element `extra` times (extra is always 1 here; the
    // original has an unrolled fast path for that case).
    u32 remaining = extra;
    while (remaining != 0)
    {
        if (out != 0)
            memcpy(out, command, 0x10);
        remaining -= 1;
        out += 0x10;
    }

    if (begin != 0)
        free(reinterpret_cast<void *>(begin));
    queue[0] = reinterpret_cast<u32>(storage);
    queue[1] = reinterpret_cast<u32>(out);
    queue[3] = reinterpret_cast<u32>(storage) + bytes;
}

EC SECTION(".text.f3_0807A554") void func_0807A554(void * object)
{
    u8 * self = static_cast<u8 *>(object);
    u32 position = *reinterpret_cast<u16 *>(self + 0x840);
    u32 limit = *reinterpret_cast<u16 *>(self + 0x842);
    i32 row;
    u32 tileRow;
    if (position > limit)
    {
        row = static_cast<i32>(position >> 4) + 8;
        tileRow = ((position >> 4) + 0xa) & 0xf;
    }
    else
    {
        row = static_cast<i32>(position >> 4) - 2;
        tileRow = (position >> 4) & 0xf;
    }

    void * tiles = self + 0x14;
    FillMessageTiles(0x0002001c, tiles, 0);
    if (row >= 0)
    {
        u32 entries = *reinterpret_cast<u32 *>(self + 0xa5c);
        u32 text = *reinterpret_cast<u32 *>(entries + static_cast<u32>(row) * 4 + 4);
        if (text != 0)
        {
            u8 formatted[0x20];
            func_0807A708(object, text, formatted);
            DrawMessageTileStringWithColors(0x0002001c, tiles, 0, 0, formatted, 0, 1);
        }
    }

    u32 * queue = static_cast<u32 *>(HardwareContext_GetDmaQueue(object));
    u8 command[0x10];
    const void * destination = reinterpret_cast<const void *>(tileRow * 0x700 + 0x06000c00);
    DmaCommand_InitializeCopy(command, tiles, destination, 0x700);
    PushDmaCommand(queue, command);
}

#endif

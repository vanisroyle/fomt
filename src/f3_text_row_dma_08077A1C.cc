#include "prelude.h"

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_08077A1C redraws one row of a centered scrolling text line: it clears
// the tile buffer, copies the row's string centered into a space-padded
// buffer, draws it, advances the row counter, and pushes a DMA copy command
// for the row onto the hardware DMA queue vector.

EC void FillMessageTiles(u32, void *, u32);
EC void DrawMessageTileStringWithColors(u32, void *, u32, u32, void *, u32, u32);
EC void * HardwareContext_GetDmaQueue(void *);
EC void DmaCommand_InitializeCopy(void *, void const *, void const *, u32);
EC void * malloc(u32);
EC void free(void *);
EC void * func_080D3BC0(u32);

// Append one 16-byte command to the vector at `queue`, growing it when full.
static SECTION(".text.f3_08077A1C") void PushDmaCommand(u32 * queue, u8 const * command)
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

EC SECTION(".text.f3_08077A1C") void func_08077A1C(void * object)
{
    u8 * self = static_cast<u8 *>(object);
    u32 row = *reinterpret_cast<u32 *>(self + 0x71c);
    u32 tileRow = (row + 0xb) & 0xf;
    void * tiles = self + 0x14;
    FillMessageTiles(0x0002001c, tiles, 0);
    if (self[0x728] != 0)
    {
        u32 index = *reinterpret_cast<u32 *>(self + 0x71c);
        u32 table = *reinterpret_cast<u32 *>(self + 0x72c);
        u8 const * text = reinterpret_cast<u8 const *>(*reinterpret_cast<u32 *>(table + index * 4));
        if (text != 0)
        {
            u8 buf[0x24] = {};
            for (i32 i = 0x1e; i >= 0; i--)
                buf[i] = 0x20;
            buf[0x20] = 0;
            i32 len = 0;
            while (text[len] != 0)
                len++;
            if (len > 0)
            {
                i32 offset = (0x1c - len) >> 1;
                for (i32 i = 0; i < len; i++)
                    buf[offset + i] = text[i];
            }
            DrawMessageTileStringWithColors(0x0002001c, tiles, 0, 0, buf, 0, 1);
        }
        else
        {
            self[0x728] = 0;
        }
    }
    *reinterpret_cast<u32 *>(self + 0x71c) += 1;

    u32 * queue = static_cast<u32 *>(HardwareContext_GetDmaQueue(object));
    u8 command[0x10];
    const void * destination = reinterpret_cast<const void *>(tileRow * 0x700 + 0x06000c00);
    DmaCommand_InitializeCopy(command, tiles, destination, 0x700);
    PushDmaCommand(queue, command);
}

#endif

#include "prelude.h"
#include <string.h>
#include <stdlib.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_08076EA8 draws the visible window of the scrollable message lists:
// entries of the two display vectors are clipped against the scroll offset,
// their tiles and palettes are queued for DMA, and the first list also gets
// OAM sprites. Returns 1.

EC void *HardwareContext_GetDmaQueue(void *);
EC void *HardwareContext_GetOamBuffer(void *);
EC void DmaCommand_InitializeCopy(void *, u32, u32, u32);
EC void InitializeMessageSpriteAttributes(void *, u32, u32, u32, u32, u32, u32, u32);
EC void func_08075C88(void *, u32);
EC void func_080D3BC0(u32);

static SECTION(".text.f3_08076EA8") void PushDmaCommand08076EA8(u8 * queue, u32 const * command)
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

EC SECTION(".text.f3_08076EA8") u32 func_08076EA8(void * object)
{
    u8 * self = static_cast<u8 *>(object);
    u8 * context = *reinterpret_cast<u8 **>(self);
    i16 scroll = *reinterpret_cast<i16 *>(self + 0x590);

    // First list: tiles, palettes and OAM sprites for the visible entries.
    u8 * firstList = self + 0x594;
    u32 count = (*reinterpret_cast<u8 **>(firstList + 4) - *reinterpret_cast<u8 **>(firstList)) / 0x10;
    u32 first = 0;
    while (first < count && static_cast<i16>(*reinterpret_cast<i16 *>(*reinterpret_cast<u8 **>(firstList) + first * 0x10)) + 0x30 < scroll)
    {
        first++;
    }

    u32 tileSlot = 0;
    for (u32 index = first; index < count; index++)
    {
        u8 * entry = *reinterpret_cast<u8 **>(firstList) + index * 0x10;
        if (static_cast<i16>(*reinterpret_cast<i16 *>(entry)) > scroll + 0xa0)
        {
            break;
        }

        u32 command[4];
        u8 * queue = static_cast<u8 *>(HardwareContext_GetDmaQueue(context));
        DmaCommand_InitializeCopy(command, *reinterpret_cast<u32 *>(entry + 8), (tileSlot * 4 + 0x20) * 0x20 + 0x06010000, 0x80);
        PushDmaCommand08076EA8(queue, command);

        queue = static_cast<u8 *>(HardwareContext_GetDmaQueue(context));
        DmaCommand_InitializeCopy(command, *reinterpret_cast<u32 *>(entry + 0xc), 0x05000200 + (tileSlot + 2) * 0x20, 0x20);
        PushDmaCommand08076EA8(queue, command);

        u8 * oam = static_cast<u8 *>(HardwareContext_GetOamBuffer(context));
        u32 attributes[8] = {};
        InitializeMessageSpriteAttributes(attributes, *reinterpret_cast<u32 *>(entry + 4), static_cast<i16>(*reinterpret_cast<i16 *>(entry)) - scroll, tileSlot * 4 + 0x20, 1, 1, 0, tileSlot + 2);
        if (oam[0] <= 0x7f)
        {
            u8 * sprite = oam + 4 + oam[0] * 8;
            *reinterpret_cast<u32 *>(sprite) = attributes[0];
            *reinterpret_cast<u16 *>(sprite + 4) = *reinterpret_cast<u16 *>(attributes + 1);
            oam[0] = oam[0] + 1;
        }
        tileSlot++;
    }

    // Second list: raw DMA entries for the visible window.
    u8 * secondList = self + 0x5a4;
    u32 secondCount = (*reinterpret_cast<u8 **>(secondList + 4) - *reinterpret_cast<u8 **>(secondList)) / 0x10;
    u32 secondFirst = 0;
    while (secondFirst < secondCount && static_cast<i16>(*reinterpret_cast<i16 *>(*reinterpret_cast<u8 **>(secondList) + secondFirst * 0x10)) + 0x30 < scroll)
    {
        secondFirst++;
    }

    for (u32 index = secondFirst; index < secondCount; index++)
    {
        u8 * entry = *reinterpret_cast<u8 **>(secondList) + index * 0x10;
        if (static_cast<i16>(*reinterpret_cast<i16 *>(entry)) > scroll + 0xa0)
        {
            break;
        }
        u32 command[4];
        u8 * queue = static_cast<u8 *>(HardwareContext_GetDmaQueue(context));
        DmaCommand_InitializeCopy(command, *reinterpret_cast<u32 *>(entry + 4), *reinterpret_cast<u32 *>(entry + 8), *reinterpret_cast<u32 *>(entry + 0xc));
        PushDmaCommand08076EA8(queue, command);
    }

    func_08075C88(*reinterpret_cast<void **>(self + 4), scroll);
    return 1;
}

#endif

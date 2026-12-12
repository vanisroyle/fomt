#include "prelude.h"
#include <string.h>
#include <stdlib.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_0806FBA4 rebuilds the object's display-record vector: for each of the
// three source frame lists of the indexed slot it initializes the animator
// state and appends a record per frame.

EC void func_0805E824(void *, void *, u32, u32);
EC void func_080D3BC0(u32);

EC u8 gUnk_080FBD94[];

static SECTION(".text.f3_0806FBA4") void PushDisplayRecord0806FBA4(u8 * queue, u32 const * record)
{
    u8 * tail = *reinterpret_cast<u8 **>(queue + 4);
    if (tail != *reinterpret_cast<u8 **>(queue + 0xc))
    {
        if (tail != 0)
        {
            memcpy(tail, record, 0x1c);
        }
        *reinterpret_cast<u8 **>(queue + 4) = tail + 0x1c;
        return;
    }

    u8 * end = tail;
    u32 capacity = 1;
    u32 count = (end - *reinterpret_cast<u8 **>(queue)) / 0x1c;
    u32 total = count + (count < 1 ? capacity : count);
    u32 bytes = 0;
    u8 * buffer = 0;
    if (total != 0)
    {
        bytes = total * 0x1c;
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
            memcpy(out, in, 0x1c);
        }
        in += 0x1c;
        out += 0x1c;
    }
    if (capacity == 1)
    {
        if (out != 0)
        {
            memcpy(out, record, 0x1c);
        }
        out += 0x1c;
    }
    else
    {
        u32 n = capacity;
        u8 * at = out;
        while (n != 0)
        {
            if (at != 0)
            {
                memcpy(at, record, 0x1c);
            }
            n -= 1;
            at += 0x1c;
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

EC SECTION(".text.f3_0806FBA4") void func_0806FBA4(void * object, u32 index)
{
    u8 * self = static_cast<u8 *>(object);

    u16 const * table = reinterpret_cast<u16 const *>(gUnk_080FBD94 + index * 4);
    u32 tileBase = table[0];
    u32 recordParam = table[1];
    u8 * slot = self + index * 0x30 + 0xe0;
    u8 * records = self + 0xd0;

    for (u32 list = 0; list < 3; list++)
    {
        u8 * vector = slot + list * 0x10;
        u8 * begin = *reinterpret_cast<u8 **>(vector);
        u8 * end = *reinterpret_cast<u8 **>(vector + 4);
        if (begin == end)
        {
            continue;
        }
        for (u8 * entry = begin; entry != end; entry += 4)
        {
            u8 animatorState[0x14] = {};
            func_0805E824(animatorState, self + 0xa0, *reinterpret_cast<u32 *>(entry), 0x100);

            u32 record[7];
            record[0] = tileBase;
            record[1] = recordParam;
            memcpy(record + 2, animatorState, 0x14);
            PushDisplayRecord0806FBA4(records, record);
            tileBase += 4;
        }
        recordParam += 0xc;
    }
}

#endif

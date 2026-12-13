#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_08097800 processes one event/milestone command. Commands 0x9b-0xa0
// are simple milestone increments. Other commands scan the active milestone
// records; on a match they refresh the record and, for the movement commands
// (0x19, 0x50, 0x7e, 0x8d), bump the same packed counter. When no record
// matches, the function detects whether the milestone state changed at all
// and, if it did, computes the direction bucket pair from the stored and
// current positions — a 9-wide horizontal bucket in object+0x33de and the
// combined 18-code compass direction in object+0x33df.

EC u32 func_0809AA58(void *, u32);
EC void func_0809A970(void *, void *, u32);
EC void func_0809A9C0(void *, void *);
EC void func_080977A0(void *, void *, void *);

// The packed byte at milestone area +0x21c3 holds a 4-bit counter in bits
// 3-6 that wraps at 16.
static SECTION(".text.f3_08097800") void IncrementMilestoneCounter08097800(u8 * area)
{
    u8 * packed = area + 0x21c3;
    u32 counter = ((*packed << 0x19) >> 0x1c) + 1;
    counter &= 0xf;
    *packed = static_cast<u8>((*packed & 0x87) | (counter << 3));
}

EC SECTION(".text.f3_08097800") u32 func_08097800(void * object, i16 * command)
{
    u8 * self = static_cast<u8 *>(object);
    u32 id = static_cast<u16>(command[0]) - 0x9b;
    u8 * area = *reinterpret_cast<u8 **>(self + 0x8c) + 0x2214;

    if (id <= 5)
    {
        if (func_0809AA58(area, static_cast<u16>(command[0])) != 0)
        {
            IncrementMilestoneCounter08097800(*reinterpret_cast<u8 **>(self + 0x8c));
        }
        return 0;
    }

    u32 count = *reinterpret_cast<u8 *>(self + 0x368);
    for (u32 i = 0; i < count; i++)
    {
        func_0809A970(area, self + 0x334, i);
        if (*reinterpret_cast<u16 *>(self + 0x348) != *reinterpret_cast<u16 *>(self + 0x334))
        {
            continue;
        }
        if ((*reinterpret_cast<u8 *>(self + 0x347) & 0x10) != 0)
        {
            break;
        }
        func_0809A9C0(area, self + 0x348);
        u32 cmd = static_cast<u16>(command[0]);
        if (cmd == 0x19 || cmd == 0x50 || cmd == 0x7e || cmd == 0x8d)
        {
            IncrementMilestoneCounter08097800(*reinterpret_cast<u8 **>(self + 0x8c));
        }
        return 1;
    }

    // Detect whether anything in the milestone state changed.
    u16 stored[10];
    memcpy(stored, self + 0x334, sizeof(stored));
    u16 * slots = stored + 1;

    u32 changed = 0;
    u16 * list = reinterpret_cast<u16 *>(self + 0x34a);
    for (u32 i = 0; i <= 7; i++)
    {
        if (list[i] == 0)
        {
            continue;
        }
        u32 j = 0;
        while (j <= 7)
        {
            if (list[i] == slots[j])
            {
                slots[j] = 0;
                break;
            }
            j++;
        }
        if (j == 8)
        {
            changed = 1;
            break;
        }
    }
    if (changed == 0)
    {
        for (u32 j = 0; j <= 7; j++)
        {
            if (slots[j] != 0)
            {
                changed = 1;
                break;
            }
        }
    }
    if ((*reinterpret_cast<u16 *>(self + 0x35a) << 0x14) != (*reinterpret_cast<u16 *>(self + 0x346) << 0x14))
    {
        changed = 1;
    }
    if (changed == 0)
    {
        return 2;
    }

    // Refresh the stored state, then bucketize the position delta.
    i16 current[8];
    func_080977A0(object, self + 0x334, current);
    i32 dx = command[1] - current[1];
    i32 dy = command[2] - current[2];

    u32 horizontal;
    if (dx <= -0xb)
    {
        horizontal = 0;
    }
    else if (dx <= -6)
    {
        horizontal = 1;
    }
    else if (dx <= -2)
    {
        horizontal = 2;
    }
    else if (dx == -1)
    {
        horizontal = 3;
    }
    else if (dx == 0)
    {
        horizontal = 4;
    }
    else if (dx == 1)
    {
        horizontal = 5;
    }
    else if (dx <= 5)
    {
        horizontal = 6;
    }
    else if (dx > 0xa)
    {
        horizontal = 8;
    }
    else
    {
        horizontal = 7;
    }

    u32 direction;
    if (dy <= -0xb)
    {
        direction = horizontal == 8 ? 0x10 : 0x11;
    }
    else if (dy <= -6)
    {
        direction = horizontal == 7 ? 0xe : 0xf;
    }
    else if (dy <= -2)
    {
        direction = horizontal == 6 ? 0xc : 0xd;
    }
    else if (dy == -1)
    {
        direction = horizontal == 5 ? 0xa : 0xb;
    }
    else if (dy == 0)
    {
        direction = horizontal == 4 ? 8 : 9;
    }
    else if (dy == 1)
    {
        direction = horizontal == 3 ? 6 : 7;
    }
    else if (dy <= 5)
    {
        direction = horizontal == 2 ? 4 : 5;
    }
    else if (dy <= 0xa)
    {
        direction = horizontal == 1 ? 2 : 3;
    }
    else
    {
        direction = horizontal != 0 ? 1 : 0;
    }

    *reinterpret_cast<u8 *>(self + 0x33de) = static_cast<u8>(horizontal);
    *reinterpret_cast<u8 *>(self + 0x33df) = static_cast<u8>(direction);
    return 3;
}

#endif

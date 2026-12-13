#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_0809A58C classifies an item record against the group table
// gUnk_0810110C.  Each 0x14-byte group entry carries a result id, bit
// masks, a required-slot id list at +8, an optional weight table at +0xc
// and a bit-weight table at +0x10.  The item's eight slot ids are consumed
// as they are matched; when every requirement of a group is satisfied the
// group id is stored in the output and the accumulated weights are
// returned with it.

struct GroupWeight0809A58C
{
    u16 mask;
    i8 weightA;
    i8 weightB;
};

EC u8 gUnk_0810110C[];

static SECTION(".text.f3_0809A58C") i32 FindSlotInRange0809A58C(u16 const * slots, u32 base, u32 width)
{
    for (u32 i = 0; i <= 7; i++)
    {
        if (static_cast<u16>(slots[i] - base) <= width)
        {
            return i;
        }
    }
    return -1;
}

EC SECTION(".text.f3_0809A58C") void * func_0809A58C(void * out, u16 const * item)
{
    u16 * result = static_cast<u16 *>(out);

    result[0] = 0;
    result[3] = item[9] & 0xfff;

    u8 const * entry = gUnk_0810110C;
    while (*reinterpret_cast<u16 const *>(entry) != 0)
    {
        result[1] = 0;
        result[2] = 0;

        u16 itemBits = item[9] & 0xfff;
        u16 slots[8];
        for (u32 i = 0; i <= 7; i++)
        {
            slots[i] = item[1 + i];
        }

        u32 failed = 0;
        u16 groupMask = *reinterpret_cast<u16 const *>(entry + 6);
        if (groupMask & 0x1000)
        {
            u32 bits = itemBits & 0x42;
            if (bits != 2)
            {
                failed = (bits ^ 0x40) != 0;
            }
            itemBits &= 0xffbd;
        }

        // Consume the item bits covered by the group mask.
        for (u32 bit = 0; bit <= 0xb; bit++)
        {
            u32 mask = 1 << bit;
            if ((groupMask & mask) == 0)
            {
                continue;
            }
            if (itemBits & mask)
            {
                itemBits ^= mask;
            }
            else
            {
                failed = 1;
            }
        }

        // Remaining bits are matched against the bit-weight table at +0x10.
        if (itemBits != 0)
        {
            GroupWeight0809A58C const * weights = *reinterpret_cast<GroupWeight0809A58C *const *>(entry + 0x10);
            if (weights != 0)
            {
                while (weights->mask != 0)
                {
                    if (itemBits & weights->mask)
                    {
                        itemBits ^= weights->mask;
                        result[1] += weights->weightA;
                        result[2] += weights->weightB;
                    }
                    weights++;
                }
            }
            if (itemBits != 0)
            {
                failed = 1;
            }
        }

        // Consume the required slot ids listed at +8.
        u16 const * required = *reinterpret_cast<u16 *const *>(entry + 8);
        while (*required != 0)
        {
            u16 want = *required;
            i32 found = -1;
            if (want == 0x200)
            {
                found = FindSlotInRange0809A58C(slots, 0x10, 5);
            }
            else if (want == 0x201)
            {
                found = FindSlotInRange0809A58C(slots, 0x1d, 5);
            }
            else if (want == 0x202)
            {
                found = FindSlotInRange0809A58C(slots, 0x23, 5);
            }
            else if (want == 0x203)
            {
                found = FindSlotInRange0809A58C(slots, 0x17, 5);
            }
            else
            {
                u16 mask = want & 0xfff;
                for (u32 i = 0; i <= 7; i++)
                {
                    if (slots[i] == mask)
                    {
                        found = i;
                        if (want & 0x8000)
                        {
                            while (*++required & 0x8000)
                            {
                            }
                        }
                        break;
                    }
                }
            }

            if (found == -1)
            {
                if ((want & 0x8000) == 0)
                {
                    failed = 1;
                    break;
                }
            }
            else
            {
                slots[found] = 0;
            }
            required++;
        }

        // Leftover slots may be consumed by the weight table at +0xc.
        u32 leftover = 0;
        for (u32 i = 0; i <= 7; i++)
        {
            if (slots[i] != 0)
            {
                leftover++;
            }
        }
        if (leftover != 0)
        {
            GroupWeight0809A58C const * weights = *reinterpret_cast<GroupWeight0809A58C *const *>(entry + 0xc);
            if (weights != 0)
            {
                while (weights->mask != 0)
                {
                    for (u32 i = 0; i <= 7; i++)
                    {
                        if (slots[i] == weights->mask)
                        {
                            slots[i] = 0;
                            result[1] += weights->weightA;
                            result[2] += weights->weightB;
                            break;
                        }
                    }
                    weights++;
                }
            }
        }

        leftover = 0;
        for (u32 i = 0; i <= 7; i++)
        {
            if (slots[i] != 0)
            {
                leftover++;
            }
        }
        if (leftover != 0)
        {
            failed = 1;
        }

        if (failed == 0)
        {
            result[0] = *reinterpret_cast<u16 const *>(entry);
            break;
        }
        entry += 0x14;
    }

    return out;
}

#endif

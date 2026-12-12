#include "prelude.h"

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_0809AE6C performs housekeeping on two embedded element lists with
// 8-byte entries (u32 pairs):
//   list 1: count at object+0x8, entries at object+0xc, scroll clamps at
//           object+0x120/0x124
//   list 2: count at object+0xfc, entries at object+0x100, scroll clamps at
//           object+0x128/0x12c
// It clamps the scroll offsets up to the last entry's values, trims list 2
// down to its last three entries by repeatedly erasing the first entry,
// appends one zeroed entry to list 2, and resets list 1 to a single zeroed
// entry. The original compiles inlined std::vector machinery; the net effect
// transcribed here was verified against the assembly control flow.

struct PairList9AE6C
{
    u32 count;
    u32 entries[0x3e][2];
};

static SECTION(".text.f3_0809AE6C") void ClampScrollOffsets(u32 * countPtr, u32 * clampA, u32 * clampB)
{
    u32 count = *countPtr;
    if (count == 0)
        return;
    u32 const * last = reinterpret_cast<u32 const *>(reinterpret_cast<u8 *>(countPtr) + 4 + (count - 1) * 8);
    if (*clampA < last[0])
        *clampA = last[0];
    if (*clampB < last[1])
        *clampB = last[1];
}

EC SECTION(".text.f3_0809AE6C") void func_0809AE6C(void * object)
{
    u8 * self = static_cast<u8 *>(object);
    u32 * count1 = reinterpret_cast<u32 *>(self + 0x8);
    u32 * count2 = reinterpret_cast<u32 *>(self + 0xfc);

    ClampScrollOffsets(count1, reinterpret_cast<u32 *>(self + 0x120), reinterpret_cast<u32 *>(self + 0x124));
    ClampScrollOffsets(count2, reinterpret_cast<u32 *>(self + 0x128), reinterpret_cast<u32 *>(self + 0x12c));

    // Trim list 2 to its last three entries by erasing the first entry
    // (memmoving the rest down) until at most three remain.
    while (*count2 > 3)
    {
        if (*count2 != 0)
        {
            u8 * base = self + 0x100;
            u8 * end = self + 0xfc + *count2 * 8 + 4;
            u8 * second = self + 0x108;
            if (second != end)
            {
                i32 elements = static_cast<i32>(end - second) >> 3;
                u32 * dst = reinterpret_cast<u32 *>(base);
                u32 * src = reinterpret_cast<u32 *>(second);
                while (elements > 0)
                {
                    dst[0] = src[0];
                    dst[1] = src[1];
                    dst += 2;
                    src += 2;
                    elements--;
                }
            }
        }
        *count2 -= 1;
    }

    // Append one zeroed entry to list 2.
    if (*count2 <= 3)
    {
        u32 * slot = reinterpret_cast<u32 *>(self + 0xfc + *count2 * 8 + 4);
        slot[0] = 0;
        slot[1] = 0;
        *count2 += 1;
    }

    // Reset list 1 to a single zeroed entry.
    u32 * first = reinterpret_cast<u32 *>(self + 0xc);
    first[0] = 0;
    first[1] = 0;
    *count1 = 1;
}

#endif

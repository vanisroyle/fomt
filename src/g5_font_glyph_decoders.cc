#include "prelude.h"

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: literal transcription of the IWRAM ARM font glyph decoders;
// the matching build uses the original ARM machine code incbin'd in
// asm/code_iwram.s. These are the routines to modify when upgrading to a
// bigger font.
//
// Both decoders expand 1-bit-per-pixel glyph bitmap rows into the game's
// 4-bit-per-pixel tile format. Glyphs are 16 tile rows tall: rows 0-1 are
// blank padding, rows 2-13 carry the 12 bitmap rows, row 14 carries the
// final nibble carry-out, and row 15 is blank. The output is two tiles:
// rows 0-7 in the first (words 0-7), rows 8-15 in the second (words 8-15),
// and each row produces one word per tile half with the pixel bits expanded
// to nibble interleaves.
//
// func_03000714 decodes wide glyphs: 16 pixels per row stored as one u16,
// the low byte expanding into one nibble stream and the high byte into a
// second stream that is interleaved for the doubled width.
//
// func_0300085C decodes narrow glyphs: 8 pixels per row stored as one byte.
//
// The source reads use the classic unaligned-stream trick: a full u32 is
// loaded whenever the cursor is word-aligned and the not-yet-consumed upper
// bytes are shifted down on the odd rows, so transcriptions keep the same
// running shift register.

EC SECTION(".text.g5_font_decoders") void func_03000714(u8 const * bitmap, u32 * output) // 0x03000714 wide
{
    uintptr_t cursor = reinterpret_cast<uintptr_t>(bitmap);
    u32 * out = output;
    u32 shiftRegister = 0;
    u32 row = 0;
    u32 r2 = 0;
    u32 r9 = 0;
    u32 r0 = 0, ip = 0, r1 = 0, r3 = 0, r7 = 0, r8 = 0;

    // Rows 0-1 are blank in both tile halves.
    u32 fill = row;
    do
    {
        out[8] = fill;
        row++;
        *out++ = fill;
    } while (row <= 1);

    // Rows 2-13 carry the twelve bitmap rows.
    for (;;)
    {
        r1 = 1;
        u32 mask = 0x80;
        ip = 0;
        r0 = ip;
        if ((cursor & 3) == 0)
        {
            shiftRegister = *reinterpret_cast<u32 const *>(cursor);
        }
        else
        {
            shiftRegister >>= 16;
        }
        cursor += 2;

        r7 = r2 >> 28;
        r9 <<= 4;
        r2 <<= 4;
        u32 saved = r2;

        // Expand the row's sixteen 1-bit pixels into two nibble streams:
        // ip collects the low-byte pixels, r0 the high-byte pixels.
        do
        {
            if ((shiftRegister & mask) != 0)
            {
                ip |= r1;
            }
            if ((shiftRegister & (mask << 8)) != 0)
            {
                r0 |= r1;
            }
            r1 <<= 4;
            mask >>= 1;
        } while (mask != 0);

        r3 = ip >> 28;
        r0 = r3 | (r0 << 4);
        ip <<= 4;
        r8 = r0 << 4;
        r2 = r8 | r7;
        r7 = ip >> 28;
        r3 = r7 | r9;
        r3 = r2 | r3;
        r3 = r3 & ~r0;
        r1 = r0 | (r3 << 1);
        r9 = r0;
        row++;
        r2 = saved;
        r3 = (r2 | (ip << 4)) & ~ip;
        out[8] = r1;
        r3 = ip | (r3 << 1);
        *out++ = r3;
        r2 = ip;
        if (row == 8)
        {
            out += 8;
        }
        if (row > 13)
        {
            break;
        }
    }

    // Row 14 carries the final carry-out nibbles, row 15 is blank.
    r3 = (r8 | r7) << 1;
    r2 = r2 << 5;
    out[8] = r3;
    row++;
    *out++ = r2;
    if (row <= 15)
    {
        fill = 0;
        do
        {
            out[8] = fill;
            row++;
            *out++ = fill;
        } while (row <= 15);
    }
}

EC SECTION(".text.g5_font_decoders") void func_0300085C(u8 const * bitmap, u32 * output) // 0x0300085C narrow
{
    uintptr_t cursor = reinterpret_cast<uintptr_t>(bitmap);
    u32 * out = output;
    u32 shiftRegister = 0;
    u32 row = 0;
    u32 r2 = 0, r3 = 0, r7 = 0, r8 = 0, ip = 0, nibble = 0;

    // Rows 0-1 are blank in both tile halves.
    u32 fill = 0;
    do
    {
        out[8] = fill;
        row++;
        *out++ = fill;
    } while (row <= 1);

    // Rows 2-13 carry the twelve bitmap rows, one source byte each.
    for (;;)
    {
        u32 bit = 1;
        u32 mask = 0x80;
        ip = 0;
        if ((cursor & 3) == 0)
        {
            shiftRegister = *reinterpret_cast<u32 const *>(cursor);
        }
        else
        {
            shiftRegister >>= 8;
        }
        cursor += 1;

        r7 = r8 >> 28;
        r2 = r8 << 4;

        // Expand the row's eight 1-bit pixels into the nibble stream ip.
        do
        {
            if ((shiftRegister & mask) != 0)
            {
                ip |= bit;
            }
            bit <<= 4;
            mask >>= 1;
        } while (mask != 0);

        ip <<= 4;
        r3 = (r2 | (ip << 4)) & ~ip;
        r8 = ip;
        nibble = ip >> 28;
        r2 = (nibble | r7) << 1;
        r3 = ip | (r3 << 1);
        out[8] = r2;
        row++;
        *out++ = r3;
        if (row == 8)
        {
            out += 8;
        }
        if (row > 13)
        {
            break;
        }
    }

    // Row 14 carries the final carry-out nibble, row 15 is blank.
    r3 = nibble << 1;
    r2 = r8 << 5;
    out[8] = r3;
    row++;
    *out++ = r2;
    if (row <= 15)
    {
        fill = 0;
        do
        {
            out[8] = fill;
            row++;
            *out++ = fill;
        } while (row <= 15);
    }
}

#endif

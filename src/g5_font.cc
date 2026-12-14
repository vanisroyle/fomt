#include "g5_font.hh"
#include <cstring>

#if !VIETNAMESE_FONT

typedef void (*GlyphDecoder)(void const *, void *);
EC void func_0300085C(void const *, void *);
static inline void DecodeNarrowGlyph(void const * data, void * out)
{
    register void * output asm("r1") = out;
    asm ("" : "+l" (output));
    register GlyphDecoder decoder asm("r2") = func_0300085C;
    asm ("" : "+l" (decoder));
    decoder(data, output);
}

EC void func_03000714(void const *, void *);
static inline void DecodeWideGlyph(void const * data, void * out)
{
    register void * output asm("r1") = out;
    asm ("" : "+l" (output));
    register GlyphDecoder decoder asm("r2") = func_03000714;
    asm ("" : "+l" (decoder));
    decoder(data, output);
}

EC i16 const gUnk_084FA7A0[];
EC i16 const gUnk_08523290[];
EC u8 const gUnk_084F90CC[][12];
EC u8 const gUnk_084FA9A0[][24];
EC u8 const gUnk_08117B20[];
EC u8 const gUnk_08117B2C[];
EC u8 const gUnk_08117B38[];
EC u8 const gUnk_08117B44[];
EC u8 const gUnk_08117B50[];
EC u8 const gUnk_08117B5C[];
EC u8 const gUnk_08117B68[];
EC u8 const gUnk_08117B74[];
EC u8 const gUnk_08117B80[];
EC u8 const gUnk_08117B8C[];
EC u8 const gUnk_08117B98[];
EC u8 const gUnk_08117BA4[];
EC u8 const gUnk_08117BB0[];
EC u8 const gUnk_08117BBC[];
EC u8 const gUnk_08117BC8[];

EC SECTION(".text.g5_080D0D28") int Font_DecodeGlyph(void * output, int encoded_character) // 0x080D0D28
{
    int advance_cells = 0;
    int glyph_index = -1;
    switch (encoded_character)
    {
    case 0xb4: DecodeNarrowGlyph(gUnk_08117B20, output); return 1;
    case 0xb6: DecodeNarrowGlyph(gUnk_08117B2C, output); return 1;
    case 0xb7: DecodeNarrowGlyph(gUnk_08117B38, output); return 1;
    case 0xb1: DecodeNarrowGlyph(gUnk_08117B44, output); return 1;
    case 0xb2: DecodeNarrowGlyph(gUnk_08117B50, output); return 1;
    case 0xb3: DecodeNarrowGlyph(gUnk_08117B5C, output); return 1;
    case 0xbb: DecodeNarrowGlyph(gUnk_08117B68, output); return 1;
    case 0xbc: DecodeNarrowGlyph(gUnk_08117B74, output); return 1;
    case 0xbd: DecodeNarrowGlyph(gUnk_08117B80, output); return 1;
    case 0xbe: DecodeNarrowGlyph(gUnk_08117B8C, output); return 1;
    case 0xbf: DecodeNarrowGlyph(gUnk_08117B98, output); return 1;
    case 0xc0: DecodeNarrowGlyph(gUnk_08117BA4, output); return 1;
    case 0xc1: DecodeNarrowGlyph(gUnk_08117BB0, output); return 1;
    case 0xc2: DecodeNarrowGlyph(gUnk_08117BBC, output); return 1;
    case 0xc3: DecodeNarrowGlyph(gUnk_08117BC8, output); return 1;
    }
    if (encoded_character > 0)
    {
        if (encoded_character <= 0xff)
        {
            glyph_index = gUnk_084FA7A0[encoded_character];
            advance_cells = 1;
        }
        else if (encoded_character <= 0xffff)
        {
            int shift_jis_index = GetShiftJisGlyphIndex(encoded_character);
            if (shift_jis_index >= 0)
            {
                glyph_index = gUnk_08523290[shift_jis_index];
                advance_cells = 2;
            }
        }
    }
    if (output != nullptr)
    {
        if (glyph_index >= 0)
        {
            if (advance_cells != 1)
                DecodeWideGlyph(gUnk_084FA9A0[glyph_index], output);
            else
                DecodeNarrowGlyph(gUnk_084F90CC[glyph_index], output);
        }
        else
            memset(output, 0, 0x80);
    }
    int return_width = 0;
    if (glyph_index >= 0)
        return_width = advance_cells;
    return return_width;
}


#else // VIETNAMESE_FONT: 15-row halfwidth font build

// Vietnamese halfwidth build: the small font carries 15 bitmap rows per glyph
// (rows 0-14 of the 16-row tile, user-drawn art; untouched slots keep their
// original 12-row bitmaps at rows 2-13). Tagged double-byte map entries
// (0x4000 bit) reference narrow small-font glyphs directly. This decoder
// replicates the original nibble/shadow expansion exactly, parameterized on
// the bitmap row window; wide large-font glyphs still use the original
// 12-row decoder.

typedef void (*GlyphDecoder)(void const *, void *);
EC void func_03000714(void const *, void *);
static inline void DecodeWideGlyph(void const * data, void * out)
{
    register void * output asm("r1") = out;
    asm ("" : "+l" (output));
    register GlyphDecoder decoder asm("r2") = func_03000714;
    asm ("" : "+l" (decoder));
    decoder(data, output);
}

EC i16 const gUnk_084FA7A0[];
EC i16 const gUnk_08523290[];
EC u8 const gVnFontSmall[][15];
EC u8 const gUnk_084FA9A0[][24];
EC u8 const gUnk_08117B20[];
EC u8 const gUnk_08117B2C[];
EC u8 const gUnk_08117B38[];
EC u8 const gUnk_08117B44[];
EC u8 const gUnk_08117B50[];
EC u8 const gUnk_08117B5C[];
EC u8 const gUnk_08117B68[];
EC u8 const gUnk_08117B74[];
EC u8 const gUnk_08117B80[];
EC u8 const gUnk_08117B8C[];
EC u8 const gUnk_08117B98[];
EC u8 const gUnk_08117BA4[];
EC u8 const gUnk_08117BB0[];
EC u8 const gUnk_08117BBC[];
EC u8 const gUnk_08117BC8[];

static SECTION(".text.g5_080D0D28") void DecodeNarrowVN(u8 const * bitmap, u32 * output, int firstRow, int rowCount)
{
    u32 lo[16] = {};
    u32 hi[16] = {};
    u32 r8 = 0;
    u32 nibble = 0;
    int row = firstRow;
    for (int i = 0; i < rowCount; i++, row++)
    {
        u8 bits = bitmap[i];
        u32 ip = 0;
        u32 bit = 1;
        for (u32 mask = 0x80; mask != 0; mask >>= 1, bit <<= 4)
        {
            if ((bits & mask) != 0)
                ip |= bit;
        }
        u32 r7 = r8 >> 28;
        u32 r2prev = r8 << 4;
        ip <<= 4;
        u32 r3 = (r2prev | (ip << 4)) & ~ip;
        r8 = ip;
        nibble = ip >> 28;
        hi[row] = (nibble | r7) << 1;
        lo[row] = ip | (r3 << 1);
    }
    if (row <= 15)
    {
        hi[row] = nibble << 1;
        lo[row] = r8 << 5;
    }
    for (int n = 0; n < 16; n++)
    {
        if (n < 8)
        {
            output[n] = lo[n];
            output[n + 8] = hi[n];
        }
        else
        {
            output[n + 8] = lo[n];
            output[n + 16] = hi[n];
        }
    }
}

static inline void DecodeNarrowFontGlyph(void const * data, void * out)
{
    DecodeNarrowVN((u8 const *)data, (u32 *)out, 0, 15);
}

static inline void DecodeNarrowSpecialGlyph(void const * data, void * out)
{
    DecodeNarrowVN((u8 const *)data, (u32 *)out, 2, 12);
}

EC SECTION(".text.g5_080D0D28") int Font_DecodeGlyph(void * output, int encoded_character)
{
    int advance_cells = 0;
    int glyph_index = -1;
    int narrow = 0;
    switch (encoded_character)
    {
    case 0xb4: DecodeNarrowSpecialGlyph(gUnk_08117B20, output); return 1;
    case 0xb6: DecodeNarrowSpecialGlyph(gUnk_08117B2C, output); return 1;
    case 0xb7: DecodeNarrowSpecialGlyph(gUnk_08117B38, output); return 1;
    case 0xb1: DecodeNarrowSpecialGlyph(gUnk_08117B44, output); return 1;
    case 0xb2: DecodeNarrowSpecialGlyph(gUnk_08117B50, output); return 1;
    case 0xb3: DecodeNarrowSpecialGlyph(gUnk_08117B5C, output); return 1;
    case 0xbb: DecodeNarrowSpecialGlyph(gUnk_08117B68, output); return 1;
    case 0xbc: DecodeNarrowSpecialGlyph(gUnk_08117B74, output); return 1;
    case 0xbd: DecodeNarrowSpecialGlyph(gUnk_08117B80, output); return 1;
    case 0xbe: DecodeNarrowSpecialGlyph(gUnk_08117B8C, output); return 1;
    case 0xbf: DecodeNarrowSpecialGlyph(gUnk_08117B98, output); return 1;
    case 0xc0: DecodeNarrowSpecialGlyph(gUnk_08117BA4, output); return 1;
    case 0xc1: DecodeNarrowSpecialGlyph(gUnk_08117BB0, output); return 1;
    case 0xc2: DecodeNarrowSpecialGlyph(gUnk_08117BBC, output); return 1;
    case 0xc3: DecodeNarrowSpecialGlyph(gUnk_08117BC8, output); return 1;
    }
    if (encoded_character > 0)
    {
        if (encoded_character <= 0xff)
        {
            glyph_index = gUnk_084FA7A0[encoded_character];
            advance_cells = 1;
            narrow = 1;
        }
        else if (encoded_character <= 0xffff)
        {
            int shift_jis_index = GetShiftJisGlyphIndex(encoded_character);
            if (shift_jis_index >= 0)
            {
                glyph_index = gUnk_08523290[shift_jis_index];
                advance_cells = 2;
                if (glyph_index >= 0x4000)
                {
                    glyph_index &= 0x3fff;
                    advance_cells = 1;
                    narrow = 1;
                }
            }
        }
    }
    if (output != nullptr)
    {
        if (glyph_index >= 0)
        {
            if (narrow)
                DecodeNarrowFontGlyph(gVnFontSmall[glyph_index], output);
            else
                DecodeWideGlyph(gUnk_084FA9A0[glyph_index], output);
        }
        else
            memset(output, 0, 0x80);
    }
    int return_width = 0;
    if (glyph_index >= 0)
        return_width = advance_cells;
    return return_width;
}

#endif

#include "g5_font.hh"

EC SECTION(".text.g5_080D0CD4") int GetShiftJisGlyphIndex(int encoded_character) // 0x080D0CD4
{
    if ((u32) encoded_character > 0xffff)
        return -1;
    int trail_byte = encoded_character & 0xff;
    int lead_byte = (encoded_character & 0xff00) >> 8;
    if ((u32) (trail_byte - 0x40) > 0xbc || (u32) lead_byte <= 0x80 || (u32) lead_byte > 0xea || (u32) (lead_byte - 0xa0) <= 0x3f)
        return -1;
    if ((u32) lead_byte <= 0x9f)
        lead_byte -= 0x81;
    else
        lead_byte -= 0xc1;
    trail_byte -= 0x40;
    return lead_byte * 189 + trail_byte;
}

EC SECTION(".text.g5_080CA6F4") void HandleMenuBg1ScanlineInterrupt() // 0x080CA6F4
{
    switch (*(volatile u8 *) 0x04000006)
    {
    case 23:
    {
        while ((*(volatile u16 *) 0x04000004 & 2) == 0) {}
        *(volatile u16 *) 0x0400000c = 0x3e43;
        *(volatile u16 *) 0x04000004 &= 0xff;
        u32 scanline_compare = 0x9f00;
        u32 flags = *(volatile u16 *) 0x04000004;
        *(volatile u16 *) 0x04000004 = scanline_compare | flags;
        break;
    }
    case 159:
    {
        *(volatile u16 *) 0x0400000c = 0x3e41;
        *(volatile u16 *) 0x04000004 &= 0xff;
        u32 scanline_compare = 0x1700;
        u32 flags = *(volatile u16 *) 0x04000004;
        *(volatile u16 *) 0x04000004 = scanline_compare | flags;
        break;
    }
    }
}

EC SECTION(".text.unpack_080D1518") void func_080D1518(void)
{
    asm volatile("movs r6, #0xf\n\tmovs r5, #0\n1:\n\tldrh r2, [r0, #2]\n\tlsr r1, r2, #4\n\tlsr r3, r2, #0xc\n\tlsr r4, r2, #8\n\tadd r1, r1, r5\n\tadd r2, r2, r1\n\tadd r3, r3, r2\n\tadd r5, r4, r3\n\tand r1, r6\n\tand r2, r6\n\tand r5, r6\n\tlsl r1, r1, #4\n\tlsl r3, r3, #0xc\n\tlsl r4, r5, #8\n\torr r1, r2\n\torr r1, r3\n\torr r1, r4\n\tstrh r1, [r0, #2]\n\tadd r0, #2\n\tcmp r0, r8\n\tblo 1b");
}
EC SECTION(".text.unpack_080D1548") void func_080D1548(void)
{
    asm volatile("movs r5, #0xff\n\tmovs r4, #0\n1:\n\tldrh r2, [r0, #2]\n\tlsr r3, r2, #8\n\tadd r2, r2, r4\n\tand r2, r5\n\tadd r4, r3, r2\n\tlsl r1, r4, #8\n\torr r1, r2\n\tstrh r1, [r0, #2]\n\tadd r0, #2\n\tcmp r0, r8\n\tblo 1b");
}
EC SECTION(".text.unpack_080D1564") void func_080D1564(void)
{
    asm volatile("movs r4, #0\n1:\n\tldrh r2, [r0, #2]\n\tadd r4, r4, r2\n\tstrh r4, [r0, #2]\n\tadd r0, #2\n\tcmp r0, r8\n\tblo 1b");
}
EC SECTION(".text.unpack_080D1574") void func_080D1574(void)
{
    asm volatile("movs r3, #0xff\n\tlsl r6, r3, #8\n\tmovs r4, #0\n\tmovs r5, #0\n1:\n\tldrh r2, [r0, #2]\n\tadd r4, r4, r2\n\tand r4, r3\n\tadd r5, r5, r2\n\tand r5, r6\n\tadd r1, r5, #0\n\torr r1, r4\n\tstrh r1, [r0, #2]\n\tadd r0, #2\n\tcmp r0, r8\n\tblo 1b");
}

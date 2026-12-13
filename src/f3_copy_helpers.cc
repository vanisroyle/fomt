#include "prelude.h"

EC void * func_080E3398(void *, void *, void *, u32);

EC SECTION(".text.f3_0807AFF4") u32 func_0807AFF4(void * self)
{
    register u32 offset asm("r2") = 0xa6;
    offset <<= 4;
    register u8 * pairAddress asm("r1") = static_cast<u8 *>(self) + offset;
    register void * first asm("r2") = *reinterpret_cast<void **>(pairAddress);
    register void * end asm("r4") = *reinterpret_cast<void **>(pairAddress + 4);
    register u32 secondOffset asm("r1") = 0x84;
    secondOffset <<= 4;
    register u8 * object asm("r0") = static_cast<u8 *>(self) + secondOffset;
    register u32 key asm("r0") = *reinterpret_cast<u16 *>(object);
    key >>= 4;
    void * stack[2];
    stack[1] = reinterpret_cast<void *>(key);
    stack[0] = nullptr;
    register void * argument0 asm("r0") = first;
    asm("" : "+r"(argument0));
    register void * argument1 asm("r1") = end;
    asm("" : "+r"(argument1));
    register void * argument2 asm("r2") = &stack[1];
    asm("" : "+r"(argument2));
    register void * result asm("r0") = func_080E3398(argument0, argument1, argument2, 0);
    register u32 matched asm("r2") = 0;
    if (result != end)
    {
        register u32 wanted asm("r1") = reinterpret_cast<u32>(stack[1]);
        register u32 found asm("r0") = *reinterpret_cast<u32 *>(result);
        if (wanted >= found)
            matched = 1;
    }
    return matched;
}

EC SECTION(".text.f3_08077E64") void func_08077E64(void * unused, u32 tileBase, u32 xStart, u32 yStart, u32 widthEnd, u32 heightEnd, u16 * source)
{
    register u32 base asm("r4") = tileBase;
    register u32 xFirst asm("r6") = xStart;
    register u32 y asm("r3") = yStart;
    register u32 width asm("r0") = widthEnd;
    register u32 height asm("r1") = heightEnd;
    register u16 * input asm("r2") = source;
    register u32 xEnd asm("r5") = xFirst + width;
    register u32 yEnd0 asm("r1") = height + y;
    register u32 yEnd asm("sb") = yEnd0;
    register u32 xByte0 asm("r0");
    register u32 xByte asm("r8");
    register u32 tileOffset asm("ip");
    register u32 x asm("r1");
    register u32 nextY asm("r4");
    if (y >= yEnd)
        goto done;
    xByte0 = xFirst << 1;
    xByte = xByte0;
    base <<= 0xb;
    tileOffset = base;
outer:
    x = xFirst;
    nextY = y + 1;
    if (x < xEnd)
    {
        register u32 address asm("r0") = y << 6;
        register u32 vram asm("r3") = 0xc0;
        vram <<= 0x13;
        address += vram;
        address += tileOffset;
        u32 xByteCopy = xByte;
        register u16 * output asm("r3") = reinterpret_cast<u16 *>(xByteCopy + address);
        do
        {
            *output = *input;
            input += 1;
            output += 1;
            x += 1;
        } while (x < xEnd);
    }
    y = nextY;
    if (y < yEnd)
        goto outer;
done:;
}

asm(".section .text.f3_08077E64\n\t.short 0");

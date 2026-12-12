#include "prelude.h"

extern u16 gSramErrorFlags; // 0x03000400
EC void Sram_CopyBytes(void const * source, void * destination, u32 byte_count);

// 0x080006E4
EC bool SramProxy_Read(void * proxy, void * destination, u32 sram_offset, u32 byte_count)
{
    gSramErrorFlags = 0;
    if (byte_count == 0)
        return false;
    else
    {
        Sram_CopyBytes(reinterpret_cast<void *>(0x0E000000 | sram_offset), destination, byte_count);
        return true;
    }
}

EC u32 SramProxy_Write(void *, u32, void const *, u32);

// 0x08000664
EC SECTION(".text.erase") u32 func_08000664(void * proxy)
{
    u8 buffer[8];
    register void * self asm("r6") = proxy;
    register u32 index asm("r2") = 0;
    register u32 fill asm("r3") = 0xff;
    do
    {
        register u8 * base asm("r1") = buffer;
        register u8 * address asm("r0") = base + index;
        register u32 byte asm("r1") = address[0];
        byte |= fill;
        address[0] = byte;
        register u32 next asm("r0") = index + 1;
        next <<= 0x18;
        index = next >> 0x18;
    } while (index <= 7);
    register u32 offset asm("r4") = 0;
    register u32 end asm("r5") = 0x80;
    end <<= 8;
    do
    {
        SramProxy_Write(self, offset, buffer, 8);
        offset += 8;
    } while (offset < end);
    return 1;
}

EC u32 func_080D38D4(void const *, u32, u32);
EC void SramProxy_RecordError(void *, u16);

// 0x080006A4
EC SECTION(".text.write") u32 SramProxy_Write(void * proxy, u32 sram_offset, void const * source, u32 byte_count)
{
    void * self = proxy;
    register u32 offset asm("r4") = sram_offset;
    register void const * input asm("r5") = source;
    register u32 size asm("r2") = byte_count;
    register volatile u16 * errorFlags asm("r1") = &gSramErrorFlags;
    register u32 zero asm("r0") = 0;
    *errorFlags = zero;
    if (size != 0)
    {
        register u32 result asm("r6") = 1;
        register u32 address asm("r1") = 0xe0;
        address <<= 0x14;
        address |= offset;
        if (func_080D38D4(input, address, size) != 0)
        {
            SramProxy_RecordError(self, 0x100);
            result = 0;
        }
        return result;
    }
    return zero;
}

EC u32 Irq_SetHandler(u32, void *);

// 0x08000714
EC SECTION(".text.tail") u32 func_08000714(void * proxy, void * handler)
{
    register u32 index asm("r0") = *reinterpret_cast<u8 *>(static_cast<u8 *>(proxy) + 4);
    register u32 mask asm("r2") = 3;
    index &= mask;
    index += 3;
    return Irq_SetHandler(index, handler);
}

asm(".section .text.tail\n\t.short 0");

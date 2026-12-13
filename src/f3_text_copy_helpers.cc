#include "prelude.h"
EC u8 gUnk_08100A36[];

EC SECTION(".text.f3_08094994") void func_08094994(void * unused, u8 * output, u8 * input)
{
    u8 * originalOutput = output;
    register u8 * inputCursor asm("r4") = input;
    register u32 count asm("r5") = 0;
    register u8 * outputCursor asm("r2");
    register u32 separator asm("ip");
    register u32 value asm("r0");
    register u32 inputValue asm("r1");
    register u32 tableIndex asm("r3");
    register const u8 * table asm("r6");
    if (*inputCursor == 0)
        goto fill;
    value = reinterpret_cast<u32>(gUnk_08100A36);
    value = *reinterpret_cast<u8 *>(value);
    separator = value;
    outputCursor = originalOutput;
outer:
    inputValue = *reinterpret_cast<volatile u8 *>(inputCursor);
    inputCursor += 1;
    tableIndex = 0;
    if (inputValue == separator)
        goto found;
    table = gUnk_08100A36;
search:
    value = tableIndex + 1;
    value <<= 24;
    tableIndex = value >> 24;
    if (tableIndex > 0x60)
        goto invalid;
    value = tableIndex + reinterpret_cast<u32>(table);
    value = *reinterpret_cast<u8 *>(value);
    if (inputValue != value)
        goto search;
found:
    if (tableIndex <= 0x60)
        goto valid;
invalid:
    outputCursor[0] = 0;
    goto fill;
valid:
    value = tableIndex + 1;
    outputCursor[0] = value;
    outputCursor += 1;
    count += 1;
    if (count > 0xb)
        goto fill;
    value = *inputCursor;
    if (value != 0)
        goto outer;
fill:
    if (count > 0xc)
        goto done;
    outputCursor = reinterpret_cast<u8 *>(0);
zeroLoop:
    originalOutput[count] = reinterpret_cast<u32>(outputCursor);
    count += 1;
    if (count <= 0xc)
        goto zeroLoop;
done:;
}

EC SECTION(".text.f3_0809A970") void func_0809A970(void * entries, void * output, u32 index)
{
    register u8 * source0 asm("r0") = static_cast<u8 *>(entries);
    register u8 * output0 asm("r1") = static_cast<u8 *>(output);
    register u32 offset asm("r3") = index;
    offset <<= 2;
    offset += index;
    offset <<= 2;
    source0 += offset;
    register u32 value asm("r2") = *reinterpret_cast<u16 *>(source0);
    *reinterpret_cast<u16 *>(output0) = value;
    register u32 bits asm("r3") = *reinterpret_cast<u16 *>(source0 + 0x12);
    bits <<= 0x14;
    bits >>= 0x14;
    register u32 existing asm("r4") = *reinterpret_cast<u16 *>(output0 + 0x12);
    register u32 masked asm("r2") = 0xfffff000;
    masked &= existing;
    masked |= bits;
    *reinterpret_cast<u16 *>(output0 + 0x12) = masked;
    register u32 sourceFlags asm("r2") = source0[0x13];
    register u32 flagBits asm("r3") = 0x10;
    flagBits &= sourceFlags;
    register u32 outputFlags asm("r4") = output0[0x13];
    register u32 flagMask asm("r2") = 0x11;
    flagMask = -flagMask;
    flagMask &= outputFlags;
    flagMask |= flagBits;
    output0[0x13] = flagMask;
    register u16 * sourceWords asm("r2") = reinterpret_cast<u16 *>(source0 + 2);
    register u16 * outputWords asm("r1") = reinterpret_cast<u16 *>(output0 + 2);
    register i32 count asm("r3") = 7;
    do
    {
        *outputWords = *sourceWords;
        sourceWords += 1;
        outputWords += 1;
        count -= 1;
    } while (count >= 0);
}

EC SECTION(".text.f3_0809A9C0") void func_0809A9C0(void * entries, void * reference)
{
    register u8 * target asm("r2") = static_cast<u8 *>(reference);
    register u8 * entry asm("r3") = static_cast<u8 *>(entries);
    register i32 index asm("r1") = 0;
    register u32 countOffset asm("r4") = 0xa06;
    register u8 * countAddress asm("r0") = entry + countOffset;
    register u32 count asm("r4") = countAddress[0];
    register u32 wanted asm("r5");
    u32 maskConstant;
    register u16 * referenceWords asm("r6");
    register u8 * countSlot asm("r4");
    if (index >= static_cast<i32>(count))
        goto done;
    wanted = *reinterpret_cast<u16 *>(target);
    maskConstant = 0xfffff000;
    asm("" : "+r"(maskConstant));
    referenceWords = reinterpret_cast<u16 *>(target + 2);
    countSlot = countAddress;
loop:
    if (*reinterpret_cast<u16 *>(entry) != wanted)
        goto next;
    {
        register u32 flags asm("r0") = entry[0x13];
        register u32 bit asm("r1") = 0x10;
        flags |= bit;
        entry[0x13] = flags;
        register u32 bits asm("r1") = *reinterpret_cast<u16 *>(target + 0x12);
        bits <<= 0x14;
        bits >>= 0x14;
        register u32 existing asm("r2") = *reinterpret_cast<u16 *>(entry + 0x12);
        register u32 masked asm("r0") = maskConstant;
        masked &= existing;
        masked |= bits;
        *reinterpret_cast<u16 *>(entry + 0x12) = masked;
        target = reinterpret_cast<u8 *>(referenceWords);
        register u16 * output asm("r1") = reinterpret_cast<u16 *>(entry + 2);
        register i32 copyCount asm("r3") = 7;
        do
        {
            *output = *reinterpret_cast<u16 *>(target);
            target += 2;
            output += 1;
            copyCount -= 1;
        } while (copyCount >= 0);
        goto done;
    }
next:
    entry += 0x14;
    index += 1;
    if (index < countSlot[0])
        goto loop;
done:;
}

#include "prelude.h"

EC SECTION(".text.sram_080D3778") void func_080D3778(void * source, u8 * destination, u32 length)
{
    register u8 * input asm("r4") = static_cast<u8 *>(source);
    register u32 remaining asm("r3") = length - 1;
    if (length != 0)
    {
        register u32 negativeOne asm("r2") = 1;
        negativeOne = -negativeOne;
        do
        {
            register u32 byte asm("r0") = input[0];
            destination[0] = byte;
            input += 1;
            destination += 1;
            remaining -= 1;
        } while (remaining != negativeOne);
    }
}

asm(".section .text.sram_080D3778\n\t.short 0");

EC SECTION(".text.sram_080D379C") void Sram_CopyBytes(void * source, u8 * destination, u32 length)
{
    u16 buffer[0x40];
    register u8 * input asm("r4") = static_cast<u8 *>(source);
    register u8 * output asm("r5") = destination;
    register u32 size asm("r6") = length;
    asm volatile("ldr r2, =0x04000204\n\tldrh r0, [r2]\n\tldr r1, =0xfffc\n\tand r0, r1\n\tmovs r1, #3\n\torr r0, r1\n\tstrh r0, [r2]\n\tldr r3, =func_080D3778\n\tmovs r0, #1\n\tbic r3, r0\n\tmov r2, sp\n\tldr r0, =Sram_CopyBytes\n\tldr r1, =func_080D3778\n\tsub r0, r0, r1\n\tlsl r0, r0, #0xf\n\tb 2f\n\t.short 0\n\t.ltorg\n1:\n\tldrh r0, [r3]\n\tstrh r0, [r2]\n\tadd r3, #2\n\tadd r2, #2\n\tsub r0, r1, #1\n\tlsl r0, r0, #0x10\n2:\n\tlsr r1, r0, #0x10\n\tcmp r1, #0\n\tbne 1b\n\tmov r3, sp\n\tadd r3, #1\n\tadd r0, r4, #0\n\tadd r1, r5, #0\n\tadd r2, r6, #0\n\tbl _call_via_r3"
        :
        : "r"(input), "r"(output), "r"(size)
        : "r0", "r1", "r2", "r3", "memory");
    asm volatile("" : : : "r0");
}

EC SECTION(".text.sram_080D3800") void func_080D3800(void * source, u8 * destination, u32 length)
{
    register u8 * input asm("r5");
    register u8 * output asm("r4");
    register u32 remaining asm("r3");
    asm volatile("add %0, r0, #0\n\tadd %1, r1, #0\n\tadd %2, r2, #0" : "=r"(input), "=r"(output), "=r"(remaining));
    register volatile u16 * waitControl asm("r2") = reinterpret_cast<volatile u16 *>(0x04000204);
    register u32 control asm("r0") = waitControl[0];
    register u32 mask asm("r1") = 0xfffc;
    control &= mask;
    mask = 3;
    control |= mask;
    waitControl[0] = control;
    remaining -= 1;
    control = 1;
    control = -control;
    if (remaining != control)
    {
        mask = control;
        do
        {
            control = input[0];
            output[0] = control;
            input += 1;
            output += 1;
            remaining -= 1;
        } while (remaining != mask);
    }
}


EC SECTION(".text.sram_080D3840") u8 * func_080D3840(u8 * first, u8 * second, u32 length)
{
    register u8 * left asm("r5") = first;
    register u8 * right asm("r3") = second;
    register u32 remaining asm("r4") = length - 1;
    if (length != 0)
    {
        register u32 negativeOne asm("r2") = 1;
        negativeOne = -negativeOne;
        do
        {
            register u32 rightByte asm("r1") = right[0];
            register u32 leftByte asm("r0") = left[0];
            left += 1;
            right += 1;
            if (rightByte != leftByte)
            {
                register u8 * result asm("r0") = right - 1;
                return result;
            }
            remaining -= 1;
        } while (remaining != negativeOne);
    }
    return 0;
}


asm(".section .text.sram_080D3840\n\t.short 0");

EC void func_080D3800(void *, u8 *, u32);
EC u8 * func_080D3870(void *, u8 *, u32);

EC SECTION(".text.sram_080D38D4") u8 * func_080D38D4(void * source, u8 * destination, u32 length)
{
    register u8 * input asm("r6") = static_cast<u8 *>(source);
    register u8 * output asm("r5") = destination;
    register u32 size asm("r4") = length;
    register u32 attempt;
    register u8 * result asm("r3");
    for (attempt = 0; attempt <= 2; attempt = static_cast<u8>(attempt + 1))
    {
        func_080D3800(input, output, size);
        result = func_080D3870(input, output, size);
        if (result == 0)
            break;
    }
    return result;
}

EC SECTION(".text.sram_080D3870") u8 * func_080D3870(void * source, u8 * destination, u32 length)
{
    u16 buffer[0x60];
    register u8 * input asm("r4") = static_cast<u8 *>(source);
    register u8 * output asm("r5") = destination;
    register u32 size asm("r6") = length;
    asm volatile("ldr r2, =0x04000204\n\tldrh r0, [r2]\n\tldr r1, =0xfffc\n\tand r0, r1\n\tmovs r1, #3\n\torr r0, r1\n\tstrh r0, [r2]\n\tldr r3, =func_080D3840\n\tmovs r0, #1\n\tbic r3, r0\n\tmov r2, sp\n\tldr r0, =func_080D3870\n\tldr r1, =func_080D3840\n\tsub r0, r0, r1\n\tlsl r0, r0, #0xf\n\tb 2f\n\t.short 0\n\t.ltorg\n1:\n\tldrh r0, [r3]\n\tstrh r0, [r2]\n\tadd r3, #2\n\tadd r2, #2\n\tsub r0, r1, #1\n\tlsl r0, r0, #0x10\n2:\n\tlsr r1, r0, #0x10\n\tcmp r1, #0\n\tbne 1b\n\tmov r3, sp\n\tadd r3, #1\n\tadd r0, r4, #0\n\tadd r1, r5, #0\n\tadd r2, r6, #0\n\tbl _call_via_r3"
        :
        : "r"(input), "r"(output), "r"(size)
        : "r0", "r1", "r2", "r3", "memory");
    register u8 * result asm("r0");
    asm volatile("" : "=r"(result));
    return result;
}


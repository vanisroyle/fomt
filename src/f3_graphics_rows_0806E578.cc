#include "prelude.h"

EC void func_0806E78C(void *, u32, u32, u32, u32);

EC SECTION(".text.f3_0806E578")
void func_0806E578(void * self)
{
    register void * selfCopy asm("r6") = self;
    u32 values[8];
    register u32 writeOffset asm("r1") = 0x446;
    asm volatile(
        "add r0, r6, %0\n\t"
        "movs r1, #0\n\t"
        "strh r1, [r0]"
        :
        : "r"(writeOffset)
        : "r0", "r1", "memory", "cc");
    register u32 modeOffset asm("r2") = 0x449;
    register i32 mode asm("r0");
    asm volatile(
        "add r0, r6, %1\n\t"
        "ldrb r0, [r0]\n\t"
        "lsl r0, r0, #0x18\n\t"
        "asr r0, r0, #0x18"
        : "=r"(mode)
        : "r"(modeOffset)
        : "memory", "cc");
    u32 start;
    switch (mode)
    {
    case 0:
    {
        start = 0xf;
        u32 * out = &values[5];
        do { *out = start; start--; out--; } while ((i32)out >= (i32)values);
        break;
    }
    case 4:
    {
        start = 0x15;
        u32 * out = &values[5];
        do { *out = start; start--; out--; } while ((i32)out >= (i32)values);
        break;
    }
    case 8:
    {
        start = 0x1b;
        u32 * out = &values[5];
        do { *out = start; start--; out--; } while ((i32)out >= (i32)values);
        break;
    }
    default:
    {
        start = 0x21;
        u32 * out = &values[5];
        do { *out = start; start--; out--; } while ((i32)out >= (i32)values);
        break;
    }
    }
    register u32 * valuePtr asm("r4") = values;
    asm volatile("" : "+r"(valuePtr));
    register u32 divOffset asm("r1") = 0x44a;
    register i32 divInput asm("r0");
    asm volatile(
        "add r0, r6, %1\n\t"
        "ldrb r0, [r0]\n\t"
        "lsl r0, r0, #0x18\n\t"
        "asr r0, r0, #0x18"
        : "=r"(divInput)
        : "r"(divOffset)
        : "memory", "cc");
    i32 quotient = (i8)(divInput / 10);
    if (quotient == 0)
        quotient = 0x1a;
    valuePtr[6] = quotient;
    register u32 modOffset asm("r2") = 0x44a;
    register i32 modInput asm("r0");
    asm volatile(
        "add r0, r6, %1\n\t"
        "ldrb r0, [r0]\n\t"
        "lsl r0, r0, #0x18\n\t"
        "asr r0, r0, #0x18"
        : "=r"(modInput)
        : "r"(modOffset)
        : "memory", "cc");
    values[7] = (i8)(modInput % 10);
    u32 * valueIter = values;
    u32 x = 0x78;
    u32 one = 1;
    for (i32 i = 5; i >= 0; i--)
    {
        u32 value = *valueIter++;
        register u32 fifth asm("r1");
        asm volatile("mov %0, %1" : "=r"(fifth) : "r"(one));
        func_0806E78C(selfCopy, x, 8, value, fifth);
        x += 8;
    }
    func_0806E78C(selfCopy, 0xc0, 8, values[6], 1);
    func_0806E78C(selfCopy, 0xc8, 8, values[7], 1);
    asm volatile(
        "movs r1, #0\n"
        ".L0806E578_row%=:\n\t"
        "movs r2, #0\n\t"
        "mov sb, r2\n\t"
        "lsl r0, r1, #3\n\t"
        "add r2, r1, #1\n\t"
        "mov sl, r2\n\t"
        "add r0, r0, r1\n\t"
        "lsl r5, r0, #1\n\t"
        "movs r0, #0x18\n\t"
        "mov r8, r0\n\t"
        "movs r7, #0x10\n"
        ".L0806E578_cell%=:\n\t"
        "cmp r4, #9\n\t"
        "bls .L0806E578_units%=\n\t"
        "add r0, r4, #0\n\t"
        "movs r1, #0xa\n\t"
        "bl __udivsi3\n\t"
        "add r3, r0, #0\n\t"
        "lsl r3, r3, #0x18\n\t"
        "lsr r3, r3, #0x18\n\t"
        "movs r1, #3\n\t"
        "str r1, [sp]\n\t"
        "add r0, r6, #0\n\t"
        "add r1, r7, #0\n\t"
        "add r2, r5, #0\n\t"
        "add r2, #0x40\n\t"
        "bl func_0806E78C\n"
        ".L0806E578_units%=:\n\t"
        "add r0, r4, #0\n\t"
        "movs r1, #0xa\n\t"
        "bl __umodsi3\n\t"
        "add r3, r0, #0\n\t"
        "lsl r3, r3, #0x18\n\t"
        "lsr r3, r3, #0x18\n\t"
        "movs r2, #3\n\t"
        "str r2, [sp]\n\t"
        "add r0, r6, #0\n\t"
        "mov r1, r8\n\t"
        "add r2, r5, #0\n\t"
        "add r2, #0x40\n\t"
        "bl func_0806E78C\n\t"
        "add r0, r4, #1\n\t"
        "lsl r0, r0, #0x18\n\t"
        "lsr r4, r0, #0x18\n\t"
        "cmp r4, #0x1e\n\t"
        "bhi .L0806E578_row_end%=\n\t"
        "movs r0, #0x20\n\t"
        "add r8, r0\n\t"
        "add r7, #0x20\n\t"
        "movs r1, #1\n\t"
        "add sb, r1\n\t"
        "mov r2, sb\n\t"
        "cmp r2, #6\n\t"
        "ble .L0806E578_cell%=\n"
        ".L0806E578_row_end%=:\n\t"
        "mov r1, sl\n\t"
        "cmp r1, #4\n\t"
        "ble .L0806E578_row%=\n\t"
        :
        :
        : "r0", "r1", "r2", "r3", "r4", "r5", "r7", "r8", "r9", "r10", "memory", "cc");

    for (i32 i = 0; i < 6; i++)
        func_0806E78C(selfCopy, i * 8, 0x28, i + 0xa, 3);
    for (i32 i = 0; i < 6; i++)
        func_0806E78C(selfCopy, 0x40 + i * 8, 0x28, i + 0x10, 3);
    for (i32 i = 0; i < 6; i++)
        func_0806E78C(selfCopy, 0x80 + i * 8, 0x28, i + 0x16, 3);
    for (i32 i = 0; i < 6; i++)
        func_0806E78C(selfCopy, 0xc0 + i * 8, 0x28, i + 0x1c, 3);
    for (i32 i = 0; i < 8; i++)
        func_0806E78C(selfCopy, 8 + i * 8, 8, i + 0x23, 3);
}

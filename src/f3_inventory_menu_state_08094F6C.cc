#include "prelude.h"

struct F3CdcMenuState
{
    u8 pad0000[0x35e];
    u8 hasEntries;
    u8 pad35f[5];
    u8 field364;
    u8 field365;
    u8 field366;
    u8 field367;
    u8 packed368;
    u8 pad0369[0x3067];
    i16 state;
};

EC void HardwareContext_ForceBlank(void *);
EC i16 func_080951B4(F3CdcMenuState *);
EC i16 func_080958C0(F3CdcMenuState *);
EC i16 func_08095D80(F3CdcMenuState *);
EC i16 func_080962F0(F3CdcMenuState *);
EC i16 func_080972AC(F3CdcMenuState *);
EC i16 func_08097AE4(F3CdcMenuState *, u32);

EC SECTION(".text.f3_08094F6C")
void ** func_08094F6C(void ** self, F3CdcMenuState * context)
{
    register void ** resultObject asm("r8") = self;
    register F3CdcMenuState * menu asm("r4") = context;
    u32 finished;
    u32 cleanupStorage[3];

    HardwareContext_ForceBlank(menu);
    finished = 0;
    register u32 * cleanupLink asm("sb") = &cleanupStorage[1];

    while (finished != 1)
    {
        i16 result;
        switch (menu->state)
        {
        case 0:
            if (menu->hasEntries == 0)
            {
                menu->state = 3;
                break;
            }
            {
                register u8 packedValue asm("r0");
                register u8 major asm("r3");
                register u8 * majorAddress asm("r2");
                register u8 * packed asm("r1");
                menu->field366 = 0;
                {
                    register u32 packedOffset asm("r2") = 0xda;
                    packedOffset <<= 2;
                    packed = (u8 *)menu + packedOffset;
                }
                packedValue = *packed;
                major = packedValue >> 3;
                {
                    register u32 majorOffset asm("r0") = 0x367;
                    majorAddress = (u8 *)menu + majorOffset;
                }
                *majorAddress = major;
                packedValue = *packed;
                {
                    register u32 mask asm("r1") = 7;
                    packedValue &= mask;
                    if (packedValue == 0)
                    {
                        register u8 decremented asm("r0") = major - 1;
                        *majorAddress = decremented;
                    }
                    menu->field364 = 0;
                    {
                        register u32 fieldOffset asm("r2") = 0xd9;
                        register u8 * fieldAddress asm("r0");
                        fieldOffset <<= 2;
                        fieldAddress = (u8 *)menu + fieldOffset;
                        *fieldAddress = 0;
                        ++fieldOffset;
                        fieldAddress = (u8 *)menu + fieldOffset;
                        *fieldAddress = mask;
                    }
                }
            }
            menu->state = 1;
            break;

        case 1:
            result = func_080951B4(menu);
            if (result == -1)
                finished = 1;
            if (result == 1)
                menu->state = 2;
            break;

        case 2:
            result = func_080958C0(menu);
            if (result == -1)
                finished = 1;
            if (result == 1)
                menu->state = 3;
            if (result == 2)
                menu->state = 1;
            break;

        case 3:
            result = func_08095D80(menu);
            if (result == -1)
                finished = 1;
            if (result == 1)
                menu->state = 4;
            if (result == 2)
            {
                if (menu->hasEntries == 0)
                    finished = 1;
                else
                    menu->state = 1;
            }
            break;

        case 4:
            result = func_080962F0(menu);
            if (result == -1)
                finished = 1;
            if (result == 1)
                menu->state = 5;
            if (result == 2)
                menu->state = 3;
            break;

        case 5:
            result = func_080972AC(menu);
            if (result == -1)
                finished = 1;
            if (result == 1)
                menu->state = 4;
            if (result == 2)
                menu->state = 3;
            if (result == 3)
                finished = 1;
            if (result == 4)
                menu->state = 6;
            break;

        case 6:
        case 7:
        {
            i16 * state = &menu->state;
            result = func_08097AE4(menu, *state != 6);
            if (result == -1)
                finished = 1;
            if (result == 1)
            {
                if (*state == 6)
                    *state = 7;
                else
                    *state = 6;
            }
            break;
        }
        }
    }

    asm volatile(
        "movs r1, #0\n\t"
        "str r1, [sp]\n\t"
        "mov r0, sp\n\t"
        "str r0, [sp, #4]\n\t"
        "mov r2, sb\n\t"
        "str r1, [r2, #4]\n\t"
        "ldr r0, [sp, #4]\n\t"
        "str r1, [r0]\n\t"
        "mov r0, r8\n\t"
        "str r1, [r0]\n\t"
        "ldr r1, [sp]\n\t"
        "cmp r1, #0\n\t"
        "beq 1f\n\t"
        "ldr r0, [r1]\n\t"
        "ldr r2, [r0, #8]\n\t"
        "add r0, r1, #0\n\t"
        "movs r1, #3\n\t"
        "bl _call_via_r2\n"
        "1:"
        :
        : "r"(cleanupLink)
        : "r0", "r1", "r2", "memory", "cc");
    return resultObject;
}

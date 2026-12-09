// F3 virtual-object mode and callback forwarding helpers.
#include "prelude.h"

EC u32 gUnk_0810084C;
EC u32 gUnk_0810098C;

typedef void (*Run38)(void *, u32, u32);
typedef void (*Run34)(void *, u32, u32, u32, u32);

static inline Run38 GetRun38(void * self)
{
    return *reinterpret_cast<Run38 *>(static_cast<u8 *>(*reinterpret_cast<void **>(self)) + 0x38);
}

static inline Run34 GetRun34(void * self)
{
    return *reinterpret_cast<Run34 *>(static_cast<u8 *>(*reinterpret_cast<void **>(self)) + 0x34);
}

EC SECTION(".text.f3_08093FB0") void func_08093FB0(void * self)
{
    u8 * object = static_cast<u8 *>(self);
    u8 * vtable = static_cast<u8 *>(*reinterpret_cast<void **>(self));
    u32 argument = **reinterpret_cast<u32 **>(object + 0x14);
    (*reinterpret_cast<Run38 *>(vtable + 0x38))(self, argument, 0);
}

EC SECTION(".text.f3_080940C0") void func_080940C0(void * self, u32 mode)
{
    u8 * object = static_cast<u8 *>(self);
    u32 state;
    if (mode == 2)
        goto mode2;
    if (mode == 3)
        goto mode3;
    goto done;
mode2:
    state = 1;
    goto store;
mode3:
    state = 0;
store:
    object[0xc] = state;
    *reinterpret_cast<u32 *>(object + 8) = reinterpret_cast<u32>(&gUnk_0810084C);
done:;
}

EC SECTION(".text.f3_080940E4") void func_080940E4(void * self)
{
    u8 * object = static_cast<u8 *>(self);
    if (object[0xc] != 0)
        GetRun38(self)(self, 0, 1);
    else
        GetRun38(self)(self, 1, 1);
}

EC SECTION(".text.f3_080941A8") void func_080941A8(void * self)
{
    u8 * object = static_cast<u8 *>(self);
    u8 * vtable = static_cast<u8 *>(*reinterpret_cast<void **>(self));
    u32 argument1 = *reinterpret_cast<u32 *>(object + 0x18);
    u32 argument2 = *reinterpret_cast<u32 *>(object + 0x1c);
    u32 argument3 = *reinterpret_cast<u32 *>(object + 0x20);
    u32 argument4 = *reinterpret_cast<u32 *>(object + 0x24);
    (*reinterpret_cast<Run34 *>(vtable + 0x34))(self, argument1, argument2, argument3, argument4);
}

EC SECTION(".text.f3_0809444C") void func_0809444C(void * self)
{
    u8 * object = static_cast<u8 *>(self);
    u8 * vtable = static_cast<u8 *>(*reinterpret_cast<void **>(self));
    u32 argument1 = *reinterpret_cast<u32 *>(object + 0x14);
    (*reinterpret_cast<Run34 *>(vtable + 0x34))(self, argument1, 8, reinterpret_cast<u32>(object + 0x18), 8);
}

EC SECTION(".text.f3_08094560") void func_08094560(void * self, u32 mode)
{
    u8 * object = static_cast<u8 *>(self);
    u32 state;
    if (mode == 2)
        goto mode2;
    if (mode == 3)
        goto mode3;
    goto done;
mode2:
    state = 1;
    goto store;
mode3:
    state = 0;
store:
    object[0xc] = state;
    *reinterpret_cast<u32 *>(object + 8) = reinterpret_cast<u32>(&gUnk_0810098C);
done:;
}

EC SECTION(".text.f3_08094584") void func_08094584(void * self)
{
    u8 * object = static_cast<u8 *>(self);
    if (object[0xc] != 0)
        GetRun38(self)(self, 0, 1);
    else
        GetRun38(self)(self, 1, 1);
}

EC SECTION(".text.f3_08094648") void func_08094648(void * self)
{
    u8 * object = static_cast<u8 *>(self);
    u8 * vtable = static_cast<u8 *>(*reinterpret_cast<void **>(self));
    u32 argument1 = *reinterpret_cast<u32 *>(object + 0x20);
    u32 argument2 = *reinterpret_cast<u32 *>(object + 0x24);
    u32 argument3 = *reinterpret_cast<u32 *>(object + 0x28);
    u32 argument4 = *reinterpret_cast<u32 *>(object + 0x2c);
    (*reinterpret_cast<Run34 *>(vtable + 0x34))(self, argument1, argument2, argument3, argument4);
}

asm(".section .text.f3_08094648\n\t.short 0");

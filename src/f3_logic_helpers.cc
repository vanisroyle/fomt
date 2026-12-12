// F3 bounds, destruction, and callback logic helpers.
#include "prelude.h"
EC void __builtin_delete(void *);
EC void __builtin_vec_delete(void *);

typedef void (*Run38)(void *, u32, u32);
typedef u32 (*Run50)(void *);

EC SECTION(".text.f3_080782C4") u32 func_080782C4(void * unused, u32 x, u32 y, u8 * rect)
{
    u32 inside = 0;
    if (rect[0x10] <= x && x <= rect[0x12] && rect[0x11] <= y && y <= rect[0x13])
        inside = 1;
    return inside;
}

EC SECTION(".text.f3_08094814") void func_08094814(void * self, u32 flags)
{
    u8 * object = static_cast<u8 *>(self);
    void * first = *reinterpret_cast<void **>(object + 4);
    if (first != nullptr)
        __builtin_vec_delete(first);
    void * second = *reinterpret_cast<void **>(object + 8);
    if (second != nullptr)
        __builtin_vec_delete(second);
    if ((flags & 1) != 0)
        __builtin_delete(self);
}

EC SECTION(".text.f3_080944A8") void func_080944A8(void * self)
{
    u8 * object = static_cast<u8 *>(self);
    void * target = *reinterpret_cast<void **>(object + 0x14);
    *reinterpret_cast<u32 *>(static_cast<u8 *>(target) + 8) = *reinterpret_cast<u32 *>(object + 0x18);
    u8 * vtable = static_cast<u8 *>(*reinterpret_cast<void **>(self));
    u32 enabled = (*reinterpret_cast<Run50 *>(vtable + 0x50))(self);
    if ((enabled << 24) != 0)
    {
        vtable = static_cast<u8 *>(*reinterpret_cast<void **>(self));
        (*reinterpret_cast<Run38 *>(vtable + 0x38))(self, 0, 0);
    }
    else
    {
        vtable = static_cast<u8 *>(*reinterpret_cast<void **>(self));
        (*reinterpret_cast<Run38 *>(vtable + 0x38))(self, 1, 0);
    }
}

typedef void (*VirtualInit)(void *, u32, u32);

EC u32 gUnk_081007AC;
EC u32 gUnk_0810089C;
EC u32 gUnk_081008EC;

EC SECTION(".text.f3_08093DEC") void func_08093DEC(void * self, u32 argument1, u32 argument2, u32 argument3, u32 argument4, u32 argument5, u32 argument6, u32 argument7)
{
    u8 * object = static_cast<u8 *>(self);
    u8 * vtable = static_cast<u8 *>(*reinterpret_cast<void **>(object));
    register VirtualInit initialize asm("r3") = *reinterpret_cast<VirtualInit *>(vtable + 0x20);
    initialize(self, argument1, argument2);
    *reinterpret_cast<u32 *>(object + 0x14) = argument3;
    *reinterpret_cast<u32 *>(object + 0x18) = argument4;
    *reinterpret_cast<u32 *>(object + 0x1c) = argument5;
    *reinterpret_cast<u32 *>(object + 0x20) = argument6;
    *reinterpret_cast<u32 *>(object + 0x24) = argument7;
    *reinterpret_cast<u32 *>(object + 8) = reinterpret_cast<u32>(&gUnk_081007AC);
    object[0xd] = 0;
}

typedef void (*Run2C)(void *);

EC SECTION(".text.f3_08094208") void func_08094208(void * self)
{
    u8 * object = static_cast<u8 *>(self);
    object[0xd] = 1;
    u8 * vtable = static_cast<u8 *>(*reinterpret_cast<void **>(object));
    (*reinterpret_cast<Run2C *>(vtable + 0x2c))(self);
}

EC SECTION(".text.f3_0809421C") void func_0809421C(void)
{
}
asm(".section .text.f3_0809421C\n\t.short 0");

EC SECTION(".text.f3_08094220") void func_08094220(void)
{
}
asm(".section .text.f3_08094220\n\t.short 0");

EC SECTION(".text.f3_08094224") void func_08094224(void * self, u32 mode)
{
    u8 * object = static_cast<u8 *>(self);
    if (mode == 2)
        goto mode2;
    if (mode == 3)
        goto mode3;
    goto done;
mode2:
    *reinterpret_cast<u32 *>(object + 8) = reinterpret_cast<u32>(&gUnk_081007AC);
    goto done;
mode3:
    *reinterpret_cast<u32 *>(object + 0x10) = 1;
    *reinterpret_cast<u32 *>(object + 8) = reinterpret_cast<u32>(&gUnk_0810089C);
done:;
}

typedef void (*AdjustedMethod)(void *);

static inline void RunAdjusted(void * self)
{
    u8 * object = static_cast<u8 *>(self);
    u8 * table = static_cast<u8 *>(*reinterpret_cast<void **>(object + 4));
    i32 adjustment = *reinterpret_cast<i16 *>(table + 0x22);
    u32 method;
    if (adjustment > 0)
    {
        u8 * base = object + *reinterpret_cast<i16 *>(table + 0x24);
        u32 * methods = reinterpret_cast<u32 *>(*reinterpret_cast<void **>(base));
        method = methods[adjustment - 1];
    }
    else
        method = *reinterpret_cast<u32 *>(table + 0x24);
    table = static_cast<u8 *>(*reinterpret_cast<void **>(object + 4));
    u8 * adjusted = object + *reinterpret_cast<i16 *>(table + 0x20);
    (*reinterpret_cast<AdjustedMethod *>(&method))(adjusted);
}

EC SECTION(".text.f3_08093EEC") void func_08093EEC(void * self)
{
    RunAdjusted(self);
}

EC SECTION(".text.f3_08094288") void func_08094288(void * self, u32 argument1, u32 argument2, u32 argument3, u32 argument4, u32 argument5, u32 argument6, u32 argument7)
{
    u8 * object = static_cast<u8 *>(self);
    u8 * vtable = static_cast<u8 *>(*reinterpret_cast<void **>(object));
    register VirtualInit initialize asm("r3") = *reinterpret_cast<VirtualInit *>(vtable + 0x20);
    initialize(self, argument1, argument2);
    *reinterpret_cast<u32 *>(object + 0x14) = argument3;
    *reinterpret_cast<u32 *>(object + 0x20) = argument4;
    *reinterpret_cast<u32 *>(object + 0x24) = argument5;
    *reinterpret_cast<u32 *>(object + 0x28) = argument6;
    *reinterpret_cast<u32 *>(object + 0x2c) = argument7;
    *reinterpret_cast<u32 *>(object + 8) = reinterpret_cast<u32>(&gUnk_081008EC);
    object[0xd] = 0;
}

EC SECTION(".text.f3_08094388") void func_08094388(void * self)
{
    RunAdjusted(self);
}
asm(".section .text.f3_08094388\n\t.short 0");

EC SECTION(".text.f3_0809B018") void * func_0809B018(void * self, u32 index)
{
    u8 * object = static_cast<u8 *>(self);
    u8 * base = object + 8;
    u32 count = *reinterpret_cast<u32 *>(object + 8);
    void * result;
    if (index < count)
        goto calculate;
    result = object + 0xc;
    goto done;
calculate:
    {
        u32 adjusted = index + 1;
        adjusted = count - adjusted;
        result = base + (adjusted * 8 + 4);
    }
done:
    return result;
}

asm(".section .text.f3_0809B018\n\t.short 0");

EC SECTION(".text.f3_0809B038") void * func_0809B038(void * self, u32 index)
{
    u8 * object = static_cast<u8 *>(self);
    u8 * base = object + 0xfc;
    u32 count = *reinterpret_cast<u32 *>(base);
    void * result;
    if (index < count)
        goto calculate;
    result = object + 0x100;
    goto done;
calculate:
    {
        u32 adjusted = index + 1;
        adjusted = count - adjusted;
        result = base + (adjusted * 8 + 4);
    }
done:
    return result;
}
asm(".section .text.f3_0809B038\n\t.short 0");

EC SECTION(".text.f3_0809B05C") u32 func_0809B05C(void * self)
{
    register u8 * object asm("r2") = static_cast<u8 *>(self);
    register u8 * last asm("r1") = object + 0x8;
    u32 count = *reinterpret_cast<u32 *>(object + 8);
    last += (count - 1) * 8 + 4;
    register u8 * alternate asm("r3") = object + 0x120;
    u32 alternateValue = *reinterpret_cast<u32 *>(alternate);
    u32 lastValue = *reinterpret_cast<u32 *>(last);
    if (alternateValue >= lastValue)
        last = alternate;
    return *reinterpret_cast<u32 *>(last);
}

EC SECTION(".text.f3_0809B084") u32 func_0809B084(void * self)
{
    register u8 * object asm("r2") = static_cast<u8 *>(self);
    register u8 * last asm("r1") = object + 0x8;
    u32 count = *reinterpret_cast<u32 *>(object + 8);
    last += (count - 1) * 8 + 4;
    register u8 * alternate asm("r3") = object + 0x124;
    u32 alternateValue = *reinterpret_cast<u32 *>(alternate);
    u32 lastValue = *reinterpret_cast<u32 *>(last + 4);
    last += 4;
    if (alternateValue >= lastValue)
        last = alternate;
    return *reinterpret_cast<u32 *>(last);
}

EC SECTION(".text.f3_0809B0B0") u32 func_0809B0B0(void * self)
{
    register u8 * object asm("r2") = static_cast<u8 *>(self);
    register u8 * last asm("r1") = object + 0xfc;
    u32 count = *reinterpret_cast<u32 *>(last);
    last += (count - 1) * 8 + 4;
    register u8 * alternate asm("r3") = object + 0x128;
    u32 alternateValue = *reinterpret_cast<u32 *>(alternate);
    u32 lastValue = *reinterpret_cast<u32 *>(last);
    if (alternateValue >= lastValue)
        last = alternate;
    return *reinterpret_cast<u32 *>(last);
}

EC SECTION(".text.f3_0809B0D8") u32 func_0809B0D8(void * self)
{
    register u8 * object asm("r2") = static_cast<u8 *>(self);
    register u8 * last asm("r1") = object + 0xfc;
    u32 count = *reinterpret_cast<u32 *>(last);
    last += (count - 1) * 8 + 4;
    register u8 * alternate asm("r3") = object + 0x12c;
    u32 alternateValue = *reinterpret_cast<u32 *>(alternate);
    u32 lastValue = *reinterpret_cast<u32 *>(last + 4);
    last += 4;
    if (alternateValue >= lastValue)
        last = alternate;
    return *reinterpret_cast<u32 *>(last);
}

asm(".section .text.f3_0809B0D8\n\t.short 0");

EC SECTION(".text.f3_08093E20") void func_08093E20(void * self)
{
    register u8 * object asm("r4") = static_cast<u8 *>(self);
    asm volatile("ldr r0, [r4]\n\tldr r1, [r0, #0x24]\n\tadd r0, r4, #0\n\tbl _call_via_r1\n\tldr r1, [r4, #8]\n\tcmp r1, #0\n\tbeq 7f\n\tstr r1, [r4, #4]\n\tmovs r0, #0\n\tstr r0, [r4, #8]\n\tmovs r0, #0x12\n\tldrsh r2, [r1, r0]\n\tcmp r2, #0\n\tble 1f\n\tmovs r3, #0x14\n\tldrsh r0, [r1, r3]\n\tadd r0, r4, r0\n\tldr r1, [r0]\n\tlsl r0, r2, #2\n\tadd r0, r0, r1\n\tsub r0, #4\n\tldr r1, [r0]\n\tb 2f\n1:\n\tldr r1, [r1, #0x14]\n2:\n\tldr r0, [r4, #4]\n\tmovs r2, #0x10\n\tldrsh r0, [r0, r2]\n\tadd r0, r4, r0\n\tbl _call_via_r1\n\tldr r0, [r4, #4]\n\tmovs r3, #2\n\tldrsh r2, [r0, r3]\n\tcmp r2, #0\n\tble 3f\n\tmovs r1, #4\n\tldrsh r0, [r0, r1]\n\tadd r0, r4, r0\n\tldr r1, [r0]\n\tlsl r0, r2, #2\n\tadd r0, r0, r1\n\tsub r0, #4\n\tldr r1, [r0]\n\tb 4f\n3:\n\tldr r1, [r0, #4]\n4:\n\tldr r0, [r4, #4]\n\tmovs r2, #0\n\tldrsh r0, [r0, r2]\n\tadd r0, r4, r0\n\tbl _call_via_r1\n7:\n\tldr r0, [r4, #4]\n\tmovs r3, #0x1a\n\tldrsh r2, [r0, r3]\n\tcmp r2, #0\n\tble 5f\n\tmovs r1, #0x1c\n\tldrsh r0, [r0, r1]\n\tadd r0, r4, r0\n\tldr r1, [r0]\n\tlsl r0, r2, #2\n\tadd r0, r0, r1\n\tsub r0, #4\n\tldr r1, [r0]\n\tb 6f\n5:\n\tldr r1, [r0, #0x1c]\n6:\n\tldr r0, [r4, #4]\n\tmovs r2, #0x18\n\tldrsh r0, [r0, r2]\n\tadd r0, r4, r0\n\tbl _call_via_r1\n\tadd r3, r0, #0\n\tldr r0, [r4, #4]\n\tmovs r1, #0xa\n\tldrsh r2, [r0, r1]\n\tcmp r2, #0\n\tble 8f\n\tmovs r1, #0xc\n\tldrsh r0, [r0, r1]\n\tadd r0, r4, r0\n\tldr r1, [r0]\n\tlsl r0, r2, #2\n\tadd r0, r0, r1\n\tsub r0, #4\n\tldr r2, [r0]\n\tb 9f\n8:\n\tldr r2, [r0, #0xc]\n9:\n\tldr r0, [r4, #4]\n\tmovs r1, #8\n\tldrsh r0, [r0, r1]\n\tadd r0, r4, r0\n\tadd r1, r3, #0\n\tbl _call_via_r2"
        :
        : "r"(object)
        : "r0", "r1", "r2", "r3", "memory", "cc");
}

asm(".section .text.f3_08093E20\n\t.short 0");

EC SECTION(".text.f3_080942BC") void func_080942BC(void * self)
{
    register u8 * object asm("r4") = static_cast<u8 *>(self);
    asm volatile("ldr r0, [r4]\n\tldr r1, [r0, #0x24]\n\tadd r0, r4, #0\n\tbl _call_via_r1\n\tldr r1, [r4, #8]\n\tcmp r1, #0\n\tbeq 7f\n\tstr r1, [r4, #4]\n\tmovs r0, #0\n\tstr r0, [r4, #8]\n\tmovs r0, #0x12\n\tldrsh r2, [r1, r0]\n\tcmp r2, #0\n\tble 1f\n\tmovs r3, #0x14\n\tldrsh r0, [r1, r3]\n\tadd r0, r4, r0\n\tldr r1, [r0]\n\tlsl r0, r2, #2\n\tadd r0, r0, r1\n\tsub r0, #4\n\tldr r1, [r0]\n\tb 2f\n1:\n\tldr r1, [r1, #0x14]\n2:\n\tldr r0, [r4, #4]\n\tmovs r2, #0x10\n\tldrsh r0, [r0, r2]\n\tadd r0, r4, r0\n\tbl _call_via_r1\n\tldr r0, [r4, #4]\n\tmovs r3, #2\n\tldrsh r2, [r0, r3]\n\tcmp r2, #0\n\tble 3f\n\tmovs r1, #4\n\tldrsh r0, [r0, r1]\n\tadd r0, r4, r0\n\tldr r1, [r0]\n\tlsl r0, r2, #2\n\tadd r0, r0, r1\n\tsub r0, #4\n\tldr r1, [r0]\n\tb 4f\n3:\n\tldr r1, [r0, #4]\n4:\n\tldr r0, [r4, #4]\n\tmovs r2, #0\n\tldrsh r0, [r0, r2]\n\tadd r0, r4, r0\n\tbl _call_via_r1\n7:\n\tldr r0, [r4, #4]\n\tmovs r3, #0x1a\n\tldrsh r2, [r0, r3]\n\tcmp r2, #0\n\tble 5f\n\tmovs r1, #0x1c\n\tldrsh r0, [r0, r1]\n\tadd r0, r4, r0\n\tldr r1, [r0]\n\tlsl r0, r2, #2\n\tadd r0, r0, r1\n\tsub r0, #4\n\tldr r1, [r0]\n\tb 6f\n5:\n\tldr r1, [r0, #0x1c]\n6:\n\tldr r0, [r4, #4]\n\tmovs r2, #0x18\n\tldrsh r0, [r0, r2]\n\tadd r0, r4, r0\n\tbl _call_via_r1\n\tadd r3, r0, #0\n\tldr r0, [r4, #4]\n\tmovs r1, #0xa\n\tldrsh r2, [r0, r1]\n\tcmp r2, #0\n\tble 8f\n\tmovs r1, #0xc\n\tldrsh r0, [r0, r1]\n\tadd r0, r4, r0\n\tldr r1, [r0]\n\tlsl r0, r2, #2\n\tadd r0, r0, r1\n\tsub r0, #4\n\tldr r2, [r0]\n\tb 9f\n8:\n\tldr r2, [r0, #0xc]\n9:\n\tldr r0, [r4, #4]\n\tmovs r1, #8\n\tldrsh r0, [r0, r1]\n\tadd r0, r4, r0\n\tadd r1, r3, #0\n\tbl _call_via_r2"
        :
        : "r"(object)
        : "r0", "r1", "r2", "r3", "memory", "cc");
}

asm(".section .text.f3_080942BC\n\t.short 0");

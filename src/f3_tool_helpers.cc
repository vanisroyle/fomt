#include "prelude.h"
EC void DestroyMessageWindow(void *, u32);
EC void func_08094814(void *, u32);
EC void func_080D02EC(void);
EC void func_08094268(void *, u32);
EC void HardwareContext_Destroy(void *, u32);
EC const u32 vtable_unk_080E7DF4[];
EC const u32 vtable_unk_080E7F00[];
EC const u32 vtable_unk_080E7F0C[];


EC SECTION(".text.f3_08091420") u32 func_08091420(void * unused, u32 direction, u32 tool)
{
    register u32 expected asm("r4") = direction;
    asm("" : "+r"(expected));
    register u32 mask asm("r0") = 7;
    expected &= mask;
    register u32 required asm("r3") = 0;
    register u32 result asm("r5") = 0;
    u32 index = tool - 0x12;
    if (index <= 0xa)
    {
        switch (index)
        {
        case 0: required = 1; break;
        case 1: required = 2; break;
        case 2: required = 3; break;
        case 3: required = 4; break;
        case 10: required = 7; break;
        }
    }
    if (expected == required)
        result = 1;
    else if (expected > required)
        result = 2;
    else if (expected < required)
        result = 3;
    return result;
}

EC SECTION(".text.f3_080914A0") u32 func_080914A0(void * unused, u32 direction, u32 tool)
{
    register u32 expected asm("r3") = direction;
    asm("" : "+r"(expected));
    register u32 mask asm("r0") = 7;
    expected &= mask;
    register u32 required asm("r4") = 0;
    register u32 result asm("r5") = 0;
    u32 index = tool - 0x12;
    if (index <= 0xa)
    {
        switch (index)
        {
        case 0: required = 1; break;
        case 1: required = 2; break;
        case 2: required = 3; break;
        case 3: required = 4; break;
        case 10: required = 7; break;
        }
    }
    if (expected == required)
        result = 0;
    else if (expected > required)
        result = 1;
    else if (expected < required)
    {
        result = required - expected;
        if (expected == 6 && required == 7)
            result = 2;
    }
    return result;
}

EC SECTION(".text.f3_08093308") void func_08093308(void * self, u32 flags)
{
    register u8 * object asm("r5") = static_cast<u8 *>(self);
    register u32 destroyFlags asm("r6") = flags;
    *reinterpret_cast<void **>(object + 8) = const_cast<u32 *>(vtable_unk_080E7DF4);
    *reinterpret_cast<void **>(object + 4) = const_cast<u32 *>(vtable_unk_080E7F00);
    DestroyMessageWindow(object + (0xe8 << 1), 2);
    void * child = *reinterpret_cast<void **>(object + (0xe4 << 1));
    if (child != nullptr)
        func_08094814(child, 3);
    register u8 * nested asm("r4") = object + 8;
    *reinterpret_cast<void **>(object + 8) = const_cast<u32 *>(vtable_unk_080E7F0C);
    func_080D02EC();
    func_08094268(nested, 0);
    HardwareContext_Destroy(object, destroyFlags);
}

EC SECTION(".text.f3_0809AA58") u32 func_0809AA58(void * self, u32 id32)
{
    register u8 * object asm("r2") = static_cast<u8 *>(self);
    register u32 id asm("r1") = id32;
    id <<= 16;
    id >>= 16;
    asm("" : "+r"(id));
    register u32 result asm("r3") = 0;
    u32 index = id - 0x9b;
    u32 offset;
    register u8 * slot asm("r1");
    if (index > 5)
        goto done;
    switch (index)
    {
    case 0: offset = 0xa0 << 4; goto check;
    case 1: offset = 0xa01; goto check;
    case 2: offset = 0xa02; goto check;
    case 3: offset = 0xa03; goto check;
    case 4: offset = 0xa04; goto check;
    case 5: offset = 0xa05; goto check;
    }
check:
    slot = object + offset;
    if (slot[0] == 0)
    {
        slot[0] = 1;
        result = 1;
    }
done:
    return result;
}


// Small F3 helper accessors and object wrappers.
#include "prelude.h"

EC void func_08070CA4(void *);
EC void func_08075C88(void *, i32);
EC void * func_08070B70(void *, void *);
EC u8 * func_080E2DC8(u8 *);
EC void * __builtin_new(u32);
EC void __builtin_delete(void *);
EC void * memset(void *, int, size_t);
EC const u32 vtable_unk_080E812C[];
EC const u32 vtable_unk_080E8028[];
EC const u32 vtable_unk_080E7B5C[];
EC const u32 vtable_unk_080E7B4C[];
EC u32 gUnk_081009DC;
EC void * gUnk_08100A98;
EC void * gUnk_08100AA0;

EC SECTION(".text.f3_0806EA6C") u32 func_0806EA6C(void * self)
{
    return static_cast<u8 *>(*reinterpret_cast<void **>(static_cast<u8 *>(self) + 4))[0x448];
}

EC SECTION(".text.f3_080713AC") u32 func_080713AC(void * self)
{
    func_08070CA4(self);
    return 1;
}

EC SECTION(".text.f3_080722D0") u32 func_080722D0(void * self)
{
    func_08070CA4(self);
    return 1;
}

EC SECTION(".text.f3_08075328") u32 func_08075328(void * self)
{
    func_08070CA4(self);
    return 1;
}

EC SECTION(".text.f3_08075DB8") void func_08075DB8(void * self, i32 value)
{
    register u32 first asm("r2") = 0xffff;
    *reinterpret_cast<u16 *>(static_cast<u8 *>(self) + 6) = first;
    i32 negative = 1;
    negative = -negative;
    *reinterpret_cast<u16 *>(static_cast<u8 *>(self) + 0xa) = negative;
    func_08075C88(self, static_cast<i16>(value));
}

EC SECTION(".text.f3_08075DD4") void func_08075DD4(void * self)
{
    u8 * base = static_cast<u8 *>(self);
    void * start = *reinterpret_cast<void **>(base + 0x18);
    void * end = *reinterpret_cast<void **>(base + 0x1c);
    memset(start, 0xff, ((static_cast<u8 *>(end) - static_cast<u8 *>(start)) >> 6) << 6);
}

EC SECTION(".text.f3_080755EC") void * func_080755EC(void * output, void * input, void * parameter)
{
    u8 * result = static_cast<u8 *>(output);
    u8 * source = static_cast<u8 *>(input);
    *reinterpret_cast<void **>(result) = const_cast<u32 *>(vtable_unk_080E7B4C);
    *reinterpret_cast<void **>(result + 4) = func_08070B70(__builtin_new(0x17c), parameter);
    void * value = *reinterpret_cast<void **>(source);
    *reinterpret_cast<u32 *>(source) = 0;
    *reinterpret_cast<void **>(result + 8) = value;
    return result;
}

EC SECTION(".text.f3_080756B0") void * func_080756B0(void * output)
{
    u8 * result = static_cast<u8 *>(output);
    *reinterpret_cast<void **>(result + 4) = const_cast<u32 *>(vtable_unk_080E7B5C);
    *reinterpret_cast<void **>(result) = func_080E2DC8(static_cast<u8 *>(__builtin_new(0x28)));
    return result;
}

EC SECTION(".text.f3_08076BE0") void func_08076BE0(void * self, u16 value)
{
    *reinterpret_cast<u16 *>(static_cast<u8 *>(*reinterpret_cast<void **>(static_cast<u8 *>(self) + 8)) + 0x590) = value;
}

EC SECTION(".text.f3_08076BEC") i32 func_08076BEC(void * self)
{
    return *reinterpret_cast<i16 *>(static_cast<u8 *>(*reinterpret_cast<void **>(static_cast<u8 *>(self) + 8)) + 0x590);
}

EC SECTION(".text.f3_0807EF00") void * func_0807EF00(void * output, void * input)
{
    u32 * slot = reinterpret_cast<u32 *>(static_cast<u8 *>(input) + 0x6ac);
    u32 value = *slot;
    *slot = 0;
    *reinterpret_cast<u32 *>(output) = value;
    return output;
}

EC SECTION(".text.f3_08081B2C") void * func_08081B2C(void * output, void * input)
{
    u32 * slot = reinterpret_cast<u32 *>(static_cast<u8 *>(input) + 0x6ac);
    u32 value = *slot;
    *slot = 0;
    *reinterpret_cast<u32 *>(output) = value;
    return output;
}

EC SECTION(".text.f3_08093AC8") u32 func_08093AC8(void * self)
{
    return *reinterpret_cast<u32 *>(static_cast<u8 *>(*reinterpret_cast<void **>(static_cast<u8 *>(self) + 4)) + 0x1c4);
}

EC SECTION(".text.f3_08093DCC") void func_08093DCC(void * self, u32 flags)
{
    *reinterpret_cast<void **>(self) = const_cast<u32 *>(vtable_unk_080E812C);
    if ((flags & 1) != 0)
        __builtin_delete(self);
}

EC SECTION(".text.f3_0809424C") void func_0809424C(void * self)
{
    u8 * object = static_cast<u8 *>(self);
    *reinterpret_cast<void **>(object) = const_cast<u32 *>(vtable_unk_080E8028);
    *reinterpret_cast<u32 *>(object + 4) = reinterpret_cast<u32>(&gUnk_081009DC);
    *reinterpret_cast<u32 *>(object + 8) = 0;
    object[0xd] = 1;
}

EC SECTION(".text.f3_08094268") void func_08094268(void * self, u32 flags)
{
    *reinterpret_cast<void **>(self) = const_cast<u32 *>(vtable_unk_080E8028);
    if ((flags & 1) != 0)
        __builtin_delete(self);
}

EC SECTION(".text.f3_080948E0") void * func_080948E0(void)
{
    return gUnk_08100A98;
}

EC SECTION(".text.f3_080948EC") void * func_080948EC(void)
{
    return gUnk_08100AA0;
}

EC SECTION(".text.f3_080948F8") void * func_080948F8(void * self)
{
    return static_cast<u8 *>(self) + 0xc;
}

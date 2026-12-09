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

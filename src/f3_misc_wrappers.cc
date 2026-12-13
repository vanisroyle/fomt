// Miscellaneous F3 forwarding and extraction helpers.
#include "prelude.h"
EC void func_08094F6C(void *, void *);
EC void func_080E2BB4(void *, u32, u32, u32, u32);
typedef void (*DestroyChild)(void *, u32);

EC SECTION(".text.f3_0809A558") void * func_0809A558(void * output, void * input)
{
    u8 * result = static_cast<u8 *>(output);
    u8 * source = static_cast<u8 *>(input);
    void * temporary;
    func_08094F6C(&temporary, *reinterpret_cast<void **>(source + 4));
    void * child = temporary;
    if (child != nullptr)
    {
        u8 * childVtable = static_cast<u8 *>(*reinterpret_cast<void **>(child));
        (*reinterpret_cast<DestroyChild *>(childVtable + 8))(child, 3);
    }
    void * value = *reinterpret_cast<void **>(source + 8);
    *reinterpret_cast<u32 *>(source + 8) = 0;
    *reinterpret_cast<void **>(result) = value;
    return result;
}

EC SECTION(".text.f3_08075AE8") void func_08075AE8(void * self, u32 argument1, u32 argument2, u32 argument3, u32 argument4)
{
    func_080E2BB4(*reinterpret_cast<void **>(self), argument1, argument2, argument3, argument4);
}

EC SECTION(".text.f3_08085EEC") u32 func_08085EEC(void * self)
{
    u32 value = *reinterpret_cast<u32 *>(static_cast<u8 *>(self) + 0x43d8);
    if (value > 1)
        return 999;
    return value;
}

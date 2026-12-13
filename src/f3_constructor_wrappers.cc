#include "prelude.h"
EC void * __builtin_new(u32);
EC void * func_08069F14(void *, void *, u32, u32);
EC void * func_08090EE0(void *, void *, u32, u32);
EC const u32 vtable_unk_080E7AB4[];
EC const u32 vtable_unk_080E7DC8[];

EC SECTION(".text.f3_0806D8C8") void * func_0806D8C8(void * self, void * input, u32 argument2, u32 argument3)
{
    u8 * object = static_cast<u8 *>(self);
    register u8 * source asm("r4") = static_cast<u8 *>(input);
    register u32 second asm("r5") = argument2;
    register u32 third asm("r6") = argument3;
    void * temporary[1];
    *reinterpret_cast<void **>(object) = const_cast<u32 *>(vtable_unk_080E7AB4);
    register void * owned asm("r1") = *reinterpret_cast<void **>(source);
    register u32 zero asm("r0") = 0;
    *reinterpret_cast<u32 *>(source) = zero;
    temporary[0] = owned;
    *reinterpret_cast<void **>(object + 4) = func_08069F14(__builtin_new(0x4178), temporary, second, third);
    void * stored = *reinterpret_cast<void **>(source);
    if (stored != nullptr)
    {
        u8 * vtable = static_cast<u8 *>(*reinterpret_cast<void **>(stored));
        (*reinterpret_cast<void (**)(void *, u32)>(vtable + 8))(stored, 3);
    }
    return object;
}

EC SECTION(".text.f3_08092570") void * func_08092570(void * self, void * input, u32 argument2, u32 argument3)
{
    register u8 * object asm("r6") = static_cast<u8 *>(self);
    register u8 * source asm("r5") = static_cast<u8 *>(input);
    register u32 second asm("sb") = argument2;
    register u32 third asm("r4") = argument3;
    third <<= 24;
    third >>= 24;
    void * temporary[1];
    *reinterpret_cast<void **>(object) = const_cast<u32 *>(vtable_unk_080E7DC8);
    register void * owned asm("r0") = *reinterpret_cast<void **>(source);
    register u32 zero asm("r1") = 0;
    register u32 zeroHigh asm("r8") = zero;
    *reinterpret_cast<u32 *>(source) = zero;
    temporary[0] = owned;
    *reinterpret_cast<void **>(object + 4) = func_08090EE0(__builtin_new(0xdc << 1), temporary, second, third);
    register void * value asm("r0") = *reinterpret_cast<void **>(source);
    register u32 zeroAgain asm("r1") = zeroHigh;
    *reinterpret_cast<u32 *>(source) = zeroAgain;
    *reinterpret_cast<void **>(object + 8) = value;
    return object;
}

#include "prelude.h"
EC void * __builtin_new(u32);
EC void * InitFarmReportMenu(void *, u32, u32);
EC void * func_08078E40(void *, u32, u32);
EC void * func_0807B0F0(void *, u32, u32);
EC void * func_08085584(void *, u32, u32);
EC void * func_08094AC0(void *, u32, u32);
EC const u32 vtable_unk_080E7A98[];
EC const u32 vtable_unk_080E7BDC[];
EC const u32 vtable_unk_080E7BF8[];
EC const u32 vtable_unk_080E7D3C[];
EC const u32 vtable_unk_080E824C[];

EC SECTION(".text.f3_08069E14") void * func_08069E14(void * self, void * input, u32 argument2, u32 argument3)
{
    register u8 * object asm("r5") = static_cast<u8 *>(self);
    register u8 * source asm("r8") = static_cast<u8 *>(input);
    register u32 second asm("r6") = argument2;
    register u32 third asm("r4") = argument3;
    third <<= 24;
    third >>= 24;
    *reinterpret_cast<void **>(object) = const_cast<u32 *>(vtable_unk_080E7A98);
    *reinterpret_cast<void **>(object + 4) = InitFarmReportMenu(__builtin_new(0xb2 << 1), second, third);
    register u8 * sourceRead asm("r0") = source;
    register void * value asm("r1") = *reinterpret_cast<void **>(sourceRead);
    register u32 zero asm("r0") = 0;
    register u8 * sourceWrite asm("r2") = source;
    *reinterpret_cast<u32 *>(sourceWrite) = zero;
    *reinterpret_cast<void **>(object + 8) = value;
    return object;
}

EC SECTION(".text.f3_0807B038") void * func_0807B038(void * self, void * input, u32 argument2, u32 argument3)
{
    register u8 * object asm("r4") = static_cast<u8 *>(self);
    register u8 * source asm("r8") = static_cast<u8 *>(input);
    register u32 second asm("r5") = argument2;
    register u32 third asm("r6") = argument3;
    *reinterpret_cast<void **>(object) = const_cast<u32 *>(vtable_unk_080E7BDC);
    *reinterpret_cast<void **>(object + 4) = func_08078E40(__builtin_new(0xa74), second, third);
    register u8 * sourceRead asm("r0") = source;
    register void * value asm("r1") = *reinterpret_cast<void **>(sourceRead);
    register u32 zero asm("r0") = 0;
    register u8 * sourceWrite asm("r2") = source;
    *reinterpret_cast<u32 *>(sourceWrite) = zero;
    *reinterpret_cast<void **>(object + 8) = value;
    return object;
}

#define EXTENDED_CTOR(addr, vtable, size, init) \
EC SECTION(".text.f3_" #addr) void * func_##addr(void * self, void * input, u32 argument2, u32 argument3) \
{ \
    register u8 * object asm("r4") = static_cast<u8 *>(self); \
    register u8 * source asm("r5") = static_cast<u8 *>(input); \
    register u32 second asm("r8") = argument2; \
    register u32 third asm("r6") = argument3; \
    *reinterpret_cast<void **>(object) = const_cast<u32 *>(vtable); \
    *reinterpret_cast<void **>(object + 4) = init(__builtin_new(size), second, third); \
    void * value = *reinterpret_cast<void **>(source); \
    *reinterpret_cast<u32 *>(source) = 0; \
    *reinterpret_cast<void **>(object + 8) = value; \
    *reinterpret_cast<u32 *>(object + 0xc) = third; \
    *reinterpret_cast<u32 *>(object + 0x10) = second; \
    return object; \
}
EXTENDED_CTOR(0807D070, vtable_unk_080E7BF8, 0x231c, func_0807B0F0)
EXTENDED_CTOR(08088168, vtable_unk_080E7D3C, 0x43e0, func_08085584)

EC SECTION(".text.f3_0809A4D4") void * func_0809A4D4(void * self, void * input, u32 argument2, u32 argument3)
{
    register u8 * object asm("r5") = static_cast<u8 *>(self);
    register u8 * source asm("r8") = static_cast<u8 *>(input);
    register u32 second asm("r6") = argument2;
    register u32 third asm("r4") = argument3;
    third <<= 24;
    third >>= 24;
    *reinterpret_cast<void **>(object) = const_cast<u32 *>(vtable_unk_080E824C);
    *reinterpret_cast<void **>(object + 4) = func_08094AC0(__builtin_new(0x33e0), second, third);
    register u8 * sourceRead asm("r0") = source;
    register void * value asm("r1") = *reinterpret_cast<void **>(sourceRead);
    register u32 zero asm("r0") = 0;
    register u8 * sourceWrite asm("r2") = source;
    *reinterpret_cast<u32 *>(sourceWrite) = zero;
    *reinterpret_cast<void **>(object + 8) = value;
    return object;
}

// F3 Harvest Sprite scene initializer helpers.
#include "prelude.h"

EC void func_080C7F58(void *, void *);
EC const u32 vtable_unk_080E7C40[];
EC const u32 vtable_unk_080E7C5C[];
EC const u32 vtable_unk_080E7C78[];
EC const u32 vtable_unk_080E7C94[];
EC const u32 vtable_unk_080E7CB0[];
EC const u32 vtable_unk_080E7CCC[];

EC SECTION(".text.f3_0807E4D4") void * func_0807E4D4(void * self, void * gameState)
{
    u8 * object = static_cast<u8 *>(self);
    func_080C7F58(self, gameState);
    *reinterpret_cast<void **>(object + 4) = const_cast<u32 *>(vtable_unk_080E7C40);
    u32 firstOffset = 0x6a4;
    u8 * firstAddress = object + firstOffset;
    u32 zero = 0;
    firstAddress[0] = zero;
    register u32 offset asm("r2") = 0xe1;
    offset <<= 3;
    u8 * secondAddress = object + offset;
    *reinterpret_cast<u32 *>(secondAddress) = zero;
    offset += 4;
    asm("" : "+r"(offset));
    register u8 * thirdAddress asm("r0") = object + offset;
    thirdAddress[0] = zero;
    return object;
}

EC SECTION(".text.f3_0807EEA0") void * func_0807EEA0(void * self, void * gameState)
{
    u8 * object = static_cast<u8 *>(self);
    func_080C7F58(self, gameState);
    *reinterpret_cast<void **>(object + 4) = const_cast<u32 *>(vtable_unk_080E7C5C);
    *reinterpret_cast<u32 *>(object + 1700) = 0;
    object[1704] = 0;
    *reinterpret_cast<u32 *>(object + 1708) = 0;
    return object;
}

EC SECTION(".text.f3_0807F63C") void * func_0807F63C(void * self, void * gameState)
{
    u8 * object = static_cast<u8 *>(self);
    func_080C7F58(self, gameState);
    *reinterpret_cast<void **>(object + 4) = const_cast<u32 *>(vtable_unk_080E7C78);
    u32 firstOffset = 0x6a4;
    u8 * firstAddress = object + firstOffset;
    u32 zero = 0;
    firstAddress[0] = zero;
    register u32 offset asm("r2") = 0xe1;
    offset <<= 3;
    u8 * secondAddress = object + offset;
    *reinterpret_cast<u32 *>(secondAddress) = zero;
    offset += 4;
    asm("" : "+r"(offset));
    register u8 * thirdAddress asm("r0") = object + offset;
    thirdAddress[0] = zero;
    return object;
}

EC SECTION(".text.f3_080804F8") void * func_080804F8(void * self, void * gameState)
{
    u8 * object = static_cast<u8 *>(self);
    func_080C7F58(self, gameState);
    *reinterpret_cast<void **>(object + 4) = const_cast<u32 *>(vtable_unk_080E7C94);
    *reinterpret_cast<u32 *>(object + 1700) = 0;
    object[1704] = 0;
    object[1708] = 0;
    return object;
}

EC SECTION(".text.f3_08080E20") void * func_08080E20(void * self, void * gameState)
{
    u8 * object = static_cast<u8 *>(self);
    func_080C7F58(self, gameState);
    *reinterpret_cast<void **>(object + 4) = const_cast<u32 *>(vtable_unk_080E7CB0);
    *reinterpret_cast<u32 *>(object + 1700) = 0;
    object[1704] = 0;
    object[1708] = 0;
    return object;
}

EC SECTION(".text.f3_08081ACC") void * func_08081ACC(void * self, void * gameState)
{
    u8 * object = static_cast<u8 *>(self);
    func_080C7F58(self, gameState);
    *reinterpret_cast<void **>(object + 4) = const_cast<u32 *>(vtable_unk_080E7CCC);
    *reinterpret_cast<u32 *>(object + 1700) = 0;
    object[1704] = 0;
    *reinterpret_cast<u32 *>(object + 1708) = 0;
    return object;
}

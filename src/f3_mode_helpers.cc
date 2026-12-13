#include "prelude.h"
EC u32 gUnk_081008C4[];
EC u32 gUnk_0810089C[];
EC u32 gUnk_081007D4[];
EC u32 gUnk_08100A04[];
EC u32 gUnk_081009DC[];
EC u32 gUnk_08100914[];
EC u32 gUnk_08100824[];
EC u32 gUnk_0810084C[];
EC u32 gUnk_08100964[];
EC u32 gUnk_0810098C[];
typedef u32 (*VirtualMethod)(void *);

#define MODE_SELECT(addr, selectedGlobal, fallbackGlobal, emptyGlobal) \
EC SECTION(".text.f3_" #addr) void func_##addr(void * self, u32 mode) \
{ \
    register u8 * object asm("r4") = static_cast<u8 *>(self); \
    u8 * vtable; \
    if (mode == 1) \
    { \
        vtable = static_cast<u8 *>(*reinterpret_cast<void **>(object)); \
        (*reinterpret_cast<VirtualMethod *>(vtable + 0x3c))(object); \
    } \
    vtable = static_cast<u8 *>(*reinterpret_cast<void **>(object)); \
    if (((*reinterpret_cast<VirtualMethod *>(vtable + 0x40))(object) << 24) == 0) \
        goto done; \
    vtable = static_cast<u8 *>(*reinterpret_cast<void **>(object)); \
    if (((*reinterpret_cast<VirtualMethod *>(vtable + 0x48))(object) << 24) != 0) \
    { \
        *reinterpret_cast<u32 *>(object + 8) = reinterpret_cast<u32>(&selectedGlobal); \
        goto done; \
    } \
    vtable = static_cast<u8 *>(*reinterpret_cast<void **>(object)); \
    if (((*reinterpret_cast<VirtualMethod *>(vtable + 0x44))(object) << 24) != 0) \
    { \
        *reinterpret_cast<u32 *>(object + 0x10) = 1; \
        *reinterpret_cast<u32 *>(object + 8) = reinterpret_cast<u32>(&fallbackGlobal); \
        goto done; \
    } \
    *reinterpret_cast<u32 *>(object + 8) = reinterpret_cast<u32>(&emptyGlobal); \
done:; \
}
MODE_SELECT(08093F48, gUnk_081008C4, gUnk_0810089C, gUnk_081007D4)
MODE_SELECT(080943E4, gUnk_08100A04, gUnk_081009DC, gUnk_08100914)

#define MODE_SELECT2(addr, selectedGlobal, middleGlobal, fallbackGlobal, emptyGlobal) \
EC SECTION(".text.f3_" #addr) void func_##addr(void * self) \
{ \
    register u8 * object asm("r4") = static_cast<u8 *>(self); \
    u8 * vtable = static_cast<u8 *>(*reinterpret_cast<void **>(object)); \
    if (((*reinterpret_cast<VirtualMethod *>(vtable + 0x40))(object) << 24) == 0) \
        goto done; \
    vtable = static_cast<u8 *>(*reinterpret_cast<void **>(object)); \
    if (((*reinterpret_cast<VirtualMethod *>(vtable + 0x48))(object) << 24) != 0) \
    { \
        *reinterpret_cast<u32 *>(object + 8) = reinterpret_cast<u32>(&selectedGlobal); \
        goto done; \
    } \
    vtable = static_cast<u8 *>(*reinterpret_cast<void **>(object)); \
    if (((*reinterpret_cast<VirtualMethod *>(vtable + 0x54))(object) << 24) != 0) \
    { \
        vtable = static_cast<u8 *>(*reinterpret_cast<void **>(object)); \
        if (((*reinterpret_cast<VirtualMethod *>(vtable + 0x58))(object) << 24) != 0) \
        { \
            *reinterpret_cast<u32 *>(object + 8) = reinterpret_cast<u32>(&middleGlobal); \
            goto done; \
        } \
        object[0xc] = 1; \
        *reinterpret_cast<u32 *>(object + 8) = reinterpret_cast<u32>(&fallbackGlobal); \
        goto done; \
    } \
    *reinterpret_cast<u32 *>(object + 0x10) = 3; \
    *reinterpret_cast<u32 *>(object + 8) = reinterpret_cast<u32>(&emptyGlobal); \
done:; \
}
MODE_SELECT2(08094048, gUnk_081008C4, gUnk_08100824, gUnk_0810084C, gUnk_0810089C)
MODE_SELECT2(080944E8, gUnk_08100A04, gUnk_08100964, gUnk_0810098C, gUnk_081009DC)

EC void func_0809AE6C(void *);
EC void * GetChicken__4CoopUi(void *, u32);
EC u32 GetProductRank__C9Livestock(void *);

EC SECTION(".text.f3_0809AB8C") void * func_0809AB8C(void * self)
{
    register u8 * object asm("r4") = static_cast<u8 *>(self);
    register u32 size asm("r0") = 0xfa;
    size <<= 1;
    *reinterpret_cast<u32 *>(object) = size;
    register u32 flags asm("r1") = object[4];
    register u32 mask asm("r0") = 2;
    mask = -mask;
    mask &= flags;
    register u32 mask2 asm("r1") = 3;
    mask2 = -mask2;
    mask &= mask2;
    object[4] = mask;
    register u32 zero asm("r1") = 0;
    *reinterpret_cast<u32 *>(object + 8) = zero;
    *reinterpret_cast<u32 *>(object + 0xfc) = zero;
    register u32 offset asm("r2") = 0x90;
    offset <<= 1;
    register u8 * slot asm("r0") = object + offset;
    *reinterpret_cast<u32 *>(slot) = zero;
    offset += 4;
    slot = object + offset;
    *reinterpret_cast<u32 *>(slot) = zero;
    offset += 4;
    slot = object + offset;
    *reinterpret_cast<u32 *>(slot) = zero;
    offset += 4;
    slot = object + offset;
    *reinterpret_cast<u32 *>(slot) = zero;
    func_0809AE6C(object);
    return object;
}

EC SECTION(".text.f3_0807BE74") u32 func_0807BE74(void * self, u32 chickenIndex)
{
    void * coop = *reinterpret_cast<void **>(static_cast<u8 *>(self) + 8);
    register u32 offset asm("r2") = 0x82;
    offset <<= 3;
    asm("" : "+r"(offset));
    void * chicken = GetChicken__4CoopUi(static_cast<u8 *>(coop) + offset, chickenIndex);
    register u32 result asm("r4") = 0xfa;
    result <<= 1;
    u32 rank = GetProductRank__C9Livestock(chicken);
    if (rank <= 4)
    {
        switch (rank)
        {
        case 0: result = 0xfa << 1; break;
        case 1: result = 0xfa << 1; break;
        case 2: result = 0xfa << 1; break;
        case 3: result = 0xfa << 2; break;
        case 4: result = 0xfa << 3; break;
        }
    }
    return result;
}

EC SECTION(".text.f3_080940BC") void func_080940BC(void)
{
}
asm(".section .text.f3_080940BC\n\t.short 0");

EC SECTION(".text.f3_0809455C") void func_0809455C(void)
{
}
asm(".section .text.f3_0809455C\n\t.short 0");

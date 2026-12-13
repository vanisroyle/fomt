#include "prelude.h"
typedef u32 (*Virtual0)(void *);
typedef void (*Run38)(void *, u32, u32);
EC u32 gUnk_081008C4;
EC u32 gUnk_081007FC;
EC u32 gUnk_08100A04;
EC u32 gUnk_0810093C;
EC u32 gUnk_0810089C;
EC u32 gUnk_081009DC;

#define SELECT_SIMPLE(selectedGlobal, fallbackGlobal) \
    register u8 * object asm("r4") = static_cast<u8 *>(self); \
    u8 * vtable = static_cast<u8 *>(*reinterpret_cast<void **>(object)); \
    u32 enabled = (*reinterpret_cast<Virtual0 *>(vtable + 0x40))(object); \
    if ((enabled << 24) == 0) \
        goto done; \
    u32 selectable; \
    vtable = static_cast<u8 *>(*reinterpret_cast<void **>(object)); \
    selectable = (*reinterpret_cast<Virtual0 *>(vtable + 0x48))(object); \
    if ((selectable << 24) == 0) \
        goto fallback; \
    *reinterpret_cast<u32 *>(object + 8) = reinterpret_cast<u32>(&selectedGlobal); \
    goto done; \
fallback: \
    *reinterpret_cast<u32 *>(object + 8) = reinterpret_cast<u32>(&fallbackGlobal); \
done:;

EC SECTION(".text.f3_08093FC4") void func_08093FC4(void * self)
{
    SELECT_SIMPLE(gUnk_081008C4, gUnk_081007FC)
}

EC SECTION(".text.f3_0809446C") void func_0809446C(void * self)
{
    SELECT_SIMPLE(gUnk_08100A04, gUnk_0810093C)
}

#define SELECT_CLEAR(selectedGlobal, fallbackGlobal) \
    register u8 * object asm("r4") = static_cast<u8 *>(self); \
    u8 * vtable = static_cast<u8 *>(*reinterpret_cast<void **>(object)); \
    u32 enabled = (*reinterpret_cast<Virtual0 *>(vtable + 0x40))(object); \
    if ((enabled << 24) == 0) \
        goto done; \
    u8 selectable; \
    vtable = static_cast<u8 *>(*reinterpret_cast<void **>(object)); \
    selectable = (*reinterpret_cast<Virtual0 *>(vtable + 0x48))(object); \
    if (selectable == 0) \
        goto fallback; \
    *reinterpret_cast<u32 *>(object + 8) = reinterpret_cast<u32>(&selectedGlobal); \
    goto done; \
fallback: \
    *reinterpret_cast<u32 *>(object + 0x10) = 0; \
    *reinterpret_cast<u32 *>(object + 8) = reinterpret_cast<u32>(&fallbackGlobal); \
done:;

EC SECTION(".text.f3_080941C8") void func_080941C8(void * self)
{
    SELECT_CLEAR(gUnk_081008C4, gUnk_0810089C)
}

EC SECTION(".text.f3_08094668") void func_08094668(void * self)
{
    SELECT_CLEAR(gUnk_08100A04, gUnk_081009DC)
}

EC SECTION(".text.f3_08094000") void func_08094000(void * self)
{
    register u8 * object asm("r4") = static_cast<u8 *>(self);
    u8 * vtable = static_cast<u8 *>(*reinterpret_cast<void **>(object));
    u32 result = (*reinterpret_cast<Virtual0 *>(vtable + 0x4c))(object);
    void * target = *reinterpret_cast<void **>(object + 0x14);
    *reinterpret_cast<u32 *>(static_cast<u8 *>(target) + 8) = result;
    vtable = static_cast<u8 *>(*reinterpret_cast<void **>(object));
    u32 enabled = (*reinterpret_cast<Virtual0 *>(vtable + 0x50))(object);
    if ((enabled << 24) != 0)
    {
        vtable = static_cast<u8 *>(*reinterpret_cast<void **>(object));
        (*reinterpret_cast<Run38 *>(vtable + 0x38))(object, 0, 0);
    }
    else
    {
        vtable = static_cast<u8 *>(*reinterpret_cast<void **>(object));
        (*reinterpret_cast<Run38 *>(vtable + 0x38))(object, 1, 0);
    }
}
asm(".section .text.f3_08094000\n\t.short 0");

EC void func_0806A1F4(void *, void *);
EC void func_0806DB38(void *, void *);
EC void func_0809152C(void *, void *);
typedef void (*Destroy)(void *, u32);

#define EXTRACT_TEMP(helper) \
    register u8 * result asm("r4") = static_cast<u8 *>(output); \
    void * volatile temporary[3]; \
    helper(reinterpret_cast<void **>(const_cast<void **>(temporary)), *reinterpret_cast<void **>(static_cast<u8 *>(input) + 4)); \
    register void * child asm("r2") = temporary[0]; \
    register void ** stackAddress asm("r0") = const_cast<void **>(temporary); \
    temporary[1] = stackAddress; \
    temporary[2] = child; \
    register void ** slot asm("r1") = stackAddress; \
    asm("" : "+r"(slot)); \
    *slot = nullptr; \
    *reinterpret_cast<void **>(result) = child; \
    void * stored = temporary[0]; \
    if (stored != nullptr) \
    { \
        u8 * vtable = static_cast<u8 *>(*reinterpret_cast<void **>(stored)); \
        (*reinterpret_cast<Destroy *>(vtable + 8))(stored, 3); \
    } \
    return result;

EC SECTION(".text.f3_0806D948") void * func_0806D948(void * output, void * input)
{
    EXTRACT_TEMP(func_0806A1F4)
}

EC SECTION(".text.f3_0806EA30") void * func_0806EA30(void * output, void * input)
{
    EXTRACT_TEMP(func_0806DB38)
}

EC SECTION(".text.f3_08092604") void * func_08092604(void * output, void * input)
{
    EXTRACT_TEMP(func_0809152C)
}

asm(".section .text.f3_08092604\n\t.short 0");

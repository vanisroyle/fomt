#include "prelude.h"
EC const u8 gUnk_08100A36[];
EC void func_080CE19C(void *);
EC void * GetFridge__9FarmHouse(void *);
EC void * GetShelf__9FarmHouse(void *);
EC const u32 vtable_unk_080E7D4C[];
EC const u32 vtable_unk_080E7D68[];
EC const u32 vtable_unk_080E7D84[];
EC const u32 vtable_unk_080E7DA0[];
EC const u32 vtable_unk_080E7DD8[];

#define STORAGE_INIT_NOGET(addr, vtable, adjust1, adjust2) \
EC SECTION(".text.f3_" #addr) void * func_##addr(void * self) \
{ \
    register u8 * object asm("r4") = static_cast<u8 *>(self); \
    func_080CE19C(object); \
    *reinterpret_cast<void **>(object + 4) = const_cast<u32 *>(vtable); \
    register u8 * byteSlot asm("r0") = object; \
    byteSlot += 0x98; \
    register u32 zero asm("r3") = 0; \
    byteSlot[0] = zero; \
    register u8 * slot asm("r2") = object; \
    slot += 0xfc; \
    register u8 * gameState asm("r1") = static_cast<u8 *>(*reinterpret_cast<void **>(object + 8)); \
    register u32 offset asm("r5") = 0x1c34; \
    *reinterpret_cast<void **>(slot) = gameState + offset; \
    register u32 objectOffset asm("r0") = 0x80; \
    objectOffset <<= 1; \
    slot = object + objectOffset; \
    offset += adjust1; \
    *reinterpret_cast<void **>(slot) = gameState + offset; \
    register u32 objectOffset2 asm("r2") = 0x82; \
    objectOffset2 <<= 1; \
    register u8 * slot2 asm("r0") = object + objectOffset2; \
    offset += adjust2; \
    *reinterpret_cast<void **>(slot2) = gameState + offset; \
    objectOffset = 0x84; \
    objectOffset <<= 1; \
    *reinterpret_cast<u32 *>(object + objectOffset) = zero; \
    return object; \
}

STORAGE_INIT_NOGET(0808ABC4, vtable_unk_080E7D68, -8, 0xc)
STORAGE_INIT_NOGET(08092640, vtable_unk_080E7DD8, -8, 0xc)

EC SECTION(".text.f3_0808ED64") void * func_0808ED64(void * self)
{
    register u8 * object asm("r4") = static_cast<u8 *>(self);
    func_080CE19C(object);
    *reinterpret_cast<void **>(object + 4) = const_cast<u32 *>(vtable_unk_080E7DA0);
    register u8 * byteSlot asm("r0") = object;
    byteSlot += 0x98;
    register u32 zero asm("r3") = 0;
    byteSlot[0] = zero;
    register u8 * slot asm("r2") = object;
    slot += 0xfc;
    register u8 * gameState asm("r1") = static_cast<u8 *>(*reinterpret_cast<void **>(object + 8));
    register u32 offset asm("r5") = 0x1c34;
    *reinterpret_cast<void **>(slot) = gameState + offset;
    register u32 objectOffset asm("r0") = 0x80;
    objectOffset <<= 1;
    slot = object + objectOffset;
    offset += 4;
    register u8 * adjustedValue asm("r0") = gameState + offset;
    *reinterpret_cast<void **>(slot) = adjustedValue;
    register u32 objectOffset2 asm("r2") = 0x82;
    objectOffset2 <<= 1;
    register u8 * slot2 asm("r0") = object + objectOffset2;
    register u32 specialOffset asm("r5") = 0xe0;
    asm("" : "+r"(specialOffset));
    specialOffset <<= 2;
    *reinterpret_cast<void **>(slot2) = gameState + specialOffset;
    objectOffset = 0x84;
    objectOffset <<= 1;
    *reinterpret_cast<u32 *>(object + objectOffset) = zero;
    return object;
}

#define STORAGE_INIT_GET(addr, vtable, getter) \
EC SECTION(".text.f3_" #addr) void * func_##addr(void * self) \
{ \
    register u8 * object asm("r6") = static_cast<u8 *>(self); \
    func_080CE19C(object); \
    *reinterpret_cast<void **>(object + 4) = const_cast<u32 *>(vtable); \
    register u8 * byteSlot asm("r0") = object; \
    byteSlot += 0x98; \
    register u32 zero asm("r5") = 0; \
    byteSlot[0] = zero; \
    register u8 * slot asm("r2") = object; \
    slot += 0xfc; \
    register u8 * gameState asm("r0") = static_cast<u8 *>(*reinterpret_cast<void **>(object + 8)); \
    register u32 offset asm("r3") = 0x1c2c; \
    register u8 * value asm("r1") = gameState + offset; \
    *reinterpret_cast<void **>(slot) = value; \
    register u32 objectOffset asm("r1") = 0x80; \
    objectOffset <<= 1; \
    slot = object + objectOffset; \
    offset += 0xc; \
    value = gameState + offset; \
    *reinterpret_cast<void **>(slot) = value; \
    objectOffset = 0x82; \
    objectOffset <<= 1; \
    register u8 ** finalSlot asm("r4") = reinterpret_cast<u8 **>(object + objectOffset); \
    offset = 0xfa; \
    asm("" : "+r"(offset)); \
    offset <<= 1; \
    *finalSlot = static_cast<u8 *>(getter(gameState + offset)); \
    objectOffset = 0x84; \
    objectOffset <<= 1; \
    *reinterpret_cast<u32 *>(object + objectOffset) = zero; \
    return object; \
}
STORAGE_INIT_GET(080882AC, vtable_unk_080E7D4C, GetFridge__9FarmHouse)
STORAGE_INIT_GET(0808C5F8, vtable_unk_080E7D84, GetShelf__9FarmHouse)

EC SECTION(".text.f3_08094A00") void func_08094A00(void * unused, u8 * output, u8 * input)
{
    register i32 index asm("r3") = 0;
    register u32 value asm("r0") = input[0];
    if (value != 0)
    {
        value -= 1;
        if (value <= 0x60)
        {
            register const u8 * table asm("r4") = gUnk_08100A36;
            do
            {
                value = *reinterpret_cast<u8 *>(value + reinterpret_cast<u32>(table));
                output[0] = value;
                output += 1;
                index += 1;
                if (index > 0xb)
                    break;
                value = input[index];
                if (value == 0)
                    break;
                value -= 1;
            } while (value <= 0x60);
        }
    }
    output[0] = 0;
}

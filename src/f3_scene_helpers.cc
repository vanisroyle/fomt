#include "prelude.h"

EC void func_080C7F58(void *, void *);
EC void * func_080773E8(void *);
EC void * __builtin_new(u32);
EC void func_080CABEC(void *, u32);
EC void __4ToolUi(void *, u32);
EC u32 GetDesc__C4Tool(void *);
EC void __4FoodUi(void *, u32);
EC u32 GetDesc__C4Food(void *);
EC const u32 vtable_unk_080E7BA4[];
EC const u32 vtable_unk_080E7C14[];
EC const u32 vtable_unk_080E7C08[];
EC u32 gUnk_080FDDD8[];
EC u32 gUnk_080FE050[];

EC SECTION(".text.f3_08077C40") void * func_08077C40(void * self, void * input)
{
    u8 * object = static_cast<u8 *>(self);
    u8 * source = static_cast<u8 *>(input);
    *reinterpret_cast<void **>(object) = const_cast<u32 *>(vtable_unk_080E7BA4);
    *reinterpret_cast<void **>(object + 4) = func_080773E8(__builtin_new(0xe6 << 3));
    void * value = *reinterpret_cast<void **>(source);
    *reinterpret_cast<u32 *>(source) = 0;
    *reinterpret_cast<void **>(object + 8) = value;
    return object;
}

EC SECTION(".text.f3_0807D194") void * func_0807D194(void * self, void * gameState)
{
    u8 * object = static_cast<u8 *>(self);
    func_080C7F58(self, gameState);
    *reinterpret_cast<void **>(object + 4) = const_cast<u32 *>(vtable_unk_080E7C14);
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

EC SECTION(".text.f3_0807DDC4") void * func_0807DDC4(void * self, void * gameState, void * parameter)
{
    u8 * object = static_cast<u8 *>(self);
    func_080C7F58(self, gameState);
    *reinterpret_cast<void **>(object + 4) = const_cast<u32 *>(vtable_unk_080E7C08);
    *reinterpret_cast<void **>(object + 0x6a4) = parameter;
    register u32 offset asm("r2") = 0xd5;
    offset <<= 3;
    u8 * byteAddress = object + offset;
    u32 zero = 0;
    byteAddress[0] = zero;
    offset += 0x64;
    register u8 * wordAddress asm("r0") = object + offset;
    *reinterpret_cast<u32 *>(wordAddress) = zero;
    return object;
}

EC SECTION(".text.f3_0807D1DC") void func_0807D1DC(void * self, u32 index)
{
    u8 * object = static_cast<u8 *>(self);
    register u32 * table asm("r2") = gUnk_080FDDD8;
    u32 * entry = reinterpret_cast<u32 *>(index * 4 + reinterpret_cast<u32>(object) + (0xaa << 2));
    u32 * record = reinterpret_cast<u32 *>(entry[0] * 8 + reinterpret_cast<u32>(table));
    u32 tool[1];
    __4ToolUi(tool, record[0]);
    func_080CABEC(self, GetDesc__C4Tool(tool));
}

EC SECTION(".text.f3_0807E51C") void func_0807E51C(void * self, u32 index)
{
    u8 * object = static_cast<u8 *>(self);
    register u32 * table asm("r2") = gUnk_080FE050;
    u32 * entry = reinterpret_cast<u32 *>(index * 4 + reinterpret_cast<u32>(object) + (0xaa << 2));
    u32 * record = reinterpret_cast<u32 *>(entry[0] * 8 + reinterpret_cast<u32>(table));
    u32 food[1];
    __4FoodUi(food, record[0]);
    func_080CABEC(self, GetDesc__C4Food(food));
}

EC SECTION(".text.f3_0809AA28") u32 func_0809AA28(void * self)
{
    register u32 objectOrCount asm("r1") = reinterpret_cast<u32>(self);
    i32 result = 0;
    register u32 offset asm("r2") = 0xa06;
    asm("" : "+r"(offset));
    register u8 * countAddress asm("r0") = reinterpret_cast<u8 *>(objectOrCount + offset);
    i32 count = *countAddress;
    if (result < count)
    {
        register u8 * entry asm("r2") = reinterpret_cast<u8 *>(objectOrCount);
        objectOrCount = count;
        do
        {
            if (static_cast<i32>(entry[0x13] << 0x1b) < 0)
                result++;
            entry += 0x14;
            objectOrCount--;
        } while (objectOrCount != 0);
    }
    return result;
}

EC SECTION(".text.f3_0809AAD4") u32 func_0809AAD4(void * self)
{
    register u8 * entry asm("r1") = static_cast<u8 *>(self);
    i32 result = 0;
    register u32 offset asm("r2") = 0xa06;
    asm("" : "+r"(offset));
    register u8 * countAddress asm("r0") = reinterpret_cast<u8 *>(entry + offset);
    register i32 count asm("r0") = *countAddress;
    if (result < count)
    {
        register i32 remaining asm("r2") = count;
        do
        {
            if (*reinterpret_cast<u16 *>(entry) <= 0xab && static_cast<i32>(entry[0x13] << 0x1b) < 0)
                result++;
            entry += 0x14;
            remaining--;
        } while (remaining != 0);
    }
    return result;
}

EC SECTION(".text.f3_08075E24") void func_08075E24(void * self, u32 value)
{
    register u8 * object asm("r2") = static_cast<u8 *>(self);
    u32 extended = value;
    asm("" : "+r"(extended) : "r"(object));
    extended <<= 16;
    u16 unsignedValue = extended >> 16;
    i32 signedValue = static_cast<i32>(extended) >> 16;
    i16 limit = *reinterpret_cast<i16 *>(object + 4);
    if (signedValue <= limit)
        *reinterpret_cast<u16 *>(object + 0xe) = unsignedValue;
    else
        *reinterpret_cast<i16 *>(object + 0xe) = limit;
    if (*reinterpret_cast<i16 *>(object + 0xe) <= 0x9f)
        *reinterpret_cast<i16 *>(object + 0xe) = 0xa0;
}

EC SECTION(".text.f3_08076B64") void func_08076B64(void * self)
{
    u8 * object = static_cast<u8 *>(self);
    u8 * slot = object + 8;
    u32 zero = 0;
    u8 * child = static_cast<u8 *>(*reinterpret_cast<void **>(object + 8));
    if (zero != reinterpret_cast<u32>(child))
    {
        if (child != nullptr)
        {
            u8 * inner = child + 0x5b4;
            u8 * vtable = static_cast<u8 *>(*reinterpret_cast<void **>(inner));
            typedef void (*Destroy)(void *, u32);
            (*reinterpret_cast<Destroy *>(vtable + 8))(child, 3);
        }
    }
    *reinterpret_cast<u32 *>(slot) = zero;
}

EC SECTION(".text.f3_08077E34") void func_08077E34(void * unused, u32 tilemap, u16 * source)
{
    register u32 row asm("r3") = 0;
    register u32 tileShift asm("r5") = tilemap << 11;
    register u32 vramBase asm("r6") = 0xc0 << 19;
    do
    {
        register u32 column asm("r1") = 0;
        register u32 rowOffset asm("r0") = row << 6;
        register u32 nextRow asm("r4") = row + 1;
        rowOffset += vramBase;
        register u16 * destination asm("r3") = reinterpret_cast<u16 *>(tileShift + rowOffset);
        do
        {
            destination[0] = source[0];
            source++;
            destination++;
            column++;
        } while (column <= 0x1d);
        row = nextRow;
    } while (row <= 0xc);
}
asm(".section .text.f3_08077E34\n\t.short 0");

EC void func_0805E8F0(void *);
EC u32 TileHandle_GetTileIndex(void *, void *);
EC u32 ResourceHandle_GetIndex(void *, void *);
EC void * HardwareContext_GetOamBuffer(void *);
EC void func_0805E99C(void *, u32, u32, void *);

struct Copy20 { u32 data[8]; };
struct Copy1C { u32 data[7]; };

EC SECTION(".text.f3_0809A3E0") void func_0809A3E0(void * self)
{
    register u8 * object asm("r5") = static_cast<u8 *>(self);
    u8 frame[0x5c];
    register u8 * sptr asm("r1") = frame;
    register u32 zero8 asm("r2") = 0;
    register u32 zero32 asm("r0") = 0;
    *reinterpret_cast<u16 *>(sptr) = zero32;
    *reinterpret_cast<u16 *>(sptr + 2) = zero32;
    *reinterpret_cast<u16 *>(sptr + 4) = zero32;
    *reinterpret_cast<u16 *>(sptr + 6) = zero32;
    *reinterpret_cast<u16 *>(sptr + 8) = zero32;
    *reinterpret_cast<u32 *>(frame + 0xc) = zero32;
    sptr[0x10] = zero8;
    sptr[0x11] = zero8;
    *reinterpret_cast<u32 *>(frame + 0x14) = zero32;
    sptr[0x18] = zero8;
    register u8 * entry asm("r6") = frame + 0x1c;
    *reinterpret_cast<u32 *>(frame + 0x1c) = zero32;
    *reinterpret_cast<u16 *>(entry + 4) = zero32;
    register u8 * slot asm("r1") = frame + 0x24;
    *reinterpret_cast<u32 *>(frame + 0x24) = zero32;
    *reinterpret_cast<u16 *>(slot + 4) = zero32;
    slot = frame + 0x2c;
    *reinterpret_cast<u32 *>(frame + 0x2c) = zero32;
    *reinterpret_cast<u16 *>(slot + 4) = zero32;
    slot = frame + 0x34;
    *reinterpret_cast<u32 *>(frame + 0x34) = zero32;
    *reinterpret_cast<u16 *>(slot + 4) = zero32;
    register u32 offset asm("r0") = 0x8e;
    offset <<= 2;
    register u8 * resource asm("r4") = object + offset;
    func_0805E8F0(resource);
    register u8 * copy asm("r4");
    asm volatile("ldr r1, [r4]\n\tldr r3, [r1]\n\tldrh r2, [r4, #0xc]\n\tmovs r4, #0x8f\n\tlsl r4, r4, #2\n\tadd r0, r5, r4\n\tlsl r2, r2, #2\n\tldr r0, [r0]\n\tadd r0, r0, r2\n\tldrh r2, [r0]\n\tadd r0, sp, #0x3c\n\tldr r3, [r3, #0x10]\n\tbl _call_via_r3\n\tadd r4, sp, #0x3c\n\tadd r0, r4, #0\n\tadd r1, r4, #0\n\tmovs r2, #0x20\n\tbl memcpy"
        : "=r"(copy)
        : "r"(object), "r"(resource)
        : "r0", "r1", "r2", "r3", "r4", "memory");
    asm volatile("add r0, r6, #0\n\tldm r4!, {r1, r2, r3}\n\tstm r0!, {r1, r2, r3}\n\tldm r4!, {r1, r2, r3}\n\tstm r0!, {r1, r2, r3}\n\tldm r4!, {r1, r2}\n\tstm r0!, {r1, r2}\n\tmov r1, sp\n\tmovs r3, #0x93\n\tlsl r3, r3, #2\n\tadd r0, r5, r3\n\tldm r0!, {r2, r3, r4}\n\tstm r1!, {r2, r3, r4}\n\tldm r0!, {r2, r3, r4}\n\tstm r1!, {r2, r3, r4}\n\tldr r0, [r0]\n\tstr r0, [r1]\n\tmov r1, sp\n\tmovs r4, #0xd8\n\tlsl r4, r4, #2\n\tadd r0, r5, r4\n\tldrh r0, [r0]\n\tstrh r0, [r1]\n\tldr r2, =0x00000362\n\tadd r0, r5, r2\n\tldrh r0, [r0]\n\tstrh r0, [r1, #2]\n\tmovs r3, #0xbc\n\tlsl r3, r3, #2\n\tadd r0, r5, r3\n\tldr r1, [r0, #4]\n\tbl TileHandle_GetTileIndex\n\tmov r1, sp\n\tstrh r0, [r1, #6]\n\tsub r4, #0x68\n\tadd r0, r5, r4\n\tldr r1, [r0, #4]\n\tbl ResourceHandle_GetIndex"
        :
        : "r"(object), "r"(entry), "r"(copy)
        : "r0", "r1", "r2", "r3", "r4", "memory", "cc");
    register u32 res asm("r0");
    asm volatile("" : "=r"(res));
    sptr = frame;
    *reinterpret_cast<u16 *>(sptr + 4) = res;
    register u32 one8 asm("r2") = 1;
    register u32 one16 asm("r0") = 1;
    *reinterpret_cast<u16 *>(sptr + 8) = one16;
    frame[0x18] = one8;
    register void * oam asm("r3") = HardwareContext_GetOamBuffer(object);
    asm volatile("ldr r0, [sp, #0x1c]\n\tadd r1, r0, #0\n\tmovs r2, #0\n\tcmp r1, #0\n\tbeq 1f\n\tldrh r2, [r6, #4]\n1:\n\tadd r0, r3, #0\n\tmov r3, sp\n\tbl func_0805E99C"
        :
        : "r"(oam)
        : "r0", "r1", "r2", "r3", "memory");
}

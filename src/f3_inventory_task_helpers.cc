#include "prelude.h"

EC u32 CountSheeps(void *) asm("CountSheeps__C4Barn");
EC u32 CountCows(void *) asm("CountCows__C4Barn");
EC u32 CountChickens(void *) asm("CountChickens__C4Coop");
EC void func_08075334(void *, void *, void *, void *, void *);
EC void Dma3_Copy(void *, void *, u32);
EC const u32 vtable_unk_080E7B68[];
EC const u32 vtable_unk_080E7BA4[];
EC const u32 vtable_unk_080E7BDC[];
EC const u32 vtable_unk_080E7BC0[];
EC const u32 vtable_unk_080E7BF8[];
EC const u32 vtable_unk_080E7BEC[];
EC const u32 vtable_unk_080E7C08[];
EC const u32 vtable_unk_080E7C14[];
EC const u32 vtable_unk_080E7C20[];
EC const u32 vtable_unk_080E5DA4[];
EC const u32 vtable_unk_080E5C64[];
EC void InventoryMenu_DestroyHardwareContext(void *, u32);
EC void __4FoodUi(void *, u32);
EC u32 GetDesc__C4Food(void *);
EC void func_080CABEC(void *, u32);
EC void Scene_DestroyBase(void *, u32);
EC void func_0807EF00(void **, void *);
EC void func_08081B2C(void **, void *);
EC void func_08077490(void **, void *);
EC void func_080790E4(void **, void *);
EC void * __builtin_new(u32);
EC u32 func_0807BEC8(void *);
EC u32 TileHandle_GetTileIndex(void *, u32);
EC u32 ResourceHandle_GetIndex(void *, u32);
EC void __builtin_delete(void *);
EC u32 gUnk_080FC024[];
EC u32 gUnk_080FDFA4[];

#define ANIMAL_PRESENCE_CHECK(section, symbol, counter, offset) \
    EC SECTION(section) u32 symbol(void * self) \
    { \
        u8 * farm = *reinterpret_cast<u8 **>(static_cast<u8 *>(self) + (0x90 << 1)); \
        u32 count = counter(farm + ((offset) << 3)); \
        return (count | -count) >> 31; \
    }

ANIMAL_PRESENCE_CHECK(".text.f3_08069EB4", func_08069EB4, CountSheeps, 0xbe)
ANIMAL_PRESENCE_CHECK(".text.f3_08069ED4", func_08069ED4, CountCows, 0xbe)
ANIMAL_PRESENCE_CHECK(".text.f3_08069EF4", func_08069EF4, CountChickens, 0x82)

#undef ANIMAL_PRESENCE_CHECK

EC SECTION(".text.f3_0806D984") void func_0806D984(void * output, void * input)
{
    u32 * source = *reinterpret_cast<u32 **>(static_cast<u8 *>(input) + 4);
    u32 second = source[6];
    u32 first = source[5];
    reinterpret_cast<u32 *>(output)[0] = first;
    reinterpret_cast<u32 *>(output)[1] = second;
}

EC SECTION(".text.f3_08075678") void func_08075678(void * first, void * second, void * third, u32 * config)
{
    func_08075334(first, second, third, reinterpret_cast<void *>(config[2]), reinterpret_cast<void *>(config[4]));
}

EC SECTION(".text.f3_08075690") void func_08075690(void * first, void * second, void * third, u32 index)
{
    u32 * entry = gUnk_080FC024 + index * 2;
    func_08075334(first, second, third, reinterpret_cast<void *>(entry[0]), reinterpret_cast<void *>(entry[1]));
}

EC SECTION(".text.f3_08075E00") u32 func_08075E00(void * self)
{
    u8 * object = static_cast<u8 *>(self);
    Dma3_Copy(*reinterpret_cast<void **>(object + 0xc), *reinterpret_cast<void **>(object + 0x10), *reinterpret_cast<u32 *>(object + 0x14));
    u32 secondSource = *reinterpret_cast<u32 *>(object + 0x1c);
    if (secondSource != 0)
        Dma3_Copy(*reinterpret_cast<void **>(object + 0x18), reinterpret_cast<void *>(secondSource), *reinterpret_cast<u32 *>(object + 0x20));
    return 0;
}

EC SECTION(".text.f3_08075E50") void func_08075E50(void * self, u32 first, u32 second, u32 third, u32 fourth, u32 fifth, u32 sixth)
{
    u8 * object = static_cast<u8 *>(self);
    *reinterpret_cast<u32 *>(object + 0xc) = first;
    *reinterpret_cast<u32 *>(object + 0x10) = second;
    *reinterpret_cast<u32 *>(object + 0x14) = third;
    *reinterpret_cast<u32 *>(object + 0x18) = fourth;
    *reinterpret_cast<u32 *>(object + 0x1c) = fifth;
    *reinterpret_cast<u32 *>(object + 0x20) = sixth;
}

EC SECTION(".text.f3_08075E6C") void func_08075E6C(void * self)
{
    u8 * object = static_cast<u8 *>(self);
    *reinterpret_cast<u32 *>(object) = 0;
    *reinterpret_cast<u32 *>(object + 4) = 0;
    *reinterpret_cast<u32 *>(object + 8) = reinterpret_cast<u32>(const_cast<u32 *>(vtable_unk_080E7B68));
}

EC SECTION(".text.f3_080773C4") void func_080773C4(void * self, u16 value)
{
    *reinterpret_cast<u16 *>(static_cast<u8 *>(self) + (0xb2 << 3)) = value;
}
asm(".section .text.f3_080773C4\n\t.short 0");

EC SECTION(".text.f3_080773D0") i32 func_080773D0(void * self)
{
    u8 * object = *reinterpret_cast<u8 **>(static_cast<u8 *>(self) + 4);
    i32 value = *reinterpret_cast<i16 *>(object + 14);
    return static_cast<i16>(value - 160);
}
asm(".section .text.f3_080773D0\n\t.short 0");

EC SECTION(".text.f3_080773E0") u32 func_080773E0(void * self)
{
    return *reinterpret_cast<u32 *>(static_cast<u8 *>(self) + 4);
}

EC SECTION(".text.f3_080773E4") u32 func_080773E4(void * self)
{
    return *reinterpret_cast<u32 *>(self);
}

#define INVENTORY_DESTRUCTOR(section, symbol, vtable) \
    EC SECTION(section) void symbol(void * self, u32 flags) \
    { \
        *reinterpret_cast<void **>(static_cast<u8 *>(self) + 4) = const_cast<u32 *>(vtable); \
        InventoryMenu_DestroyHardwareContext(self, flags); \
    }

INVENTORY_DESTRUCTOR(".text.f3_0807B174", func_0807B174, vtable_unk_080E7BEC)
INVENTORY_DESTRUCTOR(".text.f3_0807D1C8", func_0807D1C8, vtable_unk_080E7C14)
INVENTORY_DESTRUCTOR(".text.f3_0807DDF8", func_0807DDF8, vtable_unk_080E7C08)

#undef INVENTORY_DESTRUCTOR

EC SECTION(".text.f3_0807DE0C") void func_0807DE0C(void * self, u32 index)
{
    u8 storage[4];
    u32 id = gUnk_080FDFA4[index * 2];
    __4FoodUi(storage, id);
    u32 description = GetDesc__C4Food(storage);
    func_080CABEC(self, description);
}

typedef void (*DestroyObject)(void *, u32);

#define SCENE_CONTAINER_DESTRUCTOR(section, symbol, vtable_symbol) \
    EC SECTION(section) void symbol(void * self, u32 flags) \
    { \
        u8 * object = static_cast<u8 *>(self); \
        *reinterpret_cast<void **>(object) = const_cast<u32 *>(vtable_symbol); \
        void * child = *reinterpret_cast<void **>(object + 8); \
        if (child != 0) \
        { \
            u8 * vtable = static_cast<u8 *>(*reinterpret_cast<void **>(child)); \
            (*reinterpret_cast<DestroyObject *>(vtable + 8))(child, 3); \
        } \
        child = *reinterpret_cast<void **>(object + 4); \
        if (child != 0) \
        { \
            u8 * vtable = static_cast<u8 *>(*reinterpret_cast<void **>(static_cast<u8 *>(child) + 4)); \
            (*reinterpret_cast<DestroyObject *>(vtable + 8))(child, 3); \
        } \
        Scene_DestroyBase(self, flags); \
    }

SCENE_CONTAINER_DESTRUCTOR(".text.f3_08077C6C", func_08077C6C, vtable_unk_080E7BA4)
SCENE_CONTAINER_DESTRUCTOR(".text.f3_0807B07C", func_0807B07C, vtable_unk_080E7BDC)
SCENE_CONTAINER_DESTRUCTOR(".text.f3_0807D0B4", func_0807D0B4, vtable_unk_080E7BF8)

#undef SCENE_CONTAINER_DESTRUCTOR

#define MOVE_OWNED_TEMP(section, symbol, helper) \
    EC SECTION(section) void * symbol(void * output, void * input) \
    { \
        void * temporary; \
        helper(&temporary, *reinterpret_cast<void **>(static_cast<u8 *>(input) + 4)); \
        void * extracted = temporary; \
        if (extracted != 0) \
        { \
            u8 * vtable = static_cast<u8 *>(*reinterpret_cast<void **>(extracted)); \
            (*reinterpret_cast<DestroyObject *>(vtable + 8))(extracted, 3); \
        } \
        u8 * in = static_cast<u8 *>(input); \
        void * value = *reinterpret_cast<void **>(in + 8); \
        *reinterpret_cast<void **>(in + 8) = nullptr; \
        *reinterpret_cast<void **>(static_cast<u8 *>(output)) = value; \
        return output; \
    }

MOVE_OWNED_TEMP(".text.f3_08077CAC", func_08077CAC, func_08077490)
MOVE_OWNED_TEMP(".text.f3_0807B0BC", func_0807B0BC, func_080790E4)

#undef MOVE_OWNED_TEMP


EC SECTION(".text.f3_08078AE8") void func_08078AE8(void * self, u32 flags)
{
    u8 * object = static_cast<u8 *>(self);
    *reinterpret_cast<void **>(object) = const_cast<u32 *>(vtable_unk_080E7BC0);
    void * child = *reinterpret_cast<void **>(object + 4);
    if (child != 0)
    {
        u8 * vtable = static_cast<u8 *>(*reinterpret_cast<void **>(static_cast<u8 *>(child) + 4));
        (*reinterpret_cast<DestroyObject *>(vtable + 8))(child, 3);
    }
    Scene_DestroyBase(self, flags);
}

EC SECTION(".text.f3_0807D0F4") void * func_0807D0F4(void * output, void * input)
{
    register u8 * out asm("r8");
    asm("mov %0, %1" : "=r"(out) : "r"(output));
    u8 * in;
    asm("add %0, %1, #0" : "=r"(in) : "r"(input));
    u32 slots[5];
    u32 index = func_0807BEC8(*reinterpret_cast<void **>(in + 4));
    register u32 value asm("r6") = index;
    if (value != (0 - 1))
    {
        u32 * first = static_cast<u32 *>(__builtin_new(16));
        register void * owned asm("r5") = *reinterpret_cast<void **>(in + 8);
        register u32 zero asm("r4") = 0;
        *reinterpret_cast<u32 *>(in + 8) = zero;
        u32 * slot1 = slots + 1;
        register u32 * slot1copy asm("r9") = slot1;
        register u32 flags asm("r2") = *reinterpret_cast<u32 *>(in + 16);
        register u32 mode asm("r3") = 1;
        first[0] = reinterpret_cast<u32>(const_cast<u32 *>(vtable_unk_080E5DA4));
        slot1[0] = zero;
        first[1] = reinterpret_cast<u32>(owned);
        first[2] = flags;
        first[3] = mode;
        slots[0] = reinterpret_cast<u32>(first);
        u32 * second = static_cast<u32 *>(__builtin_new(20));
        owned = reinterpret_cast<void *>(slots[0]);
        slots[0] = zero;
        flags = *reinterpret_cast<u32 *>(in + 16);
        mode = 3;
        second[0] = reinterpret_cast<u32>(const_cast<u32 *>(vtable_unk_080E5C64));
        slots[2] = zero;
        second[1] = reinterpret_cast<u32>(owned);
        second[2] = flags;
        second[3] = mode;
        reinterpret_cast<u8 *>(second)[16] = value;
        slots[3] = reinterpret_cast<u32>(slot1copy);
        slots[4] = reinterpret_cast<u32>(second);
        slot1[0] = zero;
        *reinterpret_cast<u32 *>(out) = reinterpret_cast<u32>(second);
        void * temporary = reinterpret_cast<void *>(slots[0]);
        if (temporary != 0)
        {
            u8 * vtable = static_cast<u8 *>(*reinterpret_cast<void **>(temporary));
            (*reinterpret_cast<DestroyObject *>(vtable + 8))(temporary, 3);
        }
    }
    else
    {
        register void * fallbackOwned asm("r1") = *reinterpret_cast<void **>(in + 8);
        register u32 fallbackZero asm("r0") = 0;
        *reinterpret_cast<u32 *>(in + 8) = fallbackZero;
        register u8 * fallbackOut asm("r0") = out;
        *reinterpret_cast<void **>(fallbackOut) = fallbackOwned;
    }
    return out;
}

#define RESOURCE_TREE_LOOKUP(section, symbol, tree_offset, end_offset, owner_offset, helper) \
    EC SECTION(section) u32 symbol(void * self, u32 key) \
    { \
        register u8 * container asm("r5") = *reinterpret_cast<u8 **>(self); \
        u32 keyCopy = key; \
        asm("" : "+m"(keyCopy)); \
        register u8 * tree asm("r6") = container + (tree_offset); \
        u32 * keyAddress = &keyCopy; \
        register u8 * node asm("r4") = *reinterpret_cast<u8 **>(tree + 4); \
        u8 * child = *reinterpret_cast<u8 **>(node + 4); \
        while (child != 0) \
        { \
            register u32 direction asm("r3") = 0; \
            if (*reinterpret_cast<u32 *>(child + 16) < key) \
                direction = 1; \
            if (direction == 0) \
            { \
                node = child; \
                child = *reinterpret_cast<u8 **>(node + 8); \
            } \
            else \
                child = *reinterpret_cast<u8 **>(child + 12); \
        } \
        u8 * end = *reinterpret_cast<u8 **>(tree + 4); \
        register u32 before asm("r2"); \
        if (node == end) \
            goto assignEnd; \
        before = 0; \
        if (*keyAddress < *reinterpret_cast<u32 *>(node + 16)) \
            before = 1; \
        if (before == 0) \
            goto validationDone; \
    assignEnd: \
        node = end; \
    validationDone: \
        u32 inequality = reinterpret_cast<u32>(*reinterpret_cast<u8 **>(container + (end_offset))) ^ reinterpret_cast<u32>(node); \
        i32 nonzero = inequality | -inequality; \
        u32 result; \
        if (nonzero < 0) \
            result = helper(container + (owner_offset), *reinterpret_cast<u32 *>(node + 20)); \
        else \
            result = 0 - 1; \
        return result; \
    } \
    asm(".section " section "\n\t.short 0");

RESOURCE_TREE_LOOKUP(".text.f3_08075A14", func_08075A14, 4, 8, 0, TileHandle_GetTileIndex)
RESOURCE_TREE_LOOKUP(".text.f3_08075A7C", func_08075A7C, 24, 28, 20, ResourceHandle_GetIndex)

#undef RESOURCE_TREE_LOOKUP

EC SECTION(".text.f3_0807E478") void func_0807E478(void * self, u32 flags)
{
    u8 * object = static_cast<u8 *>(self);
    *reinterpret_cast<void **>(object) = const_cast<u32 *>(vtable_unk_080E7C20);
    void * child = *reinterpret_cast<void **>(object + 8);
    if (child != 0)
    {
        u8 * vtable = static_cast<u8 *>(*reinterpret_cast<void **>(child));
        (*reinterpret_cast<DestroyObject *>(vtable + 8))(child, 3);
    }
    child = *reinterpret_cast<void **>(object + 4);
    if (child != 0)
    {
        u8 * vtable = static_cast<u8 *>(*reinterpret_cast<void **>(static_cast<u8 *>(child) + 4));
        (*reinterpret_cast<DestroyObject *>(vtable + 8))(child, 3);
    }
    Scene_DestroyBase(self, flags);
}

#define EXTRACT_OWNED_TEMP(section, symbol, helper) \
    EC SECTION(section) void * symbol(void * output, void * input) \
    { \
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
        __builtin_delete(stored); \
        return result; \
    } \
    asm(".section " section "\n\t.short 0");

EXTRACT_OWNED_TEMP(".text.f3_0807F60C", func_0807F60C, func_0807EF00)
EXTRACT_OWNED_TEMP(".text.f3_080821A0", func_080821A0, func_08081B2C)

#undef EXTRACT_OWNED_TEMP

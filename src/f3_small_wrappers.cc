#include "prelude.h"

EC void func_080769A0(void *);
EC void func_0807EF90(void *);
EC void func_0807F8C8(void *);
EC void func_08081BBC(void *);
EC void func_08093364(void *);
EC void func_08076E0C(void *, u32);
EC void TaskNode_Destroy(void *, u32);
EC u32 GetAffection__C6Animal(void *);
EC i32 GetId__C4Tool(void *);
EC u32 __udivsi3(u32, u32);
EC u32 gUnk_081008EC;
EC u32 gUnk_081009DC;
EC const u32 vtable_unk_080E7B2C[];
EC const u32 vtable_unk_080E7B68[];

static inline void * ExtractOwnership(void * output, void * input, void (*destroy)(void *))
{
    void * result = output;
    void * source = input;
    destroy(*reinterpret_cast<void **>(static_cast<u8 *>(source) + 4));
    void * value = *reinterpret_cast<void **>(static_cast<u8 *>(source) + 8);
    *reinterpret_cast<u32 *>(static_cast<u8 *>(source) + 8) = 0;
    *reinterpret_cast<void **>(result) = value;
    return result;
}

EC SECTION(".text.f3_08069E98") void * func_08069E98(void * output, void * input)
{
    void * result = output;
    void * source = input;
    func_080769A0(*reinterpret_cast<void **>(static_cast<u8 *>(source) + 4));
    void * value = *reinterpret_cast<void **>(static_cast<u8 *>(source) + 8);
    *reinterpret_cast<u32 *>(static_cast<u8 *>(source) + 8) = 0;
    *reinterpret_cast<void **>(result) = value;
    return result;
}
EC SECTION(".text.f3_0807565C") void * func_0807565C(void * output, void * input)
{
    void * result = output;
    void * source = input;
    func_080769A0(*reinterpret_cast<void **>(static_cast<u8 *>(source) + 4));
    void * value = *reinterpret_cast<void **>(static_cast<u8 *>(source) + 8);
    *reinterpret_cast<u32 *>(static_cast<u8 *>(source) + 8) = 0;
    *reinterpret_cast<void **>(result) = value;
    return result;
}
EC SECTION(".text.f3_0807F5F0") void * func_0807F5F0(void * output, void * input)
{
    void * result = output;
    void * source = input;
    func_0807EF90(*reinterpret_cast<void **>(static_cast<u8 *>(source) + 4));
    void * value = *reinterpret_cast<void **>(static_cast<u8 *>(source) + 8);
    *reinterpret_cast<u32 *>(static_cast<u8 *>(source) + 8) = 0;
    *reinterpret_cast<void **>(result) = value;
    return result;
}
EC SECTION(".text.f3_080804CC") void * func_080804CC(void * output, void * input)
{
    void * result = output;
    void * source = input;
    func_0807F8C8(*reinterpret_cast<void **>(static_cast<u8 *>(source) + 4));
    void * value = *reinterpret_cast<void **>(static_cast<u8 *>(source) + 8);
    *reinterpret_cast<u32 *>(static_cast<u8 *>(source) + 8) = 0;
    *reinterpret_cast<void **>(result) = value;
    return result;
}
EC SECTION(".text.f3_08082184") void * func_08082184(void * output, void * input)
{
    void * result = output;
    void * source = input;
    func_08081BBC(*reinterpret_cast<void **>(static_cast<u8 *>(source) + 4));
    void * value = *reinterpret_cast<void **>(static_cast<u8 *>(source) + 8);
    *reinterpret_cast<u32 *>(static_cast<u8 *>(source) + 8) = 0;
    *reinterpret_cast<void **>(result) = value;
    return result;
}
EC SECTION(".text.f3_08093AD4") void * func_08093AD4(void * output, void * input)
{
    void * result = output;
    void * source = input;
    func_08093364(*reinterpret_cast<void **>(static_cast<u8 *>(source) + 4));
    void * value = *reinterpret_cast<void **>(static_cast<u8 *>(source) + 8);
    *reinterpret_cast<u32 *>(static_cast<u8 *>(source) + 8) = 0;
    *reinterpret_cast<void **>(result) = value;
    return result;
}

EC SECTION(".text.f3_08070C88") void func_08070C88(void * self, u32 flags)
{
    u8 * object = static_cast<u8 *>(self);
    register u32 offsetOrVtable asm("r2") = 0x5b4;
    asm("" : "+r"(offsetOrVtable));
    register u8 * inner asm("r3") = object + offsetOrVtable;
    offsetOrVtable = reinterpret_cast<u32>(const_cast<u32 *>(vtable_unk_080E7B2C));
    *reinterpret_cast<u32 *>(inner) = offsetOrVtable;
    func_08076E0C(self, flags);
}

EC SECTION(".text.f3_08075DEC") void func_08075DEC(void * self, u32 flags)
{
    register u32 vtable asm("r2") = reinterpret_cast<u32>(const_cast<u32 *>(vtable_unk_080E7B68));
    *reinterpret_cast<u32 *>(static_cast<u8 *>(self) + 8) = vtable;
    TaskNode_Destroy(self, flags);
}

EC SECTION(".text.f3_080946C4") void func_080946C4(void * self, u32 mode)
{
    u8 * object = static_cast<u8 *>(self);
    u32 resource;
    if (mode == 2)
        goto mode2;
    if (mode == 3)
        goto mode3;
    goto done;
mode2:
    resource = reinterpret_cast<u32>(&gUnk_081008EC);
    goto store;
mode3:
    *reinterpret_cast<u32 *>(object + 0x10) = 1;
    resource = reinterpret_cast<u32>(&gUnk_081009DC);
store:
    *reinterpret_cast<u32 *>(object + 8) = resource;
done:;
}

EC SECTION(".text.f3_080913B0") u32 func_080913B0(void * unused, u8 tool)
{
    u8 value = tool;
    if (GetId__C4Tool(&value) <= 0x2f)
    {
        if ((GetId__C4Tool(&value) & 7) == 5)
            return 1;
    }
    return 0;
}

EC SECTION(".text.f3_0807B8F4") u32 func_0807B8F4(void * unused, void * animal)
{
    u32 values[2];
    values[0] = 10;
    values[1] = __udivsi3(GetAffection__C6Animal(animal), 25);
    register u32 * quotientPointer asm("r2") = &values[1];
    u32 minimum = values[0];
    register u32 * selected asm("r3") = &values[0];
    if (minimum > values[1])
        selected = quotientPointer;
    return *selected;
}

EC SECTION(".text.f3_08085EC4") u32 func_08085EC4(void * unused, u32 value)
{
    u32 values[2];
    register u32 minimum asm("r4") = 10;
    values[0] = minimum;
    values[1] = __udivsi3(value, 25);
    register u32 * quotientPointer asm("r1") = &values[1];
    register u32 * selected asm("r2") = &values[0];
    if (minimum > values[1])
        selected = quotientPointer;
    return *selected;
}

EC SECTION(".text.f3_08093C3C") void func_08093C3C(void)
{
}
asm(".section .text.f3_08093C3C\n\t.short 0");

EC SECTION(".text.f3_080804E8") u32 func_080804E8(void * unused, i32 value)
{
    return value <= 2;
}
asm(".section .text.f3_080804E8\n\t.short 0");

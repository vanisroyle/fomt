#include "prelude.h"
EC void * __builtin_new(u32);

EC void * func_0807DDC4(void *, u32, u32);
EC u32 vtable_unk_080E7C20[];

EC SECTION(".text.f3_0807E438") void * func_0807E438(void * self, void * input, u32 argument2, u32 argument3)
{
    register u8 * object asm("r4") = static_cast<u8 *>(self);
    register u8 * source asm("r8") = static_cast<u8 *>(input);
    register u32 second asm("r5") = argument2;
    register u32 third asm("r6") = argument3;
    *reinterpret_cast<void **>(object) = const_cast<u32 *>(vtable_unk_080E7C20);
    register u32 size asm("r0") = 0xe2;
    size <<= 3;
    *reinterpret_cast<void **>(object + 4) = func_0807DDC4(__builtin_new(size), second, third);
    register u8 * sourceRead asm("r0") = source;
    register void * value asm("r1") = *reinterpret_cast<void **>(sourceRead);
    register u32 zero asm("r0") = 0;
    register u8 * sourceWrite asm("r2") = source;
    *reinterpret_cast<u32 *>(sourceWrite) = zero;
    *reinterpret_cast<void **>(object + 8) = value;
    return object;
}

EC void * GetCow__4BarnUi(void *, u32);
EC void * GetSheep__4BarnUi(void *, u32);
EC u32 IsPregnant__C10BarnAnimal(void *);
EC u32 GetCapacity__C4Barn(void *);

EC SECTION(".text.f3_080869A0") u32 func_080869A0(void * self)
{
    register u8 * object asm("r4") = static_cast<u8 *>(self);
    register u32 pregnancies asm("r6") = 0;
    register u32 index asm("r5") = 0;
    u32 barnOffset = 0xbe;
    barnOffset <<= 3;
    goto test;
loop:
    {
        register u8 * barn asm("r0") = *reinterpret_cast<u8 **>(object + 8);
        register u32 offset asm("r1") = 0xbe;
        offset <<= 3;
        barn += offset;
        register void * animal asm("r0") = GetCow__4BarnUi(barn, index);
        if (animal != nullptr)
        {
            barn = *reinterpret_cast<u8 **>(object + 8);
            barn += barnOffset;
            animal = GetCow__4BarnUi(barn, index);
        }
        else
        {
            barn = *reinterpret_cast<u8 **>(object + 8);
            barn += barnOffset;
            animal = GetSheep__4BarnUi(barn, index);
            if (animal == nullptr)
                goto next;
            barn = *reinterpret_cast<u8 **>(object + 8);
            barn += barnOffset;
            animal = GetSheep__4BarnUi(barn, index);
        }
        if ((IsPregnant__C10BarnAnimal(animal) << 24) != 0)
            pregnancies += 1;
    }
next:
    index += 1;
test:
    {
        register u8 * barn asm("r0") = *reinterpret_cast<u8 **>(object + 8);
        barn += barnOffset;
        if (index < GetCapacity__C4Barn(barn))
            goto loop;
    }
    return pregnancies;
}

asm(".section .text.f3_080869A0\n\t.short 0");

EC void Dma3_Fill(u32, void *, u32);
EC void FillMessageTiles(u32, void *, u32);
EC void Dma3_Copy(void *, void *, u32);

EC SECTION(".text.f3_080779B4") void func_080779B4(void * self)
{
    register u8 * object asm("r4") = static_cast<u8 *>(self);
    register u32 destination0 asm("r1") = 0x06000c00;
    register u32 fillSize asm("r2") = 0xe0;
    fillSize <<= 4;
    Dma3_Fill(0, reinterpret_cast<void *>(destination0), fillSize);
    u32 stackStorage[1];
    register u16 * stack asm("r5") = reinterpret_cast<u16 *>(stackStorage);
    register u32 first asm("sb") = 0x1c;
    register u32 second asm("r8") = 2;
    object += 0x14;
    u8 * destination = reinterpret_cast<u8 *>(0x06001a00);
    register i32 count asm("r6") = 8;
    do
    {
        register u32 firstCopy asm("r0") = first;
        stack[0] = firstCopy;
        register u32 secondCopy asm("r0") = second;
        stack[1] = secondCopy;
        register u32 packed asm("r0") = stackStorage[0];
        FillMessageTiles(packed, object, 0);
        register void * copySource asm("r0") = object;
        register void * copyDestination asm("r1") = destination;
        register u32 copySize asm("r2") = 0xe0;
        copySize <<= 3;
        Dma3_Copy(copySource, copyDestination, copySize);
        copySize = 0xe0;
        copySize <<= 3;
        destination += copySize;
        count -= 1;
    } while (count >= 0);
}

EC void __4ToolUi(void *, u32);
EC u32 GetDesc__C4Tool(void *);
EC void func_080CABEC(void *, u32);
EC u32 gUnk_080FED8C[];

struct ToolMenuEntry
{
    u32 values[5];
};

EC SECTION(".text.f3_08082C14") void func_08082C14(void * self, u32 index)
{
    register u8 * object asm("r5") = static_cast<u8 *>(self);
    register u32 offset asm("r0") = index;
    offset <<= 2;
    offset += index;
    offset <<= 2;
    register u32 table asm("r1") = reinterpret_cast<u32>(gUnk_080FED8C);
    register u32 entryAddress asm("r2") = offset + table;
    register u8 * entry asm("r2") = reinterpret_cast<u8 *>(entryAddress);
    ToolMenuEntry copy = *reinterpret_cast<ToolMenuEntry *>(entry);
    register i32 kind asm("r0") = copy.values[3];
    if (kind == 1)
        goto tool;
    if (kind > 1)
        goto greater;
    if (kind == 0)
        goto direct;
    goto done;
greater:
    if (kind > 3)
        goto done;
    goto direct;
tool:
    {
        u32 toolStorage[1];
        register u32 * tool asm("r4") = toolStorage;
        register u32 toolId asm("r1") = *reinterpret_cast<u32 *>(entry);
        register u32 * toolArgument asm("r0") = tool;
        __4ToolUi(toolArgument, toolId);
        register u32 description asm("r0") = GetDesc__C4Tool(tool);
        register u32 descriptionArg asm("r1") = description;
        func_080CABEC(object, descriptionArg);
        goto done;
    }
direct:
    func_080CABEC(object, copy.values[4]);
done:;
}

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
EC u32 GetProductRank__C9Livestock(void *);
EC u32 IsPregnant__C10BarnAnimal(void *);
EC u32 GetCapacity__C4Barn(void *);

EC SECTION(".text.f3_080868E4") u32 func_080868E4(void * self, u32 unused, u32 animalType)
{
    register u32 price asm("r4") = 0xbb8;
    if (animalType == 0)
    {
        register u8 * barn asm("r0") = *reinterpret_cast<u8 **>(static_cast<u8 *>(self) + 8);
        register u32 offset asm("r2") = 0xbe;
        offset <<= 3;
        barn += offset;
        u32 rank = GetProductRank__C9Livestock(GetCow__4BarnUi(barn, unused));
        switch (rank)
        {
        case 0:
            price = 0xbb8;
            break;
        case 1:
            price = 0xfa0;
            break;
        case 2:
            price = 0x1388;
            break;
        case 3:
            price = 0x1770;
            break;
        case 4:
            price = 0x1b58;
            break;
        }
    }
    else if (animalType == 1)
    {
        register u8 * barn asm("r0") = *reinterpret_cast<u8 **>(static_cast<u8 *>(self) + 8);
        register u32 offset asm("r2") = 0xbe;
        offset <<= 3;
        barn += offset;
        u32 rank = GetProductRank__C9Livestock(GetSheep__4BarnUi(barn, unused));
        switch (rank)
        {
        case 0:
            price = 0x7d0;
            break;
        case 1:
            price = 0x9c4;
            break;
        case 2:
            price = 0xbb8;
            break;
        case 3:
            price = 0xfa0;
            break;
        case 4:
            price = 0x1388;
            break;
        }
    }
    return price;
}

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

EC u32 IsSelectedScriptEvent(void *, u32);
EC void * GetRosterBacheloretteByIdConst(void *, u32);
EC u32 GetPlayerEventCount__C12Bachelorette(void *);
EC u32 GetRivalEventCount__C12Bachelorette(void *);

EC SECTION(".text.f3_080455D8") u32 func_080455D8(void * self, u16 eventId, u32 bacheloretteId, u32 requiredCount, u32 rivalFlag)
{
    register u32 third asm("r6") = bacheloretteId;
    u32 required = requiredCount;
    register u8 * flagAddress asm("r2") = reinterpret_cast<u8 *>(&rivalFlag);
    register u32 eventCopy asm("r1") = eventId;
    eventCopy <<= 0x10;
    eventCopy >>= 0x10;
    register u32 flag asm("r5") = *flagAddress;
    register u32 objectOffset asm("r2") = 0xd4;
    objectOffset <<= 2;
    register u8 * slot asm("r4") = static_cast<u8 *>(self) + objectOffset;
    register u8 * rosterOwner asm("r0") = *reinterpret_cast<u8 **>(slot);
    register u32 eventOffset asm("r2") = 0x214c;
    rosterOwner += eventOffset;
    if ((IsSelectedScriptEvent(rosterOwner, eventCopy) << 24) != 0)
        return 1;
    rosterOwner = *reinterpret_cast<u8 **>(slot);
    eventOffset = 0x1cd4;
    rosterOwner += eventOffset;
    register void * bachelorette asm("r0") = GetRosterBacheloretteByIdConst(rosterOwner, third);
    if (bachelorette == 0)
        goto zero;
    if (flag == 0)
        bachelorette = reinterpret_cast<void *>(GetPlayerEventCount__C12Bachelorette(bachelorette));
    else
        bachelorette = reinterpret_cast<void *>(GetRivalEventCount__C12Bachelorette(bachelorette));
    if (reinterpret_cast<u32>(bachelorette) >= required)
        goto success;
zero:
    return 0;
success:
    return 2;
}

EC void __4ToolUi(void *, u32);
EC u32 GetDesc__C4Tool(void *);
EC void __7ArticleUi(void *, u32);
EC u32 GetDesc__C7Article(void *);
EC void func_080CABEC(void *, u32);
EC u32 gUnk_080FE484[];

EC SECTION(".text.f3_0807F684") void func_0807F684(void * self, u32 index)
{
    register u8 * object asm("r5") = static_cast<u8 *>(self);
    u8 storage[1];
    register u32 scaled asm("r1") = index;
    scaled <<= 2;
    scaled += reinterpret_cast<u32>(object);
    register u32 offset asm("r0") = 0xaa;
    offset <<= 2;
    scaled += offset;
    register i32 itemKind asm("r2") = *reinterpret_cast<i32 *>(scaled);
    register u32 useArticle asm("r0") = 0;
    if (itemKind <= 2)
        useArticle = 1;
    u32 description;
    if (useArticle == 0)
    {
        register u32 table asm("r0") = reinterpret_cast<u32>(gUnk_080FE484);
        register u32 entryOffset asm("r1") = itemKind;
        entryOffset <<= 3;
        entryOffset += table;
        register u32 itemId asm("r1") = *reinterpret_cast<u32 *>(entryOffset);
        register void * tool asm("r0") = storage;
        __4ToolUi(tool, itemId);
        tool = storage;
        description = GetDesc__C4Tool(tool);
        goto finish;
    }
    {
        register u32 articleAddress asm("r4") = reinterpret_cast<u32>(storage);
        asm("" : "+r"(articleAddress));
        articleAddress += 1;
        u8 * article = reinterpret_cast<u8 *>(articleAddress);
        register u32 table asm("r1") = reinterpret_cast<u32>(gUnk_080FE484);
        register u32 entryOffset asm("r0") = itemKind;
        entryOffset <<= 3;
        entryOffset += table;
        register u32 itemId asm("r1") = *reinterpret_cast<u32 *>(entryOffset);
        register u8 * articleArgument asm("r0") = article;
        __7ArticleUi(articleArgument, itemId);
        articleArgument = article;
        description = GetDesc__C7Article(articleArgument);
    }
finish:
    register u32 descriptionArg asm("r1") = description;
    register u8 * objectArg asm("r0") = object;
    func_080CABEC(objectArg, descriptionArg);
}

EC void func_0809A58C(void *, void *);
EC u16 gUnk_081010E8[];

struct ItemInitData
{
    u32 values[5];
};

EC SECTION(".text.f3_080977A0") u32 func_080977A0(void * unused0, void * unused1, void * output)
{
    register u8 * result asm("r4") = static_cast<u8 *>(output);
    ItemInitData data;
    register void * stack asm("r0") = &data;
    register void * ingredient asm("r1") = unused1;
    func_0809A58C(stack, ingredient);
    register u8 * destination asm("r1") = result;
    asm("" : "+r"(destination));
    register void * copySource asm("r0") = &data;
    *reinterpret_cast<ItemInitData *>(destination) = *reinterpret_cast<ItemInitData *>(copySource);
    register u32 first asm("r0") = *reinterpret_cast<u16 *>(result);
    asm("" : "+r"(first));
    if (first == 0)
    {
        *reinterpret_cast<u16 *>(result + 2) = first;
        *reinterpret_cast<u16 *>(result + 4) = first;
        register i32 index asm("r3") = 0;
        register u16 * table asm("r6") = gUnk_081010E8;
        register u32 wanted asm("r5") = *reinterpret_cast<u16 *>(result + 6);
        register u16 * values asm("r2") = table + 1;
        register u16 * masks asm("r1") = table;
        do
        {
            register u16 mask asm("r0") = masks[0];
            mask &= wanted;
            if (mask != 0)
            {
                first = values[0];
                *reinterpret_cast<u16 *>(result) = first;
                goto check;
            }
            values += 2;
            masks += 2;
            index += 1;
        } while (index <= 7);
check:
        first = *reinterpret_cast<u16 *>(result);
        if (first == 0)
        {
            first = table[0x11];
            *reinterpret_cast<u16 *>(result) = first;
        }
    }
    first = *reinterpret_cast<u16 *>(result);
    return first;
}

asm(".section .text.f3_080977A0\n\t.short 0");

EC u32 GetFirstSlotWith__C9ToolChestUi(void *, u32);
EC u32 GetFirstSlotWithTool__C8RucksackUi(void *, u32);
EC u32 IsEmpty__C9ToolStack(void *);
EC u32 GetTool__C9ToolStack(void *);
EC u32 GetId__C4Tool(void *);

EC SECTION(".text.f3_08082C74") u32 func_08082C74(void * self, u32 toolId)
{
    u8 toolStorage[1];
    register u8 * object asm("r4") = static_cast<u8 *>(self);
    register u32 wanted asm("r6") = toolId;
    u32 result = 1;
    u32 id;
    u32 same;
    register u8 * byteSlot asm("r1");
    register u8 * toolObject asm("r0");
    register u32 toolByte asm("r0");
    register u8 * state asm("r0") = *reinterpret_cast<u8 **>(object + 8);
    register u32 offset asm("r1") = 0xe0;
    offset <<= 2;
    state += offset;
    register u32 wantedArg asm("r1") = wanted;
    register u32 slot asm("r5") = GetFirstSlotWith__C9ToolChestUi(state, wantedArg);
    register u32 negativeOne asm("r0") = 1;
    negativeOne = -negativeOne;
    if (slot == negativeOne)
    {
        state = *reinterpret_cast<u8 **>(object + 8);
        offset = 0x1c38;
        state += offset;
        wantedArg = wanted;
        register u32 rucksackSlot asm("r0") = GetFirstSlotWithTool__C8RucksackUi(state, wantedArg);
        if (rucksackSlot == slot)
            goto stackCheck;
    }
    result = 0;
stackCheck:
    state = *reinterpret_cast<u8 **>(object + 8);
    offset = 0x1c34;
    state += offset;
    if ((IsEmpty__C9ToolStack(state) << 24) != 0)
        goto done;
    state = *reinterpret_cast<u8 **>(object + 8);
    offset = 0x1c34;
    state += offset;
    toolByte = GetTool__C9ToolStack(state);
    byteSlot = toolStorage;
    *byteSlot = toolByte;
    toolObject = toolStorage;
    id = GetId__C4Tool(toolObject);
    same = 0;
    if (id == wanted)
        same = 1;
    if (same != 0)
        result = 0;
done:
    return result;
}

EC void func_080E3504(void *, u32);
EC void ResourceHandle_Release(void *, u32);
EC void ResourceHandles_Destroy(void *, u32);
EC void TileHandle_Release(void *, u32);
EC void TileHeapOwner_Destroy(void *, u32);
EC void __builtin_delete(void *);
EC u32 vtable_unk_080E7DBC[];
EC u32 vtable_unk_080E5A28[];

EC SECTION(".text.f3_08090F58") void func_08090F58(void * self, u32 flags)
{
    u8 * object = static_cast<u8 *>(self);
    u32 destroyFlags = flags;
    *reinterpret_cast<void **>(object + 4) = const_cast<u32 *>(vtable_unk_080E7DBC);
    register u32 childOffset asm("r1") = 0x88;
    childOffset <<= 1;
    register u8 * childSlot asm("r0") = object + childOffset;
    register u8 * child asm("r1") = *reinterpret_cast<u8 **>(childSlot);
    if (child != 0)
    {
        register u8 * vtable asm("r0") = *reinterpret_cast<u8 **>(child);
        typedef void (*DestroyMethod)(void *, u32);
        register DestroyMethod destroy asm("r2") = *reinterpret_cast<DestroyMethod *>(vtable + 8);
        register u8 * childArg asm("r0") = child;
        register u32 flagsArg asm("r1") = 3;
        destroy(childArg, flagsArg);
    }
    childOffset = 0x86;
    childOffset <<= 1;
    childSlot = object + childOffset;
    register u8 * resourceObject asm("r5") = *reinterpret_cast<u8 **>(childSlot);
    if (resourceObject != 0)
    {
        register u8 * resource asm("r4") = resourceObject;
        resource += 0x74;
        register u32 handle asm("r1") = *reinterpret_cast<u32 *>(resource + 4);
        register u8 * resourceArg asm("r0") = resource;
        ResourceHandle_Release(resourceArg, handle);
        resourceArg = resource;
        register u32 destroyMode asm("r1") = 2;
        ResourceHandles_Destroy(resourceArg, destroyMode);
        resource -= 8;
        handle = *reinterpret_cast<u32 *>(resource + 4);
        resourceArg = resource;
        TileHandle_Release(resourceArg, handle);
        resourceArg = resource;
        destroyMode = 2;
        TileHeapOwner_Destroy(resourceArg, destroyMode);
        *reinterpret_cast<void **>(resourceObject + 4) = const_cast<u32 *>(vtable_unk_080E5A28);
        register u8 * deleteArg asm("r0") = resourceObject;
        __builtin_delete(deleteArg);
    }
    register u8 * objectArg asm("r0") = object;
    register u32 flagsArg2 asm("r1") = destroyFlags;
    func_080E3504(objectArg, flagsArg2);
}

EC void __4FoodUi(void *, u32);
EC u32 GetDesc__C4Food(void *);
EC void func_080CABEC(void *, u32);
EC u32 gUnk_080FE2D8[];

EC SECTION(".text.f3_0807EF14") void func_0807EF14(void * self, u32 index)
{
    u8 foodStorage[1];
    register u8 * object asm("r4") = static_cast<u8 *>(self);
    register u32 slotIndex asm("r3") = index;
    register u8 * table asm("r5") = reinterpret_cast<u8 *>(gUnk_080FE2D8);
    register u32 entriesOffset asm("r0") = 0xa9;
    entriesOffset <<= 2;
    register u8 * entries asm("r2") = object + entriesOffset;
    entriesOffset = *reinterpret_cast<u32 *>(object + 0x10);
    entriesOffset <<= 2;
    entriesOffset += 4;
    asm volatile("add %0, %1, %0" : "+r"(entriesOffset) : "r"(entries));
    register u32 recordIndex asm("r1") = *reinterpret_cast<u32 *>(entriesOffset);
    register u32 recordOffset asm("r0") = recordIndex;
    recordOffset <<= 3;
    recordOffset -= recordIndex;
    recordOffset <<= 2;
    register u8 * fieldBase asm("r1") = table;
    fieldBase += 0xc;
    recordOffset += reinterpret_cast<u32>(fieldBase);
    register u32 hasText asm("r0") = *reinterpret_cast<u32 *>(recordOffset);
    if (hasText != 0)
        goto direct;
    {
    recordOffset = slotIndex;
    recordOffset <<= 2;
    recordOffset += 4;
    asm volatile("add %0, %1, %0" : "+r"(recordOffset) : "r"(entries));
    recordIndex = *reinterpret_cast<u32 *>(recordOffset);
    recordOffset = recordIndex;
    recordOffset <<= 3;
    recordOffset -= recordIndex;
    recordOffset <<= 2;
    recordOffset += reinterpret_cast<u32>(table);
    recordIndex = *reinterpret_cast<u32 *>(recordOffset);
    register void * food asm("r0") = foodStorage;
    __4FoodUi(food, recordIndex);
    food = foodStorage;
    recordOffset = GetDesc__C4Food(food);
    recordIndex = recordOffset;
    register u8 * objectArg asm("r0") = object;
    func_080CABEC(objectArg, recordIndex);
    }
    goto done;
direct:
    recordOffset = slotIndex;
    recordOffset <<= 2;
    recordOffset += 4;
    asm volatile("add %0, %1, %0" : "+r"(recordOffset) : "r"(entries));
    recordIndex = *reinterpret_cast<u32 *>(recordOffset);
    recordOffset = recordIndex;
    recordOffset <<= 3;
    recordOffset -= recordIndex;
    recordOffset <<= 2;
    fieldBase = table;
    fieldBase += 8;
    recordOffset += reinterpret_cast<u32>(fieldBase);
    recordIndex = *reinterpret_cast<u32 *>(recordOffset);
    {
        register u8 * objectArg asm("r0") = object;
        func_080CABEC(objectArg, recordIndex);
    }
done:;
}

EC void __4FoodUi(void *, u32);
EC u32 GetDesc__C4Food(void *);
EC void func_080CABEC(void *, u32);
EC u32 gUnk_080FEB60[];

EC SECTION(".text.f3_08081B40") void func_08081B40(void * self, u32 index)
{
    u8 foodStorage[1];
    register u8 * object asm("r4") = static_cast<u8 *>(self);
    register u32 slotIndex asm("r3") = index;
    register u8 * table asm("r5") = reinterpret_cast<u8 *>(gUnk_080FEB60);
    register u32 entriesOffset asm("r0") = 0xa9;
    entriesOffset <<= 2;
    register u8 * entries asm("r2") = object + entriesOffset;
    entriesOffset = *reinterpret_cast<u32 *>(object + 0x10);
    entriesOffset <<= 2;
    entriesOffset += 4;
    asm volatile("add %0, %1, %0" : "+r"(entriesOffset) : "r"(entries));
    register u32 recordIndex asm("r1") = *reinterpret_cast<u32 *>(entriesOffset);
    register u32 recordOffset asm("r0") = recordIndex;
    recordOffset <<= 3;
    recordOffset -= recordIndex;
    recordOffset <<= 2;
    register u8 * fieldBase asm("r1") = table;
    fieldBase += 0xc;
    recordOffset += reinterpret_cast<u32>(fieldBase);
    register u32 hasText asm("r0") = *reinterpret_cast<u32 *>(recordOffset);
    if (hasText != 0)
        goto direct;
    {
    recordOffset = slotIndex;
    recordOffset <<= 2;
    recordOffset += 4;
    asm volatile("add %0, %1, %0" : "+r"(recordOffset) : "r"(entries));
    recordIndex = *reinterpret_cast<u32 *>(recordOffset);
    recordOffset = recordIndex;
    recordOffset <<= 3;
    recordOffset -= recordIndex;
    recordOffset <<= 2;
    recordOffset += reinterpret_cast<u32>(table);
    recordIndex = *reinterpret_cast<u32 *>(recordOffset);
    register void * food asm("r0") = foodStorage;
    __4FoodUi(food, recordIndex);
    food = foodStorage;
    recordOffset = GetDesc__C4Food(food);
    recordIndex = recordOffset;
    register u8 * objectArg asm("r0") = object;
    func_080CABEC(objectArg, recordIndex);
    }
    goto done;
direct:
    recordOffset = slotIndex;
    recordOffset <<= 2;
    recordOffset += 4;
    asm volatile("add %0, %1, %0" : "+r"(recordOffset) : "r"(entries));
    recordIndex = *reinterpret_cast<u32 *>(recordOffset);
    recordOffset = recordIndex;
    recordOffset <<= 3;
    recordOffset -= recordIndex;
    recordOffset <<= 2;
    fieldBase = table;
    fieldBase += 8;
    recordOffset += reinterpret_cast<u32>(fieldBase);
    recordIndex = *reinterpret_cast<u32 *>(recordOffset);
    {
        register u8 * objectArg asm("r0") = object;
        func_080CABEC(objectArg, recordIndex);
    }
done:;
}

#include <string.h>
EC void func_080C7F58(void *, void *);
EC u32 vtable_unk_080E7BEC[];
EC char gUnk_080FD9EC[];

EC SECTION(".text.f3_0807B0F0") void * func_0807B0F0(void * self, void * gameState, u32 mode)
{
    u8 * object = static_cast<u8 *>(self);
    register u32 modeCopy asm("r4") = mode;
    func_080C7F58(object, gameState);
    *reinterpret_cast<void **>(object + 4) = const_cast<u32 *>(vtable_unk_080E7BEC);
    register u32 firstOffset asm("r0") = 0x6a4;
    register u32 * modeSlot asm("r1") = reinterpret_cast<u32 *>(object + firstOffset);
    if (modeCopy != 0)
    {
        firstOffset = 4;
        *modeSlot = firstOffset;
        goto afterMode;
    }
    *modeSlot = modeCopy;
afterMode:
    firstOffset = 0xd5;
    firstOffset <<= 3;
    register u8 * byteSlot asm("r0") = object + firstOffset;
    register u32 zero asm("r1") = 0;
    byteSlot[0] = zero;
    register u32 wordOffset asm("r2") = 0x6ec;
    register u8 * slot asm("r0") = object + wordOffset;
    *reinterpret_cast<u32 *>(slot) = zero;
    register i32 delay asm("r0") = 8;
    char * source = gUnk_080FD9EC;
    zero -= 1;
    do
    {
        delay -= 1;
    } while (delay != zero);
    firstOffset = 0x2234;
    register u8 * destination asm("r6") = object + firstOffset;
    register u32 length asm("r4") = strlen(source);
    if (length > 0x7f)
        length = 0x7f;
    memcpy(destination, source, length);
    register u8 * end asm("r1") = destination + length;
    register u32 finalZero asm("r0") = 0;
    end[0] = finalZero;
    register u32 lastOffset asm("r2") = 0x22b4;
    asm("" : "+r"(lastOffset));
    end = object + lastOffset;
    asm volatile("movs %0, #0" : "=r"(finalZero));
    end[0] = finalZero;
    return object;
}

#include <string.h>
EC u32 vtable_unk_080E7D14[];
EC char gUnk_080FF838[];

EC SECTION(".text.f3_08083BD4") void * func_08083BD4(void * self, void * gameState)
{
    u8 * object = static_cast<u8 *>(self);
    func_080C7F58(object, gameState);
    *reinterpret_cast<void **>(object + 4) = const_cast<u32 *>(vtable_unk_080E7D14);
    register u32 firstOffset asm("r1") = 0x6a4;
    register u8 * byteSlot asm("r0") = object + firstOffset;
    register u32 zero asm("r1") = 0;
    byteSlot[0] = zero;
    register u32 wordOffset asm("r2") = 0xe1;
    wordOffset <<= 3;
    register u8 * slot asm("r0") = object + wordOffset;
    *reinterpret_cast<u32 *>(slot) = zero;
    wordOffset += 4;
    slot = object + wordOffset;
    slot[0] = zero;
    wordOffset += 4;
    slot = object + wordOffset;
    *reinterpret_cast<u32 *>(slot) = zero;
    register i32 delay asm("r0") = 0x13;
    zero -= 1;
    do
    {
        delay -= 1;
    } while (delay != zero);
    firstOffset = 0x6170;
    register u8 * destination asm("r6") = object + firstOffset;
    char * source = gUnk_080FF838;
    register u32 length asm("r4") = strlen(source);
    if (length > 0x7f)
        length = 0x7f;
    memcpy(destination, source, length);
    register u8 * end asm("r1") = destination + length;
    register u32 finalZero asm("r0") = 0;
    end[0] = finalZero;
    register u32 lastOffset asm("r2") = 0x61f0;
    asm("" : "+r"(lastOffset));
    end = object + lastOffset;
    asm volatile("movs %0, #0" : "=r"(finalZero));
    end[0] = finalZero;
    return object;
}

EC SECTION(".text.f3_0806E78C") void func_0806E78C(void * self, u32 first, u32 second, u32 third, u32 fourth)
{
    register u8 * object asm("ip");
    register u32 stackValue asm("r6");
    asm volatile("mov %0, %2\n\tldr %1, [sp, #0x10]" : "=r"(object), "=r"(stackValue) : "r"(self));
    register u32 countOffset asm("r5") = 0x446;
    countOffset += reinterpret_cast<u32>(object);
    register u8 * countSlot asm("r5") = reinterpret_cast<u8 *>(countOffset);
    register u32 zero asm("r0") = 0;
    register i32 index asm("r4") = *reinterpret_cast<i16 *>(countSlot);
    index <<= 3;
    register u8 * base asm("r0") = object;
    base += 0x46;
    base += index;
    *reinterpret_cast<u16 *>(base) = first;
    zero = 0;
    register i32 offset asm("r1") = *reinterpret_cast<i16 *>(countSlot);
    offset <<= 3;
    base = object;
    base += 0x48;
    base += offset;
    *reinterpret_cast<u16 *>(base) = second;
    zero = 0;
    offset = *reinterpret_cast<i16 *>(countSlot);
    offset <<= 3;
    base = object;
    base += 0x4a;
    base += offset;
    *reinterpret_cast<u16 *>(base) = third;
    zero = 0;
    offset = *reinterpret_cast<i16 *>(countSlot);
    offset <<= 3;
    base = object;
    base += 0x4c;
    base += offset;
    *reinterpret_cast<u16 *>(base) = stackValue;
    register u32 count asm("r0") = *reinterpret_cast<u16 *>(countSlot);
    count += 1;
    *reinterpret_cast<u16 *>(countSlot) = count;
}

EC void * func_08076BFC(void *, void *, u32, u32, u32);
EC u32 vtable_unk_080E7B2C[];

EC SECTION(".text.f3_08070C24") void * func_08070C24(void * self, void * gameState, u32 second, u32 third, u32 fourth)
{
    register u8 * object asm("r4") = static_cast<u8 *>(self);
    register u32 fourthCopy asm("r0") = fourth;
    func_08076BFC(object, gameState, second, third, fourthCopy);
    register u32 vtableOffset asm("r0") = 0x5b4;
    register u8 * vtableSlot asm("r1") = object + vtableOffset;
    *reinterpret_cast<void **>(vtableSlot) = const_cast<u32 *>(vtable_unk_080E7B2C);
    vtableOffset = 0xb7;
    vtableOffset <<= 3;
    register u8 * entry asm("r1") = object + vtableOffset;
    register i32 index asm("r3") = 0x77;
    register u32 maskConstant asm("r0") = 0xffff;
    asm("" : "+r"(maskConstant));
    register u32 mask asm("r6") = maskConstant;
    register u32 zero asm("r2") = 0;
    register i32 minusOne asm("r5") = 1;
    minusOne = -minusOne;
    do
    {
        register u32 value asm("r0") = *reinterpret_cast<u16 *>(entry);
        value |= mask;
        *reinterpret_cast<u16 *>(entry) = value;
        entry[4] = zero;
        *reinterpret_cast<u32 *>(entry + 0x24) = zero;
        register u8 * byteSlot asm("r0") = entry;
        byteSlot += 0x28;
        byteSlot[0] = zero;
        entry += 0x2c;
        index -= 1;
    } while (index != minusOne);
    register i32 delay asm("r0") = 7;
    register i32 delayEnd asm("r1") = 1;
    delayEnd = -delayEnd;
    do
    {
        delay -= 1;
    } while (delay != delayEnd);
    return object;
}

EC void * HardwareContext_GetDisplayRegisters(void *);
EC void * HardwareContext_GetFrameTasks(void *);
EC void HardwareContext_CommitFrame(void *);
EC void DisplayFade_Initialize(void *, void *);
EC void DisplayFade_StartIn(void *, u32, u32, u32);
EC void DisplayFadeTask_Destroy(void *, u32);
EC void func_08070140(void *);
EC u32 gDisplayFadeTaskVtable[];

EC SECTION(".text.f3_0806EA78") void func_0806EA78(void * self)
{
    u32 storage[5];
    register u8 * context asm("r5") = static_cast<u8 *>(self);
    register u8 * display asm("r0") = static_cast<u8 *>(HardwareContext_GetDisplayRegisters(context));
    register u16 * zeroSlot asm("r1") = reinterpret_cast<u16 *>(storage);
    register u32 mask asm("r2") = 0x3f;
    zeroSlot[0] = mask;
    display += 0x50;
    *reinterpret_cast<u16 *>(display) = mask;
    register u8 * contextArg asm("r0") = context;
    display = static_cast<u8 *>(HardwareContext_GetDisplayRegisters(contextArg));
    register u8 * displayArg asm("r1") = display;
    register u8 * task asm("r4") = reinterpret_cast<u8 *>(&storage[1]);
    register u32 zero asm("r0") = 0;
    storage[1] = zero;
    *reinterpret_cast<u32 *>(task + 4) = zero;
    storage[3] = reinterpret_cast<u32>(gDisplayFadeTaskVtable);
    register void * fade asm("r0");
    asm volatile("add %0, sp, #0x10" : "=r"(fade));
    DisplayFade_Initialize(fade, displayArg);
    register u32 duration asm("r1") = 0x889;
    asm volatile("add %0, sp, #0x10" : "=r"(fade));
    register u32 one2 asm("r2") = 1;
    register u32 one3 asm("r3") = 1;
    DisplayFade_StartIn(fade, duration, one2, one3);
    contextArg = context;
    register void * tasks asm("r0") = HardwareContext_GetFrameTasks(contextArg);
    typedef void (*TaskMethod)(void *, void *);
    register u8 * taskObject asm("r1") = *reinterpret_cast<u8 **>(static_cast<u8 *>(tasks) + 8);
    register TaskMethod method asm("r2") = *reinterpret_cast<TaskMethod *>(taskObject + 0x10);
    register u8 * taskArg asm("r1") = task;
    method(tasks, taskArg);
    goto test;
loop:
    contextArg = context;
    func_08070140(contextArg);
    contextArg = context;
    HardwareContext_CommitFrame(contextArg);
test:
    {
        register i32 state asm("r1") = storage[1];
        register i32 negated asm("r0") = -state;
        negated |= state;
        if (negated < 0)
            goto loop;
    }
    register u8 * destroyArg asm("r0") = task;
    register u32 destroyMode asm("r1") = 2;
    DisplayFadeTask_Destroy(destroyArg, destroyMode);
}

asm(".section .text.f3_0806EA78\n\t.short 0");

EC void * HardwareContext_GetDisplayRegisters(void *);
EC void * HardwareContext_GetFrameTasks(void *);
EC void HardwareContext_CommitFrame(void *);
EC void DisplayFade_Initialize(void *, void *);
EC void DisplayFade_StartOut(void *, u32, u32, u32);
EC void DisplayFadeTask_Destroy(void *, u32);
EC void func_08070140(void *);
EC u32 gDisplayFadeTaskVtable[];

EC SECTION(".text.f3_0806EAF4") void func_0806EAF4(void * self)
{
    u32 storage[5];
    register u8 * context asm("r5") = static_cast<u8 *>(self);
    register u8 * display asm("r0") = static_cast<u8 *>(HardwareContext_GetDisplayRegisters(context));
    register u16 * zeroSlot asm("r1") = reinterpret_cast<u16 *>(storage);
    register u32 mask asm("r2") = 0x3f;
    zeroSlot[0] = mask;
    display += 0x50;
    *reinterpret_cast<u16 *>(display) = mask;
    register u8 * contextArg asm("r0") = context;
    display = static_cast<u8 *>(HardwareContext_GetDisplayRegisters(contextArg));
    register u8 * displayArg asm("r1") = display;
    register u8 * task asm("r4") = reinterpret_cast<u8 *>(&storage[1]);
    register u32 zero asm("r0") = 0;
    storage[1] = zero;
    *reinterpret_cast<u32 *>(task + 4) = zero;
    storage[3] = reinterpret_cast<u32>(gDisplayFadeTaskVtable);
    register void * fade asm("r0");
    asm volatile("add %0, sp, #0x10" : "=r"(fade));
    DisplayFade_Initialize(fade, displayArg);
    register u32 duration asm("r1") = 0x889;
    asm volatile("add %0, sp, #0x10" : "=r"(fade));
    register u32 one2 asm("r2") = 1;
    register u32 one3 asm("r3") = 1;
    DisplayFade_StartOut(fade, duration, one2, one3);
    contextArg = context;
    register void * tasks asm("r0") = HardwareContext_GetFrameTasks(contextArg);
    typedef void (*TaskMethod)(void *, void *);
    register u8 * taskObject asm("r1") = *reinterpret_cast<u8 **>(static_cast<u8 *>(tasks) + 8);
    register TaskMethod method asm("r2") = *reinterpret_cast<TaskMethod *>(taskObject + 0x10);
    register u8 * taskArg asm("r1") = task;
    method(tasks, taskArg);
    goto test;
loop:
    contextArg = context;
    func_08070140(contextArg);
    contextArg = context;
    HardwareContext_CommitFrame(contextArg);
test:
    {
        register i32 state asm("r1") = storage[1];
        register i32 negated asm("r0") = -state;
        negated |= state;
        if (negated < 0)
            goto loop;
    }
    register u8 * destroyArg asm("r0") = task;
    register u32 destroyMode asm("r1") = 2;
    DisplayFadeTask_Destroy(destroyArg, destroyMode);
}

asm(".section .text.f3_0806EAF4\n\t.short 0");

EC void * HardwareContext_GetDisplayRegisters(void *);
EC void * HardwareContext_GetFrameTasks(void *);
EC void HardwareContext_CommitFrame(void *);
EC void DisplayFade_Initialize(void *, void *);
EC void DisplayFade_StartIn(void *, u32, u32, u32);
EC void DisplayFadeTask_Destroy(void *, u32);
EC void func_080785C8(void *);
EC u32 gDisplayFadeTaskVtable[];

EC SECTION(".text.f3_08077CE0") void func_08077CE0(void * self)
{
    u32 storage[5];
    register u8 * context asm("r5") = static_cast<u8 *>(self);
    register u8 * display asm("r0") = static_cast<u8 *>(HardwareContext_GetDisplayRegisters(context));
    register u16 * zeroSlot asm("r1") = reinterpret_cast<u16 *>(storage);
    register u32 mask asm("r2") = 0x3f;
    zeroSlot[0] = mask;
    display += 0x50;
    *reinterpret_cast<u16 *>(display) = mask;
    register u8 * contextArg asm("r0") = context;
    display = static_cast<u8 *>(HardwareContext_GetDisplayRegisters(contextArg));
    register u8 * displayArg asm("r1") = display;
    register u8 * task asm("r4") = reinterpret_cast<u8 *>(&storage[1]);
    register u32 zero asm("r0") = 0;
    storage[1] = zero;
    *reinterpret_cast<u32 *>(task + 4) = zero;
    storage[3] = reinterpret_cast<u32>(gDisplayFadeTaskVtable);
    register void * fade asm("r0");
    asm volatile("add %0, sp, #0x10" : "=r"(fade));
    DisplayFade_Initialize(fade, displayArg);
    register u32 duration asm("r1") = 0x889;
    asm volatile("add %0, sp, #0x10" : "=r"(fade));
    register u32 one2 asm("r2") = 1;
    register u32 one3 asm("r3") = 1;
    DisplayFade_StartIn(fade, duration, one2, one3);
    contextArg = context;
    register void * tasks asm("r0") = HardwareContext_GetFrameTasks(contextArg);
    typedef void (*TaskMethod)(void *, void *);
    register u8 * taskObject asm("r1") = *reinterpret_cast<u8 **>(static_cast<u8 *>(tasks) + 8);
    register TaskMethod method asm("r2") = *reinterpret_cast<TaskMethod *>(taskObject + 0x10);
    register u8 * taskArg asm("r1") = task;
    method(tasks, taskArg);
    goto test;
loop:
    contextArg = context;
    func_080785C8(contextArg);
    contextArg = context;
    HardwareContext_CommitFrame(contextArg);
test:
    {
        register i32 state asm("r1") = storage[1];
        register i32 negated asm("r0") = -state;
        negated |= state;
        if (negated < 0)
            goto loop;
    }
    register u8 * destroyArg asm("r0") = task;
    register u32 destroyMode asm("r1") = 2;
    DisplayFadeTask_Destroy(destroyArg, destroyMode);
}

asm(".section .text.f3_08077CE0\n\t.short 0");

EC void * HardwareContext_GetDisplayRegisters(void *);
EC void * HardwareContext_GetFrameTasks(void *);
EC void HardwareContext_CommitFrame(void *);
EC void DisplayFade_Initialize(void *, void *);
EC void DisplayFade_StartOut(void *, u32, u32, u32);
EC void DisplayFadeTask_Destroy(void *, u32);
EC void func_080785C8(void *);
EC u32 gDisplayFadeTaskVtable[];

EC SECTION(".text.f3_08077D5C") void func_08077D5C(void * self)
{
    u32 storage[5];
    register u8 * context asm("r5") = static_cast<u8 *>(self);
    register u8 * display asm("r0") = static_cast<u8 *>(HardwareContext_GetDisplayRegisters(context));
    register u16 * zeroSlot asm("r1") = reinterpret_cast<u16 *>(storage);
    register u32 mask asm("r2") = 0x3f;
    zeroSlot[0] = mask;
    display += 0x50;
    *reinterpret_cast<u16 *>(display) = mask;
    register u8 * contextArg asm("r0") = context;
    display = static_cast<u8 *>(HardwareContext_GetDisplayRegisters(contextArg));
    register u8 * displayArg asm("r1") = display;
    register u8 * task asm("r4") = reinterpret_cast<u8 *>(&storage[1]);
    register u32 zero asm("r0") = 0;
    storage[1] = zero;
    *reinterpret_cast<u32 *>(task + 4) = zero;
    storage[3] = reinterpret_cast<u32>(gDisplayFadeTaskVtable);
    register void * fade asm("r0");
    asm volatile("add %0, sp, #0x10" : "=r"(fade));
    DisplayFade_Initialize(fade, displayArg);
    register u32 duration asm("r1") = 0x889;
    asm volatile("add %0, sp, #0x10" : "=r"(fade));
    register u32 one2 asm("r2") = 1;
    register u32 one3 asm("r3") = 1;
    DisplayFade_StartOut(fade, duration, one2, one3);
    contextArg = context;
    register void * tasks asm("r0") = HardwareContext_GetFrameTasks(contextArg);
    typedef void (*TaskMethod)(void *, void *);
    register u8 * taskObject asm("r1") = *reinterpret_cast<u8 **>(static_cast<u8 *>(tasks) + 8);
    register TaskMethod method asm("r2") = *reinterpret_cast<TaskMethod *>(taskObject + 0x10);
    register u8 * taskArg asm("r1") = task;
    method(tasks, taskArg);
    goto test;
loop:
    contextArg = context;
    func_080785C8(contextArg);
    contextArg = context;
    HardwareContext_CommitFrame(contextArg);
test:
    {
        register i32 state asm("r1") = storage[1];
        register i32 negated asm("r0") = -state;
        negated |= state;
        if (negated < 0)
            goto loop;
    }
    register u8 * destroyArg asm("r0") = task;
    register u32 destroyMode asm("r1") = 2;
    DisplayFadeTask_Destroy(destroyArg, destroyMode);
}

asm(".section .text.f3_08077D5C\n\t.short 0");

EC void free(void *);
EC void __builtin_delete(void *);
EC void func_08075DEC(void *, u32);
EC u32 vtable_unk_080E7B88[];

EC SECTION(".text.f3_08076E0C") void func_08076E0C(void * self, u32 flags)
{
    register u8 * object asm("r5") = static_cast<u8 *>(self);
    register u32 destroyFlags asm("r6") = flags;
    register u32 vtableOffset asm("r0") = 0x5b4;
    register u8 * vtableSlot asm("r1") = object + vtableOffset;
    *reinterpret_cast<u32 **>(vtableSlot) = const_cast<u32 *>(vtable_unk_080E7B88);
    register u32 firstOffset asm("r1") = 0x5a4;
    register u8 * firstVector asm("r0") = object + firstOffset;
    register u8 * end asm("r2") = *reinterpret_cast<u8 **>(firstVector + 4);
    register u8 * begin asm("r1") = *reinterpret_cast<u8 **>(firstVector);
    if (begin != end)
    {
        do
        {
            begin += 0x10;
        } while (begin != end);
    }
    register u8 * allocation asm("r0") = *reinterpret_cast<u8 **>(firstVector);
    if (allocation != 0)
        free(allocation);
    register u32 secondOffset asm("r1") = 0x594;
    register u8 * secondVector asm("r0") = object + secondOffset;
    end = *reinterpret_cast<u8 **>(secondVector + 4);
    begin = *reinterpret_cast<u8 **>(secondVector);
    if (begin != end)
    {
        do
        {
            begin += 0x10;
        } while (begin != end);
    }
    allocation = *reinterpret_cast<u8 **>(secondVector);
    if (allocation != 0)
        free(allocation);
    register u8 * child asm("r0") = *reinterpret_cast<u8 **>(object + 4);
    if (child != 0)
    {
        register u8 * childCopy asm("r4") = child;
        child += 0x28;
        func_08075DEC(child, 2);
        register u8 * childVector asm("r0") = childCopy;
        childVector += 0x18;
        end = *reinterpret_cast<u8 **>(childVector + 4);
        begin = *reinterpret_cast<u8 **>(childCopy + 0x18);
        if (begin != end)
        {
            do
            {
                begin += 0x40;
            } while (begin != end);
        }
        allocation = *reinterpret_cast<u8 **>(childVector);
        if (allocation != 0)
            free(allocation);
        __builtin_delete(childCopy);
    }
    register u32 shouldDelete asm("r0") = 1;
    shouldDelete &= destroyFlags;
    if (shouldDelete != 0)
        __builtin_delete(object);
}

EC void func_0800F390(void *);
EC void InventoryMenu_ClearLeftSpecialSlotCount(void *);
EC int GetInventoryGridCellIndex(void *, int, int);
EC void ExtractItemAt__8RucksackUi(void *, void *, u32);
EC void ClearInventorySlotCount(void *, u32);
EC void * GetFoodStackAt__6FridgeUi(void *, u32);
EC void __9FoodStack(void *);
EC void ClearRightInventorySlotCount(void *, u32);

EC SECTION(".text.f3_0808A4C0") void func_0808A4C0(void * self, int index)
{
    u32 tempStorage[1];
    register u8 * object asm("r5") = static_cast<u8 *>(self);
    register i32 slot asm("r6") = index;
    if (slot == 0)
    {
        register u8 * special asm("r0") = object;
        special += 0xfc;
        func_0800F390(*reinterpret_cast<void **>(special));
        InventoryMenu_ClearLeftSpecialSlotCount(*reinterpret_cast<void **>(object + 0x78));
    }
    else if (slot <= 8)
    {
        register u32 rucksackOffset asm("r1") = 0x80;
        rucksackOffset <<= 1;
        register u8 ** rucksackSlot asm("r0") = reinterpret_cast<u8 **>(object + rucksackOffset);
        register void * rucksack asm("r4") = *reinterpret_cast<void **>(rucksackSlot);
        register int cell asm("r2") = GetInventoryGridCellIndex(object, slot, 0);
        register void * output asm("r0") = tempStorage;
        ExtractItemAt__8RucksackUi(output, rucksack, cell);
        register void * menu asm("r4") = *reinterpret_cast<void **>(object + 0x78);
        register int cell2 asm("r1") = GetInventoryGridCellIndex(object, slot, 0);
        ClearInventorySlotCount(menu, cell2);
    }
    else
    {
        register u8 * fridgeLink asm("r0") = object;
        fridgeLink += 0x94;
        fridgeLink = *reinterpret_cast<u8 **>(fridgeLink);
        fridgeLink += 0xbc;
        register void * fridge asm("r2") = *reinterpret_cast<void **>(fridgeLink);
        register int cell asm("r1") = GetInventoryGridCellIndex(object, slot, reinterpret_cast<i32>(fridge));
        register u32 fridgeOffset asm("r2") = 0x82;
        fridgeOffset <<= 1;
        register u8 ** fridgeSlot asm("r0") = reinterpret_cast<u8 **>(object + fridgeOffset);
        register u32 * food asm("r4") = static_cast<u32 *>(GetFoodStackAt__6FridgeUi(*fridgeSlot, cell));
        register void * temp asm("r0") = tempStorage;
        __9FoodStack(temp);
        register u32 zeroValue asm("r0") = tempStorage[0];
        food[0] = zeroValue;
        register void * menu asm("r4") = *reinterpret_cast<void **>(object + 0x7c);
        register int cell2 asm("r1") = GetInventoryGridCellIndex(object, slot, 0);
        ClearRightInventorySlotCount(menu, cell2);
    }
}

asm(".section .text.f3_0808A4C0\n\t.short 0");

EC void func_0800F390(void *);
EC void InventoryMenu_ClearLeftSpecialSlotCount(void *);
EC int GetInventoryGridCellIndex(void *, int, int);
EC void ExtractItemAt__8RucksackUi(void *, void *, u32);
EC void ClearInventorySlotCount(void *, u32);
EC void * GetArticleStackAt__5ShelfUi(void *, u32);
EC void __12ArticleStack(void *);
EC void ClearRightInventorySlotCount(void *, u32);

EC SECTION(".text.f3_0808E65C") void func_0808E65C(void * self, int index)
{
    u32 tempStorage[1];
    register u8 * object asm("r5") = static_cast<u8 *>(self);
    register i32 slot asm("r6") = index;
    if (slot == 0)
    {
        register u8 * special asm("r0") = object;
        special += 0xfc;
        func_0800F390(*reinterpret_cast<void **>(special));
        InventoryMenu_ClearLeftSpecialSlotCount(*reinterpret_cast<void **>(object + 0x78));
    }
    else if (slot <= 8)
    {
        register u32 rucksackOffset asm("r1") = 0x80;
        rucksackOffset <<= 1;
        register u8 ** rucksackSlot asm("r0") = reinterpret_cast<u8 **>(object + rucksackOffset);
        register void * rucksack asm("r4") = *reinterpret_cast<void **>(rucksackSlot);
        register int cell asm("r2") = GetInventoryGridCellIndex(object, slot, 0);
        register void * output asm("r0") = tempStorage;
        ExtractItemAt__8RucksackUi(output, rucksack, cell);
        register void * menu asm("r4") = *reinterpret_cast<void **>(object + 0x78);
        register int cell2 asm("r1") = GetInventoryGridCellIndex(object, slot, 0);
        ClearInventorySlotCount(menu, cell2);
    }
    else
    {
        register u8 * fridgeLink asm("r0") = object;
        fridgeLink += 0x94;
        fridgeLink = *reinterpret_cast<u8 **>(fridgeLink);
        fridgeLink += 0xbc;
        register void * fridge asm("r2") = *reinterpret_cast<void **>(fridgeLink);
        register int cell asm("r1") = GetInventoryGridCellIndex(object, slot, reinterpret_cast<i32>(fridge));
        register u32 fridgeOffset asm("r2") = 0x82;
        fridgeOffset <<= 1;
        register u8 ** fridgeSlot asm("r0") = reinterpret_cast<u8 **>(object + fridgeOffset);
        register u32 * food asm("r4") = static_cast<u32 *>(GetArticleStackAt__5ShelfUi(*fridgeSlot, cell));
        register void * temp asm("r0") = tempStorage;
        __12ArticleStack(temp);
        register void * articleDest asm("r0") = food;
        register void * articleSrc asm("r1") = tempStorage;
        register u32 articleSize asm("r2") = 2;
        memcpy(articleDest, articleSrc, articleSize);
        register void * menu asm("r4") = *reinterpret_cast<void **>(object + 0x7c);
        register int cell2 asm("r1") = GetInventoryGridCellIndex(object, slot, 0);
        ClearRightInventorySlotCount(menu, cell2);
    }
}

EC void HardwareContext_InitializeWithKeyRepeat(void *, void *);
EC void AudioPlayer_Initialize(void *, u32);
EC void FillMessageTiles(u32, void *, u32);
EC u32 vtable_unk_080E7B98[];
EC u32 gUnk_080FC4B4[];

EC SECTION(".text.f3_080773E8") void * func_080773E8(void * self)
{
    u16 initStorage[2];
    u16 messageStorage[2];
    register u8 * object asm("r4") = static_cast<u8 *>(self);
    register u16 * init asm("r3") = initStorage;
    register u32 first asm("r1") = 0x1e;
    register u32 second asm("r2") = 1;
    register u32 zero asm("r5") = 0;
    register void * initArg asm("r0") = initStorage;
    *reinterpret_cast<u16 *>(initArg) = first;
    register u32 one asm("r6") = 1;
    init[1] = second;
    HardwareContext_InitializeWithKeyRepeat(object, initStorage);
    *reinterpret_cast<u32 **>(object + 4) = const_cast<u32 *>(vtable_unk_080E7B98);
    register u8 * audio asm("r0") = object;
    audio += 8;
    AudioPlayer_Initialize(audio, 0);
    audio = object;
    audio += 0xc;
    AudioPlayer_Initialize(audio, 1);
    register u16 * message asm("r2") = messageStorage;
    register u32 messageFirst asm("r0") = 0x1c;
    register u32 messageSecond asm("r1") = 2;
    message[0] = messageFirst;
    message[1] = messageSecond;
    register u32 packedMessage asm("r0") = *reinterpret_cast<u32 *>(messageStorage);
    register u8 * tiles asm("r1") = object;
    tiles += 0x14;
    FillMessageTiles(packedMessage, tiles, 0);
    register u32 offset asm("r0") = 0x714;
    register u8 * slot asm("r1") = object + offset;
    register u32 initial asm("r0") = 0x80;
    initial <<= 1;
    *reinterpret_cast<u16 *>(slot) = initial;
    register u32 nextOffset asm("r1") = 0x716;
    register u8 * cursor asm("r0") = object + nextOffset;
    *reinterpret_cast<u16 *>(cursor) = zero;
    nextOffset += 2;
    cursor = object + nextOffset;
    *reinterpret_cast<u16 *>(cursor) = zero;
    nextOffset += 4;
    cursor = object + nextOffset;
    *reinterpret_cast<u32 *>(cursor) = zero;
    nextOffset += 4;
    cursor = object + nextOffset;
    *reinterpret_cast<u32 *>(cursor) = zero;
    nextOffset += 4;
    cursor = object + nextOffset;
    *reinterpret_cast<u32 *>(cursor) = zero;
    nextOffset += 4;
    cursor = object + nextOffset;
    cursor[0] = one;
    nextOffset += 2;
    cursor = object + nextOffset;
    *reinterpret_cast<u16 *>(cursor) = zero;
    register u32 tableOffset asm("r0") = 0x72c;
    slot = object + tableOffset;
    *reinterpret_cast<u32 **>(slot) = const_cast<u32 *>(gUnk_080FC4B4);
    return object;
}

EC void func_0800F528(void *);
EC void InventoryMenu_SetAnimatedResourceSpecialSlotEntry(void *, void *, u32, u32);
EC int GetInventoryGridCellIndex(void *, int, int);
EC void * GetItemAt__8RucksackUi(void *, u32);
EC void TryWrap__12RucksackItem(void *);
EC void InventoryMenu_SetAnimatedResourceSlotEntry(void *, u32, void *, u32, u32);
EC u32 func_0809ACC0(void *, u32);
EC void AddNpcScheduleCounter7(void *, u32);
EC u8 gUnk_086678A0[];

EC SECTION(".text.f3_08092CD0") void func_08092CD0(void * self, int index)
{
    u32 tempStorage[1];
    register u8 * object asm("r5") = static_cast<u8 *>(self);
    register i32 slot asm("r6") = index;
    if (slot == 9)
    {
        register u32 rucksackOffset asm("r1") = 0x80;
        rucksackOffset <<= 1;
        register u8 ** rucksackSlot asm("r0") = reinterpret_cast<u8 **>(object + rucksackOffset);
        func_0800F528(*rucksackSlot);
        register void * menu asm("r0") = *reinterpret_cast<void **>(object + 0x7c);
        register void * sprites asm("r1") = gUnk_086678A0;
        register u32 position asm("r2") = 0xb0;
        position <<= 1;
        InventoryMenu_SetAnimatedResourceSpecialSlotEntry(menu, sprites, position, 1);
    }
    else
    {
        register u32 rucksackOffset asm("r1") = 0x82;
        rucksackOffset <<= 1;
        register u8 ** rucksackSlot asm("r0") = reinterpret_cast<u8 **>(object + rucksackOffset);
        register void * rucksack asm("r4") = *rucksackSlot;
        register int cell asm("r1") = GetInventoryGridCellIndex(object, slot, 0);
        register void * item asm("r0") = GetItemAt__8RucksackUi(rucksack, cell);
        TryWrap__12RucksackItem(item);
        register void * menu asm("r4") = *reinterpret_cast<void **>(object + 0x7c);
        register int cell2 asm("r1") = GetInventoryGridCellIndex(object, slot, 0);
        register void * sprites asm("r2") = gUnk_086678A0;
        register u32 position asm("r3") = 0xb0;
        position <<= 1;
        register u32 one asm("r0") = 1;
        tempStorage[0] = one;
        InventoryMenu_SetAnimatedResourceSlotEntry(menu, cell2, sprites, position, one);
    }
    register u8 * gameState asm("r0") = *reinterpret_cast<u8 **>(object + 8);
    register u32 counterOffset asm("r1") = 0x1aa8;
    gameState += counterOffset;
    func_0809ACC0(gameState, 0x64);
    gameState = *reinterpret_cast<u8 **>(object + 8);
    counterOffset = 0x1cd4;
    gameState += counterOffset;
    AddNpcScheduleCounter7(gameState, 1);
}

#include <string.h>
EC void * malloc(u32);
EC void func_080D3BC0(u32);
EC u32 vtable_unk_080E7B68[];
struct TileTemplateStorage { u32 unused; u8 data[0x40]; };

EC SECTION(".text.f3_08075B00") void * func_08075B00(void * self, u32 count, u32 first, u32 second, u32 fifth)
{
    TileTemplateStorage zeroTemplate;
    register u8 * object asm("r6") = static_cast<u8 *>(self);
    register u32 rows asm("r5") = count;
    *reinterpret_cast<u32 *>(object) = first;
    *reinterpret_cast<u32 *>(object + 0x14) = second;
    register u8 * vector = object;
    vector += 0x18;
    register u32 zero asm("r0") = 0;
    *reinterpret_cast<u32 *>(object + 0x18) = zero;
    *reinterpret_cast<u32 *>(vector + 4) = zero;
    register u8 * secondVector asm("r1") = object;
    secondVector += 0x20;
    *reinterpret_cast<u32 *>(secondVector + 4) = zero;
    register u8 * allocation asm("r0");
    register u32 bytes asm("r4");
    register u32 byteCount asm("r8");
    if (rows != 0)
    {
        bytes = rows;
        bytes <<= 6;
        allocation = static_cast<u8 *>(malloc(bytes));
        byteCount = bytes;
        if (allocation == 0)
        {
            func_080D3BC0(byteCount);
        }
    }
    else
    {
        allocation = 0;
        byteCount = 0;
    }
    *reinterpret_cast<u8 **>(vector) = allocation;
    *reinterpret_cast<u8 **>(vector + 4) = allocation;
    register u8 * capacity asm("r0") = allocation;
    capacity += byteCount;
    *reinterpret_cast<u8 **>(vector + 0xc) = capacity;
    memset(zeroTemplate.data, 0, 0x40);
    register u8 * cursor asm("r4") = *reinterpret_cast<u8 **>(vector);
    register u8 * owner asm("sb") = object;
    owner += 0x28;
    register u32 rowBytes asm("r1") = rows;
    rowBytes <<= 3;
    register u32 rowBits asm("sl") = rowBytes;
    if (rows != 0)
    {
        do
        {
            if (cursor != 0)
            {
                register void * copyDest asm("r0") = cursor;
                register void * templateSource asm("r1");
                asm volatile("add %0, sp, #4" : "=r"(templateSource));
                memcpy(copyDest, templateSource, 0x40);
            }
            rows -= 1;
            cursor += 0x40;
        } while (rows != 0);
    }
    *reinterpret_cast<u8 **>(vector + 4) = cursor;
    register u32 zero4 asm("r4") = 0;
    *reinterpret_cast<u32 *>(object + 0x28) = zero4;
    register u8 * ownerWrite asm("r0") = owner;
    reinterpret_cast<u32 *>(ownerWrite)[1] = zero4;
    register u32 * vtableValue asm("r0") = const_cast<u32 *>(vtable_unk_080E7B68);
    register u8 * ownerVtableWrite asm("r1") = owner;
    reinterpret_cast<u32 **>(ownerVtableWrite)[2] = reinterpret_cast<u32 *>(vtableValue);
    register u8 * fill asm("r0") = *reinterpret_cast<u8 **>(object + 0x18);
    memset(fill, 0xff, byteCount);
    *reinterpret_cast<u16 *>(object + 4) = rowBits;
    register u32 minusOne asm("r0") = 0xffff;
    *reinterpret_cast<u16 *>(object + 6) = minusOne;
    *reinterpret_cast<u16 *>(object + 8) = zero4;
    register i32 negativeOne asm("r0") = 1;
    negativeOne = -negativeOne;
    *reinterpret_cast<u16 *>(object + 0xa) = negativeOne;
    *reinterpret_cast<u16 *>(object + 0xc) = zero4;
    register u32 width asm("r0") = 0xa0;
    *reinterpret_cast<u16 *>(object + 0xe) = width;
    *reinterpret_cast<u32 *>(object + 0x10) = fifth;
    return object;
}

EC u32 func_08094904(void);
EC u32 func_0809490C(void *);
EC void * __builtin_vec_new(u32);

EC SECTION(".text.f3_080947BC") void * func_080947BC(void * self, void * input)
{
    register u8 * object asm("r4") = static_cast<u8 *>(self);
    asm("" : "+r"(object));
    *reinterpret_cast<void **>(object) = input;
    register u32 size asm("r0") = func_08094904();
    *reinterpret_cast<void **>(object + 4) = __builtin_vec_new(size);
    size = func_0809490C(object);
    *reinterpret_cast<void **>(object + 8) = __builtin_vec_new(size);
    register i32 index asm("r3") = 0;
    register u32 mask asm("r6") = 1;
    register u8 * output asm("r5") = object;
    output += 0x18;
    do
    {
        register u8 * flagsBase asm("r0") = *reinterpret_cast<u8 **>(object);
        register i32 byteIndex asm("r2") = index;
        if (index < 0)
            byteIndex = index + 7;
        byteIndex >>= 3;
        register u32 bitIndex asm("r1") = byteIndex;
        bitIndex <<= 3;
        bitIndex = index - bitIndex;
        flagsBase += 0x21d4;
        flagsBase += byteIndex;
        register i32 flags asm("r0") = flagsBase[0];
        flags >>= bitIndex;
        flags &= mask;
        register u8 * out asm("r1") = output + index;
        out[0] = flags;
        index += 1;
    } while (index <= 0x30);
    return object;
}

EC void func_03000C08(void *, void *);

EC SECTION(".text.f3_08094A3C") void func_08094A3C(void * self, void * output)
{
    register u8 * object asm("r8") = static_cast<u8 *>(self);
    register u8 * result = static_cast<u8 *>(output);
    register u32 lookupOffset asm("r0") = 0x814;
    lookupOffset += reinterpret_cast<u32>(object);
    register u8 * lookup asm("sb") = reinterpret_cast<u8 *>(lookupOffset);
    register u32 index asm("r6") = 0;
    do
    {
        register u32 entryOffset asm("r1") = index;
        entryOffset <<= 7;
        entryOffset += index;
        entryOffset <<= 2;
        entryOffset += 4;
        entryOffset += reinterpret_cast<u32>(object);
        register u8 * entry asm("r1") = reinterpret_cast<u8 *>(entryOffset);
        register u8 * cursor asm("r4") = entry;
        cursor += 4;
        register u32 size asm("r0") = *reinterpret_cast<u32 *>(entry);
        size <<= 2;
        size += 4;
        register u8 * end asm("r5") = entry + size;
        register void * beginArg asm("r0") = cursor;
        register void * endArg asm("r1") = end;
        register void (*copyFunc)(void *, void *) asm("r2");
        asm volatile("ldr %0, =func_03000C08" : "=r"(copyFunc));
        copyFunc(beginArg, endArg);
        index += 1;
        if (cursor != end)
        {
            register u32 mask asm("r1") = 0x7f;
            register u32 maskHigh asm("ip") = mask;
            do
            {
                register u32 key asm("r0") = *reinterpret_cast<u32 *>(cursor);
                key &= maskHigh;
                key <<= 3;
                register u8 * lookupBase asm("r1") = lookup;
                register u8 * lookupEntry asm("r3");
                asm volatile("add %0, %1, %2" : "=r"(lookupEntry) : "r"(key), "r"(lookupBase));
                register u32 count asm("r2") = result[0];
                if (count <= 0x7f)
                {
                    register u32 slotOffset asm("r0") = count;
                    slotOffset <<= 3;
                    slotOffset += 4;
                    register u8 * slot asm("r0") = result + slotOffset;
                    *reinterpret_cast<u32 *>(slot) = *reinterpret_cast<u32 *>(lookupEntry);
                    *reinterpret_cast<u16 *>(slot + 4) = *reinterpret_cast<u16 *>(lookupEntry + 4);
                    register u32 incremented asm("r0") = count;
                    incremented += 1;
                    result[0] = incremented;
                }
                cursor += 4;
            } while (cursor != end);
        }
    } while (index <= 3);
    register u32 zero asm("r0") = 0;
    register u8 * objectByte asm("r1") = object;
    objectByte[0] = zero;
}

EC SECTION(".text.f3_0806EC28") void func_0806EC28(void * unused, u32 tilemap, u32 xStart, u32 yStart, u32 width, u32 height, u16 * tiles)
{
    register u32 base asm("sl");
    register u32 x0 asm("sb");
    register u32 xEnd;
    register u32 yLimit asm("r8");
    register u32 widthValue asm("r0");
    register u32 heightValue asm("r1");
    register u16 * source asm("r4");
    asm volatile("mov %0, r1\n\tmov %1, r2\n\tldr %2, [sp, #0x20]\n\tldr %3, [sp, #0x24]\n\tldr %4, [sp, #0x28]\n\tadd %5, r2, %2\n\tadd %3, %3, r3\n\tmov %6, %3"
        : "=r"(base), "=r"(x0), "=r"(widthValue), "=r"(heightValue), "=r"(source), "=r"(xEnd), "=r"(yLimit)
        :
        : "memory");
    register u32 y asm("r3") = yStart;
    if (y < yLimit)
    {
        do
        {
            register u32 x asm("r2") = x0;
            register u32 nextYKeep asm("ip");
            asm volatile("add r0, r3, #0x1\n\tmov ip, r0" : "=r"(nextYKeep) : : "r0");
            if (x < xEnd)
            {
                register u32 yBlock2 asm("r5");
                register u32 mask asm("r6");
                register u32 rowBase asm("r3");
                asm volatile("lsr r0, r3, #0x5\n\tlsl r5, r0, #0x1\n\tmov r6, #0x1f\n\tand r3, r3, r6\n\tlsl r0, r3, #0x6\n\tmov r1, #0xc0\n\tlsl r1, r1, #0x13\n\tadd r3, r0, r1"
                    : "=r"(rowBase), "=r"(yBlock2), "=r"(mask)
                    :
                    : "r0", "r1");
                do
                {
                    register u32 xBlock asm("r0") = x;
                    xBlock >>= 5;
                    xBlock = yBlock2 + xBlock;
                    xBlock += base;
                    xBlock <<= 0xb;
                    xBlock += rowBase;
                    register u32 xInBlock asm("r1") = x;
                    xInBlock &= mask;
                    xInBlock <<= 1;
                    register u8 * address asm("r0") = reinterpret_cast<u8 *>(xBlock + xInBlock);
                    *reinterpret_cast<u16 *>(address) = source[0];
                    source += 1;
                    x += 1;
                } while (x < xEnd);
            }
            asm volatile("mov %0, %1" : "=r"(y) : "r"(nextYKeep));
        } while (y < yLimit);
    }
}

asm(".section .text.f3_0806EC28\n\t.short 0");

EC SECTION(".text.f3_080700B8") void func_080700B8(void * unused, u32 tilemap, u32 xStart, u32 yStart, u32 width, u32 height, u32 palette)
{
    register u32 x0 asm("sl");
    register u32 xEnd asm("r6");
    register u32 yLimit asm("sb");
    register u32 widthValue asm("r0");
    register u32 heightValue asm("r1");
    volatile u32 tilemapStorage;
    asm volatile("str r1, [sp]\n\tmov sl, r2\n\tldr %2, [sp, #0x24]\n\tldr %3, [sp, #0x28]\n\tadd %1, r2, %2\n\tadd %3, %3, r3\n\tmov %0, %3"
        : "=r"(yLimit), "=r"(xEnd), "=r"(widthValue), "=r"(heightValue), "=r"(x0)
        :
        : "memory");
    register u32 y asm("r3") = yStart;
    if (y < yLimit)
    {
        register u32 paletteBits asm("r5");
        asm volatile("ldr r0, [sp, #0x2c]\n\tlsl r5, r0, #0xc\n\tmov r1, #0xf0\n\tlsl r1, r1, #0x8\n\tadd r0, r1, #0\n\tand r5, r5, r0"
            : "=r"(paletteBits)
            :);
        do
        {
            register u32 x asm("r2") = x0;
            register u32 nextY asm("r7") = y + 1;
            register u32 nextYKeep asm("ip") = nextY;
            if (x < xEnd)
            {
                register u32 yBlock2 asm("r4");
                register u32 rowBase asm("r3");
                asm volatile("lsr r0, r3, #0x5\n\tlsl r4, r0, #0x1\n\tmov r0, #0x1f\n\tand r3, r3, r0\n\tlsl r0, r3, #0x6\n\tmov r1, #0xc0\n\tlsl r1, r1, #0x13\n\tadd r3, r0, r1"
                    : "=r"(rowBase), "=r"(yBlock2)
                    :
                    : "r0", "r1");
                register u32 mask asm("r8");
                asm volatile("ldr r7, =0x00000FFF\n\tmov r8, r7" : "=r"(mask) : : "r7");
                do
                {
                    register u32 xBlock asm("r0") = x >> 5;
                    xBlock = yBlock2 + xBlock;
                    xBlock = tilemapStorage + xBlock;
                    xBlock <<= 0xb;
                    xBlock += rowBase;
                    register u32 xInBlock asm("r1") = x;
                    register u32 lowMask = 0x1f;
                    asm volatile("" : "+r"(lowMask));
                    xInBlock &= lowMask;
                    xInBlock <<= 1;
                    register u8 * address asm("r0") = reinterpret_cast<u8 *>(xBlock + xInBlock);
                    asm volatile("ldrh r1, [r0]\n\tmov r7, r8\n\tand r1, r1, r7\n\torr r1, r1, r5\n\tstrh r1, [r0]"
                        :
                        : "r"(address), "r"(mask), "r"(paletteBits)
                        : "r1", "r7", "memory");
                    x += 1;
                } while (x < xEnd);
            }
            y = nextYKeep;
        } while (y < yLimit);
    }
}

extern const u32 vtable_unk_080E7CE8[];

EC SECTION(".text.f3_080821D0") void * func_080821D0(void * self, void * arg1, u32 type, void * arg3, void * arg4, u32 arg5, void * arg6)
{
    register u8 * object asm("r4") = static_cast<u8 *>(self);
    register void * third = arg3;
    register u32 mode asm("r5") = arg5;
    register u32 typeByte asm("r6") = static_cast<u8>(type);
    func_080C7F58(self, arg1);
    *reinterpret_cast<const u32 **>(object + 4) = vtable_unk_080E7CE8;
    register u32 * modeSlot asm("r1") = reinterpret_cast<u32 *>(object + 0x6a4);
    if (mode != 0)
        modeSlot[0] = 9;
    else
        modeSlot[0] = mode;
    register u32 enabled asm("r1") = 1;
    if (typeByte == 0)
    {
        register u32 negated asm("r0") = -mode;
        negated |= mode;
        enabled = negated >> 0x1f;
    }
    object[0x6a8] = enabled;
    register u32 delay asm("r0") = 10;
    register i32 end asm("r1") = -1;
    do
    {
        delay -= 1;
    } while (delay != end);
    *reinterpret_cast<void **>(object + 0x48d8) = third;
    *reinterpret_cast<void **>(object + 0x48dc) = arg4;
    *reinterpret_cast<u32 *>(object + 0x48e0) = mode;
    *reinterpret_cast<void **>(object + 0x48e4) = arg6;
    return object;
}

extern const u32 vtable_unk_080E7D04[];

EC SECTION(".text.f3_08083A7C") void * func_08083A7C(void * self, void * source, void * gameState, u32 type, void * arg4, void * arg5, void * arg6, void * arg7)
{
    register u8 * object = static_cast<u8 *>(self);
    register void * sourceObject = source;
    register void * state = gameState;
    register u32 typeByte = static_cast<u8>(type);
    register void * fourth = arg4;
    register void * fifth = arg5;
    *reinterpret_cast<const u32 **>(object) = vtable_unk_080E7D04;
    register void * nested = __builtin_new(0x48e8);
    nested = func_080821D0(nested, state, typeByte, fourth, arg5, reinterpret_cast<u32>(arg6), arg7);
    *reinterpret_cast<void **>(object + 4) = nested;
    register void ** sourceMemory = static_cast<void **>(sourceObject);
    register void * owned = sourceMemory[0];
    register u32 zero = 0;
    register void ** sourceWrite = static_cast<void **>(sourceObject);
    sourceWrite[0] = reinterpret_cast<void *>(zero);
    *reinterpret_cast<void **>(object + 8) = owned;
    *reinterpret_cast<void **>(object + 0xc) = fourth;
    *reinterpret_cast<void **>(object + 0x10) = fifth;
    *reinterpret_cast<void **>(object + 0x14) = arg6;
    *reinterpret_cast<void **>(object + 0x18) = arg7;
    *reinterpret_cast<void **>(object + 0x1c) = state;
    return object;
}

#include <string.h>

EC void func_080C7F58(void *, void *);
extern const u32 vtable_unk_080E7D30[];
extern const char gUnk_080FFC6C[];

EC SECTION(".text.f3_08085584") void * func_08085584(void * self, void * gameState, u32 mode)
{
    register u8 * object asm("r5") = static_cast<u8 *>(self);
    register u32 modeValue asm("r4") = mode;
    func_080C7F58(self, gameState);
    *reinterpret_cast<const u32 **>(object + 4) = vtable_unk_080E7D30;
    register u32 * modeSlot = reinterpret_cast<u32 *>(object + 0x6a4);
    if (modeValue != 0)
    {
        if (modeValue != 1)
        {
            modeSlot[0] = 6;
            goto modeDone;
        }
        modeSlot[0] = 5;
        goto modeDone;
    }
    modeSlot[0] = modeValue;
modeDone:
    register u32 flagOffset asm("r1") = 0xd5;
    flagOffset <<= 3;
    register u8 * flagAddress asm("r0") = object + flagOffset;
    register u32 zero asm("r1") = 0;
    flagAddress[0] = zero;
    register u32 storageOffset asm("r2") = 0x72c;
    asm volatile("" : "+r"(storageOffset));
    register u8 * storageAddress asm("r0") = object + storageOffset;
    *reinterpret_cast<u32 *>(storageAddress) = zero;
    register u32 delay asm("r0") = 0x10;
    register const char * initialText = gUnk_080FFC6C;
    asm volatile("" : "+r"(initialText));
    zero -= 1;
    register i32 delayEnd = zero;
    do
    {
        delay -= 1;
    } while (delay != delayEnd);
    register u8 * text = object + 0x3ab4;
    register u32 length = strlen(initialText);
    if (length > 0x7f)
        length = 0x7f;
    memcpy(text, initialText, length);
    register u8 * terminator asm("r1") = text + length;
    register u32 zeroOut asm("r0") = 0;
    terminator[0] = zeroOut;
    register u32 extraOffset asm("r2") = 0x3b34;
    asm volatile("" : "+r"(extraOffset));
    register u8 * extraByte asm("r1") = object + extraOffset;
    asm volatile("mov r0, #0");
    extraByte[0] = zeroOut;
    register u8 * entries = object + 0x3b98;
    register i32 count asm("r1") = 0xf;
    register u32 loopZero asm("r3") = 0;
    register i32 end asm("r2") = -1;
    do
    {
        entries[4] = loopZero;
        entries += 0x84;
        count -= 1;
    } while (count != end);
    return object;
}

EC void * GetFoodStackAt__6FridgeUi(void *, u32);
EC bool IsEmpty__C9FoodStack(void *);
EC void GetFood__C9FoodStack(void *, void *);
EC u32 GetIconId__C4Food(void *);
EC u32 GetAmount__C9FoodStack(void *);
EC void InventoryMenu_SetAnimatedResourceSlotEntry(void *, u32, void *, u32, u32);
EC void ClearRightInventorySlotCount(void *, u32);
EC u8 gUnk_086678A0[];

EC SECTION(".text.f3_080884F4") void func_080884F4(void * self, u32 foodType)
{
    u32 amountStorage;
    u32 stackStorage;
    u32 foodStorage;
    register u8 * object = static_cast<u8 *>(self);
    register u32 type = foodType;
    register u32 index = 0;
    do
    {
        register u32 fridgeOffset asm("r1");
        asm volatile("mov %0, #0x82" : "=r"(fridgeOffset));
        fridgeOffset <<= 1;
        register u8 ** fridgeSlot asm("r0") = reinterpret_cast<u8 **>(object + fridgeOffset);
        register void * fridge asm("r0") = *fridgeSlot;
        register u32 stackIndex = type;
        stackIndex <<= 3;
        stackIndex += index;
        register void * stack = GetFoodStackAt__6FridgeUi(fridge, stackIndex);
        stackStorage = *reinterpret_cast<u32 *>(stack);
        if (IsEmpty__C9FoodStack(&stackStorage) == 0)
        {
            GetFood__C9FoodStack(&foodStorage, &stackStorage);
            register u16 icon = GetIconId__C4Food(&foodStorage);
            register u32 amount = GetAmount__C9FoodStack(&stackStorage);
            register void * menu = *reinterpret_cast<void **>(object + 0x7c);
            amountStorage = amount;
            InventoryMenu_SetAnimatedResourceSlotEntry(menu, index, gUnk_086678A0, icon, amount);
        }
        else
        {
            register void * menu = *reinterpret_cast<void **>(object + 0x7c);
            ClearRightInventorySlotCount(menu, index);
        }
        index += 1;
    } while (index <= 7);
}

asm(".section .text.f3_080884F4\n\t.short 0");

EC bool func_0800F190(void *);
EC u32 InventoryMenu_GetHeldItemDescription(void *, void *, void *);
EC int GetInventoryGridCellIndex(void *, int, int);
EC void * GetItemAt__8RucksackUi(void *, u32);
EC bool IsEmpty__C12RucksackItem(void *);
EC u32 InventoryMenu_GetRucksackItemDescription(void *, void *, u32);
EC void * GetFoodStackAt__6FridgeUi(void *, u32);
EC bool IsEmpty__C9FoodStack(void *);
EC void GetFood__C9FoodStack(void *, void *);
EC u32 GetDesc__C4Food(void *);
EC void SetMessageWindowTextOptions(void *, u32, u32, u32);
EC u32 gUnk_08100030[];

EC SECTION(".text.f3_080885AC") void func_080885AC(void * self, int index)
{
    u32 storage[2];
    register u8 * object = static_cast<u8 *>(self);
    register u32 description = 0;
    register u8 * descriptionStorage = object + 0x98;
    descriptionStorage[0] = description;
    if (index == 0)
    {
        register u8 * heldSlot = object + 0xfc;
        if (!func_0800F190(*reinterpret_cast<void **>(heldSlot)))
            description = InventoryMenu_GetHeldItemDescription(object, descriptionStorage, *reinterpret_cast<void **>(heldSlot));
    }
    else if (index <= 8)
    {
        register u32 rucksackOffset = 0x80;
        rucksackOffset <<= 1;
        register void * rucksack = *reinterpret_cast<void **>(object + rucksackOffset);
        register int cell = GetInventoryGridCellIndex(object, index, 0);
        register void * item = GetItemAt__8RucksackUi(rucksack, cell);
        storage[0] = *reinterpret_cast<u32 *>(item);
        if (!IsEmpty__C12RucksackItem(storage))
        {
            storage[1] = storage[0];
            description = InventoryMenu_GetRucksackItemDescription(object, descriptionStorage, storage[1]);
        }
    }
    else
    {
        register u8 * typeLink = object + 0x94;
        typeLink = *reinterpret_cast<u8 **>(typeLink);
        typeLink += 0xbc;
        register u32 type = *reinterpret_cast<u32 *>(typeLink);
        register int cell = GetInventoryGridCellIndex(object, index, 0);
        type <<= 3;
        register u32 foodIndex = type + cell;
        register u32 fridgeOffset = 0x82;
        fridgeOffset <<= 1;
        register u8 ** fridgeSlot = reinterpret_cast<u8 **>(object + fridgeOffset);
        if (!IsEmpty__C9FoodStack(GetFoodStackAt__6FridgeUi(*fridgeSlot, foodIndex)))
        {
            register void * foodStack = GetFoodStackAt__6FridgeUi(*fridgeSlot, foodIndex);
            GetFood__C9FoodStack(storage, foodStack);
            description = GetDesc__C4Food(storage);
        }
    }
    if (description != 0)
        SetMessageWindowTextOptions(object + 0x80, description, 0, 0);
    else
        SetMessageWindowTextOptions(object + 0x80, reinterpret_cast<u32>(gUnk_08100030), 0, 0);
}


EC u32 func_0800F204(void *);
EC u32 func_0800F258(void *);
EC u32 GetId__C7Article(void *);
EC void func_0800ED2C(void *);
EC void func_0800F390(void *);
EC void InventoryMenu_ClearRightSpecialSlotCount(void *);
EC int GetInventoryGridCellIndex(void *, int, int);
EC void ExtractItemAt__8RucksackUi(void *, void *, u32);
EC u32 GetKind__C12RucksackItem(void *);
EC u32 GetArticle__C12RucksackItem(void *);
EC void ClearRightInventorySlotCount(void *, u32);

EC SECTION(".text.f3_0808BC14") void func_0808BC14(void * self, u32 index)
{
    u32 storage[2];
    register u8 * object = static_cast<u8 *>(self);
    register u32 slot = index;
    if (slot == 9)
    {
        register u32 rucksackOffset asm("r0") = 0x80;
        rucksackOffset <<= 1;
        register u8 ** rucksackSlot asm("r4") = reinterpret_cast<u8 **>(object + rucksackOffset);
        if (func_0800F204(*rucksackSlot) == 1)
        {
            register u32 article = func_0800F258(*rucksackSlot);
            register void * articleObject;
            asm volatile("add r1, r0, #0\n\tadd r0, sp, #4\n\tstrb r1, [r0]"
                : "=r"(articleObject)
                : "0"(article)
                : "r1", "memory");
            if (GetId__C7Article(articleObject) == 0x35)
                func_0800ED2C(*reinterpret_cast<u8 **>(object + 8) + 0x1bd8);
        }
        register u32 clearOffset asm("r1") = 0x80;
        clearOffset <<= 1;
        func_0800F390(*reinterpret_cast<void **>(object + clearOffset));
        InventoryMenu_ClearRightSpecialSlotCount(*reinterpret_cast<void **>(object + 0x7c));
    }
    else
    {
        register u32 shelfOffset asm("r1") = 0x82;
        shelfOffset <<= 1;
        register void * rucksack asm("r4") = *reinterpret_cast<void **>(object + shelfOffset);
        register u32 cell = GetInventoryGridCellIndex(object, slot, 0);
        ExtractItemAt__8RucksackUi(storage, rucksack, cell);
        if (GetKind__C12RucksackItem(storage) == 1)
        {
            register u32 article = GetArticle__C12RucksackItem(storage);
            register void * articleObject;
            asm volatile("add r1, r0, #0\n\tmov r0, sp\n\tadd r0, #5\n\tstrb r1, [r0]"
                : "=r"(articleObject)
                : "0"(article)
                : "r1", "memory");
            if (GetId__C7Article(articleObject) == 0x35)
                func_0800ED2C(*reinterpret_cast<u8 **>(object + 8) + 0x1bd8);
        }
        register void * menu asm("r4") = *reinterpret_cast<void **>(object + 0x7c);
        ClearRightInventorySlotCount(menu, GetInventoryGridCellIndex(object, slot, 0));
    }
}

EC void * GetArticleStackAt__5ShelfUi(void *, u32);
EC bool IsEmpty__C12ArticleStack(void *);
EC u32 GetArticle__C12ArticleStack(void *);
EC u32 GetIconId__C7Article(void *);
EC u32 GetAmount__C12ArticleStack(void *);
EC void InventoryMenu_SetAnimatedResourceSlotEntry(void *, u32, void *, u32, u32);
EC void ClearRightInventorySlotCount(void *, u32);
EC u8 gUnk_086678A0[];

EC SECTION(".text.f3_0808C840") void func_0808C840(void * self, u32 articleType)
{
    u32 amountStorage;
    u16 stackStorage;
    u32 articleStorage;
    register u8 * object = static_cast<u8 *>(self);
    register u32 type = articleType;
    register u32 index = 0;
    do
    {
        register u32 shelfOffset asm("r1");
        asm volatile("mov %0, #0x82" : "=r"(shelfOffset));
        shelfOffset <<= 1;
        register u8 ** shelfSlot asm("r0") = reinterpret_cast<u8 **>(object + shelfOffset);
        register void * shelf asm("r0") = *shelfSlot;
        register u32 stackIndex = type;
        stackIndex <<= 3;
        stackIndex += index;
        register void * stack = GetArticleStackAt__5ShelfUi(shelf, stackIndex);
        memcpy(&stackStorage, stack, 2);
        if (!IsEmpty__C12ArticleStack(&stackStorage))
        {
            register u32 article = GetArticle__C12ArticleStack(&stackStorage);
            register u8 * articleAddress;
            asm volatile("add r1, r0, #0\n\tadd r0, sp, #8\n\tstrb r1, [r0]"
                : "=r"(articleAddress)
                : "0"(article)
                : "r1", "memory");
            asm volatile("" : "+m"(articleStorage));
            register u16 icon = GetIconId__C7Article(articleAddress);
            register u32 amount = GetAmount__C12ArticleStack(&stackStorage);
            register void * menu = *reinterpret_cast<void **>(object + 0x7c);
            amountStorage = amount;
            InventoryMenu_SetAnimatedResourceSlotEntry(menu, index, gUnk_086678A0, icon, amount);
        }
        else
        {
            register void * menu = *reinterpret_cast<void **>(object + 0x7c);
            ClearRightInventorySlotCount(menu, index);
        }
        index += 1;
    } while (index <= 7);
}

asm(".section .text.f3_0808C840\n\t.short 0");


EC bool func_0800F190(void *);
EC u32 InventoryMenu_GetHeldItemDescription(void *, void *, void *);
EC int GetInventoryGridCellIndex(void *, int, int);
EC void * GetItemAt__8RucksackUi(void *, u32);
EC bool IsEmpty__C12RucksackItem(void *);
EC u32 InventoryMenu_GetRucksackItemDescription(void *, void *, u32);
EC void * GetArticleStackAt__5ShelfUi(void *, u32);
EC bool IsEmpty__C12ArticleStack(void *);
EC u32 GetArticle__C12ArticleStack(void *);
EC u32 GetDesc__C7Article(void *);
EC void SetMessageWindowTextOptions(void *, u32, u32, u32);
EC u8 gUnk_081000D0[];

EC SECTION(".text.f3_0808C8F4") void func_0808C8F4(void * self, int index)
{
    u32 storage[2];
    u32 articleStorage;
    register u8 * object = static_cast<u8 *>(self);
    register u32 description = 0;
    register u8 * descriptionStorage = object + 0x98;
    descriptionStorage[0] = description;
    if (index == 0)
    {
        register u8 * heldSlot = object + 0xfc;
        if (!func_0800F190(*reinterpret_cast<void **>(heldSlot)))
            description = InventoryMenu_GetHeldItemDescription(object, descriptionStorage, *reinterpret_cast<void **>(heldSlot));
    }
    else if (index <= 8)
    {
        register u32 rucksackOffset = 0x80;
        rucksackOffset <<= 1;
        register void * rucksack = *reinterpret_cast<void **>(object + rucksackOffset);
        register int cell = GetInventoryGridCellIndex(object, index, 0);
        register void * item = GetItemAt__8RucksackUi(rucksack, cell);
        storage[0] = *reinterpret_cast<u32 *>(item);
        if (!IsEmpty__C12RucksackItem(storage))
        {
            storage[1] = storage[0];
            description = InventoryMenu_GetRucksackItemDescription(object, descriptionStorage, storage[1]);
        }
    }
    else
    {
        register u8 * typeLink = object + 0x94;
        typeLink = *reinterpret_cast<u8 **>(typeLink);
        typeLink += 0xbc;
        register u32 type = *reinterpret_cast<u32 *>(typeLink);
        register int cell = GetInventoryGridCellIndex(object, index, 0);
        type <<= 3;
        register u32 articleIndex = type + cell;
        register u32 shelfOffset = 0x82;
        shelfOffset <<= 1;
        register u8 ** shelfSlot = reinterpret_cast<u8 **>(object + shelfOffset);
        if (!IsEmpty__C12ArticleStack(GetArticleStackAt__5ShelfUi(*shelfSlot, articleIndex)))
        {
            register u32 article = GetArticle__C12ArticleStack(GetArticleStackAt__5ShelfUi(*shelfSlot, articleIndex));
            register void * articleObject;
            asm volatile("add r1, r0, #0\n\tadd r0, sp, #8\n\tstrb r1, [r0]"
                : "=r"(articleObject)
                : "0"(article)
                : "r1", "memory");
            asm volatile("" : "+m"(articleStorage));
            description = GetDesc__C7Article(articleObject);
        }
    }
    if (description != 0)
        SetMessageWindowTextOptions(object + 0x80, description, 0, 0);
    else
        SetMessageWindowTextOptions(object + 0x80, reinterpret_cast<u32>(gUnk_081000D0), 0, 0);
}

EC void * GetToolAt__8RucksackUi(void *, u32);
EC bool IsEmptyToolStackBool(void *) asm("IsEmpty__C9ToolStack");
EC u32 GetTool__C9ToolStack(void *);
EC u32 func_0800E550(void *, u32);
EC u32 GetIconId__C4Tool(void *);
EC u32 GetAmount__C9ToolStack(void *);
EC void InventoryMenu_SetAnimatedSlotEntry(void *, u32, void *, u32, u32);
EC void InventoryMenu_SetAnimatedSpecialSlotEntry(void *, void *, u32, u32);
EC u8 gUnk_086678A0[];

EC SECTION(".text.f3_0808EDCC") void func_0808EDCC(void * self, u32 count)
{
    u32 amountStorage;
    u16 stackStorage;
    u32 toolStorage;
    register u8 * object asm("r5") = static_cast<u8 *>(self);
    register u32 toolCount asm("r8") = count;
    register u32 index = 0;
    if (toolCount != 0)
    {
        do
        {
            register u32 rucksackOffset asm("r1");
            asm volatile("mov %0, #0x80" : "=r"(rucksackOffset));
            rucksackOffset <<= 1;
            register u8 ** rucksackSlot asm("r0") = reinterpret_cast<u8 **>(object + rucksackOffset);
            register void * rucksack asm("r0") = *rucksackSlot;
            register void * stack = GetToolAt__8RucksackUi(rucksack, index);
            memcpy(&stackStorage, stack, 2);
            if (!IsEmptyToolStackBool(&stackStorage))
            {
                register u32 tool = GetTool__C9ToolStack(&stackStorage);
                register u8 * gameData = *reinterpret_cast<u8 **>(object + 8);
                register u32 mappedTool = func_0800E550(gameData + 0x1bd8, tool);
                register void * toolObject;
                asm volatile("add r1, r0, #0\n\tadd r0, sp, #8\n\tstrb r1, [r0]"
                    : "=r"(toolObject)
                    : "0"(mappedTool)
                    : "r1", "memory");
                asm volatile("" : "+m"(toolStorage));
                register u32 rawIcon asm("r0") = GetIconId__C4Tool(toolObject);
                register u32 icon asm("r6");
                asm volatile("lsl r0, r0, #0x10\n\tlsr %0, r0, #0x10"
                    : "=r"(icon)
                    : "r"(rawIcon)
                    : "r0");
                register void * menu asm("r4") = *reinterpret_cast<void **>(object + 0x78);
                register u32 amount = GetAmount__C9ToolStack(&stackStorage);
                amountStorage = amount;
                InventoryMenu_SetAnimatedSlotEntry(menu, index, gUnk_086678A0, icon, amount);
            }
            index += 1;
        } while (index < toolCount);
    }
    register u8 ** heldSlot asm("r7") = reinterpret_cast<u8 **>(object + 0xfc);
    if (!IsEmptyToolStackBool(*heldSlot))
    {
        register u32 tool = GetTool__C9ToolStack(*heldSlot);
        register u8 * gameData = *reinterpret_cast<u8 **>(object + 8);
        register u32 mappedTool = func_0800E550(gameData + 0x1bd8, tool);
        register void * toolObject;
        asm volatile("add r1, r0, #0\n\tmov r0, sp\n\tadd r0, #9\n\tstrb r1, [r0]"
            : "=r"(toolObject)
            : "0"(mappedTool)
            : "r1", "memory");
        register u32 rawIcon asm("r0") = GetIconId__C4Tool(toolObject);
        register u32 icon asm("r6");
        asm volatile("lsl r0, r0, #0x10\n\tlsr %0, r0, #0x10"
            : "=r"(icon)
            : "r"(rawIcon)
            : "r0");
        register void * menu asm("r4") = *reinterpret_cast<void **>(object + 0x78);
        register void * resource asm("r5") = gUnk_086678A0;
        register u32 amount = GetAmount__C9ToolStack(*heldSlot);
        InventoryMenu_SetAnimatedSpecialSlotEntry(menu, resource, icon, amount);
    }
}

EC void * GetToolStackAt__9ToolChestUi(void *, u32);
EC bool IsEmptyToolStackBool(void *) asm("IsEmpty__C9ToolStack");
EC u32 GetTool__C9ToolStack(void *);
EC u32 func_0800E550(void *, u32);
EC u32 GetIconId__C4Tool(void *);
EC u32 GetAmount__C9ToolStack(void *);
EC void InventoryMenu_SetAnimatedResourceSlotEntry(void *, u32, void *, u32, u32);
EC void ClearRightInventorySlotCount(void *, u32);
EC u8 gUnk_086678A0[];

EC SECTION(".text.f3_0808EE9C") void func_0808EE9C(void * self, u32 toolType)
{
    u32 amountStorage;
    u16 stackStorage;
    u32 toolStorage;
    register u8 * object asm("r6") = static_cast<u8 *>(self);
    register u32 type asm("r8") = toolType;
    register u32 index = 0;
    do
    {
        register u32 chestOffset asm("r1");
        asm volatile("mov %0, #0x82" : "=r"(chestOffset));
        chestOffset <<= 1;
        register u8 ** chestSlot asm("r0") = reinterpret_cast<u8 **>(object + chestOffset);
        register void * chest asm("r0") = *chestSlot;
        register u32 stackIndex = type;
        stackIndex <<= 3;
        stackIndex += index;
        register void * stack = GetToolStackAt__9ToolChestUi(chest, stackIndex);
        memcpy(&stackStorage, stack, 2);
        if (!IsEmptyToolStackBool(&stackStorage))
        {
            register u32 tool = GetTool__C9ToolStack(&stackStorage);
            register u8 * gameData = *reinterpret_cast<u8 **>(object + 8);
            register u32 mappedTool = func_0800E550(gameData + 0x1bd8, tool);
            register void * toolObject;
            asm volatile("add r1, r0, #0\n\tadd r0, sp, #8\n\tstrb r1, [r0]"
                : "=r"(toolObject)
                : "0"(mappedTool)
                : "r1", "memory");
            asm volatile("" : "+m"(toolStorage));
            register u16 icon = GetIconId__C4Tool(toolObject);
            register void * menu asm("r5") = *reinterpret_cast<void **>(object + 0x7c);
            register u32 amount = GetAmount__C9ToolStack(&stackStorage);
            amountStorage = amount;
            InventoryMenu_SetAnimatedResourceSlotEntry(menu, index, gUnk_086678A0, icon, amount);
        }
        else
        {
            register void * menu = *reinterpret_cast<void **>(object + 0x7c);
            ClearRightInventorySlotCount(menu, index);
        }
        index += 1;
    } while (index <= 7);
}

asm(".section .text.f3_0808EE9C\n\t.short 0");


EC char const * InventoryMenu_GetToolDescription(void *, void *, void *, u32);
EC char const gUnk_08100144[];

EC SECTION(".text.f3_0808EF68") void func_0808EF68(void * selfArg, int indexArg)
{
    u8 toolBytes[4];
    register u8 * object asm("r6") = static_cast<u8 *>(selfArg);
    int index = indexArg;
    register char const * description asm("sb") = 0;
    if (index == 0)
    {
        u8 ** heldSlot = reinterpret_cast<u8 **>(object + 0xfc);
        if ((IsEmpty__C9ToolStack(*heldSlot) << 24) == 0)
        {
            void * storage = object + 0x98;
            toolBytes[0] = GetTool__C9ToolStack(*heldSlot);
            description = InventoryMenu_GetToolDescription(object, storage, toolBytes, 1);
        }
    }
    else if (index != 9)
    {
        if (index <= 8)
        {
            register u32 rucksackSlotOffset asm("r1") = 0x80;
            rucksackSlotOffset <<= 1;
            asm volatile("" : "+r"(rucksackSlotOffset));
            rucksackSlotOffset += reinterpret_cast<u32>(object);
            asm volatile("" : "+r"(rucksackSlotOffset));
            register u8 ** initialRucksackSlot asm("r1") = reinterpret_cast<u8 **>(rucksackSlotOffset);
            register u8 ** rucksackSlot asm("r8") = initialRucksackSlot;
            void * rucksack = *initialRucksackSlot;
            int cell = GetInventoryGridCellIndex(object, index, 0);
            void * stack = GetToolAt__8RucksackUi(rucksack, cell);
            if ((IsEmpty__C9ToolStack(stack) << 24) == 0)
            {
                void * storage = object + 0x98;
                void * rucksack2 = *rucksackSlot;
                int cell2 = GetInventoryGridCellIndex(object, index, 0);
                void * stack2 = GetToolAt__8RucksackUi(rucksack2, cell2);
                register u32 rucksackTool asm("r0") = GetTool__C9ToolStack(stack2);
                register u8 * rucksackToolByte asm("r2");
                asm volatile("mov %0, sp\n\tadd %0, %0, #1" : "=r"(rucksackToolByte));
                *rucksackToolByte = rucksackTool;
                description = InventoryMenu_GetToolDescription(object, storage, rucksackToolByte, 0);
            }
        }
        else
        {
            register u32 chestSlotOffset asm("r1") = 0x82;
            chestSlotOffset <<= 1;
            asm volatile("" : "+r"(chestSlotOffset));
            register u32 chestSlotAddress asm("r0") = reinterpret_cast<u32>(object) + chestSlotOffset;
            register void * chestOwner asm("r4") = *reinterpret_cast<void **>(chestSlotAddress);
            u8 * typeLink = *reinterpret_cast<u8 **>(object + 0x94);
            int row = *reinterpret_cast<u32 *>(typeLink + 0xbc);
            int cell = GetInventoryGridCellIndex(object, index, row);
            void * stack = GetToolStackAt__9ToolChestUi(chestOwner, cell);
            if ((IsEmpty__C9ToolStack(stack) << 24) == 0)
            {
                void * storage = object + 0x98;
                register u32 chestTool asm("r0") = GetTool__C9ToolStack(stack);
                register u8 * chestToolByte asm("r2");
                asm volatile("mov %0, sp\n\tadd %0, %0, #2" : "=r"(chestToolByte));
                *chestToolByte = chestTool;
                description = InventoryMenu_GetToolDescription(object, storage, chestToolByte, 0);
            }
        }
    }
    asm volatile("" : "+r"(index));
    if (description != 0)
        SetMessageWindowTextOptions(object + 0x80, reinterpret_cast<u32>(description), 0, 0);
    else
        SetMessageWindowTextOptions(object + 0x80, reinterpret_cast<u32>(gUnk_08100144), 0, 0);
}


EC void InitializeUiEntry(void *);
EC int GetInventoryGridCellIndex(void *, int, int);
EC void * GetLeftInventorySpecialUiEntry(void *);
EC void * GetLeftInventoryUiEntry(void *, u32);
EC void * GetRightInventoryUiEntry(void *, u32);
EC void SetMessageWindowTextOptions(void *, u32, u32, u32);
EC void AudioPlayer_StartSong(void *, u32);
EC u32 gUnk_08117ADC[];

struct UiEntry908 { u32 first; u32 second; u32 third; };

EC SECTION(".text.f3_080908CC") void func_080908CC(void * self, int index)
{
    u32 storage[3];
    register u8 * object asm("r6") = static_cast<u8 *>(self);
    register int slot asm("r5") = index;
    InitializeUiEntry(storage);
    register void * entry;
    if (slot == 0)
        entry = GetLeftInventorySpecialUiEntry(*reinterpret_cast<void **>(object + 0x78));
    else if (slot <= 8)
        entry = GetLeftInventoryUiEntry(*reinterpret_cast<void **>(object + 0x78), GetInventoryGridCellIndex(object, slot, 0));
    else
        entry = GetRightInventoryUiEntry(*reinterpret_cast<void **>(object + 0x7c), GetInventoryGridCellIndex(object, slot, 0));
    register void * entryCopy asm("r0") = entry;
    asm volatile("mov r1, sp\n\tldm r0!, {r2, r3, r4}\n\tstm r1!, {r2, r3, r4}"
        :
        : "r"(entryCopy)
        : "r0", "r1", "r2", "r3", "r4", "memory");
    register u32 invalid = 0;
    if (storage[1] == 0 || storage[2] == 0)
        invalid = 1;
    if (invalid == 0)
    {
        SetMessageWindowTextOptions(object + 0x80, gUnk_08117ADC[0], 0, 0);
        register u32 flagOffset = 0x84;
        flagOffset <<= 1;
        *reinterpret_cast<u32 *>(object + flagOffset) = 1;
        AudioPlayer_StartSong(object + 0xc, 0xc7);
    }
}

EC void * GetToolAt__8RucksackUi(void *, u32);
EC bool IsEmptyToolStackBool(void *) asm("IsEmpty__C9ToolStack");
EC u32 GetTool__C9ToolStack(void *);
EC u32 func_0800E550(void *, u32);
EC u32 GetIconId__C4Tool(void *);
EC u32 GetAmount__C9ToolStack(void *);
EC void InventoryMenu_SetAnimatedSlotEntry(void *, u32, void *, u32, u32);
EC void InventoryMenu_SetAnimatedSpecialSlotEntry(void *, void *, u32, u32);
EC u8 gUnk_086678A0[];

EC SECTION(".text.f3_08090FCC") void func_08090FCC(void * self, u32 count)
{
    u32 amountStorage;
    u16 stackStorage;
    u32 toolStorage;
    register u8 * object asm("r4") = static_cast<u8 *>(self);
    register u32 toolCount = count;
    register u32 index = 0;
    if (toolCount != 0)
    {
        do
        {
            register u32 rucksackOffset asm("r1");
            asm volatile("mov %0, #0x82" : "=r"(rucksackOffset));
            rucksackOffset <<= 1;
            register u8 ** rucksackSlot asm("r0") = reinterpret_cast<u8 **>(object + rucksackOffset);
            register void * rucksack asm("r0") = *rucksackSlot;
            register void * stack = GetToolAt__8RucksackUi(rucksack, index);
            memcpy(&stackStorage, stack, 2);
            if (!IsEmptyToolStackBool(&stackStorage))
            {
                register u32 tool = GetTool__C9ToolStack(&stackStorage);
                register u8 * gameData = *reinterpret_cast<u8 **>(object + 8);
                register u32 mappedTool = func_0800E550(gameData + 0x1bd8, tool);
                register void * toolObject;
                asm volatile("add r1, r0, #0\n\tadd r0, sp, #8\n\tstrb r1, [r0]"
                    : "=r"(toolObject)
                    : "0"(mappedTool)
                    : "r1", "memory");
                asm volatile("" : "+m"(toolStorage));
                register u32 rawIcon asm("r0") = GetIconId__C4Tool(toolObject);
                register u32 icon asm("r6");
                asm volatile("lsl r0, r0, #0x10\n\tlsr %0, r0, #0x10"
                    : "=r"(icon)
                    : "r"(rawIcon)
                    : "r0");
                register u32 amount = GetAmount__C9ToolStack(&stackStorage);
                register void * menu = *reinterpret_cast<void **>(object + 0x78);
                amountStorage = amount;
                InventoryMenu_SetAnimatedSlotEntry(menu, index, gUnk_086678A0, icon, amount);
            }
            index += 1;
        } while (index < toolCount);
    }
    register u8 ** heldSlot asm("r7") = reinterpret_cast<u8 **>(object + 0xfc);
    if (!IsEmptyToolStackBool(*heldSlot))
    {
        register u32 tool = GetTool__C9ToolStack(*heldSlot);
        register u8 * gameData = *reinterpret_cast<u8 **>(object + 8);
        register u32 mappedTool = func_0800E550(gameData + 0x1bd8, tool);
        register void * toolObject;
        asm volatile("add r1, r0, #0\n\tmov r0, sp\n\tadd r0, #9\n\tstrb r1, [r0]"
            : "=r"(toolObject)
            : "0"(mappedTool)
            : "r1", "memory");
        register u32 rawIcon asm("r0") = GetIconId__C4Tool(toolObject);
        register u32 icon asm("r6");
        asm volatile("lsl r0, r0, #0x10\n\tlsr %0, r0, #0x10"
            : "=r"(icon)
            : "r"(rawIcon)
            : "r0");
        register void * menu asm("r4") = *reinterpret_cast<void **>(object + 0x78);
        register void * resource asm("r5") = gUnk_086678A0;
        register u32 amount = GetAmount__C9ToolStack(*heldSlot);
        InventoryMenu_SetAnimatedSpecialSlotEntry(menu, resource, icon, amount);
    }
}

EC void * GetToolAt__8RucksackUi(void *, u32);
EC bool IsEmptyToolStackBool(void *) asm("IsEmpty__C9ToolStack");
EC u32 GetTool__C9ToolStack(void *);
EC u32 GetIconId__C4Tool(void *);
EC u32 GetAmount__C9ToolStack(void *);
EC void InventoryMenu_SetAnimatedSlotEntry(void *, u32, void *, u32, u32);
EC void InventoryMenu_SetAnimatedSpecialSlotEntry(void *, void *, u32, u32);
EC u8 gUnk_086678A0[];

EC SECTION(".text.f3_080926A4") void func_080926A4(void * self, u32 count)
{
    u32 amountStorage;
    u16 stackStorage;
    u32 toolStorage;
    register u8 * object asm("r6") = static_cast<u8 *>(self);
    register u32 toolCount = count;
    register u32 index = 0;
    if (index < toolCount)
    {
        do
        {
            register u32 rucksackOffset asm("r1");
            asm volatile("mov %0, #0x82" : "=r"(rucksackOffset));
            rucksackOffset <<= 1;
            register u8 ** rucksackSlot asm("r0") = reinterpret_cast<u8 **>(object + rucksackOffset);
            register void * rucksack asm("r0") = *rucksackSlot;
            register void * stack = GetToolAt__8RucksackUi(rucksack, index);
            memcpy(&stackStorage, stack, 2);
            if (!IsEmptyToolStackBool(&stackStorage))
            {
                register u32 tool = GetTool__C9ToolStack(&stackStorage);
                register void * toolObject;
                asm volatile("add r1, r0, #0\n\tadd r0, sp, #8\n\tstrb r1, [r0]"
                    : "=r"(toolObject)
                    : "0"(tool)
                    : "r1", "memory");
                asm volatile("" : "+m"(toolStorage));
                register u16 icon = GetIconId__C4Tool(toolObject);
                register u32 amount = GetAmount__C9ToolStack(&stackStorage);
                register void * menu = *reinterpret_cast<void **>(object + 0x78);
                amountStorage = amount;
                InventoryMenu_SetAnimatedSlotEntry(menu, index, gUnk_086678A0, icon, amount);
            }
            index += 1;
        } while (index < toolCount);
    }
    register u8 ** heldSlot asm("r7") = reinterpret_cast<u8 **>(object + 0xfc);
    if (!IsEmptyToolStackBool(*heldSlot))
    {
        register u32 tool = GetTool__C9ToolStack(*heldSlot);
        register void * toolObject;
        asm volatile("add r1, r0, #0\n\tmov r0, sp\n\tadd r0, #9\n\tstrb r1, [r0]"
            : "=r"(toolObject)
            : "0"(tool)
            : "r1", "memory");
        register u16 icon = GetIconId__C4Tool(toolObject);
        register void * menu asm("r5") = *reinterpret_cast<void **>(object + 0x78);
        register void * resource asm("r6") = gUnk_086678A0;
        register u32 amount = GetAmount__C9ToolStack(*heldSlot);
        InventoryMenu_SetAnimatedSpecialSlotEntry(menu, resource, icon, amount);
    }
}

EC void * HardwareContext_GetOamBuffer(void *);
EC void func_08075AE8(void *, void *, void *, int, int);

EC SECTION(".text.f3_08070140") void func_08070140(void * self)
{
    register u8 * object asm("r5") = static_cast<u8 *>(self);
    register u8 * entry = object + 0xd0;
    register u32 * current asm("r4") = *reinterpret_cast<u32 **>(entry);
    register u32 * end = reinterpret_cast<u32 **>(entry)[1];
    if (current != end)
    {
        register u8 * renderer asm("r8") = object + 0x18;
        do
        {
            register void * oam = HardwareContext_GetOamBuffer(object);
            u8 sprite[0x20];
            asm volatile("ldr r1, [r4, #0x8]\n\tldr r3, [r1]\n\tldrh r2, [r4, #0x14]\n\tlsl r2, r2, #0x2\n\tldr r0, [r4, #0xc]\n\tadd r0, r0, r2\n\tldrh r2, [r0]\n\tadd r0, sp, #4\n\tldr r3, [r3, #0x10]\n\tbl _call_via_r3"
                :
                :
                : "r0", "r2", "memory");
            register void * copyDest asm("r0");
            register void * copySource asm("r1");
            asm volatile("add r0, sp, #4\n\tadd r1, r0, #0"
                : "=r"(copyDest), "=r"(copySource));
            memcpy(copyDest, copySource, 0x20);
            register int xScroll asm("r1") = *reinterpret_cast<int *>(object + 0x14);
            if (xScroll < 0)
                xScroll += 0xff;
            xScroll >>= 8;
            register int x = reinterpret_cast<int *>(current)[0] - xScroll;
            register int yScroll = *reinterpret_cast<int *>(object + 0x10);
            if (yScroll < 0)
                yScroll += 0xff;
            yScroll >>= 8;
            register int y = reinterpret_cast<int *>(current)[1] - yScroll;
            func_08075AE8(renderer, oam, sprite, x, y);
            current += 7;
        } while (current != end);
    }
}

EC void func_08077DD8(void *);
EC void * HardwareContext_GetOamBuffer(void *);
EC void * HardwareContext_GetFrameTasks(void *);
EC void func_08075AE8_4(void *, void *, void *, int) asm("func_08075AE8");
EC void DrawClockDisplay(void *, u32, u32, void *, void *);

EC SECTION(".text.f3_080785C8") void func_080785C8(void * self)
{
    register u8 * object = static_cast<u8 *>(self);
    func_08077DD8(object);
    register u32 listOffset asm("r1");
    asm volatile("mov %0, #0xe6" : "=r"(listOffset));
    listOffset <<= 1;
    register u32 ** listSlot asm("r0") = reinterpret_cast<u32 **>(object + listOffset);
    register u32 * current asm("r5") = listSlot[0];
    register u32 * end = listSlot[1];
    if (current != end)
    {
        do
        {
            register void * oam asm("r4") = HardwareContext_GetOamBuffer(object);
            u8 sprite[0x20];
            asm volatile("ldr r1, [r5, #0x8]\n\tldr r3, [r1]\n\tldrh r2, [r5, #0x14]\n\tlsl r2, r2, #0x2\n\tldr r0, [r5, #0xc]\n\tadd r0, r0, r2\n\tldrh r2, [r0]\n\tadd r0, sp, #4\n\tldr r3, [r3, #0x10]\n\tbl _call_via_r3"
                :
                :
                : "r0", "r2", "memory");
            register void * copyDest asm("r0");
            register void * copySource asm("r1");
            asm volatile("add r0, sp, #4\n\tadd r1, r0, #0"
                : "=r"(copyDest), "=r"(copySource));
            memcpy(copyDest, copySource, 0x20);
            register int x asm("r3") = reinterpret_cast<int *>(current)[0];
            register int y asm("r0") = reinterpret_cast<int *>(current)[1];
            asm volatile("str %0, [sp]" : : "r"(y) : "memory");
            func_08075AE8_4(object + 0x20, oam, sprite, x);
            current += 7;
        } while (current != end);
    }
    register u8 * state = *reinterpret_cast<u8 **>(object + 8);
    register u32 flags = state[0x2210];
    if ((static_cast<int>(flags) << 30) < 0)
    {
        register void * oam asm("r4") = HardwareContext_GetOamBuffer(object);
        register void * frameTasks = HardwareContext_GetFrameTasks(object);
        DrawClockDisplay(object + 0x1c, 0x98, 0x50, oam, frameTasks);
    }
}

EC void KeyRepeat_InitializeWithHeldKeys(void *, u32);
EC void * HardwareContext_GetOamBuffer(void *);
EC void * HardwareContext_GetDisplayRegisters(void *);
EC void * HardwareContext_GetFrameTasks(void *);
EC void * HardwareContext_GetVBlankTasks(void *);
EC void UpdateMessageWindow(void *, void *, void *, void *, void *, void *, u32);

EC SECTION(".text.f3_08077DD8") void func_08077DD8(void * self)
{
    register u8 * object asm("r4") = static_cast<u8 *>(self);
    register u32 zero asm("sb") = 0;
    u8 keys[0x24];
    KeyRepeat_InitializeWithHeldKeys(keys, 0);
    register void * oam asm("r8") = HardwareContext_GetOamBuffer(object);
    register void * display asm("r6") = HardwareContext_GetDisplayRegisters(object);
    register void * frameTasks asm("r5") = HardwareContext_GetFrameTasks(object);
    register void * vblankTasks = HardwareContext_GetVBlankTasks(object);
    object += 0x18;
    UpdateMessageWindow(object, keys, oam, display, frameTasks, vblankTasks, zero);
}

asm(".section .text.f3_08077DD8\n\t.short 0");

EC u32 HardwareContext_GetRepeatedKeys(void *);
EC void AudioPlayer_StartSong(void *, u32);
EC int __divsi3(int, int);
EC int __modsi3(int, int);

EC SECTION(".text.f3_0806E164") u32 func_0806E164(void * self)
{
    register u8 * object asm("r4") = static_cast<u8 *>(self);
    u32 result = 0;
    register u32 pressed asm("r5") = 0;
    register u32 keyBits asm("r0") = HardwareContext_GetRepeatedKeys(object);
    keyBits &= 1;
    if (keyBits != 0)
        pressed = 1;
    else if ((keyBits = HardwareContext_GetRepeatedKeys(object), (keyBits &= 8) != 0))
        pressed = 1;
    asm volatile("" : "+r"(pressed));
    if (pressed != 0)
    {
        AudioPlayer_StartSong(object + 0x14, 0x6a);
        register u8 * selection asm("r6") = object + 0x39;
        if (*reinterpret_cast<i8 *>(selection) == 0)
        {
            register u8 * backup = object + 0x38;
            asm volatile("ldrb r0, [r5]\n\tadd r1, r4, #0\n\tadd r1, #0x3a\n\tstrb r0, [r1]" : : : "r0", "r1", "memory");
            object += 0x44a;
            selection[0] = __divsi3(*reinterpret_cast<i8 *>(object) - 1, 7) + 1;
            backup[0] = (__modsi3(*reinterpret_cast<i8 *>(object) - 1, 7) << 1) + 1;
        }
        else
            result = 1;
    }
    return result;
}

asm(".section .text.f3_0806E164\n\t.short 0");

EC void func_0809A58C(void *, void *);

EC SECTION(".text.f3_0809AB08") void * func_0809AB08(void * out, void * self, u32 index)
{
    u8 result[0x14];
    u8 tempStorage[0x14];
    register u8 * temp asm("r4");
    register u8 * output asm("r8") = static_cast<u8 *>(out);
    register u8 * object asm("r5") = static_cast<u8 *>(self);
    register int wanted asm("ip") = index;
    asm volatile("mov r0, sp\n\tmovs r1, #0\n\tstrh r1, [r0]" : : : "r0", "r1", "memory");
    register int count asm("r6") = 0;
    register int i asm("r2") = 0;
    if (i < object[0xa06])
    {
        temp = tempStorage;
        register u8 * scan asm("r3") = object;
        register u8 * entry asm("r1") = object;
        do
        {
            if (*reinterpret_cast<u16 *>(scan) <= 0xab && (scan[0x13] << 27) < 0)
            {
                if (count == wanted)
                {
                    func_0809A58C(temp, entry);
                    asm volatile("mov r1, sp\n\tadd r0, r4, #0\n\tldm r0!, {r2, r3, r4}\n\tstm r1!, {r2, r3, r4}\n\tldm r0!, {r2, r7}\n\tstm r1!, {r2, r7}"
                        :
                        :
                        : "r0", "r1", "r2", "r3", "r7", "memory");
                    break;
                }
                count += 1;
            }
            scan += 0x14;
            entry += 0x14;
            i += 1;
        } while (i < object[0xa06]);
    }
    asm volatile("mov r1, r8\n\tmov r0, sp\n\tldm r0!, {r2, r3, r4}\n\tstm r1!, {r2, r3, r4}\n\tldm r0!, {r2, r7}\n\tstm r1!, {r2, r7}"
        :
        :
        : "r0", "r1", "r2", "r3", "r4", "r7", "memory");
    return output;
}

EC SECTION(".text.f3_08075BC8") void func_08075BC8(void * selfArg, i32 startArg, i32 end)
{
    u8 * object = static_cast<u8 *>(selfArg);
    register i32 start asm("r5") = startArg;
    register u8 * transfer asm("r6") = object;
    transfer += 0x28;
    register u32 stored asm("r1") = *reinterpret_cast<u32 *>(object + 0x28);
    register u32 nonzero asm("r0") = -stored;
    nonzero |= stored;
    if (static_cast<i32>(nonzero) < 0)
        return;
    if (start == 0 && end == 0)
        return;
    i32 difference = end - start;
    if (difference > 0x20)
        start = end + 0x20;
    u32 maskConstant = 0x1f;
    register u32 maskedCopy asm("ip") = maskConstant;
    register u32 masked asm("r1") = maskedCopy & end;
    asm volatile("mov %0, %1" : "=r"(maskedCopy) : "r"(masked));
    register i32 width asm("r4") = end - start;
    if (maskedCopy < static_cast<u32>(width) && masked != 0)
    {
        register i32 overlap asm("r2") = width - masked;
        register u32 tilemap asm("r4") = *reinterpret_cast<u32 *>(object + 0x18);
        register u32 first asm("r3") = start << 6;
        first = tilemap + first;
        register u32 count asm("r1") = 0x20 - overlap;
        register u32 secondOffset asm("r0") = start + overlap;
        secondOffset <<= 6;
        tilemap += secondOffset;
        count <<= 6;
        secondOffset = *reinterpret_cast<u32 *>(object + 0x10);
        count += secondOffset;
        overlap <<= 6;
        asm volatile("mov r5, ip\n\tlsl r5, r5, #6" : "+r"(start));
        *reinterpret_cast<u32 *>(transfer + 0xc) = first;
        *reinterpret_cast<u32 *>(transfer + 0x10) = count;
        *reinterpret_cast<u32 *>(transfer + 0x14) = overlap;
        *reinterpret_cast<u32 *>(transfer + 0x18) = tilemap;
        *reinterpret_cast<u32 *>(transfer + 0x1c) = secondOffset;
        *reinterpret_cast<u32 *>(transfer + 0x20) = start;
        asm volatile("ldr r0, [r7]\n\tldr r1, [r0, #8]\n\tldr r2, [r1, #0x10]\n\tadd r1, r6, #0\n\tbl _call_via_r2" : : : "r0", "r1", "r2", "memory");
    }
    else
    {
        register u32 tilemap2 asm("r3") = *reinterpret_cast<u32 *>(object + 0x18);
        register u32 shiftedStart asm("r0") = start << 6;
        tilemap2 += shiftedStart;
        shiftedStart = 0x1f;
        shiftedStart &= start;
        register u8 * transfer2 asm("r1") = object;
        transfer2 += 0x28;
        shiftedStart <<= 6;
        register u32 zeroOrBase asm("r2") = *reinterpret_cast<u32 *>(object + 0x10);
        shiftedStart += zeroOrBase;
        width <<= 6;
        zeroOrBase = 0;
        *reinterpret_cast<u32 *>(transfer2 + 0xc) = tilemap2;
        *reinterpret_cast<u32 *>(transfer2 + 0x10) = shiftedStart;
        *reinterpret_cast<u32 *>(transfer2 + 0x14) = width;
        *reinterpret_cast<u32 *>(transfer2 + 0x18) = zeroOrBase;
        *reinterpret_cast<u32 *>(transfer2 + 0x1c) = zeroOrBase;
        *reinterpret_cast<u32 *>(transfer2 + 0x20) = zeroOrBase;
        asm volatile("ldr r0, [r7]\n\tldr r2, [r0, #8]\n\tldr r2, [r2, #0x10]\n\tbl _call_via_r2" : : : "r0", "r2", "memory");
    }
    register u32 positionOffset asm("r1") = 0xc;
    register i32 position asm("r0") = *reinterpret_cast<i16 *>(object + positionOffset);
    register i32 adjusted asm("r1") = position;
    if (position < 0)
        adjusted = position + 7;
    adjusted >>= 3;
    adjusted <<= 3;
    adjusted = position - adjusted;
    position = *reinterpret_cast<u16 *>(object + 0xc);
    position -= adjusted;
    *reinterpret_cast<u16 *>(object + 0xa) = position;
}

EC void FillMessageTilemapRect(void *, u32, u32, u32, u32, u32);
EC void DrawTallMessageNumber(u32, u16 *, u32, u32, u32);

EC SECTION(".text.f3_08075220") void func_08075220(void * self, u32 amountArg, u32 slotArg)
{
    register u32 amount asm("sb") = amountArg;
    register u32 slot asm("sl") = slotArg;
    register u32 column asm("r6") = 0x1a;
    register u8 * object asm("r8") = static_cast<u8 *>(*reinterpret_cast<void **>(static_cast<u8 *>(self) + 4));
    if (amount != 0)
    {
        u32 remainder = amount % 30;
        if (remainder != 0)
        {
            register u8 * objectCopy asm("r1") = object;
            u32 tilemap = *reinterpret_cast<u32 *>(objectCopy + 0x18);
            register u32 row asm("r5") = slot << 6;
            FillMessageTilemapRect(reinterpret_cast<u16 *>(tilemap + row + 0x34), 0x88, 2, 2, 0, 32);
            register u8 * drawObject asm("r0") = object;
            DrawTallMessageNumber(remainder, reinterpret_cast<u16 *>(*reinterpret_cast<u32 *>(drawObject + 0x18) + row + 0x32), 0x120, 0, 32);
            column = 0x16;
        }
        u32 tens = amount / 30;
        tens &= 3;
        if (tens != 0)
        {
            column -= 4;
            register u8 * objectCopy asm("r1") = object;
            u32 tilemap = *reinterpret_cast<u32 *>(objectCopy + 0x18);
            register u32 row asm("r5") = slot << 6;
            FillMessageTilemapRect(reinterpret_cast<u16 *>(tilemap + row + column * 2), 0x84, 2, 2, 0, 32);
            register u8 * drawObject asm("r0") = object;
            DrawTallMessageNumber(tens, reinterpret_cast<u16 *>(*reinterpret_cast<u32 *>(drawObject + 0x18) + row + (column - 1) * 2), 0x120, 0, 32);
            column -= 6;
        }
        u32 hundreds = amount / 120;
        if (hundreds != 0)
        {
            column -= 6;
            register u8 * objectCopy asm("r1") = object;
            u32 tilemap = *reinterpret_cast<u32 *>(objectCopy + 0x18);
            register u32 row asm("r5") = slot << 6;
            FillMessageTilemapRect(reinterpret_cast<u16 *>(tilemap + row + column * 2), 0x78, 6, 2, 0, 32);
            register u8 * drawObject asm("r0") = object;
            u32 drawTilemap = *reinterpret_cast<u32 *>(drawObject + 0x18);
            drawTilemap += row;
            register u32 drawOffset asm("r0") = (column - 1) * 2;
            DrawTallMessageNumber(tens, reinterpret_cast<u16 *>(drawTilemap + drawOffset), 0x120, 0, 32);
        }
    }
}


EC SECTION(".text.f3_08084050") u32 func_08084050(void * self, int mode)
{
    register u8 * object asm("r8") = static_cast<u8 *>(self);
    register u32 tileBase asm("ip") = 0xb;
    u32 row = 4;
    register u32 * countPtr asm("r4") = reinterpret_cast<u32 *>(object + 0x20);
    register u32 * entries asm("r6") = reinterpret_cast<u32 *>(object + 0x24);
    register u32 initialCount asm("r0");
    asm volatile("mov r2, r8\n\tldr r0, [r2, #0x20]" : "=r"(initialCount) : : "r2");
    register u32 endOffset = (initialCount << 4) + 4;
    register u8 * end asm("r0") = reinterpret_cast<u8 *>(countPtr) + endOffset;
    register u8 * endCompare asm("r3") = end;
    register u8 * scan = reinterpret_cast<u8 *>(entries);
    register u32 count asm("r5") = countPtr[0];
    while (scan != endCompare)
        scan += 0x10;
    register u32 newCount asm("r0") = count - ((end - reinterpret_cast<u8 *>(entries)) >> 4);
    countPtr[0] = newCount;
    switch (mode)
    {
    case 8:
        asm volatile("movs r0, #0xb\n\tmov ip, r0" : : : "r0");
        break;
    case 9:
        asm volatile("movs r1, #0xe\n\tmov ip, r1" : : : "r1");
        break;
    case 0xa:
        asm volatile("movs r2, #0x11\n\tmov ip, r2" : : : "r2");
        break;
    default:
        break;
    }
    register u32 tileInput asm("r1") = tileBase;
    register u32 tileCalc asm("r0") = tileInput << 3;
    tileCalc += tileBase;
    tileCalc <<= 2;
    asm volatile("" : "+r"(tileCalc));
    register u32 tile asm("r4") = tileCalc;
    tile += 0xd0;
    register int iteration asm("r5") = 2;
    do
    {
        register u8 * tilemap asm("r0");
        asm volatile("mov r2, r8\n\tldr r0, [r2, #0x1c]\n\tldr r0, [r0, #0x18]" : "=r"(tilemap) : : "r2");
        tilemap += row << 6;
        tilemap += 4;
        register u32 tileParam asm("r1");
        asm volatile("lsl %0, %1, #0x10\n\tlsr %0, %0, #0x10" : "=r"(tileParam) : "r"(tile));
        FillMessageTilemapRect(tilemap, tileParam, 0x12, 2, 0, 0x20);
        row += 2;
        tile += 0x24;
        iteration -= 1;
    } while (iteration >= 0);
    return row;
}

EC SECTION(".text.f3_0808BCD0") void func_0808BCD0(void * self, u32 count)
{
    u32 amountStorage;
    u16 stackStorage;
    u32 toolStorage;
    register u8 * object asm("r5") = static_cast<u8 *>(self);
    register u32 toolCount asm("r8") = count;
    register u32 index = 0;
    if (toolCount != 0)
    {
        do
        {
            register u32 rucksackOffset asm("r1");
            asm volatile("mov %0, #0x82" : "=r"(rucksackOffset));
            rucksackOffset <<= 1;
            register u8 ** rucksackSlot asm("r0") = reinterpret_cast<u8 **>(object + rucksackOffset);
            register void * rucksack asm("r0") = *rucksackSlot;
            register void * stack = GetToolAt__8RucksackUi(rucksack, index);
            memcpy(&stackStorage, stack, 2);
            if (!IsEmptyToolStackBool(&stackStorage))
            {
                register u32 tool = GetTool__C9ToolStack(&stackStorage);
                register u8 * gameData = *reinterpret_cast<u8 **>(object + 8);
                register u32 mappedTool = func_0800E550(gameData + 0x1bd8, tool);
                register void * toolObject;
                asm volatile("add r1, r0, #0\n\tadd r0, sp, #8\n\tstrb r1, [r0]"
                    : "=r"(toolObject)
                    : "0"(mappedTool)
                    : "r1", "memory");
                asm volatile("" : "+m"(toolStorage));
                register u32 rawIcon asm("r0") = GetIconId__C4Tool(toolObject);
                register u32 icon asm("r6");
                asm volatile("lsl r0, r0, #0x10\n\tlsr %0, r0, #0x10"
                    : "=r"(icon)
                    : "r"(rawIcon)
                    : "r0");
                register void * menu asm("r4") = *reinterpret_cast<void **>(object + 0x78);
                register u32 amount = GetAmount__C9ToolStack(&stackStorage);
                amountStorage = amount;
                InventoryMenu_SetAnimatedSlotEntry(menu, index, gUnk_086678A0, icon, amount);
            }
            index += 1;
        } while (index < toolCount);
    }
    register u8 ** heldSlot asm("r7") = reinterpret_cast<u8 **>(object + 0xfc);
    if (!IsEmptyToolStackBool(*heldSlot))
    {
        register u32 tool = GetTool__C9ToolStack(*heldSlot);
        register u8 * gameData = *reinterpret_cast<u8 **>(object + 8);
        register u32 mappedTool = func_0800E550(gameData + 0x1bd8, tool);
        register void * toolObject;
        asm volatile("add r1, r0, #0\n\tmov r0, sp\n\tadd r0, #9\n\tstrb r1, [r0]"
            : "=r"(toolObject)
            : "0"(mappedTool)
            : "r1", "memory");
        register u32 rawIcon asm("r0") = GetIconId__C4Tool(toolObject);
        register u32 icon asm("r6");
        asm volatile("lsl r0, r0, #0x10\n\tlsr %0, r0, #0x10"
            : "=r"(icon)
            : "r"(rawIcon)
            : "r0");
        register void * menu asm("r4") = *reinterpret_cast<void **>(object + 0x78);
        register void * resource asm("r5") = gUnk_086678A0;
        register u32 amount = GetAmount__C9ToolStack(*heldSlot);
        InventoryMenu_SetAnimatedSpecialSlotEntry(menu, resource, icon, amount);
    }
}

EC void * GetItemAt__8RucksackUi(void *, u32);
EC void * GetFridge__9FarmHouse(void *);
EC void * GetFoodStackAt__6FridgeUi(void *, u32);
EC bool IsEmpty__C9FoodStack(void *);
EC void GetFood__C9FoodStack(void *, void *);
EC u32 GetAmount__C9FoodStack(void *);
EC void ConstructRucksackItem(void *) asm("__12RucksackItem");
EC void ConstructRucksackItemFood(void *, u32) asm("__12RucksackItemG4Food");

EC SECTION(".text.f3_08096EE8") u32 func_08096EE8(void * self, u32 * out, u32 type, u32 slot)
{
    u32 storage[3];
    register u8 * object = static_cast<u8 *>(self);
    register u32 * output = out;
    register u32 foodType asm("r6") = type;
    register u32 index asm("r5") = slot;
    register u32 result asm("r8") = 0;
    if (foodType == 0)
    {
        if ((int)index < *(int *)(object + 0x2ba0))
        {
            register void * rucksack = *reinterpret_cast<u8 **>(object + 0x8c) + 0x1c38;
            register void * item = GetItemAt__8RucksackUi(rucksack, index);
            output[0] = *reinterpret_cast<u32 *>(item);
            result = 1;
        }
        else
        {
            ConstructRucksackItem(&storage[0]);
            output[0] = storage[0];
        }
    }
    else
    {
        register void * farmHouse = *reinterpret_cast<u8 **>(object + 0x8c) + 0x1f4;
        register void * fridge = GetFridge__9FarmHouse(farmHouse);
        register u32 stackIndex = foodType - 1;
        stackIndex <<= 3;
        stackIndex += index;
        register void * stack = GetFoodStackAt__6FridgeUi(fridge, stackIndex);
        storage[0] = *reinterpret_cast<u32 *>(stack);
        if (!IsEmpty__C9FoodStack(&storage[0]))
        {
            asm volatile("add r5, sp, #4\n\tadd r4, sp, #8\n\tadd r0, r4, #0\n\tmov r1, sp\n\tbl GetFood__C9FoodStack\n\tldrb r1, [r4]\n\tmov r0, sp\n\tadd r0, #9\n\tldrb r0, [r0]\n\tlsl r0, r0, #8\n\torr r0, r1\n\tmov r1, sp\n\tadd r1, #0xa\n\tldrb r1, [r1]\n\tlsl r1, r1, #0x10\n\torr r1, r0\n\tadd r0, r5, #0\n\tbl __12RucksackItemG4Food"
                :
                :
                : "r0", "r1", "r4", "r5", "memory");
            output[0] = storage[1];
            result = static_cast<u8>(GetAmount__C9FoodStack(&storage[0]));
        }
        else
        {
            ConstructRucksackItem(&storage[1]);
            output[0] = storage[1];
        }
    }
    return result;
}

asm(".section .text.f3_08096EE8\n\t.short 0");

EC void func_0807A554(void *);

EC SECTION(".text.f3_0807AF78") void func_0807AF78(void * self, int delta)
{
    register u8 * object asm("r3") = static_cast<u8 *>(self);
    register u32 fieldValue asm("r2");
    asm volatile("movs r2, #0x84\n\tlsl r2, r2, #4\n\tadd r0, r3, r2\n\tldrh r2, [r0]" : "=r"(fieldValue) : : "r0");
    register u32 masked asm("r0") = 0xfff0;
    masked &= fieldValue;
    *reinterpret_cast<u16 *>(object + 0x842) = masked;
    register int * valuePtr = reinterpret_cast<int *>(object + 0x844);
    register int value asm("r1") = valuePtr[0] + delta;
    valuePtr[0] = value;
    register int clamped asm("r0");
    if (value < 0)
    {
        clamped = 0;
        goto storeClamped;
    }
    clamped = *reinterpret_cast<int *>(object + 0x848);
    if (value <= clamped)
        goto clampDone;
storeClamped:
    valuePtr[0] = clamped;
clampDone:
    asm volatile("ldr r1, =0x844\n\tadd r0, r3, r1\n\tmovs r2, #2\n\tldrsh r1, [r0, r2]\n\tmovs r4, #0x84\n\tlsl r4, r4, #4\n\tadd r0, r3, r4\n\tstrh r1, [r0]\n\tldr r2, =0x842\n\tadd r0, r3, r2\n\tldr r2, =0xfff0\n\tldrh r0, [r0]\n\tand r1, r2\n\tcmp r0, r1\n\tbeq 1f\n\tadd r0, r3, #0\n\tbl func_0807A554\n1:"
        :
        : "r"(object)
        : "r0", "r1", "r2", "r4", "memory");
}

EC i32 func_08076BEC(void *);
EC void func_08076B64(void *);
EC void func_08076BE0(void *, i32);
EC void func_08069C34(void *, u32);

EC SECTION(".text.f3_08069D84") void func_08069D84(void * self, u32 direction)
{
    register u8 * object asm("r6");
    register u32 move;
    asm volatile("add %0, r0, #0\n\tadd %1, r1, #0" : "=r"(object), "=r"(move));
    register u32 baseOffset asm("r0") = 0x92;
    baseOffset <<= 1;
    register u32 * base asm("r8") = reinterpret_cast<u32 *>(object + baseOffset);
    register u32 * countPtr asm("r5");
    asm volatile("movs r1, #0xb0\n\tlsl r1, r1, #1\n\tadd %0, r6, r1" : "=r"(countPtr) : "r"(object) : "r1");
    register u32 entry asm("r4") = countPtr[0];
    entry <<= 3;
    entry += 4;
    entry += reinterpret_cast<u32>(base);
    *reinterpret_cast<i16 *>(entry + 4) = func_08076BEC(object);
    func_08076B64(object);
    switch (move)
    {
    case 0:
    {
        register u32 count asm("r0") = countPtr[0];
        count += 1;
        countPtr[0] = count;
        register u32 * baseCopy asm("r2") = base;
        register u32 maximum asm("r1") = baseCopy[0];
        if (count == maximum)
            countPtr[0] = move;
        break;
    }
    case 1:
    {
        register u32 count asm("r0") = countPtr[0];
        if (count == 0)
        {
            register u32 * baseCopy asm("r1") = base;
            count = baseCopy[0];
        }
        count -= 1;
        countPtr[0] = count;
        break;
    }
    }
selectionDone:
    asm volatile("movs r2, #0x92\n\tlsl r2, r2, #1\n\tadd r4, r6, r2\n\tmovs r0, #0xb0\n\tlsl r0, r0, #1\n\tadd r5, r6, r0\n\tldr r0, [r5]\n\tlsl r0, r0, #3\n\tadd r0, #4\n\tadd r0, r4, r0\n\tldr r1, [r0]\n\tadd r0, r6, #0"
        :
        : "r"(object)
        : "r0", "r1", "r2", "r4", "r5", "memory");
    asm volatile("bl func_08069C34" : : : "r0", "r1", "r2", "r3", "memory");
    asm volatile("ldr r0, [r5]\n\tlsl r0, r0, #3\n\tadd r0, #4\n\tadd r4, r4, r0\n\tmovs r2, #4\n\tldrsh r1, [r4, r2]\n\tadd r0, r6, #0"
        :
        : "r"(object)
        : "r0", "r1", "r2", "r4", "memory");
    asm volatile("bl func_08076BE0" : : : "r0", "r1", "r2", "r3", "memory");
}


EC void func_0807549C(void *, u32);

EC SECTION(".text.f3_0807555C") void func_0807555C(void * self, u32 direction)
{
    register u8 * object asm("r6");
    register u32 move;
    asm volatile("add %0, r0, #0\n\tadd %1, r1, #0" : "=r"(object), "=r"(move));
    register u32 baseOffset asm("r0") = 0x92;
    baseOffset <<= 1;
    register u32 * base asm("r8") = reinterpret_cast<u32 *>(object + baseOffset);
    register u32 * countPtr asm("r5");
    asm volatile("movs r1, #0xbc\n\tlsl r1, r1, #1\n\tadd %0, r6, r1" : "=r"(countPtr) : "r"(object) : "r1");
    register u32 entry asm("r4") = countPtr[0];
    entry <<= 3;
    entry += 4;
    entry += reinterpret_cast<u32>(base);
    *reinterpret_cast<i16 *>(entry + 4) = func_08076BEC(object);
    func_08076B64(object);
    switch (move)
    {
    case 0:
    {
        register u32 count asm("r0") = countPtr[0];
        count += 1;
        countPtr[0] = count;
        register u32 * baseCopy asm("r2") = base;
        register u32 maximum asm("r1") = baseCopy[0];
        if (count == maximum)
            countPtr[0] = move;
        break;
    }
    case 1:
    {
        register u32 count asm("r0") = countPtr[0];
        if (count == 0)
        {
            register u32 * baseCopy asm("r1") = base;
            count = baseCopy[0];
        }
        count -= 1;
        countPtr[0] = count;
        break;
    }
    }
selectionDone:
    asm volatile("movs r2, #0x92\n\tlsl r2, r2, #1\n\tadd r4, r6, r2\n\tmovs r0, #0xbc\n\tlsl r0, r0, #1\n\tadd r5, r6, r0\n\tldr r0, [r5]\n\tlsl r0, r0, #3\n\tadd r0, #4\n\tadd r0, r4, r0\n\tldr r1, [r0]\n\tadd r0, r6, #0"
        :
        : "r"(object)
        : "r0", "r1", "r2", "r4", "r5", "memory");
    asm volatile("bl func_0807549C" : : : "r0", "r1", "r2", "r3", "memory");
    asm volatile("ldr r0, [r5]\n\tlsl r0, r0, #3\n\tadd r0, #4\n\tadd r4, r4, r0\n\tmovs r2, #4\n\tldrsh r1, [r4, r2]\n\tadd r0, r6, #0"
        :
        : "r"(object)
        : "r0", "r1", "r2", "r4", "memory");
    asm volatile("bl func_08076BE0" : : : "r0", "r1", "r2", "r3", "memory");
}


EC SECTION(".text.f3_0809ABD8") void func_0809ABD8(void * self, u32 amount)
{
    register u8 * object asm("r3") = static_cast<u8 *>(self);
    register u32 value asm("r5") = amount;
    u32 pair[4];
    register u32 * smallBase asm("r4") = reinterpret_cast<u32 *>(object + 0xfc);
    asm volatile("movs r0, #0\n\tldr r1, [r4]\n\tcmp r1, #0\n\tbne 1f\n\tmovs r0, #1\n1:\n\tcmp r0, #0\n\tbeq 2f\n\tmovs r0, #0\n\tstr r0, [sp]\n\tstr r0, [sp, #4]\n\tcmp r1, #3\n\tbhi 2f\n\tlsl r0, r1, #3\n\tadd r0, #4\n\tadd r2, r4, r0\n\tcmp r2, #0\n\tbeq 3f\n\tldr r0, [sp]\n\tldr r1, [sp, #4]\n\tstr r0, [r2]\n\tstr r1, [r2, #4]\n3:\n\tldr r0, [r4]\n\tadd r0, #1\n\tstr r0, [r4]\n2:"
        :
        : "r"(smallBase)
        : "r0", "r1", "r2", "memory", "cc");
    register u32 * entries asm("r4");
    asm volatile("movs r0, #0\n\tldr r1, [r3, #8]\n\tadd r4, r3, #0\n\tadd r4, #8\n\tcmp r1, #0\n\tbne 4f\n\tmovs r0, #1\n4:\n\tcmp r0, #0\n\tbeq 5f\n\tmovs r0, #0\n\tstr r0, [sp, #8]\n\tstr r0, [sp, #0xc]\n\tcmp r1, #0x1d\n\tbhi 5f\n\tlsl r0, r1, #3\n\tadd r0, #4\n\tadd r2, r4, r0\n\tcmp r2, #0\n\tbeq 6f\n\tldr r0, [sp, #8]\n\tldr r1, [sp, #0xc]\n\tstr r0, [r2]\n\tstr r1, [r2, #4]\n6:\n\tldr r0, [r3, #8]\n\tadd r0, #1\n\tstr r0, [r3, #8]\n5:"
        : "=r"(entries)
        : "r"(object)
        : "r0", "r1", "r2", "memory", "cc");
    asm volatile("ldr r0, [r3]\n\tadd r1, r0, #0\n\tldr r6, =0x3B9ACA00\n\tsub r0, r6, r1\n\tcmp r0, r5\n\tbls 7f\n\tadd r0, r5, #0\n7:\n\tadd r1, r1, r0\n\tstr r1, [r3]\n\tldr r0, =0x05F5E0FF\n\tcmp r1, r0\n\tbls 8f\n\tldrb r0, [r3, #4]\n\tmovs r1, #2\n\torr r0, r1\n\tstrb r0, [r3, #4]\n8:\n\tldr r0, [r3, #8]\n\tsub r0, #1\n\tlsl r0, r0, #3\n\tadd r0, #4\n\tadd r4, r4, r0\n\tadd r1, r3, #0\n\tadd r1, #0xfc\n\tldr r0, [r1]\n\tsub r0, #1\n\tlsl r0, r0, #3\n\tadd r0, #4\n\tadd r1, r1, r0\n\tldr r2, [r4]\n\tsub r0, r6, r2\n\tcmp r0, r5\n\tbls 9f\n\tadd r0, r5, #0\n9:\n\tadd r0, r2, r0\n\tstr r0, [r4]\n\tldr r2, [r1]\n\tsub r0, r6, r2\n\tcmp r0, r5\n\tbls 10f\n\tadd r0, r5, #0\n10:\n\tadd r0, r2, r0\n\tstr r0, [r1]\n\tldr r1, [r4]\n\tldr r0, =0x0001869F\n\tcmp r1, r0\n\tbls 11f\n\tldrb r0, [r3, #4]\n\tmovs r1, #1\n\torr r0, r1\n\tstrb r0, [r3, #4]\n11:"
        :
        : "r"(object), "r"(value), "r"(entries)
        : "r0", "r1", "r2", "r6", "memory", "cc");
}

EC SECTION(".text.f3_0809ACC0") u32 func_0809ACC0(void * self, u32 amount)
{
    register u8 * object asm("ip") = static_cast<u8 *>(self);
    register u32 value asm("r4") = amount;
    u32 pair[4];
    register u32 * smallBase asm("r3") = reinterpret_cast<u32 *>(object + 0xfc);
    asm volatile("movs r0, #0\n\tldr r1, [r3]\n\tcmp r1, #0\n\tbne 1f\n\tmovs r0, #1\n1:\n\tcmp r0, #0\n\tbeq 2f\n\tmovs r0, #0\n\tstr r0, [sp]\n\tstr r0, [sp, #4]\n\tcmp r1, #3\n\tbhi 2f\n\tlsl r0, r1, #3\n\tadd r0, #4\n\tadd r2, r3, r0\n\tcmp r2, #0\n\tbeq 3f\n\tldr r0, [sp]\n\tldr r1, [sp, #4]\n\tstr r0, [r2]\n\tstr r1, [r2, #4]\n3:\n\tldr r0, [r3]\n\tadd r0, #1\n\tstr r0, [r3]\n2:"
        :
        : "r"(smallBase)
        : "r0", "r1", "r2", "memory", "cc");
    register u32 * entries asm("r3");
    asm volatile("movs r0, #0\n\tmov r2, ip\n\tldr r1, [r2, #8]\n\tmov r3, ip\n\tadd r3, #8\n\tcmp r1, #0\n\tbne 4f\n\tmovs r0, #1\n4:\n\tcmp r0, #0\n\tbeq 5f\n\tmovs r0, #0\n\tstr r0, [sp, #8]\n\tstr r0, [sp, #0xc]\n\tcmp r1, #0x1d\n\tbhi 5f\n\tlsl r0, r1, #3\n\tadd r0, #4\n\tadd r2, r3, r0\n\tcmp r2, #0\n\tbeq 6f\n\tldr r0, [sp, #8]\n\tldr r1, [sp, #0xc]\n\tstr r0, [r2]\n\tstr r1, [r2, #4]\n6:\n\tmov r1, ip\n\tldr r0, [r1, #8]\n\tadd r0, #1\n\tstr r0, [r1, #8]\n5:"
        : "=r"(entries)
        : "r"(object)
        : "r0", "r1", "r2", "memory", "cc");
    asm volatile("mov r2, ip\n\tldr r0, [r2]\n\tcmp r4, r0\n\tbls 7f\n\tmovs r0, #0\n\tb 11f\n7:\n\tadd r1, r0, #0\n\tcmp r0, r4\n\tbls 8f\n\tadd r1, r4, #0\n8:\n\tsub r0, r0, r1\n\tmov r1, ip\n\tstr r0, [r1]\n\tldr r0, [r1, #8]\n\tsub r0, #1\n\tlsl r0, r0, #3\n\tadd r0, #4\n\tadd r3, r3, r0\n\tadd r1, #0xfc\n\tldr r0, [r1]\n\tsub r0, #1\n\tlsl r0, r0, #3\n\tadd r0, #4\n\tadd r1, r1, r0\n\tldr r2, [r3, #4]\n\tldr r5, =0x3B9ACA00\n\tsub r0, r5, r2\n\tcmp r0, r4\n\tbls 9f\n\tadd r0, r4, #0\n9:\n\tadd r0, r2, r0\n\tstr r0, [r3, #4]\n\tldr r2, [r1, #4]\n\tsub r0, r5, r2\n\tcmp r0, r4\n\tbls 10f\n\tadd r0, r4, #0\n10:\n\tadd r0, r2, r0\n\tstr r0, [r1, #4]\n\tldr r1, [r3, #4]\n\tldr r0, =0x0001869F\n\tcmp r1, r0\n\tbls 12f\n\tmov r2, ip\n\tldrb r0, [r2, #4]\n\tmovs r1, #1\n\torr r0, r1\n\tstrb r0, [r2, #4]\n12:\n\tmovs r0, #1\n11:"
        :
        : "r"(object), "r"(value), "r"(entries)
        : "r0", "r1", "r2", "r5", "memory", "cc");
    register u32 result asm("r0");
    asm volatile("" : "=r"(result));
    return result;
}

EC void * InitFarmOverviewReport(void *, void *, void *);
EC void * InitChickenReport(void *, void *, void *);
EC void * InitCowReport(void *, void *, void *);
EC void * InitSheepReport(void *, void *, void *);
EC void * InitHarvestSpriteReport(void *, void *, void *);
EC void * func_0806644C(void *, void *, void *);
EC void * func_08068344(void *, void *, void *);
EC void func_08076B94(void *, void *);

EC SECTION(".text.f3_08069C34") void func_08069C34(void * self, u32 mode)
{
    register u8 * object asm("r4") = static_cast<u8 *>(self);
    u32 local[2];
    local[0] = 0;
    asm volatile("" : "+m"(local));
    switch (mode)
    {
    case 0:
        InitFarmOverviewReport(__builtin_new(0x1b6c), object, *reinterpret_cast<void **>(object + 0x120));
        goto created;
    case 1:
        InitChickenReport(__builtin_new(0x431c), object, *reinterpret_cast<void **>(object + 0x120));
        goto created;
    case 2:
        InitCowReport(__builtin_new(0x431c), object, *reinterpret_cast<void **>(object + 0x120));
        goto created;
    case 3:
        InitSheepReport(__builtin_new(0x431c), object, *reinterpret_cast<void **>(object + 0x120));
        goto created;
    case 4:
        InitHarvestSpriteReport(__builtin_new(0x22b8), object, *reinterpret_cast<void **>(object + 0x120));
        goto created;
    case 5:
        func_0806644C(__builtin_new(0x19fc), object, *reinterpret_cast<void **>(object + 0x120));
        goto created;
    case 6:
        func_08068344(__builtin_new(0x9f4), object, *reinterpret_cast<void **>(object + 0x120));
        goto created;
    }
    goto final;
created:
    asm volatile("mov r6, sp\n\tadd r5, r0, #0\n\tldr r1, [sp]\n\tcmp r5, r1\n\tbeq 3f\n\tcmp r1, #0\n\tbeq 3f\n\tldr r2, =0x5b4\n\tadd r0, r1, r2\n\tldr r0, [r0]\n\tldr r2, [r0, #8]\n\tadd r0, r1, #0\n\tmovs r1, #3\n\tbl _call_via_r2\n3:\n\tstr r5, [r6]"
        :
        : "r"(object)
        : "r0", "r1", "r2", "r3", "r5", "r6", "memory");
final:
    asm volatile("ldr r0, [sp]\n\tmovs r1, #0\n\tstr r1, [sp]\n\tstr r0, [sp, #4]\n\tadd r1, sp, #4\n\tadd r0, r4, #0\n\tbl func_08076B94\n\tldr r1, [sp]\n\tcmp r1, #0\n\tbeq 4f\n\tldr r2, =0x5b4\n\tadd r0, r1, r2\n\tldr r0, [r0]\n\tldr r2, [r0, #8]\n\tadd r0, r1, #0\n\tmovs r1, #3\n\tbl _call_via_r2\n4:"
        :
        : "r"(object)
        : "r0", "r1", "r2", "r3", "memory");
}

EC void func_080CE19C(void *, void *);

EC SECTION(".text.f3_08090EE0") void * func_08090EE0(void * self, void * ownership, void * init, u32 kind)
{
    u8 * object = static_cast<u8 *>(self);
    u8 flag = static_cast<u8>(kind);
    func_080CE19C(self, init);
    *reinterpret_cast<const u32 **>(object + 4) = vtable_unk_080E7DBC;
    u8 * firstFlag = object + 0x98;
    u32 zero = 0;
    *firstFlag = zero;
    u8 ** first = reinterpret_cast<u8 **>(object + 0xfc);
    u8 * base = *reinterpret_cast<u8 **>(object + 8);
    *first = base + 0x1c34;
    *reinterpret_cast<u8 **>(object + 0x100) = base + 0x1c2c;
    *reinterpret_cast<u8 **>(object + 0x104) = base + 0x1c38;
    *reinterpret_cast<u32 *>(object + 0x108) = zero;
    *reinterpret_cast<u32 *>(object + 0x10c) = zero;
    u32 * transferred = reinterpret_cast<u32 *>(object + 0x110);
    u32 saved = *reinterpret_cast<u32 *>(ownership);
    *reinterpret_cast<u32 *>(ownership) = zero;
    *transferred = saved;
    object[0x114] = flag;
    object[0x118] = zero;
    return self;
}


EC char const * GetName__C4Farm(void *);
EC char const * GetFarmerName(void *);
EC void * GetActiveScheduleNpc(void *);
EC char * GetNamedNpcName(void *);
EC void func_08094994(void *, u8 *, char const *);
EC void func_08094974(void *, u8 *, void const *, u32);

EC SECTION(".text.f3_08094844") void func_08094844(void * self)
{
    u8 * object = static_cast<u8 *>(self);
    u8 * output = *reinterpret_cast<u8 **>(object + 4);
    u8 * root = *reinterpret_cast<u8 **>(object);
    u32 * sourcePair = reinterpret_cast<u32 *>(root + 0x21cc);
    u32 first = sourcePair[0];
    u32 pair[1];
    pair[0] = sourcePair[1];
    asm volatile("" : "+m"(pair));
    register char const * farm asm("sb") = GetName__C4Farm((*reinterpret_cast<u8 **>(object)) + 0x14);
    register char const * farmer asm("sl") = GetFarmerName((*reinterpret_cast<u8 **>(object)) + 0x1bd8);
    register char const * npc asm("r8") = GetNamedNpcName(GetActiveScheduleNpc((*reinterpret_cast<u8 **>(object)) + 0x1cd4));
    u8 * extra = (*reinterpret_cast<u8 **>(object)) + 0x21dc;
    *reinterpret_cast<u32 *>(object + 0xc) = first;
    register u32 second asm("r1") = pair[0];
    *reinterpret_cast<u32 *>(object + 0x10) = second;
    func_08094994(object, output, farm);
    func_08094994(object, output + 0xd, farmer);
    func_08094994(object, output + 0x1a, npc);
    func_08094974(object, output + 0x27, extra, 4);
}

struct EntryPair9ADA8 { u32 first; u32 second; };
EC SECTION(".text.f3_0809ADA8") void func_0809ADA8(void * self)
{
    u8 * object = static_cast<u8 *>(self);
    register u8 * base asm("r3") = object + 8;
    register u32 empty asm("r1") = 0;
    register u8 * initialCountObject asm("r2") = object;
    register u32 countValue asm("r0") = *reinterpret_cast<u32 *>(initialCountObject + 8);
    if (countValue == 0)
        empty = 1;
    if (empty == 0)
    {
        register u32 * maximum asm("r2") = reinterpret_cast<u32 *>(object + 0x120);
        register u32 maximumValue asm("r1") = *maximum;
        register u32 lastValue asm("r0") = countValue - 1;
        lastValue <<= 3;
        lastValue += 4;
        lastValue = reinterpret_cast<u32>(base) + lastValue;
        lastValue = *reinterpret_cast<u32 *>(lastValue);
        if (maximumValue < lastValue)
            *maximum = lastValue;
        maximum = reinterpret_cast<u32 *>(object + 0x124);
        maximumValue = *maximum;
        lastValue = *reinterpret_cast<u32 *>(object + 8);
        lastValue--;
        lastValue <<= 3;
        lastValue += 4;
        lastValue = reinterpret_cast<u32>(base) + lastValue;
        lastValue = *reinterpret_cast<u32 *>(lastValue + 4);
        if (maximumValue < lastValue)
            *maximum = lastValue;
    }
    register u8 * loopBase asm("r6") = object + 8;
    register u32 count asm("r1") = *reinterpret_cast<u32 *>(object + 8);
    if (count > 0x1d)
    {
        register u8 * countBase asm("r5") = loopBase;
        u8 * copyDestinationBase = object + 0xc;
        do
        {
            if (count != 0)
            {
                register u32 endValue asm("r0") = count << 3;
                endValue += 4;
                endValue = reinterpret_cast<u32>(loopBase) + endValue;
                register u8 * first asm("r1") = object + 0x14;
                if (first != reinterpret_cast<u8 *>(endValue))
                {
                    register u8 * source asm("r3") = first;
                    register u8 * destination asm("r4") = copyDestinationBase;
                    endValue -= reinterpret_cast<u32>(source);
                    register i32 entries asm("r2") = static_cast<i32>(endValue) >> 3;
                    if (entries > 0)
                    {
                        do
                        {
                            *reinterpret_cast<EntryPair9ADA8 *>(destination) = *reinterpret_cast<EntryPair9ADA8 *>(source);
                            source += 8;
                            destination += 8;
                            entries--;
                        } while (entries > 0);
                    }
                }
                register u32 decreased asm("r0") = *reinterpret_cast<u32 *>(countBase);
                decreased--;
                *reinterpret_cast<u32 *>(countBase) = decreased;
            }
            register u8 * reloadObject asm("r2") = object;
            count = *reinterpret_cast<u32 *>(reloadObject + 8);
        } while (count > 0x1d);
    }
    volatile u32 zero[2];
    zero[0] = 0;
    zero[1] = 0;
    if (count <= 0x1d)
    {
        register u32 appendOffset asm("r0") = count << 3;
        appendOffset += 4;
        register u32 * append asm("r2") = reinterpret_cast<u32 *>(reinterpret_cast<u32>(loopBase) + appendOffset);
        if (append != 0)
        {
            register u32 firstZero asm("r0") = zero[0];
            register u32 secondZero asm("r1") = zero[1];
            append[0] = firstZero;
            append[1] = secondZero;
        }
        register u8 * incrementObject asm("r4") = object;
        register u32 incremented asm("r0") = *reinterpret_cast<u32 *>(incrementObject + 8);
        incremented++;
        *reinterpret_cast<u32 *>(incrementObject + 8) = incremented;
    }
}

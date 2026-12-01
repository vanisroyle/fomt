#include "scene.hh"
#include <stdlib.h>
#include <string.h>
#include "dma_queue.hh"

struct TileResource
{
    u32 owner;
    u32 handle;
};

struct TileStagingTask
{
    u32 task[3];
    u32 const * source;
    u32 * destination;
    u8 tileCount;
    u8 interleave;
    u8 phase;
};

struct MessageArticleSubstitution
{
    u8 hasArticle;
    u8 padding[3];
    char name[32];
};

struct MessageArticleChoice
{
    u32 padding;
    u16 articleId;
};

typedef u8 const * FindFirstByteResult;

typedef u16 const * FindFirstEventHalfwordResult;

typedef u16 const * FindFirstAlternateEventHalfwordResult;

struct CopyableMapSpriteResource
{
    u32 graphics;
    TileResource tiles;
    u16 size;
    u32 commandCount;
    u8 commands[16];
    void const * vtable;
};

struct LinkonceLookupEntry
{
    u16 id;
    u16 padding;
    u32 data;
};

struct ScriptDmaCommandList
{
    u32 count;
    DmaCommand commands[0];
};

struct ScriptDmaCommandTask
{
    u32 task[3];
    ScriptDmaCommandList * list;
};

struct EventSlot;

struct EventSlot
{
    u32 fields[2];
};

struct MenuResourceKey
{
    u32 index;
    u32 resource;
};

struct MenuResourceNode
{
    u8 color;
    MenuResourceNode * parent;
    MenuResourceNode * left;
    MenuResourceNode * right;
    MenuResourceKey item;
};

struct MenuResourceIndex
{
    u32 compare;
    MenuResourceNode * header;
    u32 size;
};

struct MenuResourceInsertResult
{
    MenuResourceNode * node;
    u8 inserted;
};

typedef void (*ResourceDestroy)(void *, u32);

struct FarmReportRecord
{
    u32 contents[7];
};

struct FarmReportRecords
{
    FarmReportRecord * begin;
    FarmReportRecord * end;
};

struct FarmReportSpriteRow
{
    i16 y;
    u16 padding;
    u32 tile;
    u32 unused[2];
};

struct FarmReportSpriteAttributes
{
    u32 coordinate;
    u16 tile;
    u16 padding;
};

struct FarmReportOam
{
    u8 used;
    FarmReportSpriteAttributes sprites[128];
};

EC void TileHeapOwner_Initialize(TileResource *);
EC void TileHeapOwner_Destroy(TileResource *, u32);
EC void TileHandle_Release(TileResource *, u32);
EC void ResourceHandles_Destroy(TileResource *, u32);
EC void ResourceHandle_Release(TileResource *, u32);
EC void DestroyMessageWindow(void *, u32);
EC void HardwareContext_Destroy(void *, u32);
EC void CpuFastSet(u32 const *, u32 *, u32);
EC u32 func_080D06D0();
EC u32 func_080D06B4();
EC void __builtin_delete(void *);
EC void ConstructArticle(void *, u32) asm("__7ArticleUi");
EC char const * GetArticleName(void const *) asm("GetName__C7Article");
EC u32 TileHandle_Retain(TileResource *, u32);
EC u8 const vtable_unk_080E82D8[];
EC void DmaCommand_ExecuteCpuRange(DmaCommand const *, DmaCommand const *);
EC bool NpcEventSlotsEqual(EventSlot const *, EventSlot const *);
EC u8 const vtable_unk_080E76F8[];
EC u8 const vtable_unk_080E5A28[];
EC u8 const vtable_unk_080E65E0[];
EC void DestroyMapSpriteResource(void *, u32);
EC void DestroyPagedPanelDrawCommands(void *, u32);
EC void RefreshScriptSceneSelection(void *, void *, u32, u32, u32, u32) asm("func_080D7F9C");
EC void * RetryAllocationWithFailureHandler(u32);
EC void RebalanceMenuResourceIndex(MenuResourceNode *, MenuResourceNode **);
EC MenuResourceNode * RetreatMenuResourceIndex(MenuResourceNode *);
EC void DestroyFarmReportBuffers(void *, u32);
EC void DestroyFarmReportIndexSubtree(MenuResourceIndex *, MenuResourceNode *);
EC void DestroyClockDisplay(void *, u32);
EC void DestroyFarmReportTileState(void *, u32) asm("func_080756D0");
EC void DrawFarmReportPanel(void *) asm("func_08076EA8");
EC void * HardwareContext_GetOamBuffer(void *);
EC FarmReportSpriteAttributes BuildFarmReportSpriteAttributes(u32, i32, u32, u32, u32, u32, u32) asm("InitializeMessageSpriteAttributes");
EC void ResourceHandles_Initialize(TileResource *);

inline void ReleaseTileResource(TileResource * resource)
{
    TileHandle_Release(resource, resource->handle);
    TileHeapOwner_Destroy(resource, 2);
}

inline void ReleaseOwnedResource(TileResource * resource)
{
    ResourceHandle_Release(resource, resource->handle);
    ResourceHandles_Destroy(resource, 2);
}

inline TileResource * InitializeTileResourceSlots(TileResource * resources)
{
    TileHeapOwner_Initialize(resources);
    resources->handle = 0;
    TileResource * slot = resources;
    return slot;
}

inline void InitializeEmptyResourceIndex(MenuResourceIndex * index)
{
    index->header = 0;
    MenuResourceNode * header = static_cast<MenuResourceNode *>(malloc(sizeof(MenuResourceNode)));
    if (!header)
        header = static_cast<MenuResourceNode *>(RetryAllocationWithFailureHandler(sizeof(MenuResourceNode)));
    index->header = header;
    index->size = 0;
    reinterpret_cast<u32 *>(index)[3] = 0;
    header->color = 0;
    header->parent = 0;
    index->header->left = index->header;
    index->header->right = index->header;
}

EC SECTION(".text.linkonce.before_npc_wrappers.080D7E64") void SceneResources_Destroy(u8 * resources, u32 destructionFlags)
{
    register u8 * scene asm("r3") = resources;
    register u32 flags asm("r5") = destructionFlags;
    asm("" : "+l"(scene), "+l"(flags));
    u32 * farCount = reinterpret_cast<u32 *>(scene + 0x158);
    u8 * farEnd = reinterpret_cast<u8 *>(farCount) + (4 + *farCount * 8);
    for (u8 * cursor = scene + 0x15C; cursor != farEnd; cursor += 8)
        asm("" : "+l"(cursor));
    u8 * middle = scene + 0x14;
    u8 * middleEnd = middle + (4 + *reinterpret_cast<u32 *>(scene + 0x14) * 8);
    u8 * middleFirst = scene + 0x18;
    u8 * first = scene + 4;
    u32 count = *reinterpret_cast<u32 *>(scene);
    asm("" : "+l"(first), "+l"(count));
    for (; middleFirst != middleEnd; middleFirst += 8)
        asm("" : "+l"(middleFirst));
    u8 * end = scene + (4 + count * 8);
    u8 * cursor = first;
    asm("" : "+l"(cursor));
    for (; cursor != end; cursor += 8)
        asm("" : "+l"(cursor));
    if (flags & 1)
        __builtin_delete(scene);
}
asm(".pushsection .text.linkonce.before_npc_wrappers.080D7E64,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.before_npc_wrappers.080D7ECC") LinkonceLookupEntry * FindScriptJumpTableUpperBound(LinkonceLookupEntry * begin, LinkonceLookupEntry * end, u32 const * value)
{
    LinkonceLookupEntry * first = begin;
    asm("" : "+l"(first));
    register i32 length asm("r1") = end - first;
    asm("" : "+l"(length));
    if (length > 0)
    {
        u32 key = *value;
        do
        {
            i32 half = length >> 1;
            LinkonceLookupEntry * middle = first + half;
            register u32 before asm("r2") = 0;
            asm("" : "+l"(before));
            if (key < middle->id)
                before = 1;
            if (before)
                length = half;
            else
            {
                first = middle + 1;
                register i32 remainder asm("r0") = length - half;
                asm("" : "+l"(remainder));
                length = remainder - 1;
            }
        } while (length > 0);
    }
    return first;
}
asm(".pushsection .text.linkonce.before_npc_wrappers.080D7ECC,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.before_npc_wrappers.080DC360") void RefreshScriptSceneSelectionFromContext(u8 * scene, void * target, u32 mode, u32 flags, u32 index)
{
    typedef u32 (*ReadSelection)(void *);
    void * context = *reinterpret_cast<void **>(scene + 0xA8);
    u32 selection = (*reinterpret_cast<ReadSelection **>(context))[5](context);
    RefreshScriptSceneSelection(scene, target, selection, mode, flags, index);
}
asm(".pushsection .text.linkonce.before_npc_wrappers.080DC360,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.before_npc_wrappers.080DC67C") FindFirstByteResult FindFarmerAreaCell(u8 const * first, u8 const * last, u8 const * value)
{
    u8 const * cursor = first;
    asm("" : "+l"(cursor), "+l"(last), "+l"(value));
    int groups = (last - cursor) >> 2;
    int remainder;
    if (groups > 0)
    {
        u8 key = *value;
        do
        {

            if (*cursor == key)
                goto found;
            ++cursor;
            if (*cursor == key)
                goto found;
            ++cursor;
            if (*cursor == key)
                goto found;
            ++cursor;
            if (*cursor == key)
                goto found;
            ++cursor;
        } while (--groups > 0);
    }
    remainder = last - cursor;
    if (remainder == 1)
        goto finalItem;
    if (remainder <= 1)
        goto missing;
    if (remainder == 2)
        goto secondItem;
    if (remainder != 3)
        goto missing;
    if (*cursor == *value)
        goto found;
    ++cursor;
    secondItem:
    if (*cursor == *value)
        goto found;
    ++cursor;
    finalItem:
    if (*cursor != *value)
        goto missing;
    found:
    return cursor;
    missing:
    return last;
}
asm(".pushsection .text.linkonce.before_npc_wrappers.080DC67C,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.before_npc_wrappers.080DC840") CopyableMapSpriteResource * CopyMapSpriteTileResource(CopyableMapSpriteResource * resource, CopyableMapSpriteResource const * source)
{
    resource->vtable = vtable_unk_080E82D8;
    register u32 const * words asm("r6") = reinterpret_cast<u32 const *>(source);
    u32 graphics = *words++;
    asm("" : "+l"(graphics), "+l"(words));
    register u32 * destinationWords asm("r4") = reinterpret_cast<u32 *>(resource);
    *destinationWords++ = graphics;
    asm("" : "+l"(destinationWords));
    TileResource * tiles = reinterpret_cast<TileResource *>(destinationWords);
    TileHeapOwner_Initialize(tiles);
    tiles->handle = TileHandle_Retain(tiles, reinterpret_cast<TileResource const *>(words)->handle);
    resource->size = source->size;
    resource->commandCount = 0;
    u32 count = source->commandCount;
    u8 const * first = source->commands;
    u8 * destination = resource->commands;
    u8 const * end = first + count;
    if (end != first)
        memmove(destination, first, end - first);
    resource->commandCount = count;
    return resource;
}
asm(".pushsection .text.linkonce.before_npc_wrappers.080DC840,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.before_npc_wrappers.080DC96C") LinkonceLookupEntry * FindNpcActivityTableUpperBound(LinkonceLookupEntry * begin, LinkonceLookupEntry * end, u32 const * value)
{
    LinkonceLookupEntry * first = begin;
    asm("" : "+l"(first));
    register i32 length asm("r1") = end - first;
    asm("" : "+l"(length));
    if (length > 0)
    {
        u32 key = *value;
        do
        {
            i32 half = length >> 1;
            LinkonceLookupEntry * middle = first + half;
            register u32 before asm("r2") = 0;
            asm("" : "+l"(before));
            if (key < middle->id)
                before = 1;
            if (before)
                length = half;
            else
            {
                first = middle + 1;
                register i32 remainder asm("r0") = length - half;
                asm("" : "+l"(remainder));
                length = remainder - 1;
            }
        } while (length > 0);
    }
    return first;
}
asm(".pushsection .text.linkonce.before_npc_wrappers.080DC96C,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_npc_wrappers.080DCDB0") void DestroyNpcSpriteResourceCollections(u8 * resources, u32 flags)
{
    u8 * allocation = *reinterpret_cast<u8 **>(resources + 0x14);
    register u8 * firstAllocation asm("r0") = allocation;
    asm("" : "+l"(firstAllocation));
    if (firstAllocation)
    {
        register u8 * array asm("r6") = firstAllocation;
        asm("" : "+l"(array));
        u8 * end = array + (4 + *reinterpret_cast<u32 *>(array) * 0x50);
        for (u8 * cursor = array + 4; cursor != end; cursor += 0x50)
            DestroyMapSpriteResource(cursor, 2);
        __builtin_delete(array);
    }
    register u8 * secondAllocation asm("r0") = *reinterpret_cast<u8 **>(resources + 0x10);
    asm("" : "+l"(secondAllocation));
    if (secondAllocation)
    {
        register u8 * array asm("r6") = secondAllocation;
        asm("" : "+l"(array));
        u8 * end = array + (4 + *reinterpret_cast<u32 *>(array) * 0x40);
        for (u8 * cursor = array + 4; cursor != end; cursor += 0x40)
            (*reinterpret_cast<void (***)(void *, u32)>(cursor + 0x24))[2](cursor, 2);
        __builtin_delete(array);
    }
    void * resource = *reinterpret_cast<void **>(resources + 0xC);
    if (resource)
    {
        DestroyMapSpriteResource(resource, 2);
        __builtin_delete(resource);
    }
    resource = *reinterpret_cast<void **>(resources + 8);
    if (resource)
    {
        DestroyMapSpriteResource(resource, 2);
        __builtin_delete(resource);
    }
    *reinterpret_cast<void const **>(resources + 4) = vtable_unk_080E65E0;
    if (flags & 1)
        __builtin_delete(resources);
}
asm(".pushsection .text.linkonce.after_npc_wrappers.080DCDB0,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_npc_wrappers.080E0A08") bool UploadTilesWithOptionalInterleaving(TileStagingTask * task)
{
    u32 const * source = task->source;
    u32 * destination = task->destination;
    if (task->interleave)
    {
        u32 * end = destination + task->tileCount * 8;
        u32 phase = task->phase;
        u32 phaseBit = 1;
        asm("" : "+l"(phaseBit));
        phase ^= phaseBit;
        task->phase = phase;
        u32 firstMask = 0x0F0F0F0F << (phase * 4);
        u32 secondMask = ~firstMask;
        do
        {
            *destination++ = *source++ & firstMask;
            *destination++ = *source++ & secondMask;
            *destination++ = *source++ & firstMask;
            *destination++ = *source++ & secondMask;
            *destination++ = *source++ & firstMask;
            *destination++ = *source++ & secondMask;
            *destination++ = *source++ & firstMask;
            *destination++ = *source++ & secondMask;
        } while (destination != end);
        return true;
    }
    CpuFastSet(source, destination, task->tileCount * 8);
    return false;
}
asm(".pushsection .text.linkonce.after_npc_wrappers.080E0A08,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_npc_wrappers.080E0E80") u8 * FindByteLowerBound(u8 * begin, u8 * end, u32 const * value)
{
    register u8 * first asm("r6") = begin;
    u32 const * key = value;
    asm("" : "+l"(first), "+l"(key));
    register i32 length asm("r3") = end - first;
    testLength:
    asm("" : "+l"(length));
    if (length > 0)
    {
        register i32 half asm("r2") = length >> 1;
        asm("" : "+l"(half));


        register u8 * middle asm("r5") = first + half;
        asm("" : "+l"(middle));
        u32 current = *middle;
        register u32 before asm("r4") = 0;
        asm("" : "+l"(before) : "l"(current));
        if (current < *static_cast<u32 const volatile *>(key))
            before = 1;
        if (before)
        {
            first = middle + 1;
            register i32 remainder asm("r0") = length - half;
            asm("" : "+l"(remainder));
            length = remainder - 1;
            goto testLength;
        }
        else
            length = half;
        goto testLength;
    }
    return first;
}
asm(".pushsection .text.linkonce.after_npc_wrappers.080E0E80,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_script_search.080E0F48") bool RunCpuDmaCommandArrayTask(ScriptDmaCommandTask * task)
{
    ScriptDmaCommandList * list = task->list;
    u32 empty = 0;
    asm("" : "+l"(empty));
    u32 count = list->count;
    if (count == 0)
        empty = 1;
    if (!empty)
    {
        DmaCommand * first = list->commands;
        DmaCommand_ExecuteCpuRange(first, first + count);
        register DmaCommand * end asm("r0") = reinterpret_cast<DmaCommand *>(reinterpret_cast<u8 *>(list) + (4 + list->count * sizeof(DmaCommand)));
        asm("" : "+l"(end));
        register DmaCommand * afterLast asm("r2") = end;
        register DmaCommand * cursor asm("r1") = first;
        asm("" : "+l"(afterLast), "+l"(cursor));
        register u32 remaining asm("r3") = static_cast<ScriptDmaCommandList volatile *>(list)->count;
        asm("" : "+l"(remaining));
        while (cursor != afterLast)
            ++cursor;
        register u32 countAfterDrain asm("r0") = remaining - (end - first);
        asm("" : "+l"(countAfterDrain));
        list->count = countAfterDrain;
    }
    return false;
}
asm(".pushsection .text.linkonce.after_script_search.080E0F48,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_script_search.080E118C") MessageArticleSubstitution * BuildMessageArticleSubstitution(MessageArticleSubstitution * result, MessageArticleChoice * choice, u32 index)
{
    char buffer[32];
    if (index == 0xFF)
    {
        u32 article;
        ConstructArticle(&article, choice->articleId);
        char const * name = GetArticleName(&article);
        u32 length = strlen(name);
        if (length > 31)
            length = 31;
        memcpy(buffer, name, length);
        buffer[length] = 0;
        result->hasArticle = true;
        strcpy(result->name, buffer);
    }
    else
    {
        buffer[0] = 0;
        result->hasArticle = false;
        strcpy(result->name, buffer);
    }
    return result;
}
asm(".pushsection .text.linkonce.after_script_search.080E118C,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_medal_exchange.080E18A4") void DestroyChildhoodMemoryResourceScene(u8 * scene, u32 flags)
{
    *reinterpret_cast<void const **>(scene + 0xaec) = vtable_unk_080E76F8;
    ReleaseOwnedResource(reinterpret_cast<TileResource *>(scene + 0x144));
    ReleaseTileResource(reinterpret_cast<TileResource *>(scene + 0x13c));
    ReleaseOwnedResource(reinterpret_cast<TileResource *>(scene + 0x134));
    ReleaseTileResource(reinterpret_cast<TileResource *>(scene + 0x12c));
    ReleaseOwnedResource(reinterpret_cast<TileResource *>(scene + 0x124));
    ReleaseTileResource(reinterpret_cast<TileResource *>(scene + 0x11c));
    *reinterpret_cast<void const **>(scene + 0x50) = vtable_unk_080E5A28;
    *reinterpret_cast<void const **>(scene + 0x20) = vtable_unk_080E5A28;
    void * window = *reinterpret_cast<void **>(scene + 0x10);
    if (window)
        DestroyMessageWindow(window, 3);
    HardwareContext_Destroy(scene, flags);
}
asm(".pushsection .text.linkonce.after_medal_exchange.080E18A4,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_childhood_memory.080E1A70") bool DrawFarmReportSupplementalRows(u8 * scene)
{
    u8 * context = scene;
    DrawFarmReportPanel(context);

    FarmReportSpriteRow * second;

    {
        register u32 indexSeed asm("r0") = 0;
        asm("" : "+l"(indexSeed));
        register u32 index asm("r8") = indexSeed;
        asm("" : "+h"(index));
        register u32 rowsOffset asm("r1") = 0x1268;
        asm("" : "+l"(rowsOffset));
        register FarmReportSpriteRow * rows asm("r0") = reinterpret_cast<FarmReportSpriteRow *>(context + rowsOffset);
        asm("" : "+l"(rows));
        register u32 zero asm("r2") = 0;
        i32 initialY;
        // Load the first row's signed Y coordinate using a register offset.
        asm("ldrsh %0, [%1, %2]" : "=l"(initialY) : "l"(rows), "l"(zero));
        register i32 top asm("r0") = initialY + 48;
        asm("" : "+l"(top));

        register u32 scrollOffset asm("r3") = 0xb2;
        asm("" : "+l"(scrollOffset));
        scrollOffset *= 8;
        asm("" : "+l"(scrollOffset));

        register i16 * scroll asm("r1") = reinterpret_cast<i16 *>(context + scrollOffset);
        asm("" : "+l"(scroll));
        register u32 zeroThreshold asm("r2");
        register i32 scrollY asm("r1");
        // Load the signed scroll position and retain the zero offset.
        asm("mov %1, #0\n\tldrsh %0, [%2, %1]" : "=l"(scrollY), "=&l"(zeroThreshold) : "l"(scroll));
        if (top < scrollY)
        {
            register i32 threshold asm("r2") = scrollY;
            asm("" : "+l"(threshold));
            register u32 restartOffset asm("r3") = 0x1268;
            asm("" : "+l"(restartOffset));
            register FarmReportSpriteRow * cursor asm("r1") = reinterpret_cast<FarmReportSpriteRow *>(context + restartOffset);
            asm("" : "+l"(cursor));
            do
            {
                ++cursor;
                asm("" : "+l"(cursor));
                register u32 step asm("r0") = 1;
                asm("" : "+l"(step));
                index += step;
                asm("" : "+h"(index));
            } while (cursor->y + 48 < threshold);
        }
        register u32 countOffset asm("r1") = 0x1264;
        asm("" : "+l"(countOffset));
        register u32 * count asm("r0") = reinterpret_cast<u32 *>(context + countOffset);
        asm("" : "+l"(count));
        register u32 size asm("r0") = *count;
        asm("" : "+l"(size), "+l"(countOffset));
        register u32 secondOffset asm("r2") = 0x163c;
        asm("" : "+l"(secondOffset));
        register FarmReportSpriteRow * secondAddress asm("r2") = reinterpret_cast<FarmReportSpriteRow *>(context + secondOffset);
        asm("" : "+l"(secondAddress));
        second = secondAddress;
        asm("" : : "l"(second));
        if (index < size)
        {
            register u32 limitOffset asm("r3") = countOffset;
            asm("" : "+l"(limitOffset));
            register u32 * limit asm("sl") = reinterpret_cast<u32 *>(limitOffset + context);
            asm("" : "+h"(limit));

            register u32 viewportOffset asm("r0") = 0xb2;
            asm("" : "+l"(viewportOffset));
            viewportOffset *= 8;
            asm("" : "+l"(viewportOffset));

            register i16 * viewport asm("sb") = reinterpret_cast<i16 *>(viewportOffset + context);
            asm("" : "+h"(viewport));
            register u32 cursorOffset asm("r0") = index * sizeof(FarmReportSpriteRow);
            asm("" : "+l"(cursorOffset));
            register u32 rowOffset asm("r2") = 0x1268;
            asm("" : "+l"(rowOffset));
            cursorOffset += rowOffset;
            asm("" : "+l"(cursorOffset));
            register FarmReportSpriteRow * row asm("r5");
            // Add the scaled row offset to the scene base address.
            asm("add %0, %1, %2" : "=l"(row) : "l"(cursorOffset), "l"(context));
            do
            {
                // These reads retain the Thumb register-offset sign extension.
                register u32 zeroY asm("r3") = 0;
                asm("" : "+l"(zeroY));
                register i32 yPosition asm("r1");
                // Load the current row's signed Y coordinate.
                asm("ldrsh %0, [%1, %2]" : "=l"(yPosition) : "l"(row), "l"(zeroY));
                register i16 * scrollBase asm("r2") = viewport;
                asm("" : "+l"(scrollBase));
                register u32 zeroScroll asm("r3") = 0;
                register i32 bottom asm("r0");
                // Load the signed scroll position for the clipping test.
                asm("ldrsh %0, [%1, %2]" : "=l"(bottom) : "l"(scrollBase), "l"(zeroScroll));
                if (yPosition <= bottom + 160)
                {
                    register FarmReportOam * oam asm("r4") = static_cast<FarmReportOam *>(HardwareContext_GetOamBuffer(*reinterpret_cast<void **>(context)));
                    asm("" : "+l"(oam));
                    register u32 zeroRow asm("r0") = 0;
                    register i32 y asm("r2");
                    // Sign-extend the row's Y coordinate before clipping.
                    asm("ldrsh %0, [%1, %2]" : "=l"(y) : "l"(row), "l"(zeroRow));
                    register i16 * scrollPtr asm("r1") = viewport;
                    asm("" : "+l"(scrollPtr));
                    register u32 zeroViewport asm("r3") = 0;
                    register i32 scrolledY asm("r0");
                    // Load the signed scroll position for the sprite coordinate.
                    asm("ldrsh %0, [%1, %2]" : "=l"(scrolledY) : "l"(scrollPtr), "l"(zeroViewport));
                    y -= scrolledY;

                    FarmReportSpriteAttributes returned = BuildFarmReportSpriteAttributes(row->tile, y, 16, 2, 1, 1, 0);
                    FarmReportSpriteAttributes * initialized = &returned;
                    register u32 used asm("r2") = oam->used;
                    asm("" : "+l"(used));
                    if (used < 128)
                    {
                        register u32 byteOffset asm("r1") = used * sizeof(FarmReportSpriteAttributes);
                        asm("" : "+l"(byteOffset));
                        byteOffset += 4;
                        asm("" : "+l"(byteOffset));
                        register FarmReportSpriteAttributes * slot asm("r1") = reinterpret_cast<FarmReportSpriteAttributes *>(reinterpret_cast<u8 *>(oam) + byteOffset);
                        asm("" : "+l"(slot));
                        slot->coordinate = returned.coordinate;
                        slot->tile = initialized->tile;
                        register u32 newCount asm("r0") = used + 1;
                        asm("" : "+l"(newCount));
                        oam->used = newCount;
                    }
                }
                ++row;
                asm("" : "+l"(row));
                register u32 step asm("r0") = 1;
                asm("" : "+l"(step));
                index += step;
                asm("" : "+h"(index));
                register u32 * length asm("r1") = limit;
                asm("" : "+l"(length));
                if (index >= *length)
                    break;
            } while (true);
        }
    }

    {
        register u32 indexSeed asm("r2") = 0;
        asm("" : "+l"(indexSeed));
        register u32 index asm("r8") = indexSeed;
        asm("" : "+h"(index));

        register FarmReportSpriteRow * rows asm("r3") = second;
        asm("" : "+l"(rows));
        register u32 zero asm("r1") = 0;
        i32 initialY;
        // Load the first row's signed Y coordinate using a register offset.
        asm("ldrsh %0, [%1, %2]" : "=l"(initialY) : "l"(rows), "l"(zero));
        register i32 top asm("r0") = initialY + 48;
        asm("" : "+l"(top));

        register u32 scrollOffset asm("r2") = 0xb2;
        asm("" : "+l"(scrollOffset));
        scrollOffset *= 8;
        asm("" : "+l"(scrollOffset));

        register i16 * scroll asm("r1") = reinterpret_cast<i16 *>(context + scrollOffset);
        asm("" : "+l"(scroll));
        register u32 zeroThreshold asm("r3");
        register i32 scrollY asm("r1");
        // Load the signed scroll position and retain the zero offset.
        asm("mov %1, #0\n\tldrsh %0, [%2, %1]" : "=l"(scrollY), "=&l"(zeroThreshold) : "l"(scroll));
        if (top < scrollY)
        {
            register i32 threshold asm("r2") = scrollY;
            asm("" : "+l"(threshold));
            register u32 restartOffset asm("r0") = 0x163c;
            asm("" : "+l"(restartOffset));
            register FarmReportSpriteRow * cursor asm("r1") = reinterpret_cast<FarmReportSpriteRow *>(context + restartOffset);
            asm("" : "+l"(cursor));
            do
            {
                ++cursor;
                asm("" : "+l"(cursor));
                register u32 step asm("r3") = 1;
                asm("" : "+l"(step));
                index += step;
                asm("" : "+h"(index));
            } while (cursor->y + 48 < threshold);
        }
        register u32 countOffset asm("r1") = 0x1638;
        asm("" : "+l"(countOffset));
        register u32 * count asm("r0") = reinterpret_cast<u32 *>(context + countOffset);
        asm("" : "+l"(count));
        register u32 size asm("r0") = *count;
        asm("" : "+l"(size), "+l"(countOffset));

        if (index < size)
        {
            register u32 limitOffset asm("r2") = countOffset;
            asm("" : "+l"(limitOffset));
            register u32 * limit asm("sl") = reinterpret_cast<u32 *>(limitOffset + context);
            asm("" : "+h"(limit));

            register u32 viewportOffset asm("r3") = 0xb2;
            asm("" : "+l"(viewportOffset));
            viewportOffset *= 8;
            asm("" : "+l"(viewportOffset));

            register i16 * viewport asm("sb") = reinterpret_cast<i16 *>(viewportOffset + context);
            asm("" : "+h"(viewport));
            register u32 cursorOffset asm("r0") = index * sizeof(FarmReportSpriteRow);
            asm("" : "+l"(cursorOffset));
            register u32 rowOffset asm("r2") = 0x163c;
            asm("" : "+l"(rowOffset));
            cursorOffset += rowOffset;
            asm("" : "+l"(cursorOffset));
            register FarmReportSpriteRow * row asm("r6");
            // Add the scaled row offset to the scene base address.
            asm("add %0, %1, %2" : "=l"(row) : "l"(cursorOffset), "l"(context));
            do
            {
                // These reads retain the Thumb register-offset sign extension.
                register u32 zeroY asm("r3") = 0;
                asm("" : "+l"(zeroY));
                register i32 yPosition asm("r1");
                // Load the current row's signed Y coordinate.
                asm("ldrsh %0, [%1, %2]" : "=l"(yPosition) : "l"(row), "l"(zeroY));
                register i16 * scrollBase asm("r2") = viewport;
                asm("" : "+l"(scrollBase));
                register u32 zeroScroll asm("r3") = 0;
                register i32 bottom asm("r0");
                // Load the signed scroll position for the clipping test.
                asm("ldrsh %0, [%1, %2]" : "=l"(bottom) : "l"(scrollBase), "l"(zeroScroll));
                if (yPosition <= bottom + 160)
                {
                    register FarmReportOam * oam asm("r4") = static_cast<FarmReportOam *>(HardwareContext_GetOamBuffer(*reinterpret_cast<void **>(context)));
                    asm("" : "+l"(oam));
                    register u32 zeroRow asm("r0") = 0;
                    register i32 y asm("r2");
                    // Sign-extend the row's Y coordinate before clipping.
                    asm("ldrsh %0, [%1, %2]" : "=l"(y) : "l"(row), "l"(zeroRow));
                    register i16 * scrollPtr asm("r1") = viewport;
                    asm("" : "+l"(scrollPtr));
                    register u32 zeroViewport asm("r3") = 0;
                    register i32 scrolledY asm("r0");
                    // Load the signed scroll position for the sprite coordinate.
                    asm("ldrsh %0, [%1, %2]" : "=l"(scrolledY) : "l"(scrollPtr), "l"(zeroViewport));
                    y -= scrolledY;

                    FarmReportSpriteAttributes returned = BuildFarmReportSpriteAttributes(row->tile, y, 5, 1, 1, 0, 0);
                    FarmReportSpriteAttributes * initialized = &returned;
                    register u32 used asm("r2") = oam->used;
                    asm("" : "+l"(used));
                    if (used < 128)
                    {
                        register u32 byteOffset asm("r1") = used * sizeof(FarmReportSpriteAttributes);
                        asm("" : "+l"(byteOffset));
                        byteOffset += 4;
                        asm("" : "+l"(byteOffset));
                        register FarmReportSpriteAttributes * slot asm("r1") = reinterpret_cast<FarmReportSpriteAttributes *>(reinterpret_cast<u8 *>(oam) + byteOffset);
                        asm("" : "+l"(slot));
                        slot->coordinate = returned.coordinate;
                        slot->tile = initialized->tile;
                        register u32 newCount asm("r0") = used + 1;
                        asm("" : "+l"(newCount));
                        oam->used = newCount;
                    }
                }
                ++row;
                asm("" : "+l"(row));
                register u32 step asm("r0") = 1;
                asm("" : "+l"(step));
                index += step;
                asm("" : "+h"(index));
                register u32 * length asm("r1") = limit;
                asm("" : "+l"(length));
                if (index >= *length)
                    break;
            } while (true);
        }
    }

    return true;
}
// Zero-pad this routine to the next word boundary.
asm(".pushsection .text.linkonce.after_childhood_memory.080E1A70,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_childhood_memory.080E1C70") bool DrawHarvestSpriteReportRows(u8 * scene)
{
    register u8 * context asm("r7");
    register u8 * display asm("r0") = scene;
    context = display;
    DrawFarmReportPanel(context);

    register u32 indexSeed asm("r0") = 0;
    asm("" : "+l"(indexSeed));
    register u32 index asm("r8") = indexSeed;
    asm("" : "+h"(index));
    register u32 rowsOffset asm("r1") = 0x2168;
    asm("" : "+l"(rowsOffset));
    register FarmReportSpriteRow * rows asm("r0") = reinterpret_cast<FarmReportSpriteRow *>(context + rowsOffset);
    asm("" : "+l"(rows));
    register u32 zero asm("r2") = 0;
    i32 initialY;
    // Load the first row's signed Y coordinate using a register offset.
    asm("ldrsh %0, [%1, %2]" : "=l"(initialY) : "l"(rows), "l"(zero));
    register i32 top asm("r0") = initialY + 48;
    asm("" : "+l"(top));

    register u32 scrollOffset asm("r3") = 0xb2;
    asm("" : "+l"(scrollOffset));
    scrollOffset *= 8;
    asm("" : "+l"(scrollOffset));

    register i16 * scroll asm("r1") = reinterpret_cast<i16 *>(context + scrollOffset);
    asm("" : "+l"(scroll));
    register u32 zeroThreshold asm("r2");
    register i32 scrollY asm("r1");
    // Load the signed scroll position and retain the zero offset.
    asm("mov %1, #0\n\tldrsh %0, [%2, %1]" : "=l"(scrollY), "=&l"(zeroThreshold) : "l"(scroll));
    if (top < scrollY)
    {
        register i32 threshold asm("r2") = scrollY;
        asm("" : "+l"(threshold));
        register u32 restartOffset asm("r3") = 0x2168;
        asm("" : "+l"(restartOffset));
        register FarmReportSpriteRow * cursor asm("r1") = reinterpret_cast<FarmReportSpriteRow *>(context + restartOffset);
        asm("" : "+l"(cursor));
        do
        {
            ++cursor;
            asm("" : "+l"(cursor));
            register u32 step asm("r0") = 1;
            asm("" : "+l"(step));
            index += step;
            asm("" : "+h"(index));
        } while (cursor->y + 48 < threshold);
    }
    register u32 countOffset asm("r1") = 0x2164;
    asm("" : "+l"(countOffset));
    register u32 * count asm("r0") = reinterpret_cast<u32 *>(context + countOffset);
    asm("" : "+l"(count));
    register u32 size asm("r0") = *count;
    asm("" : "+l"(size), "+l"(countOffset));
    if (index < size)
    {
        register u32 limitOffset asm("r2") = countOffset;
        asm("" : "+l"(limitOffset));
        register u32 * limit asm("sl") = reinterpret_cast<u32 *>(limitOffset + context);
        asm("" : "+h"(limit));

        register u32 viewportOffset asm("r3") = 0xb2;
        asm("" : "+l"(viewportOffset));
        viewportOffset *= 8;
        asm("" : "+l"(viewportOffset));

        register i16 * viewport asm("sb") = reinterpret_cast<i16 *>(viewportOffset + context);
        asm("" : "+h"(viewport));
        register u32 cursorOffset asm("r0") = index * sizeof(FarmReportSpriteRow);
        asm("" : "+l"(cursorOffset));
        register u32 rowOffset asm("r2") = 0x2168;
        asm("" : "+l"(rowOffset));
        cursorOffset += rowOffset;
        asm("" : "+l"(cursorOffset));
        register FarmReportSpriteRow * row asm("r5");
        // Add the scaled row offset to the scene base address.
        asm("add %0, %1, %2" : "=l"(row) : "l"(cursorOffset), "l"(context));
        do
        {
            register u32 zeroY asm("r3") = 0;
            asm("" : "+l"(zeroY));
            register i32 yPosition asm("r1");
            // Load the current row's signed Y coordinate.
            asm("ldrsh %0, [%1, %2]" : "=l"(yPosition) : "l"(row), "l"(zeroY));
            register i16 * scrollBase asm("r2") = viewport;
            asm("" : "+l"(scrollBase));
            register u32 zeroScroll asm("r3") = 0;
            register i32 bottom asm("r0");
            // Load the signed scroll position for the clipping test.
            asm("ldrsh %0, [%1, %2]" : "=l"(bottom) : "l"(scrollBase), "l"(zeroScroll));
            if (yPosition <= bottom + 160)
            {
                register FarmReportOam * oam asm("r4") = static_cast<FarmReportOam *>(HardwareContext_GetOamBuffer(*reinterpret_cast<void **>(context)));
                asm("" : "+l"(oam));
                register u32 zeroRow asm("r0") = 0;
                register i32 y asm("r2");
                // Sign-extend the row's Y coordinate before clipping.
                asm("ldrsh %0, [%1, %2]" : "=l"(y) : "l"(row), "l"(zeroRow));
                register i16 * scrollPtr asm("r1") = viewport;
                asm("" : "+l"(scrollPtr));
                register u32 zeroViewport asm("r3") = 0;
                register i32 scrolledY asm("r0");
                // Load the signed scroll position for the sprite coordinate.
                asm("ldrsh %0, [%1, %2]" : "=l"(scrolledY) : "l"(scrollPtr), "l"(zeroViewport));
                y -= scrolledY;
                FarmReportSpriteAttributes returned = BuildFarmReportSpriteAttributes(row->tile, y, 5, 1, 1, 0, 0);
                FarmReportSpriteAttributes * initialized = &returned;
                register u32 used asm("r2") = oam->used;
                asm("" : "+l"(used));
                if (used < 128)
                {
                    register u32 byteOffset asm("r1") = used * sizeof(FarmReportSpriteAttributes);
                    asm("" : "+l"(byteOffset));
                    byteOffset += 4;
                    asm("" : "+l"(byteOffset));
                    register FarmReportSpriteAttributes * slot asm("r1") = reinterpret_cast<FarmReportSpriteAttributes *>(reinterpret_cast<u8 *>(oam) + byteOffset);
                    asm("" : "+l"(slot));
                    slot->coordinate = returned.coordinate;
                    slot->tile = initialized->tile;
                    register u32 newCount asm("r0") = used + 1;
                    asm("" : "+l"(newCount));
                    oam->used = newCount;
                }
            }
            ++row;
            asm("" : "+l"(row));
            register u32 step asm("r0") = 1;
            asm("" : "+l"(step));
            index += step;
            asm("" : "+h"(index));
            register u32 * length asm("r1") = limit;
            asm("" : "+l"(length));
            if (index >= *length)
                break;
        } while (true);
    }

    register unsigned long long savedRegisters asm("r6");
    asm volatile("" : "=l"(savedRegisters));
    return true;
}
// Zero-pad this routine to the next word boundary.
asm(".pushsection .text.linkonce.after_childhood_memory.080E1C70,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC void DestroyFarmReportTask(void *, u32) asm("func_08075DEC");

EC SECTION(".text.linkonce.after_farm_report.080E1E28") void DestroyFarmReportSceneResources(u8 * owner, u32 flags)
{

    register u8 * scene asm("r5") = owner;
    register u32 destructionFlags asm("r9") = flags;
    asm("" : "+l"(scene), "+h"(destructionFlags));
    register u32 resourceOffset asm("r1") = 0x4120;
    asm("" : "+l"(resourceOffset));
    register u8 * resourceStart asm("r0") = scene + resourceOffset;
    asm("" : "+l"(resourceStart));
    if (resourceStart)
    {
        resourceOffset += 0x50;
        asm("" : "+l"(resourceOffset));
        u8 * resource = scene + resourceOffset;
        if (resourceStart != resource)
        {
            u8 * first = scene + 0x4120;
            asm("" : "+l"(first));
            do
            {
                resource -= 8;
                ReleaseOwnedResource(reinterpret_cast<TileResource *>(resource));
            } while (first != resource);
        }
    }
    register u32 tileOffset asm("r1") = 0x40D0;
    asm("" : "+l"(tileOffset));
    register u8 * tileStart asm("r0") = scene + tileOffset;
    asm("" : "+l"(tileStart));
    u8 * firstDrawCommand = scene + 0x3FA8;
    register u32 rowOffset asm("r1") = 0x3EA4;
    asm("" : "+l"(rowOffset));
    register u8 * firstRow asm("r8") = rowOffset + scene;
    asm("" : "+l"(firstDrawCommand), "+h"(firstRow));
    if (tileStart)
    {
        u8 * tile = scene + 0x4120;
        if (tileStart != tile)
        {
            u8 * first = scene + 0x40D0;
            asm("" : "+l"(first));
            do
            {
                tile -= 8;
                ReleaseTileResource(reinterpret_cast<TileResource *>(tile));
            } while (first != tile);
        }
    }
    ReleaseOwnedResource(reinterpret_cast<TileResource *>(scene + 0x40C8));
    ReleaseTileResource(reinterpret_cast<TileResource *>(scene + 0x40C0));
    ReleaseOwnedResource(reinterpret_cast<TileResource *>(scene + 0x40B8));
    ReleaseTileResource(reinterpret_cast<TileResource *>(scene + 0x40B0));
    u8 * commandVector = scene + 0x3FA4;
    u8 * lastCommand = commandVector + 4 + *reinterpret_cast<u32 *>(commandVector) * 12;
    for (u8 * command = firstDrawCommand; command != lastCommand; command += 12)
        asm("" : "+l"(command));
    u8 * rowVector = scene + 0x3EA0;
    u8 * lastRow = rowVector + 4 + *reinterpret_cast<u32 *>(rowVector) * 16;
    for (u8 * row = firstRow; row != lastRow; row += 16)
        asm("" : "+l"(row));
    DestroyMessageWindow(scene + 0x134, 2);
    *reinterpret_cast<void const **>(scene + 0x54) = vtable_unk_080E5A28;
    *reinterpret_cast<void const **>(scene + 0x24) = vtable_unk_080E5A28;
    register u8 * panelPointer asm("r0") = *reinterpret_cast<u8 **>(scene + 0x1C);
    asm("" : "+l"(panelPointer));
    if (panelPointer)
    {
        register u8 * panel asm("r4") = panelPointer;
        DestroyFarmReportTask(panel + 0x28, 2);
        register u8 ** rows asm("r0") = reinterpret_cast<u8 **>(panel + 0x18);
        asm("" : "+l"(rows));
        register u8 * lastRow asm("r2") = rows[1];
        asm("" : "+l"(lastRow));
        for (u8 * row = *reinterpret_cast<u8 **>(panel + 0x18); row != lastRow; row += 64)
            asm("" : "+l"(row));
        register u8 * data asm("r0") = rows[0];
        if (data)
            free(data);
        __builtin_delete(panel);
    }
    void * child = *reinterpret_cast<void **>(scene + 8);
    if (child)
        (*reinterpret_cast<ResourceDestroy **>(child))[2](child, 3);
    HardwareContext_Destroy(scene, destructionFlags);
}
// Zero-pad this routine to the next word boundary.
asm(".pushsection .text.linkonce.after_farm_report.080E1E28,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_farm_report.080E1FAC") void DestroyFarmReportWindowResourcePairs(u8 * panel, u32 flags)
{
    TileResource * resource = reinterpret_cast<TileResource *>(panel + 0x30);
    ReleaseOwnedResource(resource);
    --resource;
    ReleaseTileResource(resource);
    --resource;
    ReleaseOwnedResource(resource);
    --resource;
    ReleaseTileResource(resource);
    void * window = *reinterpret_cast<void **>(panel + 0xC);
    if (window)
        DestroyMessageWindow(window, 3);
    HardwareContext_Destroy(panel, flags);
}
asm(".pushsection .text.linkonce.after_farm_report.080E1FAC,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_farm_report.080E2018") void DestroyFarmReportBufferScene(u8 * report, u32 destructionFlags)
{
    register u8 * scene asm("r5") = report;
    u32 flags = destructionFlags;
    asm("" : "+l"(scene), "+l"(flags));
    register u8 * first asm("r0") = report + 0xE0;
    asm("" : "+l"(first));
    if (first)
    {
        u8 * cursor = scene + 0x1A0;
        if (first != cursor)
        {
            register u8 * start asm("r6") = first;
            asm("" : "+l"(start));
            do
            {
                cursor -= 0x30;
                DestroyFarmReportBuffers(cursor, 0);
            } while (start != cursor);
        }
    }
    FarmReportRecords * records = reinterpret_cast<FarmReportRecords *>(scene + 0xD0);
    FarmReportRecord * end = records->end;
    FarmReportRecord * cursor = records->begin;
    void const ** vtable = reinterpret_cast<void const **>(scene + 0xA0);
    void * tiles = scene + 0x18;
    asm("" : "+l"(vtable), "+l"(tiles));
    while (cursor != end)
        ++cursor;
    if (records->begin)
        free(records->begin);
    *vtable = vtable_unk_080E5A28;
    *reinterpret_cast<void const **>(scene + 0x20) = vtable_unk_080E5A28;
    DestroyFarmReportTileState(tiles, 2);
    void * child = *reinterpret_cast<void **>(scene + 0xC);
    if (child)
        (*reinterpret_cast<ResourceDestroy **>(child))[2](child, 3);
    HardwareContext_Destroy(scene, flags);
}
asm(".pushsection .text.linkonce.after_farm_report.080E2018,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_farm_report.080E2094") TileResource * InitializeFarmReportResourceSlots(TileResource * slots)
{
    volatile u32 scratch[3];
    register TileResource * base asm("r2") = slots;
    asm("" : "+l"(base));
    register u32 noHandle asm("r0") = 0;
    asm("" : "+l"(noHandle));
    base[0].owner = noHandle;
    base[0].handle = noHandle;
    TileResource * cursor = base + 1;
    cursor->handle = noHandle;
    ++cursor;
    base[2].owner = noHandle;
    cursor->handle = noHandle;
    ++cursor;
    cursor->handle = noHandle;
    ++cursor;
    base[4].owner = noHandle;
    cursor->handle = noHandle;
    ++cursor;
    asm("" : "+l"(cursor));
    cursor->handle = noHandle;
    return base;
}
asm(".pushsection .text.linkonce.after_farm_report.080E2094,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_farm_report.080E2390") MenuResourceInsertResult * InsertUniqueFarmReportResource(MenuResourceInsertResult * output, MenuResourceIndex * index, MenuResourceKey const * value)
{
    register MenuResourceInsertResult * result asm("r6") = output;
    register MenuResourceIndex * tree asm("r8") = index;
    MenuResourceKey const * item = value;
    asm("" : "+l"(result), "+h"(tree), "+l"(item));
    MenuResourceNode * parent = index->header;
    MenuResourceNode * hint = parent->parent;
    u32 less = 1;
    if (hint)
    {
        u32 key = item->index;
        do
        {
            parent = hint;
            u32 before = 0;
            asm("" : "+l"(before));
            if (key < parent->item.index)
                before = 1;
            less = before;
            asm("" : "+l"(less));
            hint = less ? parent->left : parent->right;
        } while (hint);
    }
    struct InsertFrame
    {
        MenuResourceKey const * key;
        u32 forceRight;
        MenuResourceNode * previous;
        MenuResourceNode * firstOrInserted;
        MenuResourceNode * insertedAtStart;
    };
    InsertFrame frame;
    frame.previous = parent;
    MenuResourceNode * insertedNode;
    register u8 inserted asm("r1");
    register u32 precedes asm("r0");
    register MenuResourceNode * predecessor asm("r2");
    asm("" : "+m"(frame.previous));
    if (less)
    {
        register MenuResourceIndex * currentIndex asm("r1") = tree;
        asm("" : "+l"(currentIndex));
        frame.firstOrInserted = currentIndex->header->left;
        asm("" : : "m"(frame.firstOrInserted));
        u32 isFirst = 0;
        asm("" : "+l"(isFirst));
        if (parent == frame.firstOrInserted)
            isFirst = 1;
        if (isFirst)
        {
            {
                register MenuResourceKey const * key asm("r7") = item;
                asm("" : "+l"(key));
                register MenuResourceKey const * keyForCall asm("r7") = key;
                register MenuResourceNode * hintForCall asm("r5") = hint;
                register MenuResourceNode * parentForCall asm("r4") = parent;
                // Pass the key and forceRight flag on the stack; return the leftmost node in insertedAtStart.
                asm volatile("str %0, [sp]\n\tmov r0, #0\n\tstr r0, [sp, #4]\n\tadd r0, sp, #16\n\tmov r1, %1\n\tadd r2, %2, #0\n\tadd r3, %3, #0\n\tbl InsertFarmReportResourceNode"
                    :
                    : "l"(keyForCall), "h"(tree), "l"(hintForCall), "l"(parentForCall)
                    : "r0", "r1", "r2", "r3", "lr", "cc", "memory");
                asm("" : "=m"(frame.insertedAtStart));
            }
            inserted = true;
            asm("" : "+l"(inserted));
            insertedNode = frame.insertedAtStart;
            goto setResult;
        }
        frame.previous = RetreatMenuResourceIndex(parent);
    }
    {
        predecessor = frame.previous;
        asm("" : "+l"(predecessor));
        register u32 before asm("r3") = 0;
        asm("" : "+l"(before));
        u32 predecessorIndex = predecessor->item.index;
        register u32 itemIndex asm("r0") = item->index;
        asm("" : "+l"(itemIndex) : "l"(predecessorIndex));
        if (predecessorIndex < itemIndex)
            before = 1;
        precedes = before;
        asm("" : "+l"(precedes), "+l"(predecessor));
    }
    if (precedes)
    {
        {
            register MenuResourceKey const * keyForCall asm("r7") = item;
            register MenuResourceNode * hintForCall asm("r5") = hint;
            register MenuResourceNode * parentForCall asm("r4") = parent;
            // Pass the key and forceRight flag on the stack; return the new node in firstOrInserted.
            asm volatile("str %0, [sp]\n\tmov r0, #0\n\tstr r0, [sp, #4]\n\tadd r0, sp, #12\n\tmov r1, %1\n\tadd r2, %2, #0\n\tadd r3, %3, #0\n\tbl InsertFarmReportResourceNode"
                :
                : "l"(keyForCall), "h"(tree), "l"(hintForCall), "l"(parentForCall)
                : "r0", "r1", "r2", "r3", "lr", "cc", "memory");
            asm("" : "=m"(frame.firstOrInserted));
        }
        inserted = true;
        asm("" : "+l"(inserted));
        insertedNode = frame.firstOrInserted;
    setResult:
        result->node = insertedNode;
        result->inserted = inserted;
    }
    else
    {
        result->node = predecessor;
        result->inserted = precedes;
    }
    return result;
}
// Zero-pad this routine to the next word boundary.
asm(".pushsection .text.linkonce.after_farm_report.080E2390,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_farm_report.080E28BC") MenuResourceInsertResult * InsertUniqueFarmReportDetailResource(MenuResourceInsertResult * output, MenuResourceIndex * index, MenuResourceKey const * value)
{
    register MenuResourceInsertResult * result asm("r6") = output;
    register MenuResourceIndex * tree asm("r8") = index;
    MenuResourceKey const * item = value;
    asm("" : "+l"(result), "+h"(tree), "+l"(item));
    MenuResourceNode * parent = index->header;
    MenuResourceNode * hint = parent->parent;
    u32 less = 1;
    if (hint)
    {
        u32 key = item->index;
        do
        {
            parent = hint;
            u32 before = 0;
            asm("" : "+l"(before));
            if (key < parent->item.index)
                before = 1;
            less = before;
            asm("" : "+l"(less));
            hint = less ? parent->left : parent->right;
        } while (hint);
    }
    struct InsertFrame
    {
        MenuResourceKey const * key;
        u32 forceRight;
        MenuResourceNode * previous;
        MenuResourceNode * firstOrInserted;
        MenuResourceNode * insertedAtStart;
    };
    InsertFrame frame;
    frame.previous = parent;
    MenuResourceNode * insertedNode;
    register u8 inserted asm("r1");
    register u32 precedes asm("r0");
    register MenuResourceNode * predecessor asm("r2");
    asm("" : "+m"(frame.previous));
    if (less)
    {
        register MenuResourceIndex * currentIndex asm("r1") = tree;
        asm("" : "+l"(currentIndex));
        frame.firstOrInserted = currentIndex->header->left;
        asm("" : : "m"(frame.firstOrInserted));
        u32 isFirst = 0;
        asm("" : "+l"(isFirst));
        if (parent == frame.firstOrInserted)
            isFirst = 1;
        if (isFirst)
        {
            {
                register MenuResourceKey const * key asm("r7") = item;
                asm("" : "+l"(key));
                register MenuResourceKey const * keyForCall asm("r7") = key;
                register MenuResourceNode * hintForCall asm("r5") = hint;
                register MenuResourceNode * parentForCall asm("r4") = parent;
                // Pass the key and forceRight flag on the stack; return the leftmost node in insertedAtStart.
                asm volatile("str %0, [sp]\n\tmov r0, #0\n\tstr r0, [sp, #4]\n\tadd r0, sp, #16\n\tmov r1, %1\n\tadd r2, %2, #0\n\tadd r3, %3, #0\n\tbl InsertFarmReportDetailResourceNode"
                    :
                    : "l"(keyForCall), "h"(tree), "l"(hintForCall), "l"(parentForCall)
                    : "r0", "r1", "r2", "r3", "lr", "cc", "memory");
                asm("" : "=m"(frame.insertedAtStart));
            }
            inserted = true;
            asm("" : "+l"(inserted));
            insertedNode = frame.insertedAtStart;
            goto setResult;
        }
        frame.previous = RetreatMenuResourceIndex(parent);
    }
    {
        predecessor = frame.previous;
        asm("" : "+l"(predecessor));
        register u32 before asm("r3") = 0;
        asm("" : "+l"(before));
        u32 predecessorIndex = predecessor->item.index;
        register u32 itemIndex asm("r0") = item->index;
        asm("" : "+l"(itemIndex) : "l"(predecessorIndex));
        if (predecessorIndex < itemIndex)
            before = 1;
        precedes = before;
        asm("" : "+l"(precedes), "+l"(predecessor));
    }
    if (precedes)
    {
        {
            register MenuResourceKey const * keyForCall asm("r7") = item;
            register MenuResourceNode * hintForCall asm("r5") = hint;
            register MenuResourceNode * parentForCall asm("r4") = parent;
            // Pass the key and forceRight flag on the stack; return the new node in firstOrInserted.
            asm volatile("str %0, [sp]\n\tmov r0, #0\n\tstr r0, [sp, #4]\n\tadd r0, sp, #12\n\tmov r1, %1\n\tadd r2, %2, #0\n\tadd r3, %3, #0\n\tbl InsertFarmReportDetailResourceNode"
                :
                : "l"(keyForCall), "h"(tree), "l"(hintForCall), "l"(parentForCall)
                : "r0", "r1", "r2", "r3", "lr", "cc", "memory");
            asm("" : "=m"(frame.firstOrInserted));
        }
        inserted = true;
        asm("" : "+l"(inserted));
        insertedNode = frame.firstOrInserted;
    setResult:
        result->node = insertedNode;
        result->inserted = inserted;
    }
    else
    {
        result->node = predecessor;
        result->inserted = precedes;
    }
    return result;
}
// Zero-pad this routine to the next word boundary.
asm(".pushsection .text.linkonce.after_farm_report.080E28BC,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_farm_report.080E4304") MenuResourceInsertResult * InsertUniqueMapTileCacheResource(MenuResourceInsertResult * output, MenuResourceIndex * index, MenuResourceKey const * value)
{
    register MenuResourceInsertResult * result asm("r6") = output;
    register MenuResourceIndex * tree asm("r8") = index;
    MenuResourceKey const * item = value;
    asm("" : "+l"(result), "+h"(tree), "+l"(item));
    MenuResourceNode * parent = index->header;
    MenuResourceNode * hint = parent->parent;
    u32 less = 1;
    if (hint)
    {
        u32 key = item->index;
        do
        {
            parent = hint;
            u32 before = 0;
            asm("" : "+l"(before));
            if (static_cast<i32>(key) < static_cast<i32>(parent->item.index))
                before = 1;
            less = before;
            asm("" : "+l"(less));
            hint = less ? parent->left : parent->right;
        } while (hint);
    }
    struct InsertFrame
    {
        MenuResourceKey const * key;
        u32 forceRight;
        MenuResourceNode * previous;
        MenuResourceNode * firstOrInserted;
        MenuResourceNode * insertedAtStart;
    };
    InsertFrame frame;
    frame.previous = parent;
    MenuResourceNode * insertedNode;
    register u8 inserted asm("r1");
    register u32 precedes asm("r0");
    register MenuResourceNode * predecessor asm("r2");
    asm("" : "+m"(frame.previous));
    if (less)
    {
        register MenuResourceIndex * currentIndex asm("r1") = tree;
        asm("" : "+l"(currentIndex));
        frame.firstOrInserted = currentIndex->header->left;
        asm("" : : "m"(frame.firstOrInserted));
        u32 isFirst = 0;
        asm("" : "+l"(isFirst));
        if (parent == frame.firstOrInserted)
            isFirst = 1;
        if (isFirst)
        {
            {
                register MenuResourceKey const * key asm("r7") = item;
                asm("" : "+l"(key));
                register MenuResourceKey const * keyForCall asm("r7") = key;
                register MenuResourceNode * hintForCall asm("r5") = hint;
                register MenuResourceNode * parentForCall asm("r4") = parent;
                // Pass the key and forceRight flag on the stack; return the leftmost node in insertedAtStart.
                asm volatile("str %0, [sp]\n\tmov r0, #0\n\tstr r0, [sp, #4]\n\tadd r0, sp, #16\n\tmov r1, %1\n\tadd r2, %2, #0\n\tadd r3, %3, #0\n\tbl InsertSelectionMenuResourceNode"
                    :
                    : "l"(keyForCall), "h"(tree), "l"(hintForCall), "l"(parentForCall)
                    : "r0", "r1", "r2", "r3", "lr", "cc", "memory");
                asm("" : "=m"(frame.insertedAtStart));
            }
            inserted = true;
            asm("" : "+l"(inserted));
            insertedNode = frame.insertedAtStart;
            goto setResult;
        }
        frame.previous = RetreatMenuResourceIndex(parent);
    }
    {
        predecessor = frame.previous;
        asm("" : "+l"(predecessor));
        register u32 before asm("r3") = 0;
        asm("" : "+l"(before));
        u32 predecessorIndex = predecessor->item.index;
        register u32 itemIndex asm("r0") = item->index;
        asm("" : "+l"(itemIndex) : "l"(predecessorIndex));
        if (static_cast<i32>(predecessorIndex) < static_cast<i32>(itemIndex))
            before = 1;
        precedes = before;
        asm("" : "+l"(precedes), "+l"(predecessor));
    }
    if (precedes)
    {
        {
            register MenuResourceKey const * keyForCall asm("r7") = item;
            register MenuResourceNode * hintForCall asm("r5") = hint;
            register MenuResourceNode * parentForCall asm("r4") = parent;
            // Pass the key and forceRight flag on the stack; return the new node in firstOrInserted.
            asm volatile("str %0, [sp]\n\tmov r0, #0\n\tstr r0, [sp, #4]\n\tadd r0, sp, #12\n\tmov r1, %1\n\tadd r2, %2, #0\n\tadd r3, %3, #0\n\tbl InsertSelectionMenuResourceNode"
                :
                : "l"(keyForCall), "h"(tree), "l"(hintForCall), "l"(parentForCall)
                : "r0", "r1", "r2", "r3", "lr", "cc", "memory");
            asm("" : "=m"(frame.firstOrInserted));
        }
        inserted = true;
        asm("" : "+l"(inserted));
        insertedNode = frame.firstOrInserted;
    setResult:
        result->node = insertedNode;
        result->inserted = inserted;
    }
    else
    {
        result->node = predecessor;
        result->inserted = precedes;
    }
    return result;
}
// Zero-pad this routine to the next word boundary.
asm(".pushsection .text.linkonce.after_farm_report.080E4304,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_farm_report.080E55B0") MenuResourceInsertResult * InsertUniqueScanlineMenuResource(MenuResourceInsertResult * output, MenuResourceIndex * index, MenuResourceKey const * value)
{
    register MenuResourceInsertResult * result asm("r6") = output;
    register MenuResourceIndex * tree asm("r8") = index;
    MenuResourceKey const * item = value;
    asm("" : "+l"(result), "+h"(tree), "+l"(item));
    MenuResourceNode * parent = index->header;
    MenuResourceNode * hint = parent->parent;
    u32 less = 1;
    if (hint)
    {
        u32 key = item->index;
        do
        {
            parent = hint;
            u32 before = 0;
            asm("" : "+l"(before));
            if (key < parent->item.index)
                before = 1;
            less = before;
            asm("" : "+l"(less));
            hint = less ? parent->left : parent->right;
        } while (hint);
    }
    struct InsertFrame
    {
        MenuResourceKey const * key;
        u32 forceRight;
        MenuResourceNode * previous;
        MenuResourceNode * firstOrInserted;
        MenuResourceNode * insertedAtStart;
    };
    InsertFrame frame;
    frame.previous = parent;
    MenuResourceNode * insertedNode;
    register u8 inserted asm("r1");
    register u32 precedes asm("r0");
    register MenuResourceNode * predecessor asm("r2");
    asm("" : "+m"(frame.previous));
    if (less)
    {
        register MenuResourceIndex * currentIndex asm("r1") = tree;
        asm("" : "+l"(currentIndex));
        frame.firstOrInserted = currentIndex->header->left;
        asm("" : : "m"(frame.firstOrInserted));
        u32 isFirst = 0;
        asm("" : "+l"(isFirst));
        if (parent == frame.firstOrInserted)
            isFirst = 1;
        if (isFirst)
        {
            {
                register MenuResourceKey const * key asm("r7") = item;
                asm("" : "+l"(key));
                register MenuResourceKey const * keyForCall asm("r7") = key;
                register MenuResourceNode * hintForCall asm("r5") = hint;
                register MenuResourceNode * parentForCall asm("r4") = parent;
                // Pass the key and forceRight flag on the stack; return the leftmost node in insertedAtStart.
                asm volatile("str %0, [sp]\n\tmov r0, #0\n\tstr r0, [sp, #4]\n\tadd r0, sp, #16\n\tmov r1, %1\n\tadd r2, %2, #0\n\tadd r3, %3, #0\n\tbl InsertScanlineMenuResourceNode"
                    :
                    : "l"(keyForCall), "h"(tree), "l"(hintForCall), "l"(parentForCall)
                    : "r0", "r1", "r2", "r3", "lr", "cc", "memory");
                asm("" : "=m"(frame.insertedAtStart));
            }
            inserted = true;
            asm("" : "+l"(inserted));
            insertedNode = frame.insertedAtStart;
            goto setResult;
        }
        frame.previous = RetreatMenuResourceIndex(parent);
    }
    {
        predecessor = frame.previous;
        asm("" : "+l"(predecessor));
        register u32 before asm("r3") = 0;
        asm("" : "+l"(before));
        u32 predecessorIndex = predecessor->item.index;
        register u32 itemIndex asm("r0") = item->index;
        asm("" : "+l"(itemIndex) : "l"(predecessorIndex));
        if (predecessorIndex < itemIndex)
            before = 1;
        precedes = before;
        asm("" : "+l"(precedes), "+l"(predecessor));
    }
    if (precedes)
    {
        {
            register MenuResourceKey const * keyForCall asm("r7") = item;
            register MenuResourceNode * hintForCall asm("r5") = hint;
            register MenuResourceNode * parentForCall asm("r4") = parent;
            // Pass the key and forceRight flag on the stack; return the new node in firstOrInserted.
            asm volatile("str %0, [sp]\n\tmov r0, #0\n\tstr r0, [sp, #4]\n\tadd r0, sp, #12\n\tmov r1, %1\n\tadd r2, %2, #0\n\tadd r3, %3, #0\n\tbl InsertScanlineMenuResourceNode"
                :
                : "l"(keyForCall), "h"(tree), "l"(hintForCall), "l"(parentForCall)
                : "r0", "r1", "r2", "r3", "lr", "cc", "memory");
            asm("" : "=m"(frame.firstOrInserted));
        }
        inserted = true;
        asm("" : "+l"(inserted));
        insertedNode = frame.firstOrInserted;
    setResult:
        result->node = insertedNode;
        result->inserted = inserted;
    }
    else
    {
        result->node = predecessor;
        result->inserted = precedes;
    }
    return result;
}
// Zero-pad this routine to the next word boundary.
asm(".pushsection .text.linkonce.after_farm_report.080E55B0,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_farm_report.080E2294") MenuResourceNode ** InsertFarmReportResourceNode(MenuResourceNode ** result, MenuResourceIndex * tree, MenuResourceNode * hint, MenuResourceNode * position, MenuResourceKey const * input, u32 forceRight)
{
    register MenuResourceKey const * item asm("r4") = input;
    asm("" : "+l"(item));
    register MenuResourceNode * parent asm("r5") = position;
    asm("" : "+l"(parent));
    MenuResourceNode * node;
    bool less = false;
    if (parent == tree->header)
        goto insertLeft;
    if (forceRight)
        goto insertRight;
    if (hint)
        goto insertLeft;
    asm("" : "+l"(less));
    if (item->index < parent->item.index)
        less = true;
    if (less)
    {
    insertLeft:
        register MenuResourceNode * allocated asm("r2") = static_cast<MenuResourceNode *>(malloc(sizeof(MenuResourceNode)));
        asm("" : "+l"(allocated));
        if (!allocated)
            allocated = static_cast<MenuResourceNode *>(RetryAllocationWithFailureHandler(sizeof(MenuResourceNode)));
        register MenuResourceKey * value asm("r1") = &allocated->item;
        asm("" : "+l"(value));
        if (value)
        {
            allocated->item.index = item->index;
            value->resource = item->resource;
        }
        node = allocated;
        parent->left = node;
        if (parent == tree->header)
        {
            parent->parent = node;
            tree->header->right = node;
        }
        else if (parent == tree->header->left)
            tree->header->left = node;
    }
    else
    {
    insertRight:
        register MenuResourceNode * allocated asm("r2") = static_cast<MenuResourceNode *>(malloc(sizeof(MenuResourceNode)));
        asm("" : "+l"(allocated));
        if (!allocated)
            allocated = static_cast<MenuResourceNode *>(RetryAllocationWithFailureHandler(sizeof(MenuResourceNode)));
        register MenuResourceKey * value asm("r1") = &allocated->item;
        asm("" : "+l"(value));
        if (value)
        {
            allocated->item.index = item->index;
            value->resource = item->resource;
        }
        node = allocated;
        parent->right = node;
        if (parent == tree->header->right)
            tree->header->right = node;
    }
    node->parent = parent;
    node->left = 0;
    node->right = 0;
    RebalanceMenuResourceIndex(node, &tree->header->parent);
    ++tree->size;
    *result = node;
    return result;
}
asm(".pushsection .text.linkonce.after_farm_report.080E2294,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_farm_report.080E27FC") MenuResourceNode ** InsertFarmReportDetailResourceNode(MenuResourceNode ** result, MenuResourceIndex * tree, MenuResourceNode * hint, MenuResourceNode * position, MenuResourceKey const * input, u32 forceRight)
{
    register MenuResourceKey const * item asm("r4") = input;
    asm("" : "+l"(item));
    register MenuResourceNode * parent asm("r5") = position;
    asm("" : "+l"(parent));
    MenuResourceNode * node;
    bool less = false;
    if (parent == tree->header)
        goto insertLeft;
    if (forceRight)
        goto insertRight;
    if (hint)
        goto insertLeft;
    asm("" : "+l"(less));
    if (item->index < parent->item.index)
        less = true;
    if (less)
    {
    insertLeft:
        register MenuResourceNode * allocated asm("r2") = static_cast<MenuResourceNode *>(malloc(sizeof(MenuResourceNode)));
        asm("" : "+l"(allocated));
        if (!allocated)
            allocated = static_cast<MenuResourceNode *>(RetryAllocationWithFailureHandler(sizeof(MenuResourceNode)));
        register MenuResourceKey * value asm("r1") = &allocated->item;
        asm("" : "+l"(value));
        if (value)
        {
            allocated->item.index = item->index;
            value->resource = item->resource;
        }
        node = allocated;
        parent->left = node;
        if (parent == tree->header)
        {
            parent->parent = node;
            tree->header->right = node;
        }
        else if (parent == tree->header->left)
            tree->header->left = node;
    }
    else
    {
    insertRight:
        register MenuResourceNode * allocated asm("r2") = static_cast<MenuResourceNode *>(malloc(sizeof(MenuResourceNode)));
        asm("" : "+l"(allocated));
        if (!allocated)
            allocated = static_cast<MenuResourceNode *>(RetryAllocationWithFailureHandler(sizeof(MenuResourceNode)));
        register MenuResourceKey * value asm("r1") = &allocated->item;
        asm("" : "+l"(value));
        if (value)
        {
            allocated->item.index = item->index;
            value->resource = item->resource;
        }
        node = allocated;
        parent->right = node;
        if (parent == tree->header->right)
            tree->header->right = node;
    }
    node->parent = parent;
    node->left = 0;
    node->right = 0;
    RebalanceMenuResourceIndex(node, &tree->header->parent);
    ++tree->size;
    *result = node;
    return result;
}
asm(".pushsection .text.linkonce.after_farm_report.080E27FC,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_farm_report.080E2DC8") u8 * InitializeFarmReportTileAndResourceIndexes(u8 * report)
{
    volatile u32 scratch[4];
    TileHeapOwner_Initialize(reinterpret_cast<TileResource *>(report));
    InitializeEmptyResourceIndex(reinterpret_cast<MenuResourceIndex *>(report + 4));
    ResourceHandles_Initialize(reinterpret_cast<TileResource *>(report + 0x14));
    InitializeEmptyResourceIndex(reinterpret_cast<MenuResourceIndex *>(report + 0x18));
    return report;
}
asm(".pushsection .text.linkonce.after_farm_report.080E2DC8,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_farm_report.080E32E8") void DestroyFarmReportClockAndIndexScene(u8 * report, u32 destructionFlags)
{
    register u8 * scene asm("r5") = report;
    register u32 flags asm("r8") = destructionFlags;
    asm("" : "+l"(scene), "+h"(flags));
    MenuResourceIndex * menuIndex = reinterpret_cast<MenuResourceIndex *>(scene + 0x1DC);
    if (menuIndex->size)
    {
        DestroyFarmReportIndexSubtree(menuIndex, menuIndex->header->parent);
        menuIndex->header->left = menuIndex->header;
        menuIndex->header->parent = 0;
        menuIndex->header->right = menuIndex->header;
        menuIndex->size = 0;
    }
    if (menuIndex->header)
        free(menuIndex->header);
    FarmReportRecords * records = reinterpret_cast<FarmReportRecords *>(scene + 0x1CC);
    FarmReportRecord * end = records->end;
    FarmReportRecord * cursor = records->begin;
    void * tiles = scene + 0x20;
    void * clock = scene + 0x1C;
    void * message = scene + 0x18;
    asm("" : "+l"(tiles), "+l"(clock), "+l"(message));
    while (cursor != end)
        ++cursor;
    if (records->begin)
        free(records->begin);
    *reinterpret_cast<void const **>(scene + 0x19C) = vtable_unk_080E5A28;
    *reinterpret_cast<void const **>(scene + 0x28) = vtable_unk_080E5A28;
    DestroyFarmReportTileState(tiles, 2);
    DestroyClockDisplay(clock, 2);
    DestroyMessageWindow(message, 2);
    void * child = *reinterpret_cast<void **>(scene + 0xC);
    if (child)
        (*reinterpret_cast<ResourceDestroy **>(child))[2](child, 3);
    HardwareContext_Destroy(scene, flags);
}
asm(".pushsection .text.linkonce.after_farm_report.080E32E8,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_farm_report.080E3398") u32 * FindWordLowerBound(u32 * begin, u32 * end, u32 const * value)
{
    register u32 * first asm("r6") = begin;
    u32 const * key = value;
    asm("" : "+l"(first), "+l"(key));
    register i32 length asm("r3") = end - first;
    testLength:
    asm("" : "+l"(length));
    if (length > 0)
    {
        register i32 half asm("r2") = length >> 1;
        asm("" : "+l"(half));
        register i32 byteOffset asm("r0") = half * sizeof(u32);
        asm("" : "+l"(byteOffset));
        register u32 * middle asm("r4") = reinterpret_cast<u32 *>(reinterpret_cast<u8 *>(first) + byteOffset);
        asm("" : "+l"(middle));

        register u32 before asm("r5") = 0;
        asm("" : "+l"(before) : );
        if (*middle < *static_cast<u32 const volatile *>(key))
            before = 1;
        if (before)
        {
            first = middle + 1;
            register i32 remainder asm("r0") = length - half;
            asm("" : "+l"(remainder));
            length = remainder - 1;
            goto testLength;
        }
        else
            length = half;
        goto testLength;
    }
    return first;
}
asm(".pushsection .text.linkonce.after_farm_report.080E3398,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_farm_report.080E3504") void DestroyPagedPanelWithOwnedDrawCommands(u8 * data, u32 destructionFlags)
{
    register u8 * panel asm("r6") = data;
    u32 flags = destructionFlags;
    asm("" : "+l"(panel), "+l"(flags));
    void * commands = *reinterpret_cast<void **>(data + 0x94);
    if (commands)
        DestroyPagedPanelDrawCommands(commands, 3);
    u8 * source = *reinterpret_cast<u8 **>(panel + 0x90);
    if (source)
    {
        TileResource * resources = reinterpret_cast<TileResource *>(source + 0x74);
        ReleaseOwnedResource(resources);
        ReleaseTileResource(resources - 1);
        void const * baseVTable = vtable_unk_080E5A28;
        asm("" : "+l"(baseVTable));
        *reinterpret_cast<void const **>(source + 4) = baseVTable;
        __builtin_delete(source);
    }
    source = *reinterpret_cast<u8 **>(panel + 0x8C);
    if (source)
    {
        void const * baseVTable = vtable_unk_080E5A28;
        asm("" : "+l"(baseVTable));
        *reinterpret_cast<void const **>(source + 0x24) = baseVTable;
        TileResource * resources = reinterpret_cast<TileResource *>(source + 0x1C);
        ReleaseOwnedResource(resources);
        ReleaseTileResource(resources - 1);
        __builtin_delete(source);
    }
    DestroyMessageWindow(panel + 0x80, 2);
    register u8 * child asm("r1") = *reinterpret_cast<u8 **>(panel + 0x7C);
    asm("" : "+l"(child));
    if (child)
    {
        register u32 offset asm("r2") = 0x84 << 2;
        asm("" : "+l"(offset));
        register u8 * slot asm("r0") = child + offset;
        asm("" : "+l"(slot));
        (*reinterpret_cast<void (***)(void *, u32)>(slot))[2](child, 3);
    }
    child = *reinterpret_cast<u8 **>(panel + 0x78);
    asm("" : "+l"(child));
    if (child)
    {
        register u32 offset asm("r2") = 0x84 << 2;
        asm("" : "+l"(offset));
        register u8 * slot asm("r0") = child + offset;
        asm("" : "+l"(slot));
        (*reinterpret_cast<void (***)(void *, u32)>(slot))[2](child, 3);
    }
    *reinterpret_cast<void const **>(panel + 0x10) = vtable_unk_080E5A28;
    HardwareContext_Destroy(panel, flags);
}
asm(".pushsection .text.linkonce.after_farm_report.080E3504,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_farm_report.080E3938") bool IsJoybusStatusOtherThanCancel(u8 * scene)
{
    u32 offset = 0x1B8;
    asm("" : "+l"(offset));
    if (scene[offset])
    {
        typedef u32 (*ReadStatus)(u8 *);
        u8 * vtable = *reinterpret_cast<u8 **>(scene);
        offset -= 0xb4;
        asm("" : "+l"(offset));
        ReadStatus readStatus = *reinterpret_cast<ReadStatus *>(vtable + offset);
        u32 status = readStatus(scene) >> 8;
        register u32 bit asm("r1") = 1;
        asm("" : "+l"(bit) : "l"(status));
        bit &= status;
        asm("" : "+l"(bit));
        if (bit)
            goto inactive;
        vtable = *reinterpret_cast<u8 **>(scene);
        readStatus = *reinterpret_cast<ReadStatus *>(vtable + 0x104);
        status = readStatus(scene) >> 8;
        register u32 secondBit asm("r1") = 2;
        asm("" : "+l"(secondBit) : "l"(status));
        secondBit &= status;
        asm("" : "+l"(secondBit));
        if (secondBit)
            goto active;
    }
    {
        u32 status = func_080D06D0();
        if (status == 0)
            goto inactive;
        if (status != 11)
            goto active;
    }
    inactive:
    return false;
    active:
    return true;
}
asm(".pushsection .text.linkonce.after_farm_report.080E3938,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_farm_report.080E3994") bool IsAlternateJoybusStatusCancel(u8 * scene)
{
    u32 offset = 0x1B8;
    asm("" : "+l"(offset));
    if (scene[offset])
    {
        typedef u32 (*ReadStatus)(u8 *);
        u8 * vtable = *reinterpret_cast<u8 **>(scene);
        offset -= 0xb0;
        asm("" : "+l"(offset));
        ReadStatus readStatus = *reinterpret_cast<ReadStatus *>(vtable + offset);
        u32 status = readStatus(scene) >> 8;
        register u32 bit asm("r1") = 1;
        asm("" : "+l"(bit) : "l"(status));
        bit &= status;
        asm("" : "+l"(bit));
        if (bit)
            goto inactive;
        vtable = *reinterpret_cast<u8 **>(scene);
        readStatus = *reinterpret_cast<ReadStatus *>(vtable + 0x108);
        status = readStatus(scene) >> 8;
        register u32 secondBit asm("r1") = 2;
        asm("" : "+l"(secondBit) : "l"(status));
        secondBit &= status;
        asm("" : "+l"(secondBit));
        if (secondBit)
            goto inactive;
    }
    if (func_080D06D0() == 11)
        goto active;
    inactive:
    return false;
    active:
    return true;
}
asm(".pushsection .text.linkonce.after_farm_report.080E3994,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_farm_report.080E39EC") bool HasAlternateJoybusStatus(u8 * scene)
{
    u32 offset = 0x1B8;
    asm("" : "+l"(offset));
    if (scene[offset])
    {
        typedef u32 (*ReadStatus)(u8 *);
        u8 * vtable = *reinterpret_cast<u8 **>(scene);
        offset -= 0xb0;
        asm("" : "+l"(offset));
        ReadStatus readStatus = *reinterpret_cast<ReadStatus *>(vtable + offset);
        u32 status = readStatus(scene) >> 8;
        register u32 bit asm("r1") = 1;
        asm("" : "+l"(bit) : "l"(status));
        bit &= status;
        asm("" : "+l"(bit));
        if (bit)
            return true;
        vtable = *reinterpret_cast<u8 **>(scene);
        readStatus = *reinterpret_cast<ReadStatus *>(vtable + 0x108);
        status = readStatus(scene) >> 8;
        register u32 secondBit asm("r1") = 2;
        asm("" : "+l"(secondBit) : "l"(status));
        secondBit &= status;
        asm("" : "+l"(secondBit));
        if (secondBit)
            return true;
    }
    return func_080D06B4() != 0;
}
asm(".pushsection .text.linkonce.after_farm_report.080E39EC,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_farm_report.080E3DB4") FindFirstEventHalfwordResult FindFirstEventHalfword(u16 const * first, u16 const * last, u16 const * value)
{
    u16 const * cursor = first;
    asm("" : "+l"(cursor), "+l"(last), "+l"(value));
    int groups = (last - cursor) >> 2;
    int remainder;
    if (groups > 0)
    {
        u16 key = *value;
        do
        {

            if (*cursor == key)
                goto found;
            ++cursor;
            if (*cursor == key)
                goto found;
            ++cursor;
            if (*cursor == key)
                goto found;
            ++cursor;
            if (*cursor == key)
                goto found;
            ++cursor;
        } while (--groups > 0);
    }
    remainder = last - cursor;
    if (remainder == 1)
        goto finalItem;
    if (remainder <= 1)
        goto missing;
    if (remainder == 2)
        goto secondItem;
    if (remainder != 3)
        goto missing;
    if (*cursor == *value)
        goto found;
    ++cursor;
    secondItem:
    if (*cursor == *value)
        goto found;
    ++cursor;
    finalItem:
    if (*cursor != *value)
        goto missing;
    found:
    return cursor;
    missing:
    return last;
}
asm(".pushsection .text.linkonce.after_farm_report.080E3DB4,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_farm_report.080E3E28") FindFirstAlternateEventHalfwordResult FindFirstAlternateEventHalfword(u16 const * first, u16 const * last, u16 const * value)
{
    u16 const * cursor = first;
    asm("" : "+l"(cursor), "+l"(last), "+l"(value));
    int groups = (last - cursor) >> 2;
    int remainder;
    if (groups > 0)
    {
        u16 key = *value;
        do
        {

            if (*cursor == key)
                goto found;
            ++cursor;
            if (*cursor == key)
                goto found;
            ++cursor;
            if (*cursor == key)
                goto found;
            ++cursor;
            if (*cursor == key)
                goto found;
            ++cursor;
        } while (--groups > 0);
    }
    remainder = last - cursor;
    if (remainder == 1)
        goto finalItem;
    if (remainder <= 1)
        goto missing;
    if (remainder == 2)
        goto secondItem;
    if (remainder != 3)
        goto missing;
    if (*cursor == *value)
        goto found;
    ++cursor;
    secondItem:
    if (*cursor == *value)
        goto found;
    ++cursor;
    finalItem:
    if (*cursor != *value)
        goto missing;
    found:
    return cursor;
    missing:
    return last;
}
asm(".pushsection .text.linkonce.after_farm_report.080E3E28,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_farm_report.080E3E9C") EventSlot * FindMatchingNpcEventSlot(EventSlot * first, EventSlot * last, EventSlot const * value)
{
    register EventSlot const * key asm("r6") = value;
    register EventSlot * cursor asm("r4") = first;
    asm("" : "+l"(last), "+l"(key));
    asm("" : "+l"(cursor));
    int groups = (last - cursor) >> 2;
    int remainder;
    if (groups > 0)
    {
        do
        {

            if (NpcEventSlotsEqual(cursor, key))
                goto found;
            ++cursor;
            if (NpcEventSlotsEqual(cursor, key))
                goto found;
            ++cursor;
            if (NpcEventSlotsEqual(cursor, key))
                goto found;
            ++cursor;
            if (NpcEventSlotsEqual(cursor, key))
                goto found;
            ++cursor;
        } while (--groups > 0);
    }
    remainder = last - cursor;
    if (remainder == 1)
        goto finalItem;
    if (remainder <= 1)
        goto missing;
    if (remainder == 2)
        goto secondItem;
    if (remainder != 3)
        goto missing;
    if (NpcEventSlotsEqual(cursor, key))
        goto found;
    ++cursor;
    secondItem:
    if (NpcEventSlotsEqual(cursor, key))
        goto found;
    ++cursor;
    finalItem:
    if (!NpcEventSlotsEqual(cursor, key))
        goto missing;
    found:
    return cursor;
    missing:
    return last;
}
asm(".pushsection .text.linkonce.after_farm_report.080E3E9C,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_farm_report.080E40A0") void DestroyResourceSelectionScene(u8 * scene, u32 flags)
{
    *reinterpret_cast<void const **>(scene + 0x21c) = vtable_unk_080E76F8;
    ReleaseOwnedResource(reinterpret_cast<TileResource *>(scene + 0x1ac));
    ReleaseTileResource(reinterpret_cast<TileResource *>(scene + 0x1a4));
    ReleaseOwnedResource(reinterpret_cast<TileResource *>(scene + 0x19c));
    ReleaseTileResource(reinterpret_cast<TileResource *>(scene + 0x194));
    ReleaseOwnedResource(reinterpret_cast<TileResource *>(scene + 0x18c));
    ReleaseOwnedResource(reinterpret_cast<TileResource *>(scene + 0x184));
    ReleaseOwnedResource(reinterpret_cast<TileResource *>(scene + 0x17c));
    ReleaseTileResource(reinterpret_cast<TileResource *>(scene + 0x174));
    *reinterpret_cast<void const **>(scene + 0x80) = vtable_unk_080E5A28;
    *reinterpret_cast<void const **>(scene + 0x50) = vtable_unk_080E5A28;
    *reinterpret_cast<void const **>(scene + 0x20) = vtable_unk_080E5A28;
    void * window = *reinterpret_cast<void **>(scene + 0x10);
    if (window)
        DestroyMessageWindow(window, 3);
    HardwareContext_Destroy(scene, flags);
}
asm(".pushsection .text.linkonce.after_farm_report.080E40A0,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_farm_report.080E4244") MenuResourceNode ** InsertSelectionMenuResourceNode(MenuResourceNode ** result, MenuResourceIndex * tree, MenuResourceNode * hint, MenuResourceNode * position, MenuResourceKey const * input, u32 forceRight)
{
    register MenuResourceKey const * item asm("r4") = input;
    asm("" : "+l"(item));
    register MenuResourceNode * parent asm("r5") = position;
    asm("" : "+l"(parent));
    MenuResourceNode * node;
    bool less = false;
    if (parent == tree->header)
        goto insertLeft;
    if (forceRight)
        goto insertRight;
    if (hint)
        goto insertLeft;
    asm("" : "+l"(less));
    if (static_cast<i32>(item->index) < static_cast<i32>(parent->item.index))
        less = true;
    if (less)
    {
    insertLeft:
        register MenuResourceNode * allocated asm("r2") = static_cast<MenuResourceNode *>(malloc(sizeof(MenuResourceNode)));
        asm("" : "+l"(allocated));
        if (!allocated)
            allocated = static_cast<MenuResourceNode *>(RetryAllocationWithFailureHandler(sizeof(MenuResourceNode)));
        register MenuResourceKey * value asm("r1") = &allocated->item;
        asm("" : "+l"(value));
        if (value)
        {
            allocated->item.index = item->index;
            value->resource = item->resource;
        }
        node = allocated;
        parent->left = node;
        if (parent == tree->header)
        {
            parent->parent = node;
            tree->header->right = node;
        }
        else if (parent == tree->header->left)
            tree->header->left = node;
    }
    else
    {
    insertRight:
        register MenuResourceNode * allocated asm("r2") = static_cast<MenuResourceNode *>(malloc(sizeof(MenuResourceNode)));
        asm("" : "+l"(allocated));
        if (!allocated)
            allocated = static_cast<MenuResourceNode *>(RetryAllocationWithFailureHandler(sizeof(MenuResourceNode)));
        register MenuResourceKey * value asm("r1") = &allocated->item;
        asm("" : "+l"(value));
        if (value)
        {
            allocated->item.index = item->index;
            value->resource = item->resource;
        }
        node = allocated;
        parent->right = node;
        if (parent == tree->header->right)
            tree->header->right = node;
    }
    node->parent = parent;
    node->left = 0;
    node->right = 0;
    RebalanceMenuResourceIndex(node, &tree->header->parent);
    ++tree->size;
    *result = node;
    return result;
}
asm(".pushsection .text.linkonce.after_farm_report.080E4244,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_farm_report.080E4860") void DestroyTileResourcePack11(TileResource * resources, u32 flags)
{
    register u32 destructionFlags asm("r5") = flags;
    asm("" : "+l"(destructionFlags));
    TileResource * cursor = resources + 10;
    ReleaseTileResource(cursor);

    --cursor;
    ReleaseTileResource(cursor);

    --cursor;
    ReleaseTileResource(cursor);

    --cursor;
    ReleaseTileResource(cursor);

    --cursor;
    ReleaseTileResource(cursor);

    --cursor;
    ReleaseTileResource(cursor);

    --cursor;
    ReleaseTileResource(cursor);

    --cursor;
    ReleaseTileResource(cursor);

    --cursor;
    ReleaseTileResource(cursor);

    --cursor;
    ReleaseTileResource(cursor);

    ReleaseTileResource(resources);
    if (destructionFlags & 1)
        __builtin_delete(resources);
}
asm(".pushsection .text.linkonce.after_farm_report.080E4860,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_farm_report.080E4F34") void DestroyTileResourcePack9(TileResource * resources, u32 flags)
{
    register u32 destructionFlags asm("r5") = flags;
    asm("" : "+l"(destructionFlags));
    TileResource * cursor = resources + 8;
    ReleaseTileResource(cursor);

    --cursor;
    ReleaseTileResource(cursor);

    --cursor;
    ReleaseTileResource(cursor);

    --cursor;
    ReleaseTileResource(cursor);

    --cursor;
    ReleaseTileResource(cursor);

    --cursor;
    ReleaseTileResource(cursor);

    --cursor;
    ReleaseTileResource(cursor);

    --cursor;
    ReleaseTileResource(cursor);

    ReleaseTileResource(resources);
    if (destructionFlags & 1)
        __builtin_delete(resources);
}
asm(".pushsection .text.linkonce.after_farm_report.080E4F34,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_farm_report.080E52A0") TileResource * InitializeTileResourcePack12(TileResource * resources)
{
    TileResource * slot = InitializeTileResourceSlots(resources);

    ++slot;
    TileHeapOwner_Initialize(slot);
    slot->handle = 0;

    ++slot;
    TileHeapOwner_Initialize(slot);
    slot->handle = 0;

    ++slot;
    TileHeapOwner_Initialize(slot);
    slot->handle = 0;

    ++slot;
    TileHeapOwner_Initialize(slot);
    slot->handle = 0;

    ++slot;
    TileHeapOwner_Initialize(slot);
    slot->handle = 0;

    ++slot;
    TileHeapOwner_Initialize(slot);
    slot->handle = 0;

    ++slot;
    TileHeapOwner_Initialize(slot);
    slot->handle = 0;

    ++slot;
    TileHeapOwner_Initialize(slot);
    slot->handle = 0;

    ++slot;
    TileHeapOwner_Initialize(slot);
    slot->handle = 0;

    ++slot;
    TileHeapOwner_Initialize(slot);
    slot->handle = 0;

    ++slot;
    TileHeapOwner_Initialize(slot);
    slot->handle = 0;

    return resources;
}
asm(".pushsection .text.linkonce.after_farm_report.080E52A0,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_farm_report.080E5324") void DestroyTileResourcePack12(TileResource * resources, u32 flags)
{
    register u32 destructionFlags asm("r5") = flags;
    asm("" : "+l"(destructionFlags));
    TileResource * cursor = resources + 11;
    ReleaseTileResource(cursor);

    --cursor;
    ReleaseTileResource(cursor);

    --cursor;
    ReleaseTileResource(cursor);

    --cursor;
    ReleaseTileResource(cursor);

    --cursor;
    ReleaseTileResource(cursor);

    --cursor;
    ReleaseTileResource(cursor);

    --cursor;
    ReleaseTileResource(cursor);

    --cursor;
    ReleaseTileResource(cursor);

    --cursor;
    ReleaseTileResource(cursor);

    --cursor;
    ReleaseTileResource(cursor);

    --cursor;
    ReleaseTileResource(cursor);

    ReleaseTileResource(resources);
    if (destructionFlags & 1)
        __builtin_delete(resources);
}
asm(".pushsection .text.linkonce.after_farm_report.080E5324,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_farm_report.080E54F0") MenuResourceNode ** InsertScanlineMenuResourceNode(MenuResourceNode ** result, MenuResourceIndex * tree, MenuResourceNode * hint, MenuResourceNode * position, MenuResourceKey const * input, u32 forceRight)
{
    register MenuResourceKey const * item asm("r4") = input;
    asm("" : "+l"(item));
    register MenuResourceNode * parent asm("r5") = position;
    asm("" : "+l"(parent));
    MenuResourceNode * node;
    bool less = false;
    if (parent == tree->header)
        goto insertLeft;
    if (forceRight)
        goto insertRight;
    if (hint)
        goto insertLeft;
    asm("" : "+l"(less));
    if (item->index < parent->item.index)
        less = true;
    if (less)
    {
    insertLeft:
        register MenuResourceNode * allocated asm("r2") = static_cast<MenuResourceNode *>(malloc(sizeof(MenuResourceNode)));
        asm("" : "+l"(allocated));
        if (!allocated)
            allocated = static_cast<MenuResourceNode *>(RetryAllocationWithFailureHandler(sizeof(MenuResourceNode)));
        register MenuResourceKey * value asm("r1") = &allocated->item;
        asm("" : "+l"(value));
        if (value)
        {
            allocated->item.index = item->index;
            value->resource = item->resource;
        }
        node = allocated;
        parent->left = node;
        if (parent == tree->header)
        {
            parent->parent = node;
            tree->header->right = node;
        }
        else if (parent == tree->header->left)
            tree->header->left = node;
    }
    else
    {
    insertRight:
        register MenuResourceNode * allocated asm("r2") = static_cast<MenuResourceNode *>(malloc(sizeof(MenuResourceNode)));
        asm("" : "+l"(allocated));
        if (!allocated)
            allocated = static_cast<MenuResourceNode *>(RetryAllocationWithFailureHandler(sizeof(MenuResourceNode)));
        register MenuResourceKey * value asm("r1") = &allocated->item;
        asm("" : "+l"(value));
        if (value)
        {
            allocated->item.index = item->index;
            value->resource = item->resource;
        }
        node = allocated;
        parent->right = node;
        if (parent == tree->header->right)
            tree->header->right = node;
    }
    node->parent = parent;
    node->left = 0;
    node->right = 0;
    RebalanceMenuResourceIndex(node, &tree->header->parent);
    ++tree->size;
    *result = node;
    return result;
}
asm(".pushsection .text.linkonce.after_farm_report.080E54F0,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC LinkonceLookupEntry * func_080D7ECC(LinkonceLookupEntry * begin, LinkonceLookupEntry * end, u32 const * value) ALIAS(FindScriptJumpTableUpperBound);
EC FindFirstByteResult func_080DC67C(u8 const * first, u8 const * last, u8 const * value) ALIAS(FindFarmerAreaCell);
EC CopyableMapSpriteResource * func_080DC840(CopyableMapSpriteResource * resource, CopyableMapSpriteResource const * source) ALIAS(CopyMapSpriteTileResource);
EC LinkonceLookupEntry * func_080DC96C(LinkonceLookupEntry * begin, LinkonceLookupEntry * end, u32 const * value) ALIAS(FindNpcActivityTableUpperBound);
EC u8 * func_080E0E80(u8 * begin, u8 * end, u32 const * value) ALIAS(FindByteLowerBound);
EC TileResource * func_080E2094(TileResource * slots) ALIAS(InitializeFarmReportResourceSlots);
EC u8 * func_080E2DC8(u8 * report) ALIAS(InitializeFarmReportTileAndResourceIndexes);
EC u32 * func_080E3398(u32 * begin, u32 * end, u32 const * value) ALIAS(FindWordLowerBound);
EC void func_080E3504(u8 * data, u32 destructionFlags) ALIAS(DestroyPagedPanelWithOwnedDrawCommands);
EC FindFirstEventHalfwordResult func_080E3DB4(u16 const * first, u16 const * last, u16 const * value) ALIAS(FindFirstEventHalfword);
EC FindFirstAlternateEventHalfwordResult func_080E3E28(u16 const * first, u16 const * last, u16 const * value) ALIAS(FindFirstAlternateEventHalfword);
EC EventSlot * func_080E3E9C(EventSlot * first, EventSlot * last, EventSlot const * value) ALIAS(FindMatchingNpcEventSlot);
EC TileResource * func_080E52A0(TileResource * resources) ALIAS(InitializeTileResourcePack12);

EC void * CopySubstitutionText(void *, void const *, u32) asm("memcpy");
EC void FormatMessageInteger(i32, char *, u32);
EC char const gHorseRaceOpponentNames[][13];

struct RaceSubstitutionSource
{
    u32 unused;
    u32 opponents[4];
    i32 number;
    char const * description;
};

struct RaceSubstitution
{
    u8 available;
    char padding[3];
    char text[32];
};

EC SECTION(".text.linkonce.after_script_search.080E14B8") RaceSubstitution* BuildHorseRaceMessageSubstitution(RaceSubstitution * output, RaceSubstitutionSource const * race, u32 code)
{
    union Buffers
    {
        struct { char number[8]; char truncated[32]; } formatted;
        char description[32];
    } buffer;
    register u32 opponent asm("r1");
    switch (code)
    {
    case 250:
    {
        register char * truncated asm("r5");
        FormatMessageInteger(race->number, buffer.formatted.number, 0);
        truncated = buffer.formatted.truncated;
        asm("" : "+l"(truncated));

        register u32 length asm("r4") = strlen(buffer.formatted.number);
        asm("" : "+l"(length));
        if (length > 31)
            length = 31;
        CopySubstitutionText(truncated, buffer.formatted.number, length);
        register char * terminator asm("r1") = truncated + length;
        asm("" : "+l"(terminator));
        *terminator = 0;

        output->available = 1;
        strcpy(output->text, truncated);
        break;
    }
    case 252:
        opponent = race->opponents[0];
        goto opponentName;
    case 253:
        opponent = race->opponents[1];
        goto opponentName;
    case 254:
        opponent = race->opponents[2];
        goto opponentName;
    case 255:
        opponent = race->opponents[3];
    opponentName:
        asm("" : "+l"(opponent));
        if (opponent != 128)
        {
            register char * truncated asm("r6") = buffer.formatted.truncated;
            asm("" : "+l"(truncated));
            register u32 stride asm("r0") = sizeof(gHorseRaceOpponentNames[0]);
            asm("" : "+l"(stride));
            register u32 nameOffset asm("r5") = opponent;
            asm("" : "+l"(nameOffset));
            nameOffset *= stride;
            asm("" : "+l"(nameOffset));
            register char const * names asm("r0") = &gHorseRaceOpponentNames[0][0];
            asm("" : "+l"(names));
            register char const * name asm("r5") = reinterpret_cast<char const *>(nameOffset + reinterpret_cast<u32>(names));
            asm("" : "+l"(name));

            u32 length = strlen(name);
            if (length > 31)
                length = 31;
            CopySubstitutionText(truncated, name, length);
            truncated[length] = 0;

            output->available = 1;
            strcpy(output->text, truncated);
            break;
        }
        goto raceDescription;
    default:
    {
        register char * truncated asm("r1") = buffer.formatted.truncated;
        asm("" : "+l"(truncated));
        register u32 unavailable asm("r0") = 0;
        asm("" : "+l"(unavailable));
        truncated[0] = unavailable;
        output->available = unavailable;
        strcpy(output->text, truncated);
        break;
    }
    case 251:
    raceDescription:
    {
        char const * description = race->description;

        u32 length = strlen(description);
        if (length > 31)
            length = 31;
        CopySubstitutionText(buffer.description, description, length);
        buffer.description[length] = 0;

        output->available = 1;
        strcpy(output->text, buffer.description);
        break;
    }
    }
    return output;
}
asm(".pushsection .text.linkonce.after_script_search.080E14B8,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC char const gUnk_08104938[];
EC char const gUnk_08104940[];
EC char const gUnk_08104948[];
EC char const gUnk_08104950[];

struct NpcCalendarSubstitutionSource
{
    void const * vtable;
    i8 number;
    i8 selection;
    char const * description;
};

struct NpcCalendarTextSubstitution
{
    u8 available;
    char padding[3];
    char text[32];
};

EC SECTION(".text.linkonce.after_farm_report.080E3F40") NpcCalendarTextSubstitution * BuildNpcCalendarTextSubstitution(
    NpcCalendarTextSubstitution * destination, NpcCalendarSubstitutionSource const * context, i32 code)
{
    union
    {
        struct { char number[8]; char description[32]; } input;
        struct { char formatted[32]; char truncated[32]; } text;
    } buffer;
    // Keep r7 in the saved register set when the text pointer is allocated there.
    {
        register u32 savedRegister asm("r7");
        asm volatile("" : "=l"(savedRegister));
    }
    register NpcCalendarTextSubstitution * output asm("r6") = destination;
    register NpcCalendarSubstitutionSource const * source asm("r3") = context;
    asm("" : "+l"(output), "+l"(source));
    register char const * name asm("r5");
    register char * truncated asm("r5");
    register u32 length asm("r4");
    register char const * copySource asm("r1");
    register char * copyDestination asm("r0");
    switch (code)
    {
    case 240:
        {
            register u32 fieldOffset asm("r5") = offsetof(NpcCalendarSubstitutionSource, selection);
            asm("" : "+l"(fieldOffset));
            register i32 selection asm("r5");
            asm("ldrsb %0, [%1, %0]" : "=l"(selection) : "l"(source), "0"(fieldOffset) : "memory");
            asm("" : "+l"(selection));
            switch (selection)
            {
            case 0:
                {
                    char const * name = gUnk_08104938;
                    asm volatile("" : : : "r7");
                    asm("" : "+l"(name));
                    length = strlen(name);
                    asm("" : "+l"(length));
                    if (length > 31)
                        length = 31;
                    CopySubstitutionText(buffer.text.formatted, name, length);
                    register char * stackText asm("r1") = buffer.text.formatted;
                    asm("" : "+l"(stackText));
                    register char * terminator asm("r0") = stackText + length;
                    asm("" : "+l"(terminator));
                    *terminator = selection;
                    output->available = 1;
                    asm volatile("" : "+l"(output) : "l"(stackText));
                    strcpy(output->text, stackText);
                    asm volatile("" : : "l"(output));
                    return output;
                }
            case 1:
                {
                    register char const * name asm("r7") = gUnk_08104940;
                    asm volatile("" : : : "r7");
                    asm("" : "+l"(name));
                    length = strlen(name);
                    asm("" : "+l"(length));
                    if (length > 31)
                        length = 31;
                    CopySubstitutionText(buffer.text.formatted, name, length);
                    register char * stackText asm("r1") = buffer.text.formatted;
                    asm("" : "+l"(stackText));
                    register char * terminator asm("r0") = stackText + length;
                    asm("" : "+l"(terminator));
                    register u32 zero asm("r1") = 0;
                    asm("" : "+l"(zero));
                    *terminator = zero;
                    output->available = selection;
                    goto useFormattedText;
                }
            case 2:
                name = gUnk_08104948;
                goto useNamedSelection;
            case 3:
                name = gUnk_08104950;
            useNamedSelection:
                {
                    length = strlen(name);
                    asm("" : "+l"(length));
                    if (length > 31)
                        length = 31;
                    CopySubstitutionText(buffer.text.formatted, name, length);
                    register char * stackText asm("r0") = buffer.text.formatted;
                    asm("" : "+l"(stackText));
                    register char * terminator asm("r1") = stackText + length;
                    asm("" : "+l"(terminator));
                    *terminator = 0;
                    output->available = 1;
                }
            useFormattedText:
                strcpy(output->text, buffer.text.formatted);
                asm volatile("" : : "l"(output));
                return output;
            default:
                goto missingSelection;
            }
        }
    case 241:
        {
            if (source->number <= 9)
            {
                buffer.text.formatted[0] = 0x81;
                buffer.text.formatted[1] = 0x40;
                FormatMessageInteger(source->number, buffer.text.formatted + 2, 0);
            }
            else
            FormatMessageInteger(source->number, buffer.text.formatted, 0);
            truncated = buffer.text.truncated;
            asm("" : "+l"(truncated));
            length = strlen(buffer.text.formatted);
            asm("" : "+l"(length));
            if (length > 31)
                length = 31;
            copyDestination = truncated;
            copySource = buffer.text.formatted;
            asm("" : "+l"(copyDestination), "+l"(copySource));
            goto copyTruncated;
        }
    case 242:
        {
            truncated = buffer.input.description;
            asm("" : "+l"(truncated));
            char const * description = source->description;
            asm volatile("" : : : "r7");
            asm("" : "+l"(description));
            length = strlen(description);
            asm("" : "+l"(length));
            if (length > 31)
                length = 31;
            copyDestination = truncated;
            copySource = description;
            asm("" : "+l"(copyDestination), "+l"(copySource));
            goto copyTruncated;
        }
default:
        goto missingSelection;
    }
copyTruncated:
    {
        CopySubstitutionText(copyDestination, copySource, length);
        register char * terminator asm("r1") = truncated + length;
        asm("" : "+l"(terminator));
        *terminator = 0;
        output->available = 1;
        strcpy(output->text, truncated);
        asm volatile("" : : : "r7");
        asm volatile("" : : "l"(output));
        return output;
    }
missingSelection:
    {
        register char * stackText asm("r1") = buffer.text.formatted;
        asm("" : "+l"(stackText));
        register u32 unavailable asm("r0") = 0;
        asm("" : "+l"(unavailable));
        stackText[0] = unavailable;
        output->available = unavailable;
        strcpy(output->text, stackText);
        return output;
    }
}
asm(".pushsection .text.linkonce.after_farm_report.080E3F40,\"ax\",%progbits\n.balign 4,0\n.popsection");

#define RELEASE_DIALOGUE_RESOURCE(slot, offsetReg, handleType, owner) \
    { \
        register u32 offset asm(offsetReg) = slot; \
        asm("" : "+l"(offset)); \
        offset *= sizeof(TileResource); \
        asm("" : "+l"(offset)); \
        register TileResource * resource asm("r4") = reinterpret_cast<TileResource *>(context + offset); \
        asm("" : "+l"(resource)); \
        handleType##_Release(resource, resource->handle); \
        owner##_Destroy(resource, 2); \
    }

EC SECTION(".text.linkonce.after_script_search.080E11EC") void DestroyFrisbeeDialogue(u8 * scene, u32 flags)
{
    u8 * context = scene;
    register u32 releaseFlags asm("sl") = flags;
    asm("" : "+l"(context), "+h"(releaseFlags));

    register u32 vtableOffset asm("r0") = 0x23A0;
    asm("" : "+l"(vtableOffset));

    register u8 const ** derivedVtable asm("r1") = reinterpret_cast<u8 const **>(context + vtableOffset);
    asm("" : "+l"(derivedVtable));
    *derivedVtable = vtable_unk_080E76F8;

    register u32 tileOffset asm("r1") = 0xa8;
    asm("" : "+l"(tileOffset));
    tileOffset *= 8;
    asm("" : "+l"(tileOffset));

    register TileResource * tiles asm("r5") = reinterpret_cast<TileResource *>(context + tileOffset);
    asm("" : "+l"(tiles));

    register u32 resourceOffset asm("r2") = 0xa9;
    asm("" : "+l"(resourceOffset));
    resourceOffset *= 8;
    asm("" : "+l"(resourceOffset));

    register TileResource * first asm("r0") = reinterpret_cast<TileResource *>(context + resourceOffset);
    asm("" : "+l"(first));
    if (first)
    {
        tileOffset += 0x18;
        asm("" : "+l"(tileOffset));
        register TileResource * resource asm("r4") = reinterpret_cast<TileResource *>(context + tileOffset);
        asm("" : "+l"(resource));
        if (first != resource)
        {
            register TileResource * stop asm("r7") = first;
            asm("" : "+l"(stop));
            do
            {
                --resource;
                ResourceHandle_Release(resource, resource->handle);
                ResourceHandles_Destroy(resource, 2);
            } while (stop != resource);
        }
    }

    TileHandle_Release(tiles, tiles->handle);
    TileHeapOwner_Destroy(tiles, 2);

    register u32 pairOffset asm("r2") = 0xa0;
    asm("" : "+l"(pairOffset));
    pairOffset *= 8;
    asm("" : "+l"(pairOffset));

    register TileResource * pairFirst asm("r0") = reinterpret_cast<TileResource *>(context + pairOffset);
    asm("" : "+l"(pairFirst));
    register u32 panelOffset asm("r1") = 0xE0;
    asm("" : "+l"(panelOffset));
    register u8 const ** upperPanel asm("r8") = reinterpret_cast<u8 const **>(panelOffset + context);
    asm("" : "+h"(upperPanel));
    u8 const ** middlePanel = reinterpret_cast<u8 const **>(context + 0xB0);
    asm("" : "+l"(middlePanel));
    register u32 lowerOffset asm("r2") = 0x80;
    asm("" : "+l"(lowerOffset));
    register u8 const ** lowerPanel asm("sb") = reinterpret_cast<u8 const **>(lowerOffset + context);
    asm("" : "+h"(lowerPanel));
    if (pairFirst)
    {
        register u32 limitOffset asm("r1") = 0xa8;
        asm("" : "+l"(limitOffset));
        limitOffset *= 8;
        asm("" : "+l"(limitOffset));
        register TileResource * pair asm("r5") = reinterpret_cast<TileResource *>(context + limitOffset);
        asm("" : "+l"(pair));
        if (pairFirst != pair)
        {
            do
            {
                pair -= 2;
                asm("" : "+l"(pair));
                register TileResource * resource asm("r4") = pair + 1;
                asm("" : "+l"(resource));

                ResourceHandle_Release(resource, resource->handle);
                ResourceHandles_Destroy(resource, 2);

                TileHandle_Release(pair, pair->handle);
                TileHeapOwner_Destroy(pair, 2);

                register u32 compareOffset asm("r2") = 0xa0;
                asm("" : "+l"(compareOffset));
                compareOffset *= 8;
                asm("" : "+l"(compareOffset));
                register TileResource * stop asm("r0") = reinterpret_cast<TileResource *>(context + compareOffset);
                asm("" : "+l"(stop));
                if (stop == pair)
                    break;
            } while (true);
        }
    }
    RELEASE_DIALOGUE_RESOURCE(0x9f, "r0", ResourceHandle, ResourceHandles)
    RELEASE_DIALOGUE_RESOURCE(0x9e, "r1", TileHandle, TileHeapOwner)
    RELEASE_DIALOGUE_RESOURCE(0x9d, "r2", ResourceHandle, ResourceHandles)
    RELEASE_DIALOGUE_RESOURCE(0x9c, "r0", TileHandle, TileHeapOwner)
    RELEASE_DIALOGUE_RESOURCE(0x9b, "r1", ResourceHandle, ResourceHandles)
    RELEASE_DIALOGUE_RESOURCE(0x9a, "r2", TileHandle, TileHeapOwner)
    RELEASE_DIALOGUE_RESOURCE(0x99, "r0", TileHandle, TileHeapOwner)
    RELEASE_DIALOGUE_RESOURCE(0x98, "r1", ResourceHandle, ResourceHandles)
    RELEASE_DIALOGUE_RESOURCE(0x97, "r2", TileHandle, TileHeapOwner)
    RELEASE_DIALOGUE_RESOURCE(0x96, "r0", ResourceHandle, ResourceHandles)
    RELEASE_DIALOGUE_RESOURCE(0x95, "r1", TileHandle, TileHeapOwner)
    RELEASE_DIALOGUE_RESOURCE(0x94, "r2", ResourceHandle, ResourceHandles)
    RELEASE_DIALOGUE_RESOURCE(0x93, "r0", TileHandle, TileHeapOwner)
    RELEASE_DIALOGUE_RESOURCE(0x92, "r1", ResourceHandle, ResourceHandles)
    RELEASE_DIALOGUE_RESOURCE(0x91, "r2", TileHandle, TileHeapOwner)
    RELEASE_DIALOGUE_RESOURCE(0x90, "r0", ResourceHandle, ResourceHandles)
    RELEASE_DIALOGUE_RESOURCE(0x8f, "r1", TileHandle, TileHeapOwner)
    RELEASE_DIALOGUE_RESOURCE(0x8e, "r2", ResourceHandle, ResourceHandles)
    RELEASE_DIALOGUE_RESOURCE(0x8d, "r0", TileHandle, TileHeapOwner)

    register u32 slotOffset asm("r2") = 0xe8;
    asm("" : "+l"(slotOffset));
    slotOffset *= 2;
    asm("" : "+l"(slotOffset));

    register u8 const ** location asm("r1") = reinterpret_cast<u8 const **>(context + slotOffset);
    asm("" : "+l"(location));
    register u8 const * baseVtable asm("r0") = vtable_unk_080E5A28;
    asm("" : "+l"(baseVtable));
    *location = baseVtable;

    slotOffset -= 0x30;
    asm("" : "+l"(slotOffset));
    location = reinterpret_cast<u8 const **>(context + slotOffset);
    asm("" : "+l"(location));
    *location = baseVtable;

    slotOffset -= 0x30;
    asm("" : "+l"(slotOffset));
    location = reinterpret_cast<u8 const **>(context + slotOffset);
    asm("" : "+l"(location));
    *location = baseVtable;

    slotOffset -= 0x30;
    asm("" : "+l"(slotOffset));
    location = reinterpret_cast<u8 const **>(context + slotOffset);
    asm("" : "+l"(location));
    *location = baseVtable;

    slotOffset -= 0x30;
    asm("" : "+l"(slotOffset));
    location = reinterpret_cast<u8 const **>(context + slotOffset);
    asm("" : "+l"(location));
    *location = baseVtable;

    *upperPanel = baseVtable;
    *middlePanel = baseVtable;
    register u8 const ** lastPanel asm("r2") = lowerPanel;
    asm("" : "+l"(lastPanel));
    *lastPanel = baseVtable;
    *reinterpret_cast<u8 const **>(context + 0x50) = baseVtable;
    *reinterpret_cast<u8 const **>(context + 0x20) = baseVtable;

    void * window = *reinterpret_cast<void **>(context + 0x10);
    if (window)
        DestroyMessageWindow(window, 3);
    HardwareContext_Destroy(context, releaseFlags);
}
asm(".pushsection .text.linkonce.after_script_search.080E11EC,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_script_search.080E15C0") void DestroyHorseRaceDialogue(u8 * scene, u32 flags)
{
    u8 * context = scene;
    register u32 releaseFlags asm("r8") = flags;
    asm("" : "+l"(context), "+h"(releaseFlags));

    register u32 vtableOffset asm("r0") = 0xa7;
    asm("" : "+l"(vtableOffset));
    vtableOffset *= 32;
    asm("" : "+l"(vtableOffset));

    register u8 const ** derivedVtable asm("r1") = reinterpret_cast<u8 const **>(context + vtableOffset);
    asm("" : "+l"(derivedVtable));
    *derivedVtable = vtable_unk_080E76F8;

    register u32 firstOffset asm("r1") = 0xcb;
    asm("" : "+l"(firstOffset));
    firstOffset *= 8;
    asm("" : "+l"(firstOffset));

    register TileResource * first asm("r0") = reinterpret_cast<TileResource *>(context + firstOffset);
    asm("" : "+l"(first));
    if (first)
    {
        register u32 endOffset asm("r2") = 0xd7;
        asm("" : "+l"(endOffset));
        endOffset *= 8;
        asm("" : "+l"(endOffset));

        register TileResource * group asm("r5") = reinterpret_cast<TileResource *>(context + endOffset);
        asm("" : "+l"(group));
        if (first != group)
        {
            do
            {
                group -= 3;
                asm("" : "+l"(group));
                register TileResource * resourceStart asm("r0") = group + 1;
                asm("" : "+l"(resourceStart));
                if (resourceStart)
                {
                    register TileResource * resource asm("r4") = group + 3;
                    asm("" : "+l"(resource));
                    if (resourceStart != resource)
                    {
                        register TileResource * resourceFirst asm("r6") = resourceStart;
                        asm("" : "+l"(resourceFirst));
                        do
                        {
                            --resource;
                        ResourceHandle_Release(resource, resource->handle);
                        ResourceHandles_Destroy(resource, 2);

                        } while (resourceFirst != resource);
                    }
                }

            TileHandle_Release(group, group->handle);
            TileHeapOwner_Destroy(group, 2);

            register u32 compareOffset asm("r1") = 0xcb;
            asm("" : "+l"(compareOffset));
            compareOffset *= 8;
            asm("" : "+l"(compareOffset));

                register TileResource * groupFirst asm("r0") = reinterpret_cast<TileResource *>(context + compareOffset);
                asm("" : "+l"(groupFirst));
                if (groupFirst == group)
                    break;
            } while (true);
        }
    }
    RELEASE_DIALOGUE_RESOURCE(0xca, "r2", TileHandle, TileHeapOwner)
    RELEASE_DIALOGUE_RESOURCE(0xc9, "r0", ResourceHandle, ResourceHandles)
    RELEASE_DIALOGUE_RESOURCE(0xc8, "r1", TileHandle, TileHeapOwner)
    RELEASE_DIALOGUE_RESOURCE(0xc7, "r2", ResourceHandle, ResourceHandles)
    RELEASE_DIALOGUE_RESOURCE(0xc6, "r0", TileHandle, TileHeapOwner)
    RELEASE_DIALOGUE_RESOURCE(0xc5, "r1", TileHandle, TileHeapOwner)
    RELEASE_DIALOGUE_RESOURCE(0xc4, "r2", ResourceHandle, ResourceHandles)
    RELEASE_DIALOGUE_RESOURCE(0xc3, "r0", ResourceHandle, ResourceHandles)
    RELEASE_DIALOGUE_RESOURCE(0xc2, "r1", TileHandle, TileHeapOwner)
    RELEASE_DIALOGUE_RESOURCE(0xc1, "r2", ResourceHandle, ResourceHandles)
    RELEASE_DIALOGUE_RESOURCE(0xc0, "r0", TileHandle, TileHeapOwner)
    RELEASE_DIALOGUE_RESOURCE(0xbf, "r1", ResourceHandle, ResourceHandles)
    RELEASE_DIALOGUE_RESOURCE(0xbe, "r2", TileHandle, TileHeapOwner)
    RELEASE_DIALOGUE_RESOURCE(0xbd, "r0", ResourceHandle, ResourceHandles)
    RELEASE_DIALOGUE_RESOURCE(0xbc, "r1", TileHandle, TileHeapOwner)
    RELEASE_DIALOGUE_RESOURCE(0xbb, "r2", ResourceHandle, ResourceHandles)
    RELEASE_DIALOGUE_RESOURCE(0xba, "r0", TileHandle, TileHeapOwner)
    RELEASE_DIALOGUE_RESOURCE(0xb9, "r1", ResourceHandle, ResourceHandles)
    RELEASE_DIALOGUE_RESOURCE(0xb8, "r2", TileHandle, TileHeapOwner)

    register u32 lastSlot asm("r0") = 0xd0;
    asm("" : "+l"(lastSlot));
    lastSlot *= 2;
    asm("" : "+l"(lastSlot));

    register u8 const ** location asm("r1") = reinterpret_cast<u8 const **>(context + lastSlot);
    asm("" : "+l"(location));
    register u8 const * baseVtable asm("r0") = vtable_unk_080E5A28;
    asm("" : "+l"(baseVtable));
    *location = baseVtable;

    register u32 slotOffset asm("r2") = 0xb8;
    asm("" : "+l"(slotOffset));
    slotOffset *= 2;
    asm("" : "+l"(slotOffset));


    location = reinterpret_cast<u8 const **>(context + slotOffset);
    asm("" : "+l"(location));
    *location = baseVtable;

    slotOffset -= 0x30;
    asm("" : "+l"(slotOffset));

    location = reinterpret_cast<u8 const **>(context + slotOffset);
    asm("" : "+l"(location));
    *location = baseVtable;

    slotOffset -= 0x30;
    asm("" : "+l"(slotOffset));

    location = reinterpret_cast<u8 const **>(context + slotOffset);
    asm("" : "+l"(location));
    *location = baseVtable;

    location = reinterpret_cast<u8 const **>(context + 0xE0);
    asm("" : "+l"(location));
    *location = baseVtable;
    location = reinterpret_cast<u8 const **>(reinterpret_cast<u8 *>(location) - 0x30);
    asm("" : "+l"(location));
    *location = baseVtable;
    location = reinterpret_cast<u8 const **>(reinterpret_cast<u8 *>(location) - 0x30);
    asm("" : "+l"(location));
    *location = baseVtable;
    *reinterpret_cast<u8 const **>(context + 0x50) = baseVtable;
    *reinterpret_cast<u8 const **>(context + 0x20) = baseVtable;

    void * window = *reinterpret_cast<void **>(context + 0x10);
    if (window)
        DestroyMessageWindow(window, 3);
    HardwareContext_Destroy(context, releaseFlags);
}
asm(".pushsection .text.linkonce.after_script_search.080E15C0,\"ax\",%progbits\n.balign 4,0\n.popsection");

#undef RELEASE_DIALOGUE_RESOURCE

#include "scene.hh"
#include <stdlib.h>
#include <string.h>
#include "dma_queue.hh"

struct TileResource
{
    u32 owner;
    u32 handle;
};

struct SpriteLayerMethods
{
    void * unused[2];
    void (*destroy)(void *, u32);
    void * draw;
    void (*update)(void *, u32, u32, u32);
};

struct SpriteLayerCollection
{
    u32 * context;
    void const * vtable;
    u32 count;
    void * layers[0];
};

struct LayerUpdate
{
    u32 tick;
    u32 unused;
    u32 flags;
};

EC void TileHeapOwner_Destroy(TileResource *, u32);
EC void TileHandle_Release(TileResource *, u32);
EC void ResourceHandles_Destroy(TileResource *, u32);
EC void ResourceHandle_Release(TileResource *, u32);
EC void __builtin_delete(void *);
EC u8 const vtable_unk_080E5A28[];
EC u32 UpdateActivityNpcWandering(void *, void *, u32);
EC void SetActivityAnimation(void *, u32) asm("func_0805E860");
EC void TaskNode_Destroy(void *, u32);
EC u8 const vtable_unk_080E76D4[];
EC u8 const gBaseReactionSpriteVTable[] asm("vtable_unk_080E65E0");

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

EC SECTION(".text.linkonce.after_npc_wrappers.080DE0AC") void UpdateActivitySpriteWanderingVariant1(u8 * actor)
{
    if (!UpdateActivityNpcWandering(actor, actor + 0x50, 0x8000))
        return;
    register i32 facing asm("r6") = static_cast<i8>(actor[0x62]);
    asm("" : "+l"(facing));
    u32 animation;
    register u8 * state asm("r0");
    register u8 active asm("r1");
    if (facing == 0)
    {
        animation = *reinterpret_cast<u32 *>(actor + 0x50) + 0x9B6;
        if (*reinterpret_cast<u16 *>(actor + 4) == animation)
            return;
        SetActivityAnimation(actor + 0x30, animation);
        state = actor + 0x44;
        active = 1;
        asm("" : "+l"(state), "+l"(active));
        state[0] = active;
        state += 2;
        *state = facing;
    }
    else
    {
        animation = *reinterpret_cast<u32 *>(actor + 0x50) + 0x9BA;
        if (*reinterpret_cast<u16 *>(actor + 4) == animation)
            return;
        SetActivityAnimation(actor + 0x30, animation);
        state = actor + 0x44;
        register u8 initialFrame asm("r2") = 0;
        asm("" : "+l"(initialFrame));
        active = 1;
        asm("" : "+l"(state), "+l"(active));
        state[0] = active;
        state += 2;
        *state = initialFrame;
    }
    asm("" : "+l"(state), "+l"(active));
    ++state;
    asm("" : "+l"(state));
    *state = active;
    *reinterpret_cast<u16 *>(actor + 4) = animation;
}
asm(".pushsection .text.linkonce.after_npc_wrappers.080DE0AC,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_npc_wrappers.080DE134") void DispatchScriptSpriteLayerUpdates(SpriteLayerCollection * collection, LayerUpdate const * update)
{
    register u32 context asm("r9") = *collection->context;
    register u32 flags asm("r8") = update->flags;
    u32 tick = update->tick;
    asm("" : "+h"(context), "+h"(flags), "+l"(tick));
    void ** layerSlot = collection->layers;
    asm("" : "+l"(layerSlot));
    register u32 byteOffset asm("r1") = collection->count * 4;
    asm("" : "+l"(byteOffset));
    byteOffset += reinterpret_cast<u32>(collection);
    asm("" : "+l"(byteOffset));
    register void ** end asm("r6") = reinterpret_cast<void **>(byteOffset + 0xC);
    asm("" : "+l"(end));
    for (; layerSlot != end; ++layerSlot)
    {
        void * layer = *layerSlot;
        if (layer)
        {
            (*reinterpret_cast<SpriteLayerMethods **>(static_cast<u8 *>(layer) + 0x4C))->update(layer, context, flags, tick);
        }
    }
}
asm(".pushsection .text.linkonce.after_npc_wrappers.080DE134,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_npc_wrappers.080DE1B4") void DestroyScriptSpriteLayers(SpriteLayerCollection * collection, u32 flags)
{
    collection->vtable = vtable_unk_080E76D4;
    u32 iteratorScratch[1];
    void ** finish;
    u32 startScratch[1];
    void ** start;
    u8 * byteOffset = reinterpret_cast<u8 *>(collection->count * 4);
    asm("" : "+l"(byteOffset));
    asm("" : "=m"(iteratorScratch));
    finish = reinterpret_cast<void **>(byteOffset + reinterpret_cast<u32>(collection) + 0xC);
    asm("" : : "m"(finish));
    asm("" : "=m"(startScratch));
    start = collection->layers;
    asm("" : : "m"(start));
    for (;;)
    {
        register void ** cursor asm("r2") = finish;
        register void ** first asm("r0") = start;
        asm("" : "+l"(cursor), "+l"(first));
        register u32 done asm("r1") = 0;
        asm("" : "+l"(done));
        if (cursor == first)
            done = 1;
        if (done)
            break;
        register void ** slot asm("r0") = cursor - 1;
        asm("" : "+l"(slot));
        void * layer = *slot;
        if (layer)
            (*reinterpret_cast<SpriteLayerMethods **>(static_cast<u8 *>(layer) + 0x4C))->destroy(layer, 3);
        --finish;
    }
    collection->vtable = gBaseReactionSpriteVTable;
    if (flags & 1)
        __builtin_delete(collection);
}
asm(".pushsection .text.linkonce.after_npc_wrappers.080DE1B4,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_npc_wrappers.080E0D70") void DestroyClockDisplayData(u8 * data, u32 flags)
{
    {
            register u32 taskOffset asm("r1") = 832;
            asm("" : "+l"(taskOffset));
            TaskNode_Destroy(data + taskOffset, 2);
            register u32 resourceOffset asm("r0") = 824;
            asm("" : "+l"(resourceOffset));
            ReleaseTileResource(reinterpret_cast<TileResource *>(data + resourceOffset));
        }

        {
            register u32 taskOffset asm("r1") = 796;
            asm("" : "+l"(taskOffset));
            TaskNode_Destroy(data + taskOffset, 2);
            register u32 resourceOffset asm("r0") = 788;
            asm("" : "+l"(resourceOffset));
            ReleaseTileResource(reinterpret_cast<TileResource *>(data + resourceOffset));
        }

        {
            register u32 taskOffset asm("r1") = 764;
            asm("" : "+l"(taskOffset));
            TaskNode_Destroy(data + taskOffset, 2);
            register u32 resourceOffset asm("r0") = 756;
            asm("" : "+l"(resourceOffset));
            ReleaseOwnedResource(reinterpret_cast<TileResource *>(data + resourceOffset));
        }

        {
            register u32 taskOffset asm("r1") = 728;
            asm("" : "+l"(taskOffset));
            TaskNode_Destroy(data + taskOffset, 2);
            register u32 resourceOffset asm("r0") = 720;
            asm("" : "+l"(resourceOffset));
            ReleaseTileResource(reinterpret_cast<TileResource *>(data + resourceOffset));
        }

        {
            register u32 taskOffset asm("r1") = 692;
            asm("" : "+l"(taskOffset));
            TaskNode_Destroy(data + taskOffset, 2);
            register u32 resourceOffset asm("r0") = 680;
            asm("" : "+l"(resourceOffset));
            ReleaseTileResource(reinterpret_cast<TileResource *>(data + resourceOffset));
        }

        {
            register u32 taskOffset asm("r1") = 400;
            asm("" : "+l"(taskOffset));
            TaskNode_Destroy(data + taskOffset, 2);
            register u32 resourceOffset asm("r0") = 388;
            asm("" : "+l"(resourceOffset));
            ReleaseTileResource(reinterpret_cast<TileResource *>(data + resourceOffset));
        }

    TaskNode_Destroy(data + 0x68, 2);
    ReleaseOwnedResource(reinterpret_cast<TileResource *>(data + 0x60));
    *reinterpret_cast<void const **>(data + 0x30) = vtable_unk_080E5A28;
    *reinterpret_cast<void const **>(data) = vtable_unk_080E5A28;
    if (flags & 1)
        __builtin_delete(data);
}
asm(".pushsection .text.linkonce.after_npc_wrappers.080E0D70,\"ax\",%progbits\n.balign 4,0\n.popsection");

struct PauseMenuGraphics;

EC void * InitializePauseMenuAnimationData(void *, void const *) asm("InitSpriteAnimationData");
EC void * InitializePauseMenuAnimator(void *, void const *, u32, int) asm("InitSpriteAnimator");
EC void * InitializePauseMenuPalette(void *) asm("ResourceHandles_Initialize");
EC u32 ResourceHandle_Allocate(void *);
EC void * InitializePauseMenuTileHeap(void *) asm("TileHeapOwner_Initialize");
EC u32 TileHandle_Allocate(void *, u32);
EC void ReleasePauseMenuTiles(void *, u32) asm("TileHandle_Release");
EC void DestroyPauseMenuTileHeap(void *, u32) asm("TileHeapOwner_Destroy");
EC void * __builtin_new(u32);
EC u8 const gUnk_0871E7A8[];
EC u32 const gUnk_080F19CC[];
EC u8 const vtable_unk_080E77D0[];

EC SECTION(".text.linkonce.after_npc_wrappers.080E0A94") PauseMenuGraphics * InitializePauseMenuGraphics(void * graphics)
{
    u8 * state = static_cast<u8 *>(graphics);
    InitializePauseMenuAnimationData(graphics, gUnk_0871E7A8);
    register u8 * palette asm("r4") = state + 0x30;
    asm("" : "+l"(palette));
    InitializePauseMenuPalette(palette);
    reinterpret_cast<u32 *>(palette)[1] = ResourceHandle_Allocate(palette);
    register u32 * task asm("r0") = reinterpret_cast<u32 *>(state + 0x38);
    asm("" : "+l"(task));
    register u32 zero asm("r4") = 0;
    asm("" : "+l"(zero));
    *reinterpret_cast<u32 *>(state + 0x38) = zero;
    task[1] = zero;
    register u8 const * taskVtable asm("r6") = vtable_unk_080E77D0;
    asm("" : "+l"(taskVtable));
    task[2] = reinterpret_cast<u32>(taskVtable);
    task[3] = zero;
    task[4] = zero;
    task[5] = zero;
    register u8 * allocation asm("r0") = static_cast<u8 *>(__builtin_new(0x34));
    asm("" : "+l"(allocation));
    register u8 * cursor asm("r5") = allocation;
    asm("" : "+l"(cursor));
    InitializePauseMenuTileHeap(allocation);
    reinterpret_cast<u32 *>(cursor)[1] = TileHandle_Allocate(cursor, 2);
    task = reinterpret_cast<u32 *>(cursor + 8);
    asm("" : "+l"(task));
    *reinterpret_cast<u32 *>(cursor + 8) = zero;
    task[1] = zero;
    task[2] = reinterpret_cast<u32>(taskVtable);
    task[3] = zero;
    task[4] = zero;
    task[5] = zero;
    task += 6;
    asm("" : "+l"(task));
    register u8 * source asm("r1") = state;
    asm("" : "+l"(source));
    register u32 cursorAnimation asm("r2") = 7;
    asm("" : "+l"(cursorAnimation));
    InitializePauseMenuAnimator(task, source, cursorAnimation, 0x100);
    *reinterpret_cast<u8 **>(state + 0x50) = cursor;
    register u8 ** tabs asm("r1") = reinterpret_cast<u8 **>(state + 0x54);
    asm("" : "+l"(tabs));
    register i32 remainingTabs asm("r0") = 6;
    asm("" : "+l"(remainingTabs));
    register u8 * emptyTab asm("r3") = 0;
    asm("" : "+l"(emptyTab));
    register i32 limit asm("r2") = -1;
    asm("" : "+l"(limit));
    do
    {
        *tabs++ = emptyTab;
        --remainingTabs;
    } while (remainingTabs != limit);
    register u32 storageOffset asm("r0") = 0x70;
    asm("" : "+l"(storageOffset));
    register u8 * label asm("r8") = storageOffset + state;
    asm("" : "+h"(label));
    register u32 heapOffset asm("r2") = 0xdd;
    asm("" : "+l"(heapOffset));
    heapOffset *= 4;
    asm("" : "+l"(heapOffset));
    register u8 * heap asm("r4") = state + heapOffset;
    asm("" : "+l"(heap));
    register i32 heapsLeft asm("r5") = 2;
    asm("" : "+l"(heapsLeft));
    register u32 emptyHandle asm("sb") = 0;
    asm("" : "+h"(emptyHandle));
    register i32 lastHeap asm("r6") = -1;
    asm("" : "+l"(lastHeap));
    do
    {
        InitializePauseMenuTileHeap(heap);
        reinterpret_cast<u32 *>(heap)[1] = emptyHandle;
        heap += 8;
        --heapsLeft;
    } while (heapsLeft != lastHeap);
    register u32 taskOffset asm("r0") = 0xc7;
    asm("" : "+l"(taskOffset));
    taskOffset *= 4;
    asm("" : "+l"(taskOffset));
    task = reinterpret_cast<u32 *>(label + taskOffset);
    asm("" : "+l"(task));
    register i32 tasksLeft asm("r2") = 5;
    asm("" : "+l"(tasksLeft));
    register u32 emptyField asm("r1") = 0;
    asm("" : "+l"(emptyField));
    register u8 const * labelVtable asm("r4") = vtable_unk_080E77D0;
    asm("" : "+l"(labelVtable));
    register i32 lastTask asm("r3") = -1;
    asm("" : "+l"(lastTask));
    do
    {
        task[0] = emptyField;
        task[1] = emptyField;
        task[2] = reinterpret_cast<u32>(labelVtable);
        task[3] = emptyField;
        task[4] = emptyField;
        task[5] = emptyField;
        task += 6;
        --tasksLeft;
    } while (tasksLeft != lastTask);
    register u32 tileRow asm("r6") = 0;
    asm("" : "+l"(tileRow));
    register u32 handleOffset asm("r5") = 0xc2;
    asm("" : "+l"(handleOffset));
    handleOffset *= 4;
    asm("" : "+l"(handleOffset));
    register u32 * handle asm("r5") = reinterpret_cast<u32 *>(label + handleOffset);
    asm("" : "+l"(handle));
    do
    {
        heap = label + tileRow * 8;
        asm("" : "+l"(heap));
        register u32 tileOffset asm("r0") = 0xc1;
        asm("" : "+l"(tileOffset));
        tileOffset *= 4;
        asm("" : "+l"(tileOffset));
        heap += tileOffset;
        register u32 previousHandle asm("r1") = *handle;
        asm("" : "+l"(previousHandle));
        ReleasePauseMenuTiles(heap, previousHandle);
        *handle = TileHandle_Allocate(heap, 3);
        handle += 2;
        ++tileRow;
    } while (tileRow <= 2);
    register u32 startTab asm("r2") = 0;
    asm("" : "+l"(startTab));
    register u32 tabIndex asm("r8") = startTab;
    asm("" : "+h"(tabIndex));
    register u32 emptyTaskField asm("r6") = 0;
    asm("" : "+l"(emptyTaskField));
    register u32 tabOffset asm("r0") = 0x54;
    asm("" : "+l"(tabOffset));
    tabOffset += reinterpret_cast<u32>(state);
    asm("" : "+l"(tabOffset));
    register u8 ** tabSlot asm("sb") = reinterpret_cast<u8 **>(tabOffset);
    asm("" : "+h"(tabSlot));
    do
    {
        register u8 * tab asm("r4") = static_cast<u8 *>(__builtin_new(0x34));
        asm("" : "+l"(tab));
        register u8 const * constUnused asm("r1") = reinterpret_cast<u8 const *>(gUnk_080F19CC);
        asm("" : "+l"(constUnused));
        register u32 animation asm("r5") = reinterpret_cast<u32 const *>(constUnused)[tabIndex];
        InitializePauseMenuTileHeap(tab);
        reinterpret_cast<u32 *>(tab)[1] = TileHandle_Allocate(tab, 2);
        register u32 * upload asm("r1") = reinterpret_cast<u32 *>(tab + 8);
        asm("" : "+l"(upload));
        *reinterpret_cast<u32 *>(tab + 8) = emptyTaskField;
        upload[1] = emptyTaskField;
        upload[2] = reinterpret_cast<u32>(vtable_unk_080E77D0);
        upload[3] = emptyTaskField;
        upload[4] = emptyTaskField;
        upload[5] = emptyTaskField;
        InitializePauseMenuAnimator(tab + 0x20, state, animation, 0x100);
        register u8 * oldTab asm("r5") = *tabSlot;
        asm("" : "+l"(oldTab));
        if (tab != oldTab)
        {
            register u8 * displacedTab asm("r5") = oldTab;
            register u32 noTab asm("r0") = 0;
            if (displacedTab != reinterpret_cast<u8 *>(noTab))
            {
                TaskNode_Destroy(displacedTab + 8, 2);
                ReleasePauseMenuTiles(displacedTab, reinterpret_cast<u32 *>(displacedTab)[1]);
                DestroyPauseMenuTileHeap(displacedTab, 2);
                __builtin_delete(displacedTab);
            }
        }
        register u8 ** slot asm("r2") = tabSlot;
        asm("" : "+l"(slot));
        ++slot;
        asm("" : "+l"(slot));
        tabSlot = slot;
        asm("" : "+h"(tabSlot));
        --slot;
        asm("" : "+l"(slot));
        // Store the installed tab and advance the slot pointer.
        asm volatile("stmia %0!, {%1}" : "+l"(slot) : "l"(tab) : "memory");
        register u32 advance asm("r0") = 1;
        asm("" : "+l"(advance));
        tabIndex += advance;
        asm("" : "+h"(tabIndex));
        register u32 nextTab asm("r2") = tabIndex;
        asm("" : "+l"(nextTab));
        if (nextTab > 6)
        break;
    } while (true);
    return reinterpret_cast<PauseMenuGraphics *>(state);
}
// Zero-pad this routine to the next word boundary.
asm(".pushsection .text.linkonce.after_npc_wrappers.080E0A94,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_npc_wrappers.080E0C38") void DestroyPauseMenuGraphics(PauseMenuGraphics * graphics, int flags)
{
    register u8 * state asm("r6") = reinterpret_cast<u8 *>(graphics);
    asm("" : "+l"(state));
    u32 savedFlags = flags;
    asm("" : "+m"(savedFlags));
    register u8 * tileStorage asm("r8") = state + 0x70;
    asm("" : "+h"(tileStorage));
    register u32 taskOffset asm("r1") = 0xe3;
    asm("" : "+l"(taskOffset));
    taskOffset *= 4;
    asm("" : "+l"(taskOffset));
    u8 * firstTask = state + taskOffset;
    if (firstTask)
    {
        taskOffset += 0x90;
        asm("" : "+l"(taskOffset));
        register u8 * task asm("r4") = state + taskOffset;
        if (firstTask != task)
        {
            register u32 offset asm("r0") = 0xe3;
            asm("" : "+l"(offset));
            offset *= 4;
            asm("" : "+l"(offset));
            register u8 * begin asm("r5") = state + offset;
            asm("" : "+l"(begin));
            do
            {
                task -= 0x18;
                (*reinterpret_cast<void (***)(u8 *, u32)>(task + 8))[3](task, 0);
            } while (begin != task);
        }
    }
    register u32 heapOffset asm("r5") = 0xc1;
    asm("" : "+l"(heapOffset));
    heapOffset *= 4;
    asm("" : "+l"(heapOffset));
    register u8 * firstHeap asm("r5") = tileStorage + heapOffset;
    asm("" : "+l"(firstHeap));
    u8 * firstOwner = state + 0x54;
    register u32 uploadOffset asm("r1") = 0x38;
    asm("" : "+l"(uploadOffset));
    register u8 * uploadAddress asm("r1") = reinterpret_cast<u8 *>(uploadOffset);
    asm("" : "+l"(uploadAddress));
    uploadAddress += reinterpret_cast<u32>(state);
    asm("" : "+l"(uploadAddress));
    register u8 * uploadTask asm("sl") = uploadAddress;
    asm("" : "+h"(uploadTask));
    register u8 * paletteOwner asm("sb") = state + 0x30;
    asm("" : "+h"(paletteOwner));
    if (firstHeap)
    {
        register u32 offset asm("r4") = 0xc7;
        asm("" : "+l"(offset));
        offset *= 4;
        asm("" : "+l"(offset));
        register u8 * heap asm("r4") = tileStorage + offset;
        if (firstHeap != heap)
        {
            do
            {
                heap -= 8;
                TileHandle_Release(reinterpret_cast<TileResource *>(heap), *reinterpret_cast<u32 *>(heap + 4));
                TileHeapOwner_Destroy(reinterpret_cast<TileResource *>(heap), 2);
            } while (firstHeap != heap);
        }
    }
    if (firstOwner)
    {
        register u8 * slot asm("r5") = state + 0x70;
        while (firstOwner != slot)
        {
            slot -= 4;
            register u8 * owner asm("r4") = *reinterpret_cast<u8 **>(slot);
            if (!owner)
                continue;
            TaskNode_Destroy(owner + 8, 2);
            TileHandle_Release(reinterpret_cast<TileResource *>(owner), *reinterpret_cast<u32 *>(owner + 4));
            TileHeapOwner_Destroy(reinterpret_cast<TileResource *>(owner), 2);
            __builtin_delete(owner);
        }
    }
    register u8 * mainOwner asm("r4") = *reinterpret_cast<u8 **>(state + 0x50);
    if (mainOwner)
    {
        TaskNode_Destroy(mainOwner + 8, 2);
        TileHandle_Release(reinterpret_cast<TileResource *>(mainOwner), *reinterpret_cast<u32 *>(mainOwner + 4));
        TileHeapOwner_Destroy(reinterpret_cast<TileResource *>(mainOwner), 2);
        __builtin_delete(mainOwner);
    }
    TaskNode_Destroy(uploadTask, 2);
    register u8 * palette asm("r0") = paletteOwner;
    asm("" : "+l"(palette));
    ResourceHandle_Release(reinterpret_cast<TileResource *>(palette), *reinterpret_cast<u32 *>(palette + 4));
    ResourceHandles_Destroy(reinterpret_cast<TileResource *>(paletteOwner), 2);
    *reinterpret_cast<u8 const **>(state) = vtable_unk_080E5A28;
    register u32 deleteFlag asm("r0") = 1;
    asm("" : "+l"(deleteFlag));
    register u32 flagBits asm("r1") = savedFlags;
    asm("" : "+l"(flagBits));
    deleteFlag &= flagBits;
    asm("" : "+l"(deleteFlag));
    if (deleteFlag)
        __builtin_delete(state);
}
asm(".pushsection .text.linkonce.after_npc_wrappers.080E0C38,\"ax\",%progbits\n.balign 4,0\n.popsection");

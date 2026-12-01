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

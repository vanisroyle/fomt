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

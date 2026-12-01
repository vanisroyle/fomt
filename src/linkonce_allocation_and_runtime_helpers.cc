#include "dma_queue.hh"
#include "scene.hh"
#include <stddef.h>
#include <stdlib.h>

struct MessageWindow;
struct ScriptActor;
struct JoybusSceneStatus;
struct JoybusDialogue
{
    STRUCT_PAD(0x00, 0x1C8);
    u32 windowStorage;
    STRUCT_PAD(0x1CC, 0x1D4);
    u32 nextStep;
    STRUCT_PAD(0x1D8, 0x3D8);
    u32 transferWord;
    u32 expectedWord;
};

struct JoybusSceneStatusVtable
{
    STRUCT_PAD(0x00, 0x4C);
    u32 (*isBusy)(JoybusSceneStatus *);
};

struct JoybusTransferStatus
{
    u32 prefix;
    u32 receivedWord;
};

struct JoybusSceneStatus
{
    JoybusSceneStatusVtable const * vtable;
    STRUCT_PAD(0x04, 0x14);
    JoybusTransferStatus * transfer;
    u32 expectedWord;
    STRUCT_PAD(0x1C, 0x1B8);
    u8 useTransferFlags;
    u8 firstFlag;
    u8 secondFlag;
    u8 thirdFlag;
};

struct DmaCommandVector
{
    DmaCommand * begin;
    DmaCommand * end;
};

struct ScriptActorQueue
{
    STRUCT_PAD(0x00, 0x30);
    ScriptActor * actors[100];
    u32 count;
};

struct LinkonceSceneFactory
{
    void const * vtable;
    SmartPtr<AUnk_0800080C> next;
    void * context;
    u32 arguments[4];
    u8 argument;
};

struct LinkonceOwnedHandle
{
    void * owner;
    u32 handle;
};

struct LinkonceHandleVector
{
    LinkonceOwnedHandle * begin;
    LinkonceOwnedHandle * end;
    u32 unused;
    LinkonceOwnedHandle * limit;
};

struct LinkonceCacheNode
{
    u8 color;
    LinkonceCacheNode * parent;
    LinkonceCacheNode * left;
    LinkonceCacheNode * right;
    u32 key;
    u32 value;
};

struct LinkonceCacheTree
{
    u32 bookkeeping;
    LinkonceCacheNode * header;
    u32 size;
};

struct LinkonceMapCache
{
    u32 nextTile;
    u32 nextPalette;
    LinkonceCacheTree tree;
};

struct MapTileCacheLayer
{
    u32 cells[8];
};

struct MapTileCacheSnapshot
{
    u8 width;
    u8 height;
    MapTileCacheLayer layers[2];
    LinkonceOwnedHandle tiles[2];
};

struct ScriptLayerSet
{
    STRUCT_PAD(0x00, 0x04);
    void const * vtable;
    u32 count;
    void * layers[0];
};

struct LayerSetMethods
{
    u32 prefix[2];
    void (*destroy)(void *, u32);
    void (*update)(void *);
};

struct ScriptTextValue
{
    u8 kind;
    STRUCT_PAD(0x01, 0x04);
    char text[32];
};

EC u16 Irq_Disable(u16);
EC u16 Irq_Enable(u16);

struct ScopedVBlankIrqDisable
{
    ScopedVBlankIrqDisable(u16 mask) { previouslyEnabled = mask & Irq_Disable(mask); }
    ~ScopedVBlankIrqDisable()
    {
        if (previouslyEnabled)
            Irq_Enable(previouslyEnabled);
    }
    u16 previouslyEnabled;
};

template<class Buffer> struct LinkonceDmaTask
{
    STRUCT_PAD(0x00, 0x0C);
    Buffer * queue;
};

template<unsigned Depth> struct LinkonceAllocationNode
{
    u8 full;
    u8 empty;
    LinkonceAllocationNode<Depth - 1> children[2];
};
template<> struct LinkonceAllocationNode<0> { u32 bits; };

EC void AllocationBitset_FreeBlock(LinkonceAllocationNode<0> *, u32, u32);
EC void TaskList_Clear(void *);
EC void TaskList_Append(void *, void *);
EC void TaskList_Remove(void *, void *);
EC void TaskList_Splice(void *, void *);
EC void TaskList_SwapHeads(void *, void *);
EC void TaskList_Destroy(void *, u32);
EC void IrqTaskList_Clear(void *);
EC u8 const gIrqTaskListVtable[];
EC void ResourceHandles_Initialize(LinkonceOwnedHandle *);
EC u32 ResourceHandle_Retain(LinkonceOwnedHandle *, u32);
EC void ResourceHandle_Release(LinkonceOwnedHandle *, u32);
EC void ResourceHandles_Destroy(LinkonceOwnedHandle *, u32);
EC void TileHeapOwner_Initialize(LinkonceOwnedHandle *);
EC void TileHandle_Release(LinkonceOwnedHandle *, u32);
EC u32 TileHandle_Retain(LinkonceOwnedHandle *, u32);
EC void TileHeapOwner_Destroy(LinkonceOwnedHandle *, u32);
EC void HardwareContext_Destroy(void *, u32);
EC void DestroyMessageWindow(MessageWindow *, u32);
EC u8 const vtable_unk_080E5A28[];
EC void DestroyFarmReportPanel(void *, u32) asm("func_08076E0C");
EC void * RetryAllocationWithFailureHandler(u32);
EC i32 GetMessageWindowPhase(MessageWindow *);
EC u32 GetMessageWindowSelection(MessageWindow *);
EC void ConfigureMessageWindowChoices(MessageWindow *, char const *, char const *, char const *, char const *, char const *, char const *, void const *);
EC void ConfigureMessageWindowPromptChoices(MessageWindow *, char const *, char const *, char const *, char const *, char const *, void const *);
EC char const gUnk_08100588[], gUnk_0810058C[], gUnk_08100590[];
EC char * strcpy(char *, char const *);
EC void * __builtin_new(u32);
EC u8 const vtable_unk_080E5E84[];
EC u8 const vtable_unk_080E82B8[];
EC u8 const vtable_unk_080E8288[];
EC u8 const vtable_unk_080E8298[];
EC u8 const vtable_unk_080E82A8[];
EC void DmaCommand_ExecuteRange(DmaCommand const *, DmaCommand const *);
EC void DestroySavedItemCollections(u8 *, u32);
EC void DestroySavedActorCollections(u8 *, u32);
EC u32 AllocationBitset_AllocateBlock(LinkonceAllocationNode<0> *, u32);
EC void AllocationTreeLeafPair_MarkFull(LinkonceAllocationNode<1> *);
EC void AllocationTreeLeafPair_MarkEmpty(LinkonceAllocationNode<1> *);
EC void AllocationTreeLeafPair_FreeBlock(LinkonceAllocationNode<1> *, u32, u32);
EC void AllocationTreeFourLeafSubtree_MarkFull(LinkonceAllocationNode<2> *);
EC void AllocationTreeFourLeafSubtree_MarkEmpty(LinkonceAllocationNode<2> *);
EC void AllocationTreeFourLeafSubtree_FreeBlock(LinkonceAllocationNode<2> *, u32, u32);
EC u32 AllocationTreeFourLeafSubtree_AllocateBlock(LinkonceAllocationNode<2> *, u32);
EC void AllocationTreeFourLeafSubtree_MarkRangeFull(LinkonceAllocationNode<2> *, u32, u32);
EC void AllocationTreeFourLeafSubtree_MarkRangeEmpty(LinkonceAllocationNode<2> *, u32, u32);
EC void AllocationTreeEightLeafSubtree_MarkFull(LinkonceAllocationNode<3> *);
EC void AllocationTreeEightLeafSubtree_MarkEmpty(LinkonceAllocationNode<3> *);
EC void AllocationTreeEightLeafSubtree_FreeBlock(LinkonceAllocationNode<3> *, u32, u32);
EC u32 AllocationTreeEightLeafSubtree_AllocateBlock(LinkonceAllocationNode<3> *, u32);
EC void AllocationTreeBranch_MarkFull(LinkonceAllocationNode<4> *);
EC void AllocationTreeBranch_MarkEmpty(LinkonceAllocationNode<4> *);

inline u32 const & LinkonceAllocationMin(u32 const & lhs, u32 const & rhs)
{
    return rhs < lhs ? rhs : lhs;
}

inline bool LinkonceAllocationIndexValid(u32 index, u32 maxIndex) { return index <= maxIndex; }

inline u32 LinkonceAllocationValue(u32 value) { return value; }

inline u32 IsAllocationLeafFull(LinkonceAllocationNode<0> const * node)
{
    register u32 isFull asm("r1") = 0;
    asm("" : "+l"(isFull));
    register u32 bits asm("r0") = node->bits;
    asm("" : "+l"(bits));
    if (bits + 1 == 0)
        isFull = 1;
    return isFull;
}

inline bool LinkonceBitsetIsEmpty(LinkonceAllocationNode<0> const * node) { return node->bits == 0; }

inline u32 LinkonceAllocationBitMask(u32 bits)
{
    u32 nextBit = 1;
    asm("lsl %0, %1" : "+l"(nextBit) : "l"(bits) : "cc");
    return nextBit - 1;
}

template<class Node> inline u8 LinkonceBranchIsEmpty(Node const * node)
{
    asm("" : "+l"(node));
    return node->empty;
}

inline u8 AllocationBranchChildIsEmpty(LinkonceAllocationNode<4> * node)
{
    register LinkonceAllocationNode<3> * child asm("r0") = &node->children[1];
    asm("" : "+l"(child));
    return child->empty;
}

template<class T>
inline void WalkTrivialSaveSlots(u8 * base, u32 countOffset, u32 entriesOffset)
{
    u8 * vector = base + countOffset;
    T * end = reinterpret_cast<T *>(vector + sizeof(u32) + *reinterpret_cast<u32 *>(vector) * sizeof(T));
    T * first = reinterpret_cast<T *>(base + entriesOffset);
    while (first != end)
        ++first;
}

typedef SmartPtr<AScene> LinkonceSceneResult;
inline void * operator new(size_t, LinkonceSceneResult * address) { return address; }

#define DEFINE_MAP_SCRIPT_INITIALIZER(name, vtable) \
    inline AScene * name(u8 * storage, LinkonceSceneFactory * factory) \
    { \
        AUnk_0800080C * next = factory->next.Move(); \
        void * context = factory->context; \
        *reinterpret_cast<void const **>(storage) = vtable; \
        SmartPtr<AUnk_0800080C> movedNext(next); \
        *reinterpret_cast<AUnk_0800080C **>(storage + 4) = movedNext.Move(); \
        *reinterpret_cast<void **>(storage + 8) = context; \
        return reinterpret_cast<AScene *>(storage); \
    }

DEFINE_MAP_SCRIPT_INITIALIZER(InitializeMapScriptScene, vtable_unk_080E5E84)
DEFINE_MAP_SCRIPT_INITIALIZER(InitializeAlternateMapScriptScene, vtable_unk_080E82B8)

#undef DEFINE_MAP_SCRIPT_INITIALIZER

#define DEFINE_ARGUMENT_SCRIPT_INITIALIZER(name, vtable) \
    inline AScene * name(u8 * storage, LinkonceSceneFactory * factory) \
    { \
        AUnk_0800080C * next = factory->next.Move(); \
        void * context = factory->context; \
        u32 argument = factory->arguments[0]; \
        *reinterpret_cast<void const **>(storage) = vtable; \
        SmartPtr<AUnk_0800080C> movedNext(next); \
        *reinterpret_cast<AUnk_0800080C **>(storage + 4) = movedNext.Move(); \
        *reinterpret_cast<void **>(storage + 8) = context; \
        *reinterpret_cast<u32 *>(storage + 12) = argument; \
        return reinterpret_cast<AScene *>(storage); \
    }

DEFINE_ARGUMENT_SCRIPT_INITIALIZER(InitializeWordArgumentScriptScene, vtable_unk_080E8288)
DEFINE_ARGUMENT_SCRIPT_INITIALIZER(InitializeFirstAlternateWordArgumentScriptScene, vtable_unk_080E8298)
DEFINE_ARGUMENT_SCRIPT_INITIALIZER(InitializeSecondAlternateWordArgumentScriptScene, vtable_unk_080E82A8)

#undef DEFINE_ARGUMENT_SCRIPT_INITIALIZER

inline AScene * InitializeByteArgumentScriptScene(u8 * storage, LinkonceSceneFactory * factory)
{
    AUnk_0800080C * next = factory->next.Move();
    u8 argument = reinterpret_cast<u8 *>(factory)[0x10];
    void * context = factory->context;
    u32 argument0 = factory->arguments[0];
    *reinterpret_cast<void const **>(storage) = vtable_unk_080E82B8 + 0x10;
    SmartPtr<AUnk_0800080C> movedNext(next);
    *reinterpret_cast<AUnk_0800080C **>(storage + 4) = movedNext.Move();
    *reinterpret_cast<void **>(storage + 8) = context;
    *reinterpret_cast<u32 *>(storage + 12) = argument0;
    storage[16] = argument;
    return reinterpret_cast<AScene *>(storage);
}

EC SECTION(".text.linkonce.before_animal_assignment.080D406C") void DestroySceneTransitionMessage(u8 * scene, u32 flags)
{
    LinkonceOwnedHandle * resource = reinterpret_cast<LinkonceOwnedHandle *>(scene + 0x54);
    ResourceHandle_Release(resource, resource->handle);
    ResourceHandles_Destroy(resource, 2);
    LinkonceOwnedHandle * tiles = resource - 1;
    TileHandle_Release(tiles, tiles->handle);
    TileHeapOwner_Destroy(tiles, 2);
    *reinterpret_cast<void const **>(scene + 0x1C) = vtable_unk_080E5A28;
    DestroyMessageWindow(reinterpret_cast<MessageWindow *>(scene + 0x10), 2);
    void * object = *reinterpret_cast<void **>(scene + 0xC);
    if (object)
        (*reinterpret_cast<LayerSetMethods const **>(object))->destroy(object, 3);
    HardwareContext_Destroy(scene, flags);
}
asm(".pushsection .text.linkonce.before_animal_assignment.080D406C,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.before_animal_assignment.080D4480") void DestroyExpandedSaveState(u8 * data, u32 flags)
{
    WalkTrivialSaveSlots<u8>(data, 0x1ca0, 0x1ca4);
    DestroySavedItemCollections(data + 0x1C38, 2);
    DestroySavedActorCollections(data + 0x1AA8, 2);
    if (flags & 1)
        delete data;
}
asm(".pushsection .text.linkonce.before_animal_assignment.080D4480,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_animal_assignment.080D6B00") void DestroySavedItemCollections(u8 * data, u32 flags)
{
    WalkTrivialSaveSlots<u16>(data, 0x24, 0x28);
    WalkTrivialSaveSlots<u32>(data, 0x0, 0x4);
    if (flags & 1)
        delete data;
}
asm(".pushsection .text.linkonce.after_animal_assignment.080D6B00,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_animal_assignment.080D6C08") void DestroySavedActorCollections(u8 * data, u32 flags)
{
    WalkTrivialSaveSlots<u64>(data, 0xfc, 0x100);
    WalkTrivialSaveSlots<u64>(data, 0x8, 0xc);
    if (flags & 1)
        delete data;
}
asm(".pushsection .text.linkonce.after_animal_assignment.080D6C08,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_animal_assignment.080D6F7C") void AllocationTreeLeafPair_MarkRangeFull(LinkonceAllocationNode<1> * self, u32 start, u32 count)
{
    if (start <= 63 && LinkonceAllocationValue(count) != 0)
    {
        if (start == 0 && count > 63)
        {
            AllocationTreeLeafPair_MarkFull(self);
            return;
        }
        if (start < 32)
        {
            register u32 leftCount asm("r0") = LinkonceAllocationMin(count, 32 - start);
            asm("" : "+l"(leftCount));
            self->children[0].bits |= LinkonceAllocationBitMask(leftCount) << start;
        }
        register u32 end asm("r0") = start + count;
        asm("" : "+l"(end));
        if (end > 32)
        {
            u32 rightStart = 0;
            if (start >= 32)
                rightStart = start - 32;
            u32 rightCount = end - 32;
            rightCount -= rightStart;
            self->children[1].bits |= LinkonceAllocationBitMask(rightCount) << rightStart;
        }
        self->full = IsAllocationLeafFull(&self->children[0]) && IsAllocationLeafFull(&self->children[1]);
        self->empty = 0;
    }
}
asm(".pushsection .text.linkonce.after_animal_assignment.080D6F7C,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_animal_assignment.080D71AC") void AllocationTreeLeafPair_MarkRangeEmpty(LinkonceAllocationNode<1> * self, u32 start, u32 count)
{
    if (start <= 63 && LinkonceAllocationValue(count) != 0)
    {
        if (start == 0 && count > 63)
        {
            AllocationTreeLeafPair_MarkEmpty(self);
            return;
        }
        if (start < 32)
        {
            register u32 leftCount asm("r0") = LinkonceAllocationMin(count, 32 - start);
            asm("" : "+l"(leftCount));
            self->children[0].bits &= ~(LinkonceAllocationBitMask(leftCount) << start);
        }
        register u32 end asm("r0") = start + count;
        asm("" : "+l"(end));
        if (end > 32)
        {
            u32 rightStart = 0;
            if (start >= 32)
                rightStart = start - 32;
            u32 rightCount = end - 32;
            rightCount -= rightStart;
            self->children[1].bits &= ~(LinkonceAllocationBitMask(rightCount) << rightStart);
        }
        self->full = 0;
        self->empty = LinkonceBitsetIsEmpty(&self->children[0]) && LinkonceBitsetIsEmpty(&self->children[1]);
    }
}
asm(".pushsection .text.linkonce.after_animal_assignment.080D71AC,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_animal_assignment.080D6DB8") void ReserveResourceHandleVector(LinkonceHandleVector * slots, u32 capacity)
{
    LinkonceHandleVector * vector = slots;
    asm("" : "+l"(vector));
    register LinkonceOwnedHandle * limit asm("r0");
    register LinkonceOwnedHandle * oldBegin asm("r2");
    limit = vector->limit;
    oldBegin = vector->begin;
    asm("" : "+l"(limit), "+l"(oldBegin));
    if (static_cast<u32>(limit - oldBegin) >= capacity)
        return;
    register LinkonceOwnedHandle * oldEnd asm("r3");
    oldEnd = vector->end;
    asm("" : "+l"(oldEnd));
    register u32 count asm("sl") = oldEnd - oldBegin;
    asm("" : "+h"(count));
    register LinkonceOwnedHandle * newBegin asm("r6");
    register u32 bytes asm("r8");
    if (oldBegin)
    {
        register LinkonceOwnedHandle * source asm("r5") = oldBegin;
        register LinkonceOwnedHandle * end asm("r6") = oldEnd;
        asm("" : "+l"(source), "+l"(end));
        register LinkonceOwnedHandle * allocated asm("r0");
        if (capacity)
        {
            register u32 request asm("r4") = capacity * sizeof(LinkonceOwnedHandle);
            asm("" : "+l"(request));
            allocated = static_cast<LinkonceOwnedHandle *>(malloc(request));
            bytes = request;
            asm("" : "+h"(bytes), "+l"(allocated));
            if (!allocated)
                allocated = static_cast<LinkonceOwnedHandle *>(RetryAllocationWithFailureHandler(bytes));
        }
        else
        {
            allocated = 0;
            asm("" : "+l"(allocated));
            bytes = reinterpret_cast<u32>(allocated);
            asm("" : "+h"(bytes));
        }
        register LinkonceOwnedHandle * allocation asm("sb") = allocated;
        asm("" : "+h"(allocation));
        register LinkonceOwnedHandle * destination asm("r4") = allocation;
        asm("" : "+l"(destination));
        count *= sizeof(LinkonceOwnedHandle);
        asm("" : "+h"(count));
        for (; source != end; ++source, ++destination)
        {
            if (destination)
            {
                ResourceHandles_Initialize(destination);
                destination->handle = ResourceHandle_Retain(destination, source->handle);
            }
        }
        newBegin = allocation;
        asm("" : "+l"(newBegin));
        register LinkonceOwnedHandle * finish asm("r5");
        register LinkonceOwnedHandle * cursor asm("r4");
        finish = vector->end;
        cursor = vector->begin;
        asm("" : "+l"(finish), "+l"(cursor));
        for (; cursor != finish; ++cursor)
        {
            register u32 handle asm("r1") = cursor->handle;
            asm("" : "+l"(handle) : "l"(cursor));
            ResourceHandle_Release(cursor, handle);
            asm("" : "+l"(cursor));
            ResourceHandles_Destroy(cursor, 2);
        }
        register LinkonceOwnedHandle * before asm("r0");
        before = vector->begin;
        asm("" : "+l"(before));
        if (before)
            free(before);
    }
    else
    {
        register LinkonceOwnedHandle * allocated asm("r0");
        if (capacity)
        {
            register u32 request asm("r4") = capacity * sizeof(LinkonceOwnedHandle);
            asm("" : "+l"(request));
            allocated = static_cast<LinkonceOwnedHandle *>(malloc(request));
            bytes = request;
            asm("" : "+h"(bytes), "+l"(allocated));
            if (!allocated)
                allocated = static_cast<LinkonceOwnedHandle *>(RetryAllocationWithFailureHandler(bytes));
        }
        else
        {
            allocated = 0;
            asm("" : "+l"(allocated));
            bytes = reinterpret_cast<u32>(allocated);
            asm("" : "+h"(bytes));
        }
        newBegin = allocated;
        asm("" : "+l"(newBegin));
        // Convert the retained slot count to bytes using the original scratch register.
        asm("mov r1, %0\n\tlsl r1, r1, #3\n\tmov %0, r1" : "+h"(count) : : "r1");
    }
    register u32 offset asm("r2") = count;
    asm("" : "+l"(offset));
    register LinkonceOwnedHandle * newEnd asm("r0");
    // Add the live byte count to the new allocation base.
    asm("add %0, %1, %2" : "=l"(newEnd) : "l"(offset), "l"(newBegin));
    offset = bytes;
    asm("" : "+l"(offset));
    register LinkonceOwnedHandle * newLimit asm("r1");
    // Compute the allocation limit in the same operand order.
    asm("add %0, %1, %2" : "=l"(newLimit) : "l"(offset), "l"(newBegin));
    vector->begin = newBegin;
    vector->end = newEnd;
    vector->limit = newLimit;
}
// Retain the original word alignment after the Thumb return.
asm(".pushsection .text.linkonce.after_animal_assignment.080D6DB8,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_animal_assignment.080D7014") void AllocationTreeFourLeafSubtree_MarkRangeFull(LinkonceAllocationNode<2> * self, u32 start, u32 count)
{
    if (start <= 127 && LinkonceAllocationValue(count) != 0)
    {
        if (start == 0 && count > 127)
        {
            AllocationTreeFourLeafSubtree_MarkFull(self);
            return;
        }
        if (start < 64)
        {
            u32 leftCount = LinkonceAllocationMin(count, 64 - start);
            AllocationTreeLeafPair_MarkRangeFull(&self->children[0], start, leftCount);
        }
        register u32 end asm("r0") = start + count;
        asm("" : "+l"(end));
        if (end > 64)
        {

            u32 rightStart = 0;
            if (start >= 64)
                rightStart = start - 64;
            u32 rightCount = end - 64;
            rightCount -= rightStart;
            AllocationTreeLeafPair_MarkRangeFull(&self->children[1], rightStart, rightCount);
        }
        self->full = self->children[0].full && self->children[1].full;
        self->empty = 0;
    }
}
asm(".pushsection .text.linkonce.after_animal_assignment.080D7014,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_animal_assignment.080D7094") void AllocationTreeEightLeafSubtree_MarkRangeFull(LinkonceAllocationNode<3> * self, u32 start, u32 count)
{
    if (start <= 255 && LinkonceAllocationValue(count) != 0)
    {
        if (start == 0 && count > 255)
        {
            AllocationTreeEightLeafSubtree_MarkFull(self);
            return;
        }
        if (start < 128)
        {
            u32 leftCount = LinkonceAllocationMin(count, 128 - start);
            AllocationTreeFourLeafSubtree_MarkRangeFull(&self->children[0], start, leftCount);
        }
        register u32 end asm("r0") = start + count;
        asm("" : "+l"(end));
        if (end > 128)
        {

            u32 rightStart = 0;
            if (start >= 128)
                rightStart = start - 128;
            u32 rightCount = end - 128;
            rightCount -= rightStart;
            AllocationTreeFourLeafSubtree_MarkRangeFull(&self->children[1], rightStart, rightCount);
        }
        self->full = self->children[0].full && self->children[1].full;
        self->empty = 0;
    }
}
asm(".pushsection .text.linkonce.after_animal_assignment.080D7094,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_animal_assignment.080D7118") void AllocationTreeBranch_MarkRangeFull(LinkonceAllocationNode<4> * self, u32 start, u32 count)
{
    register u32 limit asm("r1") = 511;
    asm("" : "+l"(limit));
    if (start <= limit)
    {
        register u32 length asm("r0") = count;
        asm("" : "+l"(length));
        if (!length)
            return;
        if (start == 0 && length > limit)
        {
            AllocationTreeBranch_MarkFull(self);
            return;
        }
        if (start < 256)
        {
            u32 leftCount = LinkonceAllocationMin(count, 256 - start);
            AllocationTreeEightLeafSubtree_MarkRangeFull(&self->children[0], start, leftCount);
        }
        register u32 savedCount asm("r0") = *reinterpret_cast<volatile u32 *>(&count);
        asm("" : "+l"(savedCount));
        register u32 end asm("r2") = start + savedCount;
        asm("" : "+l"(end));
        register u32 split asm("r0") = 256;
        asm("" : "+l"(split));
        if (end > split)
        {
            u32 rightStart = 0;
            if (start >= 256)
                rightStart = start - 256;
            u32 rightCount = end - split;
            rightCount -= rightStart;
            AllocationTreeEightLeafSubtree_MarkRangeFull(&self->children[1], rightStart, rightCount);
        }
        self->full = self->children[0].full && self->children[1].full;
        self->empty = 0;
    }
}
// Zero-pad this routine to the next word boundary.
asm(".pushsection .text.linkonce.after_animal_assignment.080D7118,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_animal_assignment.080D7240") void AllocationTreeFourLeafSubtree_MarkRangeEmpty(LinkonceAllocationNode<2> * self, u32 start, u32 count)
{
    if (start <= 127 && LinkonceAllocationValue(count) != 0)
    {
        if (start == 0 && count > 127)
        {
            AllocationTreeFourLeafSubtree_MarkEmpty(self);
            return;
        }
        LinkonceAllocationNode<1> * first = &self->children[0];
        if (start < 64)
        {
            u32 leftCount = LinkonceAllocationMin(count, 64 - start);
            AllocationTreeLeafPair_MarkRangeEmpty(first, start, leftCount);
        }
        register u32 end asm("r0") = start + count;
        asm("" : "+l"(end));
        if (end > 64)
        {

            u32 rightStart = 0;
            if (start >= 64)
                rightStart = start - 64;
            u32 rightCount = end - 64;
            rightCount -= rightStart;
            AllocationTreeLeafPair_MarkRangeEmpty(&self->children[1], rightStart, rightCount);
        }
        self->full = 0;
        self->empty = first->empty && self->children[1].empty;
    }
}
asm(".pushsection .text.linkonce.after_animal_assignment.080D7240,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_animal_assignment.080D72C4") void AllocationTreeEightLeafSubtree_MarkRangeEmpty(LinkonceAllocationNode<3> * self, u32 start, u32 count)
{
    if (start <= 255 && LinkonceAllocationValue(count) != 0)
    {
        if (start == 0 && count > 255)
        {
            AllocationTreeEightLeafSubtree_MarkEmpty(self);
            return;
        }
        LinkonceAllocationNode<2> * first = &self->children[0];
        if (start < 128)
        {
            u32 leftCount = LinkonceAllocationMin(count, 128 - start);
            AllocationTreeFourLeafSubtree_MarkRangeEmpty(first, start, leftCount);
        }
        register u32 end asm("r0") = start + count;
        asm("" : "+l"(end));
        if (end > 128)
        {

            u32 rightStart = 0;
            if (start >= 128)
                rightStart = start - 128;
            u32 rightCount = end - 128;
            rightCount -= rightStart;
            AllocationTreeFourLeafSubtree_MarkRangeEmpty(&self->children[1], rightStart, rightCount);
        }
        self->full = 0;
        self->empty = first->empty && LinkonceBranchIsEmpty(&self->children[1]);
    }
}
asm(".pushsection .text.linkonce.after_animal_assignment.080D72C4,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_animal_assignment.080D734C") void AllocationTreeBranch_MarkRangeEmpty(LinkonceAllocationNode<4> * self, u32 start, u32 count)
{
    register u32 limit asm("r1") = 511;
    asm("" : "+l"(limit));
    if (start <= limit)
    {
        register u32 length asm("r0") = count;
        asm("" : "+l"(length));
        if (!length)
            return;
        if (start == 0 && length > limit)
        {
            AllocationTreeBranch_MarkEmpty(self);
            return;
        }
        LinkonceAllocationNode<3> * first = &self->children[0];
        if (start < 256)
        {
            u32 leftCount = LinkonceAllocationMin(count, 256 - start);
            AllocationTreeEightLeafSubtree_MarkRangeEmpty(first, start, leftCount);
        }
        register u32 savedCount asm("r0") = count;
        asm("" : "+l"(savedCount));
        register u32 end asm("r2") = start + savedCount;
        asm("" : "+l"(end));
        register u32 split asm("r0") = 256;
        asm("" : "+l"(split));
        if (end > split)
        {
            u32 rightStart = 0;
            if (start >= 256)
                rightStart = start - 256;
            u32 rightCount = end - split;
            rightCount -= rightStart;
            AllocationTreeEightLeafSubtree_MarkRangeEmpty(&self->children[1], rightStart, rightCount);
        }
        self->full = 0;
        self->empty = first->empty && AllocationBranchChildIsEmpty(self);
    }
}
// Zero-pad this routine to the next word boundary.
asm(".pushsection .text.linkonce.after_animal_assignment.080D734C,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_animal_assignment.080D73E4") u32 AllocationTreeLeafPair_AllocateBlock(LinkonceAllocationNode<1> * self, u32 order)
{
    do
    {
        u32 full;
        do
        {
            if (order <= 5)
            {
                i32 childIndex = 0;
                LinkonceAllocationNode<0> * child = &self->children[0];
                do
                {
                    full = IsAllocationLeafFull(child);
                    if (full == 0)
                    {
                        u32 index = AllocationBitset_AllocateBlock(child, order);
                        if (LinkonceAllocationIndexValid(index, 31))
                        {
                            self->empty = full;
                            self->full = IsAllocationLeafFull(&self->children[0]) && IsAllocationLeafFull(&self->children[1]);
                            return (childIndex << 5) | index;
                        }
                    }
                    ++child;
                    ++childIndex;
                }
                while (childIndex <= 1);
            }
            else if (order == 6 && self->empty)
            {
                AllocationTreeLeafPair_MarkFull(self);
                return 0;
            }
        }
        while (0);
        return 64;
    }
    while (0);
}
asm(".pushsection .text.linkonce.after_animal_assignment.080D73E4,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_animal_assignment.080D7480") u32 AllocationTreeFourLeafSubtree_AllocateBlock(LinkonceAllocationNode<2> * self, u32 order)
{
    u32 full;
    do
    {
        if (order <= 6)
        {
            i32 childIndex = 0;
            LinkonceAllocationNode<1> * child = &self->children[0];
            do
            {
                full = child->full;
                if (full == 0)
                {
                    u32 index = AllocationTreeLeafPair_AllocateBlock(child, order);
                    if (LinkonceAllocationIndexValid(index, 63))
                    {
                        self->empty = full;
                        self->full = self->children[0].full && self->children[1].full;
                        return (childIndex << 6) | index;
                    }
                }
                ++child;
                ++childIndex;
            }
            while (childIndex <= 1);
        }
        else if (order == 7 && self->empty)
        {
            AllocationTreeFourLeafSubtree_MarkFull(self);
            return 0;
        }
    }
    while (0);
    return 128;
}
asm(".pushsection .text.linkonce.after_animal_assignment.080D7480,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_animal_assignment.080D74F0") u32 AllocationTreeEightLeafSubtree_AllocateBlock(LinkonceAllocationNode<3> * self, u32 order)
{
    u32 full;
    do
    {
        if (order <= 7)
        {
            i32 childIndex = 0;
            LinkonceAllocationNode<2> * child = &self->children[0];
            do
            {
                full = child->full;
                if (full == 0)
                {
                    u32 index = AllocationTreeFourLeafSubtree_AllocateBlock(child, order);
                    if (LinkonceAllocationIndexValid(index, 127))
                    {
                        self->empty = full;
                        self->full = self->children[0].full && self->children[1].full;
                        return (childIndex << 7) | index;
                    }
                }
                ++child;
                ++childIndex;
            }
            while (childIndex <= 1);
        }
        else if (order == 8 && self->empty)
        {
            AllocationTreeEightLeafSubtree_MarkFull(self);
            return 0;
        }
    }
    while (0);
    return 256;
}
asm(".pushsection .text.linkonce.after_animal_assignment.080D74F0,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_animal_assignment.080D7568") u32 AllocationTreeBranch_AllocateBlock(LinkonceAllocationNode<4> * self, u32 order)
{
    u32 full;
    do
    {
        if (order <= 8)
        {
            i32 childIndex = 0;
            LinkonceAllocationNode<3> * child = &self->children[0];
            do
            {
                full = child->full;
                if (full == 0)
                {
                    u32 index = AllocationTreeEightLeafSubtree_AllocateBlock(child, order);
                    if (LinkonceAllocationIndexValid(index, 255))
                    {
                        self->empty = full;
                        self->full = self->children[0].full && self->children[1].full;
                        return (childIndex << 8) | index;
                    }
                }
                ++child;
                ++childIndex;
            }
            while (childIndex <= 1);
        }
        else if (order == 9 && self->empty)
        {
            AllocationTreeBranch_MarkFull(self);
            return 0;
        }
    }
    while (0);
    return 512;
}
asm(".pushsection .text.linkonce.after_animal_assignment.080D7568,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_animal_assignment.080D75E0") void AllocationTreeLeafPair_FreeBlock(LinkonceAllocationNode<1> * self, u32 index, u32 order)
{
    if (order <= 5)
    {
        u32 selector = index & 32;
        LinkonceAllocationNode<0> * first = &self->children[0];
        LinkonceAllocationNode<0> * target = first;
        if (selector)
            target = &self->children[1];
        AllocationBitset_FreeBlock(target, index, order);
        self->full = 0;
        self->empty = LinkonceBitsetIsEmpty(&self->children[0]) && LinkonceBitsetIsEmpty(&self->children[1]);
    }
    else if (order == 6)
        AllocationTreeLeafPair_MarkEmpty(self);
}
asm(".pushsection .text.linkonce.after_animal_assignment.080D75E0,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_animal_assignment.080D7634") void AllocationTreeFourLeafSubtree_FreeBlock(LinkonceAllocationNode<2> * self, u32 index, u32 order)
{
    if (order <= 6)
    {
        u32 selector = index & 64;
        LinkonceAllocationNode<1> * first = &self->children[0];
        LinkonceAllocationNode<1> * target = first;
        if (selector)
            target = &self->children[1];
        AllocationTreeLeafPair_FreeBlock(target, index, order);
        self->full = 0;
        self->empty = first->empty && self->children[1].empty;
    }
    else if (order == 7)
        AllocationTreeFourLeafSubtree_MarkEmpty(self);
}
asm(".pushsection .text.linkonce.after_animal_assignment.080D7634,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_animal_assignment.080D7678") void AllocationTreeEightLeafSubtree_FreeBlock(LinkonceAllocationNode<3> * self, u32 index, u32 order)
{
    if (order <= 7)
    {
        u32 selector = index & 128;
        LinkonceAllocationNode<2> * first = &self->children[0];
        LinkonceAllocationNode<2> * target = first;
        if (selector)
            target = &self->children[1];
        AllocationTreeFourLeafSubtree_FreeBlock(target, index, order);
        self->full = 0;
        self->empty = first->empty && LinkonceBranchIsEmpty(&self->children[1]);
    }
    else if (order == 8)
        AllocationTreeEightLeafSubtree_MarkEmpty(self);
}
asm(".pushsection .text.linkonce.after_animal_assignment.080D7678,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_animal_assignment.080D76C0") void AllocationTreeBranch_FreeBlock(LinkonceAllocationNode<4> * self, u32 index, u32 order)
{
    if (order <= 8)
    {
        u32 selector = index & 256;
        LinkonceAllocationNode<3> * first = &self->children[0];
        LinkonceAllocationNode<3> * target = first;
        if (selector)
            target = &self->children[1];
        AllocationTreeEightLeafSubtree_FreeBlock(target, index, order);
        self->full = 0;
        self->empty = first->empty && AllocationBranchChildIsEmpty(self);
    }
    else if (order == 9)
        AllocationTreeBranch_MarkEmpty(self);
}
asm(".pushsection .text.linkonce.after_animal_assignment.080D76C0,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_animal_assignment.080D772C") void ReserveTileHandleVector(LinkonceHandleVector * slots, u32 capacity)
{
    LinkonceHandleVector * vector = slots;
    asm("" : "+l"(vector));
    register LinkonceOwnedHandle * limit asm("r0");
    register LinkonceOwnedHandle * oldBegin asm("r2");
    limit = vector->limit;
    oldBegin = vector->begin;
    asm("" : "+l"(limit), "+l"(oldBegin));
    if (static_cast<u32>(limit - oldBegin) >= capacity)
        return;
    register LinkonceOwnedHandle * oldEnd asm("r3");
    oldEnd = vector->end;
    asm("" : "+l"(oldEnd));
    register u32 count asm("sl") = oldEnd - oldBegin;
    asm("" : "+h"(count));
    register LinkonceOwnedHandle * newBegin asm("r6");
    register u32 bytes asm("r8");
    if (oldBegin)
    {
        register LinkonceOwnedHandle * source asm("r5") = oldBegin;
        register LinkonceOwnedHandle * end asm("r6") = oldEnd;
        asm("" : "+l"(source), "+l"(end));
        register LinkonceOwnedHandle * allocated asm("r0");
        if (capacity)
        {
            register u32 request asm("r4") = capacity * sizeof(LinkonceOwnedHandle);
            asm("" : "+l"(request));
            allocated = static_cast<LinkonceOwnedHandle *>(malloc(request));
            bytes = request;
            asm("" : "+h"(bytes), "+l"(allocated));
            if (!allocated)
                allocated = static_cast<LinkonceOwnedHandle *>(RetryAllocationWithFailureHandler(bytes));
        }
        else
        {
            allocated = 0;
            asm("" : "+l"(allocated));
            bytes = reinterpret_cast<u32>(allocated);
            asm("" : "+h"(bytes));
        }
        register LinkonceOwnedHandle * allocation asm("sb") = allocated;
        asm("" : "+h"(allocation));
        register LinkonceOwnedHandle * destination asm("r4") = allocation;
        asm("" : "+l"(destination));
        count *= sizeof(LinkonceOwnedHandle);
        asm("" : "+h"(count));
        for (; source != end; ++source, ++destination)
        {
            if (destination)
            {
                TileHeapOwner_Initialize(destination);
                destination->handle = TileHandle_Retain(destination, source->handle);
            }
        }
        newBegin = allocation;
        asm("" : "+l"(newBegin));
        register LinkonceOwnedHandle * finish asm("r5");
        register LinkonceOwnedHandle * cursor asm("r4");
        finish = vector->end;
        cursor = vector->begin;
        asm("" : "+l"(finish), "+l"(cursor));
        for (; cursor != finish; ++cursor)
        {
            register u32 handle asm("r1") = cursor->handle;
            asm("" : "+l"(handle) : "l"(cursor));
            TileHandle_Release(cursor, handle);
            asm("" : "+l"(cursor));
            TileHeapOwner_Destroy(cursor, 2);
        }
        register LinkonceOwnedHandle * before asm("r0");
        before = vector->begin;
        asm("" : "+l"(before));
        if (before)
            free(before);
    }
    else
    {
        register LinkonceOwnedHandle * allocated asm("r0");
        if (capacity)
        {
            register u32 request asm("r4") = capacity * sizeof(LinkonceOwnedHandle);
            asm("" : "+l"(request));
            allocated = static_cast<LinkonceOwnedHandle *>(malloc(request));
            bytes = request;
            asm("" : "+h"(bytes), "+l"(allocated));
            if (!allocated)
                allocated = static_cast<LinkonceOwnedHandle *>(RetryAllocationWithFailureHandler(bytes));
        }
        else
        {
            allocated = 0;
            asm("" : "+l"(allocated));
            bytes = reinterpret_cast<u32>(allocated);
            asm("" : "+h"(bytes));
        }
        newBegin = allocated;
        asm("" : "+l"(newBegin));
        // Convert the retained slot count to bytes using the original scratch register.
        asm("mov r1, %0\n\tlsl r1, r1, #3\n\tmov %0, r1" : "+h"(count) : : "r1");
    }
    register u32 offset asm("r2") = count;
    asm("" : "+l"(offset));
    register LinkonceOwnedHandle * newEnd asm("r0");
    // Add the live byte count to the new allocation base.
    asm("add %0, %1, %2" : "=l"(newEnd) : "l"(offset), "l"(newBegin));
    offset = bytes;
    asm("" : "+l"(offset));
    register LinkonceOwnedHandle * newLimit asm("r1");
    // Compute the allocation limit in the same operand order.
    asm("add %0, %1, %2" : "=l"(newLimit) : "l"(offset), "l"(newBegin));
    vector->begin = newBegin;
    vector->end = newEnd;
    vector->limit = newLimit;
}
// Retain the original word alignment after the Thumb return.
asm(".pushsection .text.linkonce.after_animal_assignment.080D772C,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_animal_assignment.080D782C") bool RunDmaCommandVectorTask(LinkonceDmaTask<DmaCommandVector> * task)
{
    DmaCommandVector * queue = task->queue;
    register u32 empty asm("r2") = 0;
    asm("" : "+l"(empty) : "l"(queue) : "memory");
    register DmaCommand * first asm("r0") = queue->begin;
    DmaCommand * last = queue->end;
    if (first == last)
        empty = 1;
    asm("" : "+l"(empty));
    if (!empty)
    {
        i32 count = last - first;
        asm("" : "+l"(count));
        DmaCommand_ExecuteRange(first, first + count);
        register DmaCommand * cursor asm("r0") = queue->begin;
        asm("" : "+l"(cursor));
        register DmaCommand * begin asm("r2") = cursor;
        asm("" : "+l"(begin));
        DmaCommand * end = queue->end;
        if (begin != end)
            do
                ++cursor;
            while (cursor != end);
        queue->end = begin;
    }
    return false;
}
asm(".pushsection .text.linkonce.after_animal_assignment.080D782C,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_animal_assignment.080D788C") void ClearVBlankTaskList(void * list)
{
    ScopedVBlankIrqDisable lock(1);
    TaskList_Clear(list);
}
asm(".pushsection .text.linkonce.after_animal_assignment.080D788C,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_animal_assignment.080D78BC") void DestroyVBlankTaskListBase(u8 * list, u32 flags)
{
    *reinterpret_cast<void const **>(list + 8) = gIrqTaskListVtable;
    IrqTaskList_Clear(list);
    TaskList_Destroy(list, flags);
}
asm(".pushsection .text.linkonce.after_animal_assignment.080D78BC,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_animal_assignment.080D7990") void AppendVBlankTaskListNode(void * list, void * other)
{
    ScopedVBlankIrqDisable lock(1);
    TaskList_Append(list, other);
}
asm(".pushsection .text.linkonce.after_animal_assignment.080D7990,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_animal_assignment.080D79F8") void RemoveVBlankTaskListNode(void * list, void * other)
{
    ScopedVBlankIrqDisable lock(1);
    TaskList_Remove(list, other);
}
asm(".pushsection .text.linkonce.after_animal_assignment.080D79F8,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_animal_assignment.080D7A34") void SpliceVBlankTaskLists(void * list, void * other)
{
    ScopedVBlankIrqDisable lock(1);
    TaskList_Splice(list, other);
}
asm(".pushsection .text.linkonce.after_animal_assignment.080D7A34,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_animal_assignment.080D7A70") void SwapVBlankTaskListHeads(void * list, void * other)
{
    ScopedVBlankIrqDisable lock(1);
    TaskList_SwapHeads(list, other);
}
asm(".pushsection .text.linkonce.after_animal_assignment.080D7A70,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.before_npc_wrappers.080DB320") LinkonceSceneResult * CreateMapScriptScene(LinkonceSceneResult * result, LinkonceSceneFactory * factory)
{
    LinkonceSceneResult scene(InitializeMapScriptScene(static_cast<u8 *>(__builtin_new(12)), factory));
    new (result) LinkonceSceneResult(static_cast<LinkonceSceneResult::MoveReference>(scene));
    return result;
}
asm(".pushsection .text.linkonce.before_npc_wrappers.080DB320,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.before_npc_wrappers.080DB474") LinkonceSceneResult * CreateScriptSceneWithByteArgument(LinkonceSceneResult * result, LinkonceSceneFactory * factory)
{
    LinkonceSceneResult scene(InitializeByteArgumentScriptScene(static_cast<u8 *>(__builtin_new(20)), factory));
    new (result) LinkonceSceneResult(static_cast<LinkonceSceneResult::MoveReference>(scene));
    return result;
}
asm(".pushsection .text.linkonce.before_npc_wrappers.080DB474,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.before_npc_wrappers.080DB4F0") LinkonceSceneResult * CreateScriptSceneWithWordArgument(LinkonceSceneResult * result, LinkonceSceneFactory * factory)
{
    LinkonceSceneResult scene(InitializeWordArgumentScriptScene(static_cast<u8 *>(__builtin_new(16)), factory));
    new (result) LinkonceSceneResult(static_cast<LinkonceSceneResult::MoveReference>(scene));
    return result;
}
asm(".pushsection .text.linkonce.before_npc_wrappers.080DB4F0,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.before_npc_wrappers.080DB568") LinkonceSceneResult * CreateFirstAlternateScriptSceneWithWordArgument(LinkonceSceneResult * result, LinkonceSceneFactory * factory)
{
    LinkonceSceneResult scene(InitializeFirstAlternateWordArgumentScriptScene(static_cast<u8 *>(__builtin_new(16)), factory));
    new (result) LinkonceSceneResult(static_cast<LinkonceSceneResult::MoveReference>(scene));
    return result;
}
asm(".pushsection .text.linkonce.before_npc_wrappers.080DB568,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.before_npc_wrappers.080DB5E0") LinkonceSceneResult * CreateSecondAlternateScriptSceneWithWordArgument(LinkonceSceneResult * result, LinkonceSceneFactory * factory)
{
    LinkonceSceneResult scene(InitializeSecondAlternateWordArgumentScriptScene(static_cast<u8 *>(__builtin_new(16)), factory));
    new (result) LinkonceSceneResult(static_cast<LinkonceSceneResult::MoveReference>(scene));
    return result;
}
asm(".pushsection .text.linkonce.before_npc_wrappers.080DB5E0,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.before_npc_wrappers.080DB658") LinkonceSceneResult * CreateAlternateMapScriptScene(LinkonceSceneResult * result, LinkonceSceneFactory * factory)
{
    LinkonceSceneResult scene(InitializeAlternateMapScriptScene(static_cast<u8 *>(__builtin_new(12)), factory));
    new (result) LinkonceSceneResult(static_cast<LinkonceSceneResult::MoveReference>(scene));
    return result;
}
asm(".pushsection .text.linkonce.before_npc_wrappers.080DB658,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_npc_wrappers.080DE184") void UpdateAllScriptSpriteLayers(ScriptLayerSet * set)
{
    void ** begin = set->layers;
    register u8 * endBase asm("r1") = reinterpret_cast<u8 *>(set->count * 4);
    asm("" : "+l"(endBase));
    endBase += reinterpret_cast<u32>(set);
    asm("" : "+l"(endBase));
    void ** end = reinterpret_cast<void **>(endBase + 0xC);
    for (; begin != end; ++begin)
    {
        void * layer = *begin;
        if (layer)
            (*reinterpret_cast<LayerSetMethods const **>(static_cast<u8 *>(layer) + 0x4C))->update(layer);
    }
}
asm(".pushsection .text.linkonce.after_npc_wrappers.080DE184,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_npc_wrappers.080DE240") ScriptTextValue * ClearScriptTextValue(ScriptTextValue * value)
{
    char empty[32];
    empty[0] = '\0';
    value->kind = 0;
    strcpy(value->text, empty);
    return value;
}
asm(".pushsection .text.linkonce.after_npc_wrappers.080DE240,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_npc_wrappers.080E09E4") void QueueScriptActor(ScriptActorQueue * queue, ScriptActor * actor)
{
    asm("" : "+l"(actor));
    register ScriptActor ** actors asm("r1") = queue->actors;
    asm("" : "+l"(actors));
    register u32 * countSlot asm("r3") = &queue->count;
    asm("" : "+l"(countSlot));
    register u32 count asm("r2") = *countSlot;
    asm("" : "+l"(count));
    if (count <= 99)
    {
        register u32 offset asm("r0") = count * sizeof(ScriptActor *);
        asm("" : "+l"(offset));
        *reinterpret_cast<ScriptActor **>(offset + reinterpret_cast<u8 *>(actors)) = actor;
        register u32 nextCount asm("r0") = count + 1;
        asm("" : "+l"(nextCount));
        *countSlot = nextCount;
    }
}

EC SECTION(".text.linkonce.after_script_search.080E0EFC") void FormatDecimalDigits(u32 number, char * buffer)
{
    char * end = buffer + 1;
    register u32 maxThreshold asm("r2") = 0x19999999;
    asm("" : "+l"(maxThreshold));
    u32 threshold = 10;
    if (number >= threshold)
    {
        ++end;
        do
        {
            threshold *= 10;
            if (number < threshold)
                break;
            ++end;
        }
        while (threshold <= maxThreshold);
    }
    *end = '\0';
    do
    {
        --end;
        u32 quotient = number / 10;
        *end = '0' + (number - quotient * 10);
        number = quotient;
    }
    while (number);
}
asm(".pushsection .text.linkonce.after_script_search.080E0EFC,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_childhood_memory.080E1C18") void DestroyDoubleQueueFarmReportPanel(u8 * data, u32 flags)
{
    WalkTrivialSaveSlots<DmaCommand>(data, 0x1638, 0x163c);
    WalkTrivialSaveSlots<DmaCommand>(data, 0x1264, 0x1268);
    DestroyFarmReportPanel(data, flags);
}
asm(".pushsection .text.linkonce.after_childhood_memory.080E1C18,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_childhood_memory.080E1D54") void DestroySingleQueueFarmReportPanel(u8 * data, u32 flags)
{
    WalkTrivialSaveSlots<DmaCommand>(data, 0x2164, 0x2168);
    DestroyFarmReportPanel(data, flags);
}
asm(".pushsection .text.linkonce.after_childhood_memory.080E1D54,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_farm_report.080E33D0") void DestroyMenuPanelWithTileResources(u8 * panel, u32 flags)
{
    void * buffer = *reinterpret_cast<void **>(panel + 0xA60);
    if (buffer)
        free(buffer);
    LinkonceOwnedHandle * handle;

    handle = reinterpret_cast<LinkonceOwnedHandle *>(panel + 0x838);
    ResourceHandle_Release(handle, handle->handle);
    ResourceHandles_Destroy(handle, 2);
    handle = reinterpret_cast<LinkonceOwnedHandle *>(panel + 0x830);
    TileHandle_Release(handle, handle->handle);
    TileHeapOwner_Destroy(handle, 2);
    handle = reinterpret_cast<LinkonceOwnedHandle *>(panel + 0x828);
    ResourceHandle_Release(handle, handle->handle);
    ResourceHandles_Destroy(handle, 2);
    handle = reinterpret_cast<LinkonceOwnedHandle *>(panel + 0x820);
    TileHandle_Release(handle, handle->handle);
    TileHeapOwner_Destroy(handle, 2);
    handle = reinterpret_cast<LinkonceOwnedHandle *>(panel + 0x818);
    ResourceHandle_Release(handle, handle->handle);
    ResourceHandles_Destroy(handle, 2);
    handle = reinterpret_cast<LinkonceOwnedHandle *>(panel + 0x810);
    TileHandle_Release(handle, handle->handle);
    TileHeapOwner_Destroy(handle, 2);
    *reinterpret_cast<void const **>(panel + 0x744) = vtable_unk_080E5A28;
    *reinterpret_cast<void const **>(panel + 0x714) = vtable_unk_080E5A28;
    HardwareContext_Destroy(panel, flags);
}
asm(".pushsection .text.linkonce.after_farm_report.080E33D0,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_farm_report.080E36B4") u32 PollJoybusTransferPrompt(JoybusDialogue * dialogue)
{
    register u32 selection asm("r6") = 0;
    asm("" : "+l"(selection));
    asm("" : "+l"(selection));
    register JoybusDialogue * dialogueBase asm("r0") = dialogue;
    asm("" : "+l"(dialogueBase));
    u32 * step = &dialogueBase->expectedWord;
    register u32 state asm("r1") = *step;
    asm("" : "+l"(state));
    switch (state)
    {
    case 0:
    {
        MessageWindow * window = reinterpret_cast<MessageWindow *>(&dialogueBase->windowStorage);
        if (GetMessageWindowPhase(window) == 3)
        {
            *step = 1;
            ConfigureMessageWindowPromptChoices(window, gUnk_08100588, gUnk_0810058C, gUnk_08100590, reinterpret_cast<char const *>(selection), reinterpret_cast<char const *>(selection), reinterpret_cast<void const *>(selection));
        }
        break;
    }
    case 1:
    {
        MessageWindow * window = reinterpret_cast<MessageWindow *>(&dialogueBase->windowStorage);
        if (GetMessageWindowPhase(window) == 3)
            switch (GetMessageWindowSelection(window))
            {
            case 1: selection = 2; break;
            case 2: selection = 3; break;
            }
        break;
    }
    }
    return selection;
}
asm(".pushsection .text.linkonce.after_farm_report.080E36B4,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_farm_report.080E37DC") u32 PollAlternateJoybusTransferPrompt(JoybusDialogue * dialogue)
{
    u32 selection = 0;
    u32 * step = &dialogue->expectedWord;
    switch (*step)
    {
    case 0:
        if (dialogue->nextStep == 3)
        {
            *step = 1;
            ConfigureMessageWindowChoices(reinterpret_cast<MessageWindow *>(&dialogue->windowStorage), gUnk_0810058C, gUnk_08100590, 0, 0, 0, 0, 0);
        }
        break;
    case 1:
        if (dialogue->nextStep == 3)
            switch (GetMessageWindowSelection(reinterpret_cast<MessageWindow *>(&dialogue->windowStorage)))
            {
            case 1: selection = 2; break;
            case 2: selection = 3; break;
            }
        break;
    }
    return selection;
}
asm(".pushsection .text.linkonce.after_farm_report.080E37DC,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_farm_report.080E3874") u32 JoybusSceneTransferCanContinue(JoybusSceneStatus * scene)
{
    register u32 offset asm("r1") = 0x1B8;
    asm("" : "+l"(offset));
    if (reinterpret_cast<u8 *>(scene)[offset])
    {
        offset += 3;
        asm("" : "+l"(offset));
        register u8 * flag asm("r0") = reinterpret_cast<u8 *>(scene) + offset;
        asm("" : "+l"(flag));
        if (*flag)
            return 0;
        return 1;
    }
    u32 busy = scene->vtable->isBusy(scene);
    bool ready = false;
    asm("" : "+l"(ready));
    if (!busy)
        ready = true;
    return ready;
}
asm(".pushsection .text.linkonce.after_farm_report.080E3874,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_farm_report.080E43FC") LinkonceMapCache * InitializeMapTileCache(LinkonceMapCache * cache)
{
    u32 allocationScratch[2];
    asm("" : "=m"(allocationScratch));
    LinkonceCacheTree * tree = &cache->tree;
    tree->header = 0;
    LinkonceCacheNode * header = static_cast<LinkonceCacheNode *>(malloc(sizeof(LinkonceCacheNode)));
    if (!header)
        header = static_cast<LinkonceCacheNode *>(RetryAllocationWithFailureHandler(sizeof(LinkonceCacheNode)));
    tree->header = header;
    tree->size = 0;
    asm("" : : : "memory");
    reinterpret_cast<u32 *>(tree)[3] = 0;
    header->color = 0;
    header->parent = 0;
    tree->header->left = tree->header;
    tree->header->right = tree->header;
    return cache;
}
asm(".pushsection .text.linkonce.after_farm_report.080E43FC,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.after_farm_report.080E4438") MapTileCacheSnapshot * CopyMapTileCacheSnapshot(MapTileCacheSnapshot * destination, MapTileCacheSnapshot const * source)
{
    register MapTileCacheSnapshot * output asm("r8") = destination;
    register MapTileCacheSnapshot const * input asm("ip") = source;
    asm("" : "+h"(output), "+h"(input));
    register u32 width asm("r0") = source->width;
    asm("" : "+l"(width));
    register MapTileCacheSnapshot * out asm("r1") = output;
    asm("" : "+l"(out));
    out->width = width;
    register MapTileCacheSnapshot const * in asm("r5") = input;
    asm("" : "+l"(in));
    out->height = in->height;
    register MapTileCacheLayer * layer asm("r3") = output->layers;
    i32 layerIndex = 1;
    register MapTileCacheLayer const * incoming asm("r2") = input->layers;
    register i32 bottom asm("r6") = 1;
    asm("" : "+l"(bottom));
    register i32 lastLayer asm("r9") = -bottom;
    asm("" : "+l"(layer), "+l"(layerIndex), "+l"(incoming), "+h"(lastLayer));
    do
    {
        register MapTileCacheLayer * destinationLayer asm("r1") = layer;
        register MapTileCacheLayer const * sourceLayer asm("r0") = incoming;
        asm("" : "+l"(destinationLayer), "+l"(sourceLayer));
        // Copy the layer in three-word transfers, advancing both pointers.
        asm volatile(
            "ldmia %0!, {r5, r6, r7}\n\tstmia %1!, {r5, r6, r7}\n\t"
            "ldmia %0!, {r5, r6, r7}\n\tstmia %1!, {r5, r6, r7}\n\t"
            "ldmia %0!, {r5, r7}\n\tstmia %1!, {r5, r7}"
            : "+l"(sourceLayer), "+l"(destinationLayer) : : "r5", "r6", "r7", "memory");
        ++layer;
        ++incoming;
        --layerIndex;
    } while (layerIndex != lastLayer);

    register LinkonceOwnedHandle * tile asm("r4") = output->tiles;
    register i32 tileIndex asm("r6") = 1;
    register LinkonceOwnedHandle const * sourceTile asm("r5") = input->tiles;
    asm("" : "+l"(tile), "+l"(tileIndex), "+l"(sourceTile));
    do
    {
        if (sourceTile != tile)
        {
            TileHandle_Release(tile, tile->handle);
            tile->handle = TileHandle_Retain(tile, sourceTile->handle);
        }
        ++tile;
        ++sourceTile;
        --tileIndex;
        asm("" : "+l"(tile), "+l"(tileIndex), "+l"(sourceTile));
        register i32 lastTile asm("r0") = -1;
        asm("" : "+l"(lastTile) : "l"(tileIndex));
        if (tileIndex == lastTile)
            break;
    } while (true);
    register unsigned long long savedLayerCopyRegisters asm("r6");
    asm volatile("" : "=l"(savedLayerCopyRegisters));
    return output;
}
// Zero-pad this routine to the next word boundary.
asm(".pushsection .text.linkonce.after_farm_report.080E4438,\"ax\",%progbits\n.balign 4,0\n.popsection");

EC void GameState_Destroy(void *, u32) ALIAS(DestroyExpandedSaveState);
EC u32 func_080D7568(LinkonceAllocationNode<4> *, u32) ALIAS(AllocationTreeBranch_AllocateBlock);
EC void func_080D76C0(LinkonceAllocationNode<4> *, u32, u32) ALIAS(AllocationTreeBranch_FreeBlock);
EC LinkonceMapCache * func_080E43FC(LinkonceMapCache *) ALIAS(InitializeMapTileCache);

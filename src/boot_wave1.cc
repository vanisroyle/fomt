#include "prelude.h"

template<u32 Depth> struct AllocationTreeNode
{
    AllocationTreeNode() : full(0), empty(1) {}
    u8 full;
    u8 empty;
    u16 alignment_padding;
    AllocationTreeNode<Depth - 1> children[2];
};

template<> struct AllocationTreeNode<0>
{
    AllocationTreeNode() : bits(0) {}
    u32 bits;
};

struct AllocationTree
{
    AllocationTree() SECTION(".text.AllocationTree_Construct");
    u8 full;
    u8 empty;
    u16 alignment_padding;
    AllocationTreeNode<4> children[2];
};

// 0x080080F4: out-of-line constructor for an empty 1024-tile allocation tree.
AllocationTree::AllocationTree() : full(0), empty(1) {}

EC void AllocationTree_MarkRangeFull(AllocationTree * self, u32 start, u32 count);
EC void AllocationTree_MarkRangeEmpty(AllocationTree * self, u32 start, u32 count);
EC void AllocationTree_FreeBlock(AllocationTree * self, u32 tile_index, u32 order);

union TileHeapEntry
{
    TileHeapEntry * next_free;
    struct
    {
        u16 tile_index : 10;
        u16 order : 4;
        u16 reserved : 2;
        u16 ref_count;
        u16 generation;
        u16 alignment_padding;
    } params;
};

struct TileHeapEntryPool
{
    TileHeapEntry & GetEntry(u32 index) { return entries[index]; }
    void FreeEntry(TileHeapEntry * entry) { entry->next_free = free_head; free_head = entry; }
    TileHeapEntry * free_head;
    TileHeapEntry entries[256];
};

struct TileHeapState
{
    bool IsAllocated(u32 index) const
    {
        return index < 256 && (allocated_mask[index / 32] & (1u << (index % 32))) != 0;
    }
    void ClearAllocated(u32 index)
    {
        if (index < 256)
            allocated_mask[index / 32] &= ~(1u << (index % 32));
    }
    u32 allocated_mask[8];
    TileHeapEntryPool entry_pool;
    AllocationTree tree;
    u16 allocated_count;
    u16 next_generation;
    u32 owner_count;
    u16 reserved_start;
    u16 reserved_count;
};

extern TileHeapState * gTileHeapState; // 0x03000408

struct TileHeapOwner;

// 0x08007A28
EC void SECTION(".text.TileHeap_ReserveRange") TileHeap_ReserveRange(TileHeapOwner * self, u32 start, u32 count) asm("func_08007A28");
EC void TileHeap_ReserveRange(TileHeapOwner * self, u32 start, u32 count)
{
    TileHeapState * heap = gTileHeapState;
    if (heap->reserved_count != 0)
    {
        AllocationTree_MarkRangeEmpty(&heap->tree, heap->reserved_start, heap->reserved_count);
        heap->reserved_count = 0;
    }
    if (count != 0)
    {
        u32 end = start + count;
        u32 index = 0;
        u32 remaining = heap->allocated_count;
        AllocationTree * tree;
        u16 * reserved_start;
        u16 * reserved_count = &heap->reserved_count;
        tree = &heap->tree;
        reserved_start = &heap->reserved_start;
        u16 * allocated_count = &heap->allocated_count;
        if (remaining != 0)
        {
            // Release every live handle whose tile block overlaps the reserved range.
            for (;;)
            {
                TileHeapEntry * entry = &heap->entry_pool.entries[index];
                if (heap->IsAllocated(index))
                {
                    u32 tile_index = entry->params.tile_index;
                    if (start < tile_index + (1u << entry->params.order) && tile_index < end)
                    {
                        AllocationTree_FreeBlock(tree, entry->params.tile_index, entry->params.order);
                        entry->params.generation = 0;
                        heap->entry_pool.FreeEntry(entry);
                        heap->ClearAllocated(index);
                        --*allocated_count;
                    }
                }
                ++index;
                if (*allocated_count == 0 || index >= 256)
                    break;
            }
        }
        AllocationTree_MarkRangeFull(tree, start, count);
        *reserved_start = start;
        *reserved_count = count;
    }
}

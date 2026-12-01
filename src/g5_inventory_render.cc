#include "dma_queue.hh"
#include "g5_context.hh"
#include "sprite_rendering.hh"
#include <stdlib.h>
EC void * HardwareContext_GetOamBuffer(void *);
EC void * HardwareContext_GetState(void *);
EC void * HardwareContext_GetDisplayRegisters(void *);
EC void * HardwareContext_GetFrameTasks(void *);
EC void * HardwareContext_GetVBlankTasks(void *);
EC DmaTransferQueue * HardwareContext_GetDmaQueue(void *);
EC u32 TileHandle_GetTileIndex(void *, u32);
EC u32 ResourceHandle_GetIndex(void *, u32);
EC u32 GetMessageWindowPhase(void *);
EC u32 UpdateMessageWindow(void *, void *, void *, void *, void *, void *, void *);
EC void * func_080D3BC0(u32);
EC void func_0805E8F0(void *);
EC void func_0805E99C(void *, void const *, u32, SpriteFrameDrawOptions const *);
struct InventoryRenderMessageSprite
{
    u32 words[2];
};
// The four remaining sprite arguments occupy the outgoing stack words.
EC void InventoryRender_InitializeSpriteRegisters(InventoryRenderMessageSprite *, u32, u32,
                                                  u32) asm("InitializeMessageSpriteAttributes");
struct InventoryRenderResourceNode
{
    u8 color;
    u8 pad[3];
    InventoryRenderResourceNode *parent, *left, *right;
    u32 key, slot;
};
struct InventoryRenderResourceTree
{
    u32 allocator;
    InventoryRenderResourceNode * header;
    u32 count, compare;
};
struct InventoryRenderResourcePair
{
    u32 key, slot;
};
EC void func_080E5664(void *, InventoryRenderResourceTree *, InventoryRenderResourceNode **,
                      InventoryRenderResourcePair const *);
EC void func_080E54C4(InventoryRenderResourceTree *, InventoryRenderResourceNode *);
struct InventoryRenderWords3
{
    u32 words[3];
};
struct InventoryRenderSegment
{
    void const * data;
    u16 size;
};
struct InventoryRenderFrame
{
    InventoryRenderSegment objects, tiles, palettes, extras;
};
typedef void (*InventoryRenderFrameReader)(InventoryRenderFrame *, void const *, u32);
struct InventoryRenderFrameTable
{
    u32 prefix[4];
    InventoryRenderFrameReader read;
};

EC void * InventoryRender_CopyResourcePair(void *, void const *, u32) asm("memcpy");

struct InventoryRenderGrowth
{
    u32 old_size, count;
};
union InventoryRenderScratch
{
    struct
    {
        InventoryRenderResourceTree tiles;
        InventoryRenderResourceNode *tile_iterator, *palette_iterator;
        InventoryRenderResourceTree palettes;
        u32 temporary[14];
    } list;
    struct
    {
        SpriteFrameDrawOptions options;
        InventoryRenderFrame frame;
        DmaCommand command;
        u32 temporary[5];
    } animator;
    u8 bytes[96];
};
struct InventoryRenderWork
{
    u32 outgoing_flags;
    InventoryRenderScratch scratch;
    u32 tile_key;
    InventoryRenderGrowth tile_growth;
    u32 palette_key;
    InventoryRenderGrowth palette_growth;
    InventoryRenderMessageSprite entry_sprite;
    InventoryRenderGrowth animator_growth[5];
    u32 advance_animators, entry_count;
    i32 bottom_row;
    u8 * entry;
    u32 tile_index;
    InventoryRenderResourceNode ** tile_iterator_pointer;
    u32 tile_slots, palette_slots;
    InventoryRenderResourceNode ** palette_iterator_pointer;
    InventoryRenderResourceTree * palette_tree;
    u8 * entries;
    u32 next_entry;
    u32 * palette_key_pointer;
    u32 entry_offset;
    DmaCommand *old_end, *allocation;
};
// Offsets include the 12-byte compiler outgoing area; its fourth word is reserved above.
enum InventoryRenderStackOffset
{
    kRenderOutgoingPalette = 0,
    kRenderOutgoingMode = 4,
    kRenderOutgoingPriority = 8,
    kRenderOutgoingFlags = 12,
    kRenderOptionsOrTileTree = 16,
    kRenderTileHeader = 20,
    kRenderTileTreeCount = 24,
    kRenderTileComparator = 28,
    kRenderTileIterator = 32,
    kRenderPaletteIterator = 36,
    kRenderPaletteTree = 40,
    kRenderFrameOrPaletteHeader = 44,
    kRenderPaletteTreeCount = 48,
    kRenderTileSegmentOrPaletteComparator = 52,
    kRenderTileInsertResult = 56,
    kRenderPaletteInsertResult = 60,
    kRenderInsertionPair = 64,
    kRenderInsertionSlot = 68,
    kRenderResourcePair = 72,
    kRenderDmaCommand = 76,
    kRenderTilePosition = 80,
    kRenderPalettePosition = 84,
    kRenderFirstDmaCommand = 88,
    kRenderFixedSprite = 104,
    kRenderTileKey = 112,
    kRenderFirstQueueSize = 116,
    kRenderFirstQueueCount = 120,
    kRenderPaletteKey = 124,
    kRenderSecondQueueSize = 128,
    kRenderSecondQueueCount = 132,
    kRenderEntrySprite = 136,
    kRenderThirdQueueSize = 144,
    kRenderThirdQueueCount = 148,
    kRenderFourthQueueSize = 152,
    kRenderFourthQueueCount = 156,
    kRenderFifthQueueSize = 160,
    kRenderFifthQueueCount = 164,
    kRenderSixthQueueSize = 168,
    kRenderSixthQueueCount = 172,
    kRenderSeventhQueueSize = 176,
    kRenderSeventhQueueCount = 180,
    kRenderAdvanceAnimators = 184,
    kRenderEntryCount = 188,
    kRenderBottomRow = 192,
    kRenderEntry = 196,
    kRenderTileIndex = 200,
    kRenderTileIteratorPointer = 204,
    kRenderTileSlots = 208,
    kRenderPaletteSlots = 212,
    kRenderPaletteIteratorPointer = 216,
    kRenderPaletteTreePointer = 220,
    kRenderEntries = 224,
    kRenderNextEntry = 228,
    kRenderPaletteKeyPointer = 232,
    kRenderEntryOffset = 236,
    kRenderOldEnd = 240,
    kRenderAllocation = 244,
};
typedef char InventoryRenderLayoutCheck
    [sizeof(InventoryRenderResourceNode) == 24 && sizeof(InventoryRenderResourceTree) == 16 &&
             sizeof(InventoryRenderMessageSprite) == 8 && sizeof(InventoryRenderSegment) == 8 &&
             sizeof(InventoryRenderFrame) == 32 && sizeof(InventoryRenderScratch) == 96 &&
             sizeof(InventoryRenderWork) == 236 &&
             offsetof(InventoryRenderWork, scratch) + 12 == kRenderOptionsOrTileTree &&
             offsetof(InventoryRenderWork, tile_key) + 12 == kRenderTileKey &&
             offsetof(InventoryRenderWork, tile_growth) + 12 == kRenderFirstQueueSize &&
             offsetof(InventoryRenderWork, palette_growth) + 12 == kRenderSecondQueueSize &&
             offsetof(InventoryRenderWork, entry_sprite) + 12 == kRenderEntrySprite &&
             offsetof(InventoryRenderWork, animator_growth) + 12 == kRenderThirdQueueSize &&
             offsetof(InventoryRenderWork, advance_animators) + 12 == kRenderAdvanceAnimators &&
             offsetof(InventoryRenderWork, tile_slots) + 12 == kRenderTileSlots &&
             offsetof(InventoryRenderWork, old_end) + 12 == kRenderOldEnd &&
             offsetof(InventoryRenderWork, allocation) + 12 == kRenderAllocation
         ? 1
         : -1];
#define INVENTORY_RENDER_STACK_ADDRESS(type, offset)                                               \
    ({                                                                                             \
        register u8 * stack asm("sp");                                                             \
        asm("" : "=r"(stack));                                                                     \
        (type *)(stack + (offset));                                                                \
    })

EC SECTION(".text.g5_080C96C4") void InventoryMenu_UpdateDisplay(u8 * input) // 0x080C96C4
{
    register u8 * menu asm("r10") = input;
    asm("" : "+r"(menu));
    InventoryRenderWork work;
    asm("" : "=m"(work.outgoing_flags));
    (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderAdvanceAnimators)) = 1;
    {
        register void * oam asm("r5") = HardwareContext_GetOamBuffer(menu);
        asm("" : "+l"(oam));
        register u8 * tile_handle asm("r0") = menu + 0x354;
        asm("" : "+l"(tile_handle));
        register u32 tile asm("r4") =
            TileHandle_GetTileIndex(tile_handle, *(u32 *)(tile_handle + 4));
        asm("" : "+l"(tile));
        register u8 * palette_handle asm("r0") = menu + 0x35c;
        asm("" : "+l"(palette_handle));
        u32 palette = ResourceHandle_GetIndex(palette_handle, *(u32 *)(palette_handle + 4));
        (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderOutgoingPalette)) = palette;
        {
            register u32 outgoing asm("r0") = 0;
            asm("" : "+l"(outgoing));
            (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderOutgoingMode)) = outgoing;
            {
                u32 flag = ({
                    register u32 result asm("r1") =
                        (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderAdvanceAnimators));
                    asm("" : "+l"(result));
                    result;
                });
                (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderOutgoingPriority)) = flag;
            }
            (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderOutgoingFlags)) = outgoing;
        }
        register InventoryRenderMessageSprite * sprite asm("r6") =
            INVENTORY_RENDER_STACK_ADDRESS(InventoryRenderMessageSprite, kRenderFixedSprite);
        asm("" : "+l"(sprite));
        {
            register InventoryRenderMessageSprite * output asm("r0") = sprite;
            asm("" : "+l"(output));
            register u32 x asm("r1") = 16;
            asm("" : "+l"(x));
            register u32 y asm("r2") = 4;
            asm("" : "+l"(y));
            register u32 tile_index asm("r3") = tile;
            asm("" : "+l"(tile_index));
            InventoryRender_InitializeSpriteRegisters(output, x, y, tile_index);
        }
        {
            register u32 count asm("r2") = *(u8 *)oam;
            asm("" : "+l"(count));
            if (count <= 127)
            {
                register u32 offset asm("r0") = count * 8;
                asm("" : "+l"(offset));
                offset += 4;
                asm("" : "+l"(offset));
                register u8 * destination asm("r0") = (u8 *)oam + offset;
                asm("" : "+l"(destination));
                register u32 first_word asm("r1") =
                    (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderFixedSprite));
                asm("" : "+l"(first_word));
                *(u32 *)destination = first_word;
                register u32 last_halfword asm("r1") = *(u16 *)((u8 *)sprite + 4);
                asm("" : "+l"(last_halfword));
                *(u16 *)(destination + 4) = last_halfword;
                register u32 next asm("r0") = count + 1;
                asm("" : "+l"(next));
                *(u8 *)oam = next;
            }
        }
    }
    {
        register u8 * window_low asm("r2") = menu + 0x348;
        asm("" : "+l"(window_low));
        register u8 * window asm("r8") = window_low;
        asm("" : "+r"(window));
        {
            u32 phase = ({
                register u32 result asm("r0") = GetMessageWindowPhase(window);
                asm("" : "+l"(result));
                result;
            });
            register u32 * phase_field asm("r1") = (u32 *)(menu + 0x34c);
            asm("" : "+l"(phase_field));
            *phase_field = phase;
        }
        register void * state asm("r9") = HardwareContext_GetState(menu);
        asm("" : "+r"(state));
        register void * oam asm("r6") = HardwareContext_GetOamBuffer(menu);
        asm("" : "+l"(oam));
        register void * display asm("r5") = HardwareContext_GetDisplayRegisters(menu);
        asm("" : "+l"(display));
        register void * tasks asm("r4") = HardwareContext_GetFrameTasks(menu);
        asm("" : "+l"(tasks));
        void * vblank = ({
            register void * result asm("r0") = HardwareContext_GetVBlankTasks(menu);
            asm("" : "+l"(result));
            result;
        });
        register u8 * audio asm("r1") = menu + 0x18;
        asm("" : "+l"(audio));
        u32 result = ({
            register u32 result asm("r0") =
                UpdateMessageWindow(window, state, oam, display, tasks, vblank, audio);
            asm("" : "+l"(result));
            result;
        });
        {
            register u32 * result_field asm("r1") = (u32 *)(menu + 0x350);
            asm("" : "+l"(result_field));
            *result_field = result;
        }
        register u32 zero asm("r3") = 0;
        asm("" : : "l"(zero));
        (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderAdvanceAnimators)) = zero;
        if (result == 3)
        {
            register u8 * modal asm("r0") = menu + 0x684;
            asm("" : "+l"(modal));
            u32 flag = ({
                register u32 result asm("r0") = modal[8];
                asm("" : "+l"(result));
                result;
            });
            if (!flag)
            {
                register u32 one asm("r4") = 1;
                asm("" : "+l"(one));
                (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderAdvanceAnimators)) = one;
            }
        }
    }
    {
        register u8 * base asm("r5") = menu;
        asm("" : "+l"(base));
        u32 length = ({
            register u32 result asm("r0") = *(u32 *)(base + 32);
            asm("" : "+l"(result));
            result;
        });
        if (length)
            goto InventoryRenderHasEntries;
        asm volatile("b .LInventoryRenderEntriesDone");
    InventoryRenderHasEntries:
    {
        register u32 index asm("r4") = 0;
        asm("" : "+l"(index));
        (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderEntryCount)) = length;
        {
            register u32 scroll_offset asm("r7") = 12;
            asm("" : : "l"(scroll_offset));
            register i32 scroll asm("r0") = ({
                i32 loaded;
                asm volatile("ldrsh %0, [%1, %2]" : "=l"(loaded) : "l"(base), "l"(scroll_offset));
                loaded;
            });
            asm("" : "+l"(scroll));
            register i32 top asm("r2") = scroll;
            asm("" : "+l"(top));
            top -= 8;
            asm("" : "+l"(top));
            InventoryRenderResourceTree * second_tree = ({
                register InventoryRenderResourceTree * result asm("r0") = ({
                    register u8 * stack asm("sp");
                    asm("" : "=r"(stack));
                    register u8 * base asm("r0") = stack;
                    asm("" : "+l"(base));
                    base += 40;
                    asm("" : "+l"(base));
                    (InventoryRenderResourceTree *)base;
                });
                asm("" : "+l"(result));
                result;
            });
            (*INVENTORY_RENDER_STACK_ADDRESS(InventoryRenderResourceTree *,
                                             kRenderPaletteTreePointer)) = second_tree;
            u32 limit = ({
                register u32 result asm("r1") =
                    (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderEntryCount));
                asm("" : "+l"(result));
                result;
            });
            if (index < limit)
            {
                register u32 row_offset asm("r3") = 36;
                asm("" : : "l"(row_offset));
                i32 row = ({
                    register i32 result asm("r0") = ({
                        i32 loaded;
                        asm volatile("ldrsh %0, [%1, %2]"
                                     : "=l"(loaded)
                                     : "l"(base), "l"(row_offset));
                        loaded;
                    });
                    asm("" : "+l"(result));
                    result;
                });
                if (row < top)
                {
                    register u8 * cursor asm("r1") = menu + 36;
                    asm("" : "+l"(cursor));
                    do
                    {
                        cursor += 16;
                        asm("" : "+l"(cursor));
                        ++index;
                        asm("" : "+l"(index));
                        u32 limit = ({
                            register u32 result asm("r5") =
                                (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderEntryCount));
                            asm("" : "+l"(result));
                            result;
                        });
                        if (index >= limit)
                            break;
                        register u32 row_offset asm("r7") = 0;
                        asm("" : : "l"(row_offset));
                        i32 next_row = ({
                            register i32 result asm("r0") = ({
                                i32 loaded;
                                asm volatile("ldrsh %0, [%1, %2]"
                                             : "=l"(loaded)
                                             : "l"(cursor), "l"(row_offset));
                                loaded;
                            });
                            asm("" : "+l"(result));
                            result;
                        });
                        if (next_row >= top)
                            break;
                    } while (true);
                }
            }
        }
        {
            register u32 zero asm("r0") = 0;
            asm("" : : "l"(zero));
            (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderTileSlots)) = zero;
            (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderTileHeader)) = zero;
            InventoryRenderResourceNode * allocation = (InventoryRenderResourceNode *)malloc(24);
            if (!allocation)
                allocation = (InventoryRenderResourceNode *)func_080D3BC0(24);
            register InventoryRenderResourceNode * header asm("r0") = allocation;
            asm("" : "+l"(header));
            (*INVENTORY_RENDER_STACK_ADDRESS(InventoryRenderResourceNode *, kRenderTileHeader)) =
                header;
            register u32 saved_zero asm("r1") =
                (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderTileSlots));
            asm("" : "+l"(saved_zero));
            (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderTileTreeCount)) = saved_zero;
            (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderTileComparator)) = saved_zero;
            header->color = saved_zero;
            register u32 parent_zero asm("r3") =
                (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderTileSlots));
            asm("" : "+l"(parent_zero));
            header->parent = (InventoryRenderResourceNode *)parent_zero;
            register InventoryRenderResourceNode * node_left asm("r0") =
                (*INVENTORY_RENDER_STACK_ADDRESS(InventoryRenderResourceNode *, kRenderTileHeader));
            asm("" : "+l"(node_left));
            node_left->left = node_left;
            register InventoryRenderResourceNode * node_right asm("r0") =
                (*INVENTORY_RENDER_STACK_ADDRESS(InventoryRenderResourceNode *, kRenderTileHeader));
            asm("" : "+l"(node_right));
            node_right->right = node_right;
        }
        {
            register u32 zero asm("r5") = 0;
            asm("" : : "l"(zero));
            (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderPaletteSlots)) = zero;
            (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderFrameOrPaletteHeader)) = zero;
            InventoryRenderResourceNode * allocation = (InventoryRenderResourceNode *)malloc(24);
            if (!allocation)
                allocation = (InventoryRenderResourceNode *)func_080D3BC0(24);
            register InventoryRenderResourceNode * header asm("r0") = allocation;
            asm("" : "+l"(header));
            (*INVENTORY_RENDER_STACK_ADDRESS(InventoryRenderResourceNode *,
                                             kRenderFrameOrPaletteHeader)) = header;
            register u32 saved_zero asm("r7") =
                (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderPaletteSlots));
            asm("" : "+l"(saved_zero));
            register InventoryRenderResourceTree * tree asm("r1") =
                (*INVENTORY_RENDER_STACK_ADDRESS(InventoryRenderResourceTree *,
                                                 kRenderPaletteTreePointer));
            asm("" : "+l"(tree));
            tree->count = saved_zero;
            (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderTileSegmentOrPaletteComparator)) =
                saved_zero;
            header->color = saved_zero;
            register u32 parent_zero asm("r3") =
                (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderPaletteSlots));
            asm("" : "+l"(parent_zero));
            header->parent = (InventoryRenderResourceNode *)parent_zero;
            register InventoryRenderResourceNode * node_left asm("r0") =
                (*INVENTORY_RENDER_STACK_ADDRESS(InventoryRenderResourceNode *,
                                                 kRenderFrameOrPaletteHeader));
            asm("" : "+l"(node_left));
            node_left->left = node_left;
            register InventoryRenderResourceNode * node_right asm("r0") =
                (*INVENTORY_RENDER_STACK_ADDRESS(InventoryRenderResourceNode *,
                                                 kRenderFrameOrPaletteHeader));
            asm("" : "+l"(node_right));
            node_right->right = node_right;
        }
        {
            register u8 * base asm("r5") = menu;
            asm("" : "+l"(base));
            register u32 scroll_offset asm("r7") = 12;
            asm("" : : "l"(scroll_offset));
            register i32 bottom asm("r0") = ({
                i32 loaded;
                asm volatile("ldrsh %0, [%1, %2]" : "=l"(loaded) : "l"(base), "l"(scroll_offset));
                loaded;
            });
            asm("" : "+l"(bottom));
            bottom += 104;
            asm("" : "+l"(bottom));
            (*INVENTORY_RENDER_STACK_ADDRESS(i32, kRenderBottomRow)) = bottom;
        }
        {
            u32 limit = ({
                register u32 result asm("r0") =
                    (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderEntryCount));
                asm("" : "+l"(result));
                result;
            });
            if (index < limit)
            {
                register u8 * records asm("r1") = menu + 32;
                asm("" : "+l"(records));
                register u32 offset asm("r2") = index * 16;
                asm("" : "+l"(offset));
                register u32 record_offset asm("r0") = offset + 4;
                asm("" : "+l"(record_offset));
                register u8 * record asm("r0") = records + record_offset;
                asm("" : "+l"(record));
                register u32 zero asm("r3") = 0;
                asm("" : : "l"(zero));
                i32 row = ({
                    register i32 result asm("r0") = ({
                        i32 loaded;
                        asm volatile("ldrsh %0, [%1, %2]" : "=l"(loaded) : "l"(record), "l"(zero));
                        loaded;
                    });
                    asm("" : "+l"(result));
                    result;
                });
                (*INVENTORY_RENDER_STACK_ADDRESS(u8 *, kRenderEntries)) = records;
                (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderEntryOffset)) = offset;
                i32 bottom = ({
                    register i32 result asm("r5") =
                        (*INVENTORY_RENDER_STACK_ADDRESS(i32, kRenderBottomRow));
                    asm("" : "+l"(result));
                    result;
                });
                if (row <= bottom)
                {
                    {
                        register u8 * stack asm("sp");
                        asm("" : "=r"(stack));
                        register u8 * base asm("r7") = stack;
                        asm("" : "+l"(base));
                        base += 32;
                        asm("" : "+l"(base));
                        asm volatile("str %0, [sp, #204]" : : "l"(base) : "memory");
                    }
                    {
                        InventoryRenderResourceNode ** palette_iterator_pointer = ({
                            register u8 * stack asm("sp");
                            asm("" : "=r"(stack));
                            register u8 * base asm("r0") = stack;
                            asm("" : "+l"(base));
                            base += 36;
                            asm("" : "+l"(base));
                            (InventoryRenderResourceNode **)base;
                        });
                        (*INVENTORY_RENDER_STACK_ADDRESS(InventoryRenderResourceNode **,
                                                         kRenderPaletteIteratorPointer)) =
                            palette_iterator_pointer;
                    }
                    {
                        u32 * palette_key_pointer = ({
                            register u8 * stack asm("sp");
                            asm("" : "=r"(stack));
                            register u8 * base asm("r1") = stack;
                            asm("" : "+l"(base));
                            base += 124;
                            asm("" : "+l"(base));
                            (u32 *)base;
                        });
                        (*INVENTORY_RENDER_STACK_ADDRESS(u32 *, kRenderPaletteKeyPointer)) =
                            palette_key_pointer;
                    }
                InventoryRenderEntryLoop:
                {
                    {
                        register u32 offset asm("r0") =
                            (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderEntryOffset));
                        asm("" : "+l"(offset));
                        offset += 4;
                        asm("" : "+l"(offset));
                        register u8 * base asm("r2") =
                            (*INVENTORY_RENDER_STACK_ADDRESS(u8 *, kRenderEntries));
                        asm("" : "+l"(base));
                        register u8 * record asm("r0") = base + offset;
                        asm("" : "+l"(record));
                        (*INVENTORY_RENDER_STACK_ADDRESS(u8 *, kRenderEntry)) = record;
                        u32 key = ({
                            register u32 result asm("r0") = *(u32 *)(record + 8);
                            asm("" : "+l"(result));
                            result;
                        });
                        (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderTileKey)) = key;
                        {
                            InventoryRenderResourceNode * header = ({
                                register InventoryRenderResourceNode * result asm("r3") =
                                    (*INVENTORY_RENDER_STACK_ADDRESS(InventoryRenderResourceNode *,
                                                                     kRenderTileHeader));
                                asm("" : "+l"(result));
                                result;
                            });
                            InventoryRenderResourceNode * node = ({
                                register InventoryRenderResourceNode * result asm("r1") =
                                    header->parent;
                                asm("" : "+l"(result));
                                result;
                            });
                            ++index;
                            asm("" : "+l"(index));
                            (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderNextEntry)) = index;
                            InventoryRenderResourceNode * sentinel = ({
                                register InventoryRenderResourceNode * result asm("r5") = header;
                                asm("" : "+l"(result));
                                result;
                            });
                            if (node)
                            {
                                register u32 search_key asm("r4") = key;
                                asm("" : "+l"(search_key));
                                do
                                {
                                    register u32 less asm("r2") = 0;
                                    asm("" : "+l"(less));
                                    {
                                        u32 node_key = ({
                                            register u32 result asm("r0") = node->key;
                                            asm("" : "+l"(result));
                                            result;
                                        });
                                        if (node_key < search_key)
                                            less = 1;
                                        asm("" : "+l"(less));
                                    }
                                    if (!less)
                                    {
                                        header = node;
                                        asm("" : "+l"(header));
                                        node = header->left;
                                    }
                                    else
                                        node = node->right;
                                    asm("" : "+l"(node));
                                } while (node);
                            }
                            {
                                register InventoryRenderResourceNode ** iterator_address asm("r4") =
                                    (*INVENTORY_RENDER_STACK_ADDRESS(InventoryRenderResourceNode **,
                                                                     kRenderTileIteratorPointer));
                                asm("" : "+l"(iterator_address));
                                *iterator_address = header;
                            }
                            u32 insert = ({
                                register u32 result asm("r2") = 0;
                                asm("" : "+l"(result));
                                result;
                            });
                            (*INVENTORY_RENDER_STACK_ADDRESS(InventoryRenderResourceNode *,
                                                             kRenderPaletteIterator)) = sentinel;
                            u32 absent = ({
                                register u32 result asm("r1") = 0;
                                asm("" : "+l"(result));
                                result;
                            });
                            InventoryRenderResourceNode * found = ({
                                register InventoryRenderResourceNode * result asm("r0") =
                                    (*INVENTORY_RENDER_STACK_ADDRESS(InventoryRenderResourceNode *,
                                                                     kRenderTileIterator));
                                asm("" : "+l"(result));
                                result;
                            });
                            if (found == sentinel)
                                absent = 1;
                            asm("" : "+l"(absent));
                            if (absent)
                                goto CheckResourceSlots0;
                            {
                                register u32 key asm("r1") =
                                    (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderTileKey));
                                asm("" : "+l"(key));
                                u32 node_key = ({
                                    register u32 result asm("r0") = found->key;
                                    asm("" : "+l"(result));
                                    result;
                                });
                                if (key >= node_key)
                                    goto ResourceTestDone0;
                            }
                        CheckResourceSlots0:
                        {
                            i32 count = ({
                                register i32 result asm("r5") =
                                    (*INVENTORY_RENDER_STACK_ADDRESS(i32, kRenderTileSlots));
                                asm("" : "+l"(result));
                                result;
                            });
                            if (count <= 8)
                                insert = 1;
                        }
                        ResourceTestDone0:
                            asm("" : "+l"(insert));
                            if (insert)
                            {
                                register u32 upload_slot asm("r7");
                                {
                                    register InventoryRenderResourceNode * position asm("r0") =
                                        (*INVENTORY_RENDER_STACK_ADDRESS(
                                            InventoryRenderResourceNode *, kRenderTileIterator));
                                    asm("" : "+l"(position));
                                    (*INVENTORY_RENDER_STACK_ADDRESS(InventoryRenderResourceNode *,
                                                                     kRenderPaletteInsertResult)) =
                                        position;
                                }
                                {
                                    register InventoryRenderResourcePair * pair asm("r1") =
                                        INVENTORY_RENDER_STACK_ADDRESS(InventoryRenderResourcePair,
                                                                       kRenderResourcePair);
                                    asm("" : "+l"(pair));
                                    {
                                        u32 key = ({
                                            register u32 result asm("r0") =
                                                (*INVENTORY_RENDER_STACK_ADDRESS(u32,
                                                                                 kRenderTileKey));
                                            asm("" : "+l"(result));
                                            result;
                                        });
                                        (*INVENTORY_RENDER_STACK_ADDRESS(
                                            u32, kRenderResourcePair)) = key;
                                    }
                                    asm volatile("ldr %0, [sp, #208]" : "=l"(upload_slot));
                                    asm volatile("str %0, [sp, #76]"
                                                 :
                                                 : "l"(upload_slot)
                                                 : "memory");
                                    InventoryRender_CopyResourcePair(pair, pair, 8);
                                }
                                {
                                    u32 key = ({
                                        register u32 result asm("r0") =
                                            (*INVENTORY_RENDER_STACK_ADDRESS(u32,
                                                                             kRenderResourcePair));
                                        asm("" : "+l"(result));
                                        result;
                                    });
                                    (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderInsertionPair)) =
                                        key;
                                }
                                {
                                    u32 slot = ({
                                        register u32 result asm("r0") =
                                            (*INVENTORY_RENDER_STACK_ADDRESS(u32,
                                                                             kRenderDmaCommand));
                                        asm("" : "+l"(result));
                                        result;
                                    });
                                    (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderInsertionSlot)) =
                                        slot;
                                }
                                {
                                    InventoryRenderResourceNode * hint = ({
                                        register InventoryRenderResourceNode * result asm("r0") =
                                            (*INVENTORY_RENDER_STACK_ADDRESS(
                                                InventoryRenderResourceNode *,
                                                kRenderPaletteInsertResult));
                                        asm("" : "+l"(result));
                                        result;
                                    });
                                    (*INVENTORY_RENDER_STACK_ADDRESS(InventoryRenderResourceNode *,
                                                                     kRenderTilePosition)) = hint;
                                }
                                {
                                    register u32 * output asm("r0") =
                                        INVENTORY_RENDER_STACK_ADDRESS(u32,
                                                                       kRenderTileInsertResult);
                                    asm("" : "+l"(output));
                                    register InventoryRenderResourceTree * tree asm("r1") =
                                        INVENTORY_RENDER_STACK_ADDRESS(InventoryRenderResourceTree,
                                                                       kRenderOptionsOrTileTree);
                                    asm("" : "+l"(tree));
                                    register InventoryRenderResourceNode ** hint asm("r2") =
                                        INVENTORY_RENDER_STACK_ADDRESS(
                                            InventoryRenderResourceNode *, kRenderTilePosition);
                                    asm("" : "+l"(hint));
                                    register InventoryRenderResourcePair const * pair asm("r3") =
                                        INVENTORY_RENDER_STACK_ADDRESS(InventoryRenderResourcePair,
                                                                       kRenderInsertionPair);
                                    asm("" : "+l"(pair));
                                    func_080E5664(output, tree, hint, pair);
                                }
                                register DmaCommand * command asm("r4") =
                                    INVENTORY_RENDER_STACK_ADDRESS(DmaCommand,
                                                                   kRenderTileInsertResult);
                                asm("" : "+l"(command));
                                {
                                    register u32 scaled asm("r0");
                                    asm volatile("lsl %0, %1, #3"
                                                 : "=l"(scaled)
                                                 : "l"(upload_slot));
                                    u8 * base = ({
                                        register u8 * result asm("r0") = menu + scaled;
                                        asm("" : "+l"(result));
                                        result;
                                    });
                                    u32 handle_offset = ({
                                        register u32 result asm("r1") = 0x3a4;
                                        asm("" : "+l"(result));
                                        result;
                                    });
                                    u8 * handle = ({
                                        register u8 * result asm("r0") = base + handle_offset;
                                        asm("" : "+l"(result));
                                        result;
                                    });
                                    u32 id = ({
                                        register u32 result asm("r0") =
                                            TileHandle_GetTileIndex(handle, *(u32 *)(handle + 4));
                                        asm("" : "+l"(result));
                                        result;
                                    });
                                    (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderTileIndex)) = id;
                                }
                                register DmaTransferQueue * queue asm("r6") =
                                    HardwareContext_GetDmaQueue(menu);
                                asm("" : "+l"(queue));
                                {
                                    register void const * source asm("r1") =
                                        (void const *)(*INVENTORY_RENDER_STACK_ADDRESS(
                                            u32, kRenderTileKey));
                                    asm("" : "+l"(source));
                                    u32 id = ({
                                        register u32 result asm("r3") =
                                            (*INVENTORY_RENDER_STACK_ADDRESS(u32,
                                                                             kRenderTileIndex));
                                        asm("" : "+l"(result));
                                        result;
                                    });
                                    register u32 destination asm("r2") = id * 32;
                                    asm("" : "+l"(destination));
                                    u32 vram = ({
                                        register u32 result asm("r5") = 0x6010000;
                                        asm("" : "+l"(result));
                                        result;
                                    });
                                    destination += vram;
                                    asm("" : "+l"(destination));
                                    register DmaCommand * output asm("r0") = command;
                                    asm("" : "+l"(output));
                                    DmaCommand_InitializeCopy(output, source, (void *)destination,
                                                              128);
                                }
                                {
                                    register DmaCommand const * value asm("r9") = command;
                                    asm("" : "+r"(value));
                                    DmaCommand * end = ({
                                        register DmaCommand * result asm("r1") = queue->end;
                                        asm("" : "+l"(result));
                                        result;
                                    });
                                    DmaCommand * capacity = ({
                                        register DmaCommand * result asm("r0") =
                                            queue->capacity_end;
                                        asm("" : "+l"(result));
                                        result;
                                    });
                                    if (end != capacity)
                                    {
                                        if (end)
                                        {
                                            register DmaCommand * destination asm("r0") = end;
                                            asm("" : "+l"(destination));
                                            register DmaCommand const * source asm("r1") = value;
                                            asm("" : "+l"(source));
                                            register u32 reserve4 asm("r4");
                                            asm("" : "=l"(reserve4));
                                            register u32 reserve5 asm("r5");
                                            asm("" : "=l"(reserve5));
                                            register u32 reserve6 asm("r6");
                                            asm("" : "=l"(reserve6));
                                            *destination = *source;
                                            asm("" : : "l"(reserve4), "l"(reserve5), "l"(reserve6));
                                        }
                                        register DmaCommand * next asm("r0") = queue->end;
                                        asm("" : "+l"(next));
                                        ++next;
                                        asm("" : "+l"(next));
                                        queue->end = next;
                                    }
                                    else
                                    {
                                        (*INVENTORY_RENDER_STACK_ADDRESS(DmaCommand *,
                                                                         kRenderOldEnd)) = end;
                                        register u32 one asm("r0") = 1;
                                        asm("" : "+l"(one));
                                        (*INVENTORY_RENDER_STACK_ADDRESS(
                                            u32, kRenderFirstQueueCount)) = one;
                                        register DmaCommand * begin asm("r1") = queue->begin;
                                        asm("" : "+l"(begin));
                                        register DmaCommand * old_end asm("r4") =
                                            (*INVENTORY_RENDER_STACK_ADDRESS(DmaCommand *,
                                                                             kRenderOldEnd));
                                        asm("" : "+l"(old_end));
                                        register i32 difference asm("r0") =
                                            (u8 *)old_end - (u8 *)begin;
                                        asm("" : "+l"(difference));
                                        register u32 size asm("r4") = difference >> 4;
                                        asm("" : "+l"(size));
                                        (*INVENTORY_RENDER_STACK_ADDRESS(
                                            u32, kRenderFirstQueueSize)) = size;
                                        register u32 * count_address asm("r2") =
                                            INVENTORY_RENDER_STACK_ADDRESS(u32,
                                                                           kRenderFirstQueueCount);
                                        asm("" : "+l"(count_address));
                                        register u32 * size_address asm("r0") =
                                            INVENTORY_RENDER_STACK_ADDRESS(u32,
                                                                           kRenderFirstQueueSize);
                                        asm("" : "+l"(size_address));
                                        asm volatile("cmp %0, #1\n\tbhs .LInventoryRenderKeepSize0"
                                                     : "+l"(size), "+l"(size_address),
                                                       "+l"(count_address)
                                                     :
                                                     : "cc", "memory");
                                        size_address = count_address;
                                        asm("" : "+l"(size_address));
                                        asm volatile(".LInventoryRenderKeepSize0:"
                                                     : "+l"(size_address)
                                                     :
                                                     : "memory");
                                        register u32 extra asm("r0") = *size_address;
                                        asm("" : "+l"(extra));
                                        u32 new_size = ({
                                            register u32 result asm("r0") = size + extra;
                                            asm("" : "+l"(result));
                                            result;
                                        });
                                        register u32 bytes asm("r8");
                                        DmaCommand * allocation;
                                        if (new_size)
                                        {
                                            register u32 allocation_bytes asm("r4") = new_size * 16;
                                            asm("" : "+l"(allocation_bytes));
                                            allocation = (DmaCommand *)malloc(allocation_bytes);
                                            bytes = allocation_bytes;
                                            asm("" : "+r"(bytes));
                                            if (!allocation)
                                                allocation = (DmaCommand *)func_080D3BC0(bytes);
                                            begin = queue->begin;
                                            asm("" : "+l"(begin));
                                        }
                                        else
                                        {
                                            allocation = 0;
                                            bytes = 0;
                                            asm("" : "+r"(bytes));
                                        }
                                        register DmaCommand * output asm("r5") = allocation;
                                        asm("" : "+l"(output));
                                        (*INVENTORY_RENDER_STACK_ADDRESS(
                                            DmaCommand *, kRenderAllocation)) = output;
                                        register DmaCommand * input asm("r2") = begin;
                                        asm("" : "+l"(input));
                                        register DmaCommand * copy_output asm("r3") = output;
                                        asm("" : "+l"(copy_output));
                                        {
                                            register DmaCommand * old_end asm("r5");
                                            asm volatile("ldr %0, [sp, #240]" : "=l"(old_end));
                                            asm volatile(
                                                "cmp %0, %2\n\tbeq .LInventoryRenderOldCopyDone0"
                                                : "+l"(input), "+l"(copy_output)
                                                : "l"(old_end)
                                                : "cc", "memory");
                                        }
                                        do
                                        {
                                            if (copy_output)
                                            {
                                                register DmaCommand * destination asm("r0") =
                                                    copy_output;
                                                asm("" : "+l"(destination));
                                                register DmaCommand const * source asm("r1") =
                                                    input;
                                                asm("" : "+l"(source));
                                                register u32 reserve2 asm("r2");
                                                asm("" : "=l"(reserve2));
                                                register u32 reserve3 asm("r3");
                                                asm("" : "=l"(reserve3));
                                                register u32 reserve6 asm("r6");
                                                asm("" : "=l"(reserve6));
                                                *destination = *source;
                                                asm(""
                                                    :
                                                    : "l"(reserve2), "l"(reserve3), "l"(reserve6));
                                            }
                                            ++input;
                                            ++copy_output;
                                            asm("" : "+l"(input), "+l"(copy_output));
                                        } while (input != ({
                                                     register DmaCommand * old_end asm("r7");
                                                     asm volatile("ldr %0, [sp, #240]"
                                                                  : "=l"(old_end));
                                                     old_end;
                                                 }));
                                        asm volatile(".LInventoryRenderOldCopyDone0:"
                                                     : "+l"(copy_output)
                                                     :
                                                     : "memory");
                                        output = copy_output;
                                        asm("" : "+l"(output));
                                        register u32 insert_count asm("r0") =
                                            (*INVENTORY_RENDER_STACK_ADDRESS(
                                                u32, kRenderFirstQueueCount));
                                        asm("" : "+l"(insert_count));
                                        if (insert_count == 1)
                                        {
                                            if (output)
                                            {
                                                register DmaCommand * destination asm("r0") =
                                                    output;
                                                asm("" : "+l"(destination));
                                                register DmaCommand const * source asm("r1") =
                                                    value;
                                                asm("" : "+l"(source));
                                                register u32 reserve5 asm("r5");
                                                asm("" : "=l"(reserve5));
                                                register u32 reserve6 asm("r6");
                                                asm("" : "=l"(reserve6));
                                                register u32 reserve7 asm("r7");
                                                asm("" : "=l"(reserve7));
                                                *destination = *source;
                                                asm(""
                                                    :
                                                    : "l"(reserve5), "l"(reserve6), "l"(reserve7));
                                            }
                                            ++output;
                                            asm("" : "+l"(output));
                                        }
                                        else
                                        {
                                            register u32 remaining asm("r3") = insert_count;
                                            asm("" : "+l"(remaining));
                                            register DmaCommand * tail asm("r2") = output;
                                            asm("" : "+l"(tail));
                                            if (remaining)
                                                do
                                                {
                                                    if (tail)
                                                    {
                                                        register DmaCommand * destination asm(
                                                            "r0") = tail;
                                                        asm("" : "+l"(destination));
                                                        register DmaCommand const * source asm(
                                                            "r1") = value;
                                                        asm("" : "+l"(source));
                                                        register u32 reserve2 asm("r2");
                                                        asm("" : "=l"(reserve2));
                                                        register u32 reserve3 asm("r3");
                                                        asm("" : "=l"(reserve3));
                                                        register u32 reserve6 asm("r6");
                                                        asm("" : "=l"(reserve6));
                                                        *destination = *source;
                                                        asm(""
                                                            :
                                                            : "l"(reserve2), "l"(reserve3),
                                                              "l"(reserve6));
                                                    }
                                                    --remaining;
                                                    ++tail;
                                                    asm("" : "+l"(remaining), "+l"(tail));
                                                } while (remaining);
                                            output = tail;
                                            asm("" : "+l"(output));
                                        }
                                        register DmaCommand * destroy_end asm("r2") = queue->end;
                                        asm("" : "+l"(destroy_end));
                                        DmaCommand * destroy_begin = ({
                                            register DmaCommand * result asm("r1") = queue->begin;
                                            asm("" : "+l"(result));
                                            result;
                                        });
                                        register DmaCommand * it asm("r0") = destroy_begin;
                                        asm("" : "+l"(it));
                                        if (destroy_begin != destroy_end)
                                            do
                                            {
                                                ++it;
                                                asm("" : "+l"(it));
                                            } while (it != destroy_end);
                                        if (destroy_begin)
                                            free(destroy_begin);
                                        register u8 * new_end asm("r0") =
                                            (u8 *)(*INVENTORY_RENDER_STACK_ADDRESS(
                                                DmaCommand *, kRenderAllocation));
                                        asm("" : "+l"(new_end));
                                        new_end += bytes;
                                        asm("" : "+l"(new_end));
                                        register DmaCommand * new_begin asm("r7") =
                                            (*INVENTORY_RENDER_STACK_ADDRESS(DmaCommand *,
                                                                             kRenderAllocation));
                                        asm("" : "+l"(new_begin));
                                        queue->begin = new_begin;
                                        queue->end = output;
                                        queue->capacity_end = (DmaCommand *)new_end;
                                    }
                                }
                                {
                                    u32 count = ({
                                        register u32 result asm("r0") =
                                            (*INVENTORY_RENDER_STACK_ADDRESS(u32,
                                                                             kRenderTileSlots));
                                        asm("" : "+l"(result));
                                        result;
                                    });
                                    ++count;
                                    (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderTileSlots)) =
                                        count;
                                }
                            }
                            else
                            {
                                InventoryRenderResourceNode * node = ({
                                    register InventoryRenderResourceNode * result asm("r0") =
                                        (*INVENTORY_RENDER_STACK_ADDRESS(
                                            InventoryRenderResourceNode *, kRenderTileIterator));
                                    asm("" : "+l"(result));
                                    result;
                                });
                                register u32 slot asm("r0") = node->slot;
                                asm("" : "+l"(slot));
                                slot *= 8;
                                asm("" : "+l"(slot));
                                u8 * base = ({
                                    register u8 * result asm("r0") = menu + slot;
                                    asm("" : "+l"(result));
                                    result;
                                });
                                u32 handle_offset = ({
                                    register u32 result asm("r1") = 0x3a4;
                                    asm("" : "+l"(result));
                                    result;
                                });
                                u8 * handle = ({
                                    register u8 * result asm("r0") = base + handle_offset;
                                    asm("" : "+l"(result));
                                    result;
                                });
                                u32 id = ({
                                    register u32 result asm("r0") =
                                        TileHandle_GetTileIndex(handle, *(u32 *)(handle + 4));
                                    asm("" : "+l"(result));
                                    result;
                                });
                                (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderTileIndex)) = id;
                            }
                        }
                    }
                    register u32 palette_index asm("r9");
                    {
                        register u8 * record asm("r2") =
                            (*INVENTORY_RENDER_STACK_ADDRESS(u8 *, kRenderEntry));
                        asm("" : "+l"(record));
                        u32 key = ({
                            register u32 result asm("r0") = *(u32 *)(record + 12);
                            asm("" : "+l"(result));
                            result;
                        });
                        (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderPaletteKey)) = key;
                    }
                    {
                        register InventoryRenderResourceNode ** iterator_address asm("r6") =
                            (*INVENTORY_RENDER_STACK_ADDRESS(InventoryRenderResourceNode **,
                                                             kRenderPaletteIteratorPointer));
                        asm("" : "+l"(iterator_address));
                        InventoryRenderResourceNode * header = ({
                            register InventoryRenderResourceNode * result asm("r3") =
                                (*INVENTORY_RENDER_STACK_ADDRESS(InventoryRenderResourceNode *,
                                                                 kRenderFrameOrPaletteHeader));
                            asm("" : "+l"(result));
                            result;
                        });
                        InventoryRenderResourceNode * node = ({
                            register InventoryRenderResourceNode * result asm("r1") =
                                header->parent;
                            asm("" : "+l"(result));
                            result;
                        });
                        InventoryRenderResourceNode * sentinel = ({
                            register InventoryRenderResourceNode * result asm("r5") = header;
                            asm("" : "+l"(result));
                            result;
                        });
                        if (node)
                        {
                            register u32 * key_address asm("r7") =
                                (*INVENTORY_RENDER_STACK_ADDRESS(u32 *, kRenderPaletteKeyPointer));
                            asm("" : "+l"(key_address));
                            register u32 search_key asm("r4") = *key_address;
                            asm("" : "+l"(search_key));
                            do
                            {
                                register u32 less asm("r2") = 0;
                                asm("" : "+l"(less));
                                {
                                    u32 node_key = ({
                                        register u32 result asm("r0") = node->key;
                                        asm("" : "+l"(result));
                                        result;
                                    });
                                    if (node_key < search_key)
                                        less = 1;
                                    asm("" : "+l"(less));
                                }
                                if (!less)
                                {
                                    header = node;
                                    asm("" : "+l"(header));
                                    node = header->left;
                                }
                                else
                                    node = node->right;
                                asm("" : "+l"(node));
                            } while (node);
                        }
                        *iterator_address = header;
                        u32 insert = ({
                            register u32 result asm("r2") = 0;
                            asm("" : "+l"(result));
                            result;
                        });
                        (*INVENTORY_RENDER_STACK_ADDRESS(InventoryRenderResourceNode *,
                                                         kRenderTileInsertResult)) = sentinel;
                        u32 absent = ({
                            register u32 result asm("r1") = 0;
                            asm("" : "+l"(result));
                            result;
                        });
                        InventoryRenderResourceNode * found = ({
                            register InventoryRenderResourceNode * result asm("r0") =
                                (*INVENTORY_RENDER_STACK_ADDRESS(InventoryRenderResourceNode *,
                                                                 kRenderPaletteIterator));
                            asm("" : "+l"(result));
                            result;
                        });
                        if (found == sentinel)
                            absent = 1;
                        asm("" : "+l"(absent));
                        if (absent)
                            goto CheckResourceSlots1;
                        {
                            register u32 key asm("r1") =
                                (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderPaletteKey));
                            asm("" : "+l"(key));
                            u32 node_key = ({
                                register u32 result asm("r0") = found->key;
                                asm("" : "+l"(result));
                                result;
                            });
                            if (key >= node_key)
                                goto ResourceTestDone1;
                        }
                    CheckResourceSlots1:
                    {
                        i32 count = ({
                            register i32 result asm("r0") =
                                (*INVENTORY_RENDER_STACK_ADDRESS(i32, kRenderPaletteSlots));
                            asm("" : "+l"(result));
                            result;
                        });
                        if (count <= 8)
                            insert = 1;
                    }
                    ResourceTestDone1:
                        asm("" : "+l"(insert));
                        if (insert)
                        {
                            u32 upload_slot;
                            {
                                register InventoryRenderResourceNode * position asm("r0") =
                                    (*INVENTORY_RENDER_STACK_ADDRESS(InventoryRenderResourceNode *,
                                                                     kRenderPaletteIterator));
                                asm("" : "+l"(position));
                                (*INVENTORY_RENDER_STACK_ADDRESS(InventoryRenderResourceNode *,
                                                                 kRenderInsertionPair)) = position;
                            }
                            {
                                register InventoryRenderResourcePair * pair asm("r1") =
                                    INVENTORY_RENDER_STACK_ADDRESS(InventoryRenderResourcePair,
                                                                   kRenderDmaCommand);
                                asm("" : "+l"(pair));
                                {
                                    u32 key = ({
                                        register u32 result asm("r0") =
                                            (*INVENTORY_RENDER_STACK_ADDRESS(u32,
                                                                             kRenderPaletteKey));
                                        asm("" : "+l"(result));
                                        result;
                                    });
                                    (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderDmaCommand)) = key;
                                }
                                u32 slot = ({
                                    register u32 result asm("r2") =
                                        (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderPaletteSlots));
                                    asm("" : "+l"(result));
                                    result;
                                });
                                upload_slot = slot;
                                (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderTilePosition)) = slot;
                                InventoryRender_CopyResourcePair(pair, pair, 8);
                            }
                            {
                                u32 key = ({
                                    register u32 result asm("r0") =
                                        (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderDmaCommand));
                                    asm("" : "+l"(result));
                                    result;
                                });
                                (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderInsertionSlot)) = key;
                            }
                            {
                                u32 slot = ({
                                    register u32 result asm("r0") =
                                        (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderTilePosition));
                                    asm("" : "+l"(result));
                                    result;
                                });
                                (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderResourcePair)) = slot;
                            }
                            {
                                InventoryRenderResourceNode * hint = ({
                                    register InventoryRenderResourceNode * result asm("r0") =
                                        (*INVENTORY_RENDER_STACK_ADDRESS(
                                            InventoryRenderResourceNode *, kRenderInsertionPair));
                                    asm("" : "+l"(result));
                                    result;
                                });
                                (*INVENTORY_RENDER_STACK_ADDRESS(InventoryRenderResourceNode *,
                                                                 kRenderPalettePosition)) = hint;
                            }
                            {
                                register u32 * output asm("r0") =
                                    INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderPaletteInsertResult);
                                asm("" : "+l"(output));
                                register InventoryRenderResourceTree * tree asm("r1") =
                                    INVENTORY_RENDER_STACK_ADDRESS(InventoryRenderResourceTree,
                                                                   kRenderPaletteTree);
                                asm("" : "+l"(tree));
                                register InventoryRenderResourceNode ** hint asm("r2") =
                                    INVENTORY_RENDER_STACK_ADDRESS(InventoryRenderResourceNode *,
                                                                   kRenderPalettePosition);
                                asm("" : "+l"(hint));
                                register InventoryRenderResourcePair const * pair asm("r3") =
                                    INVENTORY_RENDER_STACK_ADDRESS(InventoryRenderResourcePair,
                                                                   kRenderInsertionSlot);
                                asm("" : "+l"(pair));
                                func_080E5664(output, tree, hint, pair);
                            }
                            register DmaCommand * command asm("r4") =
                                INVENTORY_RENDER_STACK_ADDRESS(DmaCommand,
                                                               kRenderPaletteInsertResult);
                            asm("" : "+l"(command));
                            register u32 slot asm("r3") =
                                (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderPaletteSlots));
                            asm("" : "+l"(slot));
                            {
                                u32 scaled = ({
                                    register u32 result asm("r0") = slot * 8;
                                    asm("" : "+l"(result));
                                    result;
                                });
                                u8 * base = ({
                                    register u8 * result asm("r0") = menu + scaled;
                                    asm("" : "+l"(result));
                                    result;
                                });
                                u32 handle_offset = ({
                                    register u32 result asm("r5") = 0x3ec;
                                    asm("" : "+l"(result));
                                    result;
                                });
                                u8 * handle = ({
                                    register u8 * result asm("r0") = base + handle_offset;
                                    asm("" : "+l"(result));
                                    result;
                                });
                                u32 id = ({
                                    register u32 result asm("r0") =
                                        ResourceHandle_GetIndex(handle, *(u32 *)(handle + 4));
                                    asm("" : "+l"(result));
                                    result;
                                });
                                palette_index = id;
                                asm("" : "+r"(palette_index));
                            }
                            register DmaTransferQueue * queue asm("r6") =
                                HardwareContext_GetDmaQueue(menu);
                            asm("" : "+l"(queue));
                            {
                                register void const * source asm("r1") =
                                    (void const *)(*INVENTORY_RENDER_STACK_ADDRESS(
                                        u32, kRenderPaletteKey));
                                asm("" : "+l"(source));
                                register u32 id asm("r7") = palette_index;
                                asm("" : "+l"(id));
                                register u32 destination asm("r2");
                                asm volatile("lsl %0, %1, #5" : "=l"(destination) : "l"(id));
                                u32 vram = ({
                                    register u32 result asm("r0") = 0x5000200;
                                    asm("" : "+l"(result));
                                    result;
                                });
                                destination += vram;
                                asm("" : "+l"(destination));
                                register DmaCommand * output asm("r0") = command;
                                asm("" : "+l"(output));
                                DmaCommand_InitializeCopy(output, source, (void *)destination, 32);
                            }
                            {
                                DmaCommand * end = ({
                                    register DmaCommand * result asm("r1") = queue->end;
                                    asm("" : "+l"(result));
                                    result;
                                });
                                DmaCommand * capacity = ({
                                    register DmaCommand * result asm("r0") = queue->capacity_end;
                                    asm("" : "+l"(result));
                                    result;
                                });
                                if (end != capacity)
                                {
                                    if (end)
                                    {
                                        register DmaCommand * destination asm("r0") = end;
                                        asm("" : "+l"(destination));
                                        register DmaCommand const * source asm("r1") =
                                            INVENTORY_RENDER_STACK_ADDRESS(
                                                DmaCommand, kRenderPaletteInsertResult);
                                        asm("" : "+l"(source));
                                        register u32 reserve5 asm("r5");
                                        asm("" : "=l"(reserve5));
                                        register u32 reserve6 asm("r6");
                                        asm("" : "=l"(reserve6));
                                        register u32 reserve7 asm("r7");
                                        asm("" : "=l"(reserve7));
                                        *destination = *source;
                                        asm("" : : "l"(reserve5), "l"(reserve6), "l"(reserve7));
                                    }
                                    register DmaCommand * next asm("r0") = queue->end;
                                    asm("" : "+l"(next));
                                    ++next;
                                    asm("" : "+l"(next));
                                    queue->end = next;
                                }
                                else
                                {
                                    (*INVENTORY_RENDER_STACK_ADDRESS(DmaCommand *, kRenderOldEnd)) =
                                        end;
                                    register u32 one asm("r0") = 1;
                                    asm("" : "+l"(one));
                                    (*INVENTORY_RENDER_STACK_ADDRESS(
                                        u32, kRenderSecondQueueCount)) = one;
                                    register DmaCommand * begin asm("r1") = queue->begin;
                                    asm("" : "+l"(begin));
                                    register DmaCommand * old_end asm("r5") =
                                        (*INVENTORY_RENDER_STACK_ADDRESS(DmaCommand *,
                                                                         kRenderOldEnd));
                                    asm("" : "+l"(old_end));
                                    register i32 difference asm("r0") = (u8 *)old_end - (u8 *)begin;
                                    asm("" : "+l"(difference));
                                    register u32 size asm("r4") = difference >> 4;
                                    asm("" : "+l"(size));
                                    (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderSecondQueueSize)) =
                                        size;
                                    register u32 * count_address asm("r2") =
                                        INVENTORY_RENDER_STACK_ADDRESS(u32,
                                                                       kRenderSecondQueueCount);
                                    asm("" : "+l"(count_address));
                                    register u32 * size_address asm("r0") =
                                        INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderSecondQueueSize);
                                    asm("" : "+l"(size_address));
                                    asm volatile("cmp %0, #1\n\tbhs .LInventoryRenderKeepSize1"
                                                 : "+l"(size), "+l"(size_address),
                                                   "+l"(count_address)
                                                 :
                                                 : "cc", "memory");
                                    size_address = count_address;
                                    asm("" : "+l"(size_address));
                                    asm volatile(".LInventoryRenderKeepSize1:"
                                                 : "+l"(size_address)
                                                 :
                                                 : "memory");
                                    register u32 extra asm("r0") = *size_address;
                                    asm("" : "+l"(extra));
                                    u32 new_size = ({
                                        register u32 result asm("r0") = size + extra;
                                        asm("" : "+l"(result));
                                        result;
                                    });
                                    register u32 bytes asm("r8");
                                    DmaCommand * allocation;
                                    if (new_size)
                                    {
                                        register u32 allocation_bytes asm("r4") = new_size * 16;
                                        asm("" : "+l"(allocation_bytes));
                                        allocation = (DmaCommand *)malloc(allocation_bytes);
                                        bytes = allocation_bytes;
                                        asm("" : "+r"(bytes));
                                        if (!allocation)
                                            allocation = (DmaCommand *)func_080D3BC0(bytes);
                                        begin = queue->begin;
                                        asm("" : "+l"(begin));
                                    }
                                    else
                                    {
                                        allocation = 0;
                                        bytes = 0;
                                        asm("" : "+r"(bytes));
                                    }
                                    register DmaCommand * output asm("r5") = allocation;
                                    asm("" : "+l"(output));
                                    (*INVENTORY_RENDER_STACK_ADDRESS(DmaCommand *,
                                                                     kRenderAllocation)) = output;
                                    register DmaCommand * input asm("r2") = begin;
                                    asm("" : "+l"(input));
                                    register DmaCommand * copy_output asm("r3") = output;
                                    asm("" : "+l"(copy_output));
                                    {
                                        register DmaCommand * old_end asm("r7");
                                        asm volatile("ldr %0, [sp, #240]" : "=l"(old_end));
                                        asm volatile(
                                            "cmp %0, %2\n\tbeq .LInventoryRenderOldCopyDone1"
                                            : "+l"(input), "+l"(copy_output)
                                            : "l"(old_end)
                                            : "cc", "memory");
                                    }
                                    do
                                    {
                                        if (copy_output)
                                        {
                                            register DmaCommand * destination asm("r0") =
                                                copy_output;
                                            asm("" : "+l"(destination));
                                            register DmaCommand const * source asm("r1") = input;
                                            asm("" : "+l"(source));
                                            register u32 reserve2 asm("r2");
                                            asm("" : "=l"(reserve2));
                                            register u32 reserve3 asm("r3");
                                            asm("" : "=l"(reserve3));
                                            register u32 reserve6 asm("r6");
                                            asm("" : "=l"(reserve6));
                                            *destination = *source;
                                            asm("" : : "l"(reserve2), "l"(reserve3), "l"(reserve6));
                                        }
                                        ++input;
                                        ++copy_output;
                                        asm("" : "+l"(input), "+l"(copy_output));
                                    } while (input != ({
                                                 register DmaCommand * old_end asm("r0");
                                                 asm volatile("ldr %0, [sp, #240]" : "=l"(old_end));
                                                 old_end;
                                             }));
                                    asm volatile(".LInventoryRenderOldCopyDone1:"
                                                 : "+l"(copy_output)
                                                 :
                                                 : "memory");
                                    output = copy_output;
                                    asm("" : "+l"(output));
                                    register u32 insert_count asm("r0") =
                                        (*INVENTORY_RENDER_STACK_ADDRESS(u32,
                                                                         kRenderSecondQueueCount));
                                    asm("" : "+l"(insert_count));
                                    if (insert_count == 1)
                                    {
                                        if (output)
                                        {
                                            register DmaCommand * destination asm("r0") = output;
                                            asm("" : "+l"(destination));
                                            register DmaCommand const * source asm("r1") =
                                                INVENTORY_RENDER_STACK_ADDRESS(
                                                    DmaCommand, kRenderPaletteInsertResult);
                                            asm("" : "+l"(source));
                                            register u32 reserve5 asm("r5");
                                            asm("" : "=l"(reserve5));
                                            register u32 reserve6 asm("r6");
                                            asm("" : "=l"(reserve6));
                                            register u32 reserve7 asm("r7");
                                            asm("" : "=l"(reserve7));
                                            *destination = *source;
                                            asm("" : : "l"(reserve5), "l"(reserve6), "l"(reserve7));
                                        }
                                        ++output;
                                        asm("" : "+l"(output));
                                    }
                                    else
                                    {
                                        register u32 remaining asm("r3") = insert_count;
                                        asm("" : "+l"(remaining));
                                        register DmaCommand * tail asm("r2") = output;
                                        asm("" : "+l"(tail));
                                        if (remaining)
                                            do
                                            {
                                                if (tail)
                                                {
                                                    register DmaCommand * destination asm("r0") =
                                                        tail;
                                                    asm("" : "+l"(destination));
                                                    register DmaCommand const * source asm("r1") =
                                                        INVENTORY_RENDER_STACK_ADDRESS(
                                                            DmaCommand, kRenderPaletteInsertResult);
                                                    asm("" : "+l"(source));
                                                    register u32 reserve2 asm("r2");
                                                    asm("" : "=l"(reserve2));
                                                    register u32 reserve3 asm("r3");
                                                    asm("" : "=l"(reserve3));
                                                    register u32 reserve6 asm("r6");
                                                    asm("" : "=l"(reserve6));
                                                    *destination = *source;
                                                    asm(""
                                                        :
                                                        : "l"(reserve2), "l"(reserve3),
                                                          "l"(reserve6));
                                                }
                                                --remaining;
                                                ++tail;
                                                asm("" : "+l"(remaining), "+l"(tail));
                                            } while (remaining);
                                        output = tail;
                                        asm("" : "+l"(output));
                                    }
                                    register DmaCommand * destroy_end asm("r2") = queue->end;
                                    asm("" : "+l"(destroy_end));
                                    DmaCommand * destroy_begin = ({
                                        register DmaCommand * result asm("r1") = queue->begin;
                                        asm("" : "+l"(result));
                                        result;
                                    });
                                    register DmaCommand * it asm("r0") = destroy_begin;
                                    asm("" : "+l"(it));
                                    if (destroy_begin != destroy_end)
                                        do
                                        {
                                            ++it;
                                            asm("" : "+l"(it));
                                        } while (it != destroy_end);
                                    if (destroy_begin)
                                        free(destroy_begin);
                                    register u8 * new_end asm("r0") =
                                        (u8 *)(*INVENTORY_RENDER_STACK_ADDRESS(DmaCommand *,
                                                                               kRenderAllocation));
                                    asm("" : "+l"(new_end));
                                    new_end += bytes;
                                    asm("" : "+l"(new_end));
                                    register DmaCommand * new_begin asm("r7") =
                                        (*INVENTORY_RENDER_STACK_ADDRESS(DmaCommand *,
                                                                         kRenderAllocation));
                                    asm("" : "+l"(new_begin));
                                    queue->begin = new_begin;
                                    queue->end = output;
                                    queue->capacity_end = (DmaCommand *)new_end;
                                }
                            }
                            {
                                u32 count = ({
                                    register u32 result asm("r0") =
                                        (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderPaletteSlots));
                                    asm("" : "+l"(result));
                                    result;
                                });
                                ++count;
                                (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderPaletteSlots)) = count;
                            }
                        }
                        else
                        {
                            InventoryRenderResourceNode * node = ({
                                register InventoryRenderResourceNode * result asm("r0") =
                                    (*INVENTORY_RENDER_STACK_ADDRESS(InventoryRenderResourceNode *,
                                                                     kRenderPaletteIterator));
                                asm("" : "+l"(result));
                                result;
                            });
                            register u32 slot asm("r0") = node->slot;
                            asm("" : "+l"(slot));
                            slot *= 8;
                            asm("" : "+l"(slot));
                            u8 * base = ({
                                register u8 * result asm("r0") = menu + slot;
                                asm("" : "+l"(result));
                                result;
                            });
                            u32 handle_offset = ({
                                register u32 result asm("r1") = 0x3ec;
                                asm("" : "+l"(result));
                                result;
                            });
                            u8 * handle = ({
                                register u8 * result asm("r0") = base + handle_offset;
                                asm("" : "+l"(result));
                                result;
                            });
                            u32 id = ({
                                register u32 result asm("r0") =
                                    ResourceHandle_GetIndex(handle, *(u32 *)(handle + 4));
                                asm("" : "+l"(result));
                                result;
                            });
                            palette_index = id;
                            asm("" : "+r"(palette_index));
                        }
                    }
                    asm("" : "+r"(menu));
                    if (({
                            i32 index = ({
                                register i32 result asm("r2") =
                                    (*INVENTORY_RENDER_STACK_ADDRESS(i32, kRenderTileIndex));
                                asm("" : "+l"(result));
                                result;
                            });
                            index;
                        }) >= 0 &&
                        ({
                            i32 index = ({
                                register i32 result asm("r3") = palette_index;
                                asm("" : "+l"(result));
                                result;
                            });
                            index;
                        }) >= 0)
                    {
                        register void * oam asm("r5") = HardwareContext_GetOamBuffer(menu);
                        asm("" : "+l"(oam));
                        register u32 offset asm("r1") =
                            (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderEntryOffset));
                        asm("" : "+l"(offset));
                        offset += 4;
                        asm("" : "+l"(offset));
                        register u8 * records asm("r4") =
                            (*INVENTORY_RENDER_STACK_ADDRESS(u8 *, kRenderEntries));
                        asm("" : "+l"(records));
                        register u8 * record asm("r1") = records + offset;
                        asm("" : "+l"(record));
                        register u32 zero asm("r7") = 0;
                        asm("" : : "l"(zero));
                        register i32 y asm("r2") = ({
                            i32 loaded;
                            asm volatile("ldrsh %0, [%1, %2]"
                                         : "=l"(loaded)
                                         : "l"(record), "l"(zero));
                            loaded;
                        });
                        asm("" : "+l"(y));
                        register u8 * base asm("r3") = menu;
                        asm("" : "+l"(base));
                        register u32 scroll_offset asm("r4") = 12;
                        asm("" : : "l"(scroll_offset));
                        i32 scroll = ({
                            register i32 result asm("r0") = ({
                                i32 loaded;
                                asm volatile("ldrsh %0, [%1, %2]"
                                             : "=l"(loaded)
                                             : "l"(base), "l"(scroll_offset));
                                loaded;
                            });
                            asm("" : "+l"(result));
                            result;
                        });
                        y -= scroll;
                        asm("" : "+l"(y));
                        u32 x = ({
                            register u32 result asm("r1") = *(u32 *)(record + 4);
                            asm("" : "+l"(result));
                            result;
                        });
                        {
                            register u32 palette asm("r7") = palette_index;
                            asm("" : "+l"(palette));
                            (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderOutgoingPalette)) =
                                palette;
                        }
                        {
                            register u32 outgoing asm("r0") = 2;
                            asm("" : "+l"(outgoing));
                            (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderOutgoingMode)) = outgoing;
                            outgoing = 1;
                            asm("" : "+l"(outgoing));
                            (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderOutgoingPriority)) =
                                outgoing;
                            outgoing = 0;
                            asm("" : "+l"(outgoing));
                            (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderOutgoingFlags)) = outgoing;
                        }
                        register InventoryRenderMessageSprite * sprite asm("r4") =
                            INVENTORY_RENDER_STACK_ADDRESS(InventoryRenderMessageSprite,
                                                           kRenderEntrySprite);
                        asm("" : "+l"(sprite));
                        {
                            register InventoryRenderMessageSprite * output asm("r0") = sprite;
                            asm("" : "+l"(output));
                            register u32 tile asm("r3") =
                                (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderTileIndex));
                            asm("" : "+l"(tile));
                            InventoryRender_InitializeSpriteRegisters(output, x, y, tile);
                        }
                        {
                            register u32 count asm("r2") = *(u8 *)oam;
                            asm("" : "+l"(count));
                            if (count <= 127)
                            {
                                register u32 offset asm("r1") = count * 8;
                                asm("" : "+l"(offset));
                                offset += 4;
                                asm("" : "+l"(offset));
                                register u8 * destination asm("r1") = (u8 *)oam + offset;
                                asm("" : "+l"(destination));
                                register u32 first_word asm("r0") =
                                    (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderEntrySprite));
                                asm("" : "+l"(first_word));
                                *(u32 *)destination = first_word;
                                register u32 last_halfword asm("r0") = *(u16 *)((u8 *)sprite + 4);
                                asm("" : "+l"(last_halfword));
                                *(u16 *)(destination + 4) = last_halfword;
                                register u32 next asm("r0") = count + 1;
                                asm("" : "+l"(next));
                                *(u8 *)oam = next;
                            }
                        }
                    }
                    register u32 next_index asm("r4") =
                        (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderNextEntry));
                    asm("" : "+l"(next_index));
                    index = next_index;
                    {
                        u32 limit = ({
                            register u32 result asm("r0") =
                                (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderEntryCount));
                            asm("" : "+l"(result));
                            result;
                        });
                        if (index >= limit)
                            goto InventoryRenderEntryLoopDone;
                        register u32 offset asm("r0") = index * 16;
                        asm("" : "+l"(offset));
                        register u32 record_offset asm("r1") = offset + 4;
                        asm("" : "+l"(record_offset));
                        register u8 * records asm("r2") =
                            (*INVENTORY_RENDER_STACK_ADDRESS(u8 *, kRenderEntries));
                        asm("" : "+l"(records));
                        register u8 * record asm("r1") = records + record_offset;
                        asm("" : "+l"(record));
                        register u32 zero asm("r3") = 0;
                        asm("" : : "l"(zero));
                        i32 row = ({
                            register i32 result asm("r1") = ({
                                i32 loaded;
                                asm volatile("ldrsh %0, [%1, %2]"
                                             : "=l"(loaded)
                                             : "l"(record), "l"(zero));
                                loaded;
                            });
                            asm("" : "+l"(result));
                            result;
                        });
                        (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderEntryOffset)) = offset;
                        i32 bottom = ({
                            register i32 result asm("r5") =
                                (*INVENTORY_RENDER_STACK_ADDRESS(i32, kRenderBottomRow));
                            asm("" : "+l"(result));
                            result;
                        });
                        if (row > bottom)
                            goto InventoryRenderEntryLoopDone;
                    }
                    goto InventoryRenderEntryLoop;
                }
                InventoryRenderEntryLoopDone:;
                }
            }
        }
        {
            u32 count = ({
                register u32 result asm("r0") =
                    (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderPaletteTreeCount));
                asm("" : "+l"(result));
                result;
            });
            if (count)
            {
                {
                    register InventoryRenderResourceNode * header asm("r0") =
                        (*INVENTORY_RENDER_STACK_ADDRESS(InventoryRenderResourceNode *,
                                                         kRenderFrameOrPaletteHeader));
                    asm("" : "+l"(header));
                    register InventoryRenderResourceNode * root asm("r1") = header->parent;
                    asm("" : "+l"(root));
                    register InventoryRenderResourceTree * tree asm("r0") =
                        (*INVENTORY_RENDER_STACK_ADDRESS(InventoryRenderResourceTree *,
                                                         kRenderPaletteTreePointer));
                    asm("" : "+l"(tree));
                    func_080E54C4(tree, root);
                }
                register InventoryRenderResourceNode * left asm("r0") =
                    (*INVENTORY_RENDER_STACK_ADDRESS(InventoryRenderResourceNode *,
                                                     kRenderFrameOrPaletteHeader));
                asm("" : "+l"(left));
                left->left = left;
                register InventoryRenderResourceNode * root asm("r0") =
                    (*INVENTORY_RENDER_STACK_ADDRESS(InventoryRenderResourceNode *,
                                                     kRenderFrameOrPaletteHeader));
                asm("" : "+l"(root));
                register u32 zero asm("r1") = 0;
                asm("" : : "l"(zero));
                root->parent = (InventoryRenderResourceNode *)zero;
                register InventoryRenderResourceNode * right asm("r0") =
                    (*INVENTORY_RENDER_STACK_ADDRESS(InventoryRenderResourceNode *,
                                                     kRenderFrameOrPaletteHeader));
                asm("" : "+l"(right));
                right->right = right;
                {
                    register InventoryRenderResourceTree * tree asm("r7");
                    asm volatile("ldr %0, [sp, #220]\n\tstr %1, [%0, #8]"
                                 : "=&l"(tree)
                                 : "l"(zero)
                                 : "memory");
                }
            }
            InventoryRenderResourceNode * header = ({
                register InventoryRenderResourceNode * result asm("r0") =
                    (*INVENTORY_RENDER_STACK_ADDRESS(InventoryRenderResourceNode *,
                                                     kRenderFrameOrPaletteHeader));
                asm("" : "+l"(result));
                result;
            });
            if (header)
                free(header);
        }
        {
            u32 count = ({
                register u32 result asm("r0") =
                    (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderTileTreeCount));
                asm("" : "+l"(result));
                result;
            });
            if (count)
            {
                {
                    register InventoryRenderResourceNode * header asm("r0") =
                        (*INVENTORY_RENDER_STACK_ADDRESS(InventoryRenderResourceNode *,
                                                         kRenderTileHeader));
                    asm("" : "+l"(header));
                    register InventoryRenderResourceNode * root asm("r1") = header->parent;
                    asm("" : "+l"(root));
                    register InventoryRenderResourceTree * tree asm("r0") =
                        INVENTORY_RENDER_STACK_ADDRESS(InventoryRenderResourceTree,
                                                       kRenderOptionsOrTileTree);
                    asm("" : "+l"(tree));
                    func_080E54C4(tree, root);
                }
                register InventoryRenderResourceNode * left asm("r0") =
                    (*INVENTORY_RENDER_STACK_ADDRESS(InventoryRenderResourceNode *,
                                                     kRenderTileHeader));
                asm("" : "+l"(left));
                left->left = left;
                register InventoryRenderResourceNode * root asm("r0") =
                    (*INVENTORY_RENDER_STACK_ADDRESS(InventoryRenderResourceNode *,
                                                     kRenderTileHeader));
                asm("" : "+l"(root));
                register u32 zero asm("r1") = 0;
                asm("" : : "l"(zero));
                root->parent = (InventoryRenderResourceNode *)zero;
                register InventoryRenderResourceNode * right asm("r0") =
                    (*INVENTORY_RENDER_STACK_ADDRESS(InventoryRenderResourceNode *,
                                                     kRenderTileHeader));
                asm("" : "+l"(right));
                right->right = right;
                (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderTileTreeCount)) = zero;
            }
            InventoryRenderResourceNode * header = ({
                register InventoryRenderResourceNode * result asm("r0") =
                    (*INVENTORY_RENDER_STACK_ADDRESS(InventoryRenderResourceNode *,
                                                     kRenderTileHeader));
                asm("" : "+l"(result));
                result;
            });
            if (header)
                free(header);
        }
    }
    }
    asm volatile(".LInventoryRenderEntriesDone:");
    asm("" : "+r"(menu));
    {
        register SpriteFrameDrawOptions * options asm("r1") =
            INVENTORY_RENDER_STACK_ADDRESS(SpriteFrameDrawOptions, kRenderOptionsOrTileTree);
        asm("" : "+l"(options));
        register u8 zero_byte asm("r2") = 0;
        asm("" : "+l"(zero_byte));
        register u32 zero_word asm("r0") = 0;
        asm("" : : "l"(zero_word));
        asm volatile("strh %1, [%0, #0]\n\tstrh %1, [%0, #2]"
                     :
                     : "l"(options), "l"(zero_word)
                     : "memory");
        asm volatile("strh %1, [%0, #4]\n\tstrh %1, [%0, #6]"
                     :
                     : "l"(options), "l"(zero_word)
                     : "memory");
        asm volatile("strh %1, [%0, #8]" : : "l"(options), "l"(zero_word) : "memory");
        (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderTileComparator)) = zero_word;
        options->flip = zero_byte;
        options->affine_index = zero_byte;
        (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderPaletteIterator)) = zero_word;
        options->mosaic = zero_byte;
        {
            register u8 * base asm("r0") = menu;
            asm("" : "+l"(base));
            register u32 scroll_offset asm("r3") = 12;
            asm("" : : "l"(scroll_offset));
            i32 scroll = ({
                register i32 result asm("r1") = ({
                    i32 loaded;
                    asm volatile("ldrsh %0, [%1, %2]"
                                 : "=l"(loaded)
                                 : "l"(base), "l"(scroll_offset));
                    loaded;
                });
                asm("" : "+l"(result));
                result;
            });
            register u8 * state asm("r0") = *(u8 **)(base + 28);
            asm("" : "+l"(state));
            register u32 height_offset asm("r4") = 14;
            asm("" : : "l"(height_offset));
            register i32 bottom asm("r0") = ({
                i32 loaded;
                asm volatile("ldrsh %0, [%1, %2]" : "=l"(loaded) : "l"(state), "l"(height_offset));
                loaded;
            });
            asm("" : "+l"(bottom));
            bottom -= 160;
            asm("" : "+l"(bottom));
            if (scroll >= bottom)
            {
                register u8 * flag asm("r0") = menu + 0x5d0;
                asm("" : "+l"(flag));
                *flag = zero_byte;
            }
            else
            {
                register u8 * flag asm("r1") = menu + 0x5d0;
                asm("" : "+l"(flag));
                register u32 one asm("r0") = 1;
                asm("" : "+l"(one));
                *flag = one;
            }
        }
        {
            register u8 * base asm("r5") = menu;
            asm("" : "+l"(base));
            register u32 scroll_offset asm("r7") = 12;
            asm("" : : "l"(scroll_offset));
            i32 scroll = ({
                register i32 result asm("r1") = ({
                    i32 loaded;
                    asm volatile("ldrsh %0, [%1, %2]"
                                 : "=l"(loaded)
                                 : "l"(base), "l"(scroll_offset));
                    loaded;
                });
                asm("" : "+l"(result));
                result;
            });
            if (scroll == 0)
            {
                register u8 * flag asm("r0") = menu + 0x598;
                asm("" : "+l"(flag));
                *flag = scroll;
            }
            else
            {
                register u8 * flag asm("r1") = menu + 0x598;
                asm("" : "+l"(flag));
                register u32 one asm("r0") = 1;
                asm("" : "+l"(one));
                *flag = one;
            }
        }
    }
    {
        register u8 * modal asm("r3") = menu + 0x684;
        asm("" : "+l"(modal));
        u32 flag = ({
            register u32 result asm("r1") = modal[8];
            asm("" : "+l"(result));
            result;
        });
        if (flag)
        {
            {
                register u8 * first asm("r0") = menu + 0x608;
                asm("" : "+l"(first));
                register u32 one asm("r1") = 1;
                asm("" : "+l"(one));
                *first = one;
                register u8 * second asm("r0") = menu + 0x640;
                asm("" : "+l"(second));
                *second = one;
            }
            {
                register u32 value asm("r0") = *(u32 *)(modal + 16);
                asm("" : "+l"(value));
                value += 2;
                asm("" : "+l"(value));
                value *= 8;
                asm("" : "+l"(value));
                register u16 * destination asm("r1") = (u16 *)(menu + 0x5d4);
                asm("" : "+l"(destination));
                *destination = value;
            }
            register u32 * row asm("r2") = (u32 *)(menu + 0x648);
            asm("" : "+l"(row));
            {
                register u32 value asm("r0") = *row;
                asm("" : "+l"(value));
                value -= 8;
                asm("" : "+l"(value));
                register u16 * destination asm("r1") = (u16 *)(menu + 0x5d6);
                asm("" : "+l"(destination));
                *destination = value;
            }
            {
                register u32 value asm("r0") = *(u32 *)(modal + 16);
                asm("" : "+l"(value));
                value += 2;
                asm("" : "+l"(value));
                value *= 8;
                asm("" : "+l"(value));
                register u16 * destination asm("r1") = (u16 *)(menu + 0x60c);
                asm("" : "+l"(destination));
                *destination = value;
            }
            {
                register u32 value asm("r0") = *row;
                asm("" : "+l"(value));
                value += 8;
                asm("" : "+l"(value));
                register u16 * destination asm("r1") = (u16 *)(menu + 0x60e);
                asm("" : "+l"(destination));
                *destination = value;
            }
        }
        else
        {
            register u8 * first asm("r0") = menu + 0x608;
            asm("" : "+l"(first));
            *first = flag;
            register u8 * second asm("r0") = menu + 0x640;
            asm("" : "+l"(second));
            *second = flag;
        }
    }
    asm("" : "+r"(menu));
    if (menu[0x67c])
    {
        if ((*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderAdvanceAnimators)))
            func_0805E8F0(menu + 0x64c);
        register InventoryRenderFrame * frame asm("r6") =
            INVENTORY_RENDER_STACK_ADDRESS(InventoryRenderFrame, kRenderFrameOrPaletteHeader);
        asm("" : "+l"(frame));
        {
            register u8 * animator asm("r0") = menu + 0x64c;
            asm("" : "+l"(animator));
            register void const * resource asm("r1") = *(void const **)animator;
            asm("" : "+l"(resource));
            register InventoryRenderFrameTable const * table asm("r3") =
                *(InventoryRenderFrameTable const **)resource;
            asm("" : "+l"(table));
            register u32 key_offset asm("r2") = *(u16 *)(animator + 12);
            asm("" : "+l"(key_offset));
            register u8 ** keys_field asm("r0") = (u8 **)(menu + 0x650);
            asm("" : "+l"(keys_field));
            key_offset *= 4;
            asm("" : "+l"(key_offset));
            register u8 * keys asm("r0") = *keys_field;
            asm("" : "+l"(keys));
            keys += key_offset;
            asm("" : "+l"(keys));
            register u32 id asm("r2") = *(u16 *)keys;
            asm("" : "+l"(id));
            register InventoryRenderFrame * output asm("r0") = frame;
            asm("" : "+l"(output));
            register InventoryRenderFrameReader method asm("r3") = table->read;
            asm("" : "+l"(method));
            method(output, resource, id);
        }
        {
            register InventoryRenderWords3 * destination asm("r1") =
                (InventoryRenderWords3 *)INVENTORY_RENDER_STACK_ADDRESS(SpriteFrameDrawOptions,
                                                                        kRenderOptionsOrTileTree);
            asm("" : "+l"(destination));
            register InventoryRenderWords3 const * source asm("r0") =
                (InventoryRenderWords3 const *)(menu + 0x660);
            asm("" : "+l"(source));
            {
                register u32 word0 asm("r2");
                register u32 word1 asm("r3");
                register u32 word2 asm("r4");
                asm volatile("ldmia %1!, {%2, %3, %4}\n\tstmia %0!, {%2, %3, %4}"
                             : "+l"(destination), "+l"(source), "=&l"(word0), "=&l"(word1),
                               "=&l"(word2)
                             :
                             : "memory");
            }
            {
                register u32 word0 asm("r2");
                register u32 word1 asm("r5");
                register u32 word2 asm("r7");
                asm volatile("ldmia %1!, {%2, %3, %4}\n\tstmia %0!, {%2, %3, %4}"
                             : "+l"(destination), "+l"(source), "=&l"(word0), "=&l"(word1),
                               "=&l"(word2)
                             :
                             : "memory");
            }
            register u32 last_word asm("r0") = *(u32 const *)source;
            asm("" : "+l"(last_word));
            *(u32 *)destination = last_word;
        }
        {
            register SpriteFrameDrawOptions * options asm("r1") =
                INVENTORY_RENDER_STACK_ADDRESS(SpriteFrameDrawOptions, kRenderOptionsOrTileTree);
            asm("" : "+l"(options));
            {
                register u16 * x_address asm("r0") = (u16 *)(menu + 0x644);
                asm("" : "+l"(x_address));
                register u32 x asm("r0") = *x_address;
                asm("" : "+l"(x));
                options->offset_x = x;
            }
            {
                register u8 * y_address asm("r0") = menu + 0x648;
                asm("" : "+l"(y_address));
                register u32 y asm("r1") = *(u32 *)y_address;
                asm("" : "+l"(y));
                register SpriteFrameDrawOptions * destination asm("r0") =
                    INVENTORY_RENDER_STACK_ADDRESS(SpriteFrameDrawOptions,
                                                   kRenderOptionsOrTileTree);
                asm("" : "+l"(destination));
                destination->offset_y = y;
            }
        }
        register u32 mosaic asm("r4") = 1;
        asm("" : "+l"(mosaic));
        register u32 one_low asm("r3") = 1;
        asm("" : "+l"(one_low));
        register u32 one_saved asm("r9") = one_low;
        asm("" : "+r"(one_saved));
        {
            register u32 priority asm("r5") = one_saved;
            asm("" : "+l"(priority));
            register SpriteFrameDrawOptions * options asm("r0");
            asm volatile("" : "=l"(options));
            options->priority = priority;
        }
        {
            register u8 * handle asm("r0") = menu + 0x36c;
            asm("" : "+l"(handle));
            u32 index = ({
                register u32 result asm("r0") =
                    ResourceHandle_GetIndex(handle, *(u32 *)(handle + 4));
                asm("" : "+l"(result));
                result;
            });
            register SpriteFrameDrawOptions * options asm("r1") =
                INVENTORY_RENDER_STACK_ADDRESS(SpriteFrameDrawOptions, kRenderOptionsOrTileTree);
            asm("" : "+l"(options));
            options->palette_base = index;
        }
        register u8 * tile_handle asm("r5") = menu + 0x364;
        asm("" : "+l"(tile_handle));
        {
            u32 index = ({
                register u32 result asm("r0") =
                    TileHandle_GetTileIndex(tile_handle, *(u32 *)(tile_handle + 4));
                asm("" : "+l"(result));
                result;
            });
            register SpriteFrameDrawOptions * options asm("r1") =
                INVENTORY_RENDER_STACK_ADDRESS(SpriteFrameDrawOptions, kRenderOptionsOrTileTree);
            asm("" : "+l"(options));
            options->tile_base = index;
            register SpriteFrameDrawOptions * destination asm("r0") = options;
            asm("" : "+l"(destination));
            destination->mosaic = mosaic;
        }
        {
            register void * oam asm("r0") = HardwareContext_GetOamBuffer(menu);
            asm("" : "+l"(oam));
            void const * objects = ({
                register void const * result asm("r1") =
                    (*INVENTORY_RENDER_STACK_ADDRESS(void const *, kRenderFrameOrPaletteHeader));
                asm("" : "+l"(result));
                result;
            });
            register u32 count asm("r2") = 0;
            asm("" : "+l"(count));
            if (objects)
            {
                count = frame->objects.size;
                asm("" : "+l"(count));
            }
            register SpriteFrameDrawOptions * options asm("r3") =
                INVENTORY_RENDER_STACK_ADDRESS(SpriteFrameDrawOptions, kRenderOptionsOrTileTree);
            asm("" : "+l"(options));
            func_0805E99C(oam, objects, count, options);
        }
        register DmaTransferQueue * queued asm("r4") = HardwareContext_GetDmaQueue(menu);
        asm("" : "+l"(queued));
        register void const * tiles asm("r7") =
            (*INVENTORY_RENDER_STACK_ADDRESS(void const *, kRenderTileSegmentOrPaletteComparator));
        asm("" : "+l"(tiles));
        u32 tile_word = ({
            register u32 result asm("r0") =
                TileHandle_GetTileIndex(tile_handle, *(u32 *)(tile_handle + 4));
            asm("" : "+l"(result));
            result;
        });
        register u32 tile_index asm("r2") = tile_word;
        asm("" : "+l"(tile_index));
        register InventoryRenderSegment * segment asm("r1") = INVENTORY_RENDER_STACK_ADDRESS(
            InventoryRenderSegment, kRenderTileSegmentOrPaletteComparator);
        asm("" : "+l"(segment));
        void const * tile_test = ({
            register void const * result asm("r0") = (*INVENTORY_RENDER_STACK_ADDRESS(
                void const *, kRenderTileSegmentOrPaletteComparator));
            asm("" : "+l"(result));
            result;
        });
        register u32 bytes asm("r3") = 0;
        asm("" : "+l"(bytes));
        if (tile_test)
        {
            bytes = segment->size;
            asm("" : "+l"(bytes));
        }
        register DmaTransferQueue * queue asm("r6") = queued;
        asm("" : "+l"(queue));
        tile_index *= 32;
        asm("" : "+l"(tile_index));
        register u32 base asm("r0") = 0x06010000;
        asm("" : "+l"(base));
        tile_index += base;
        asm("" : "+l"(tile_index));
        register DmaCommand * command asm("r0") =
            INVENTORY_RENDER_STACK_ADDRESS(DmaCommand, kRenderFirstDmaCommand);
        asm("" : "+l"(command));
        register void const * source asm("r1") = tiles;
        asm("" : "+l"(source));
        DmaCommand_InitializeCopy(command, source, (void *)tile_index, bytes);
        {
            register DmaCommand const * low_value asm("r1") =
                INVENTORY_RENDER_STACK_ADDRESS(DmaCommand, kRenderFirstDmaCommand);
            asm("" : "+l"(low_value));
            register DmaCommand const * value asm("r8") = low_value;
            asm("" : "+r"(value));
            DmaCommand * end = ({
                register DmaCommand * result asm("r1") = queue->end;
                asm("" : "+l"(result));
                result;
            });
            DmaCommand * capacity = ({
                register DmaCommand * result asm("r0") = queue->capacity_end;
                asm("" : "+l"(result));
                result;
            });
            if (end != capacity)
            {
                if (end)
                {
                    register DmaCommand * destination asm("r0") = end;
                    asm("" : "+l"(destination));
                    register DmaCommand const * source asm("r1") = value;
                    asm("" : "+l"(source));
                    register u32 reserve5 asm("r5");
                    asm("" : "=l"(reserve5));
                    register u32 reserve6 asm("r6");
                    asm("" : "=l"(reserve6));
                    register u32 reserve7 asm("r7");
                    asm("" : "=l"(reserve7));
                    *destination = *source;
                    asm("" : : "l"(reserve5), "l"(reserve6), "l"(reserve7));
                }
                register DmaCommand * next asm("r0") = queue->end;
                asm("" : "+l"(next));
                ++next;
                asm("" : "+l"(next));
                queue->end = next;
            }
            else
            {
                (*INVENTORY_RENDER_STACK_ADDRESS(DmaCommand *, kRenderOldEnd)) = end;
                register u32 * count_address asm("r1") =
                    INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderThirdQueueCount);
                asm("" : "+l"(count_address));
                register u32 one asm("r5") = one_saved;
                asm("" : "+l"(one));
                *count_address = one;
                register DmaCommand * begin asm("r0") = queue->begin;
                asm("" : "+l"(begin));
                register DmaCommand * old_end asm("r7") =
                    (*INVENTORY_RENDER_STACK_ADDRESS(DmaCommand *, kRenderOldEnd));
                asm("" : "+l"(old_end));
                register i32 difference asm("r0") = (u8 *)old_end - (u8 *)begin;
                asm("" : "+l"(difference));
                register u32 size asm("r4") = difference >> 4;
                asm("" : "+l"(size));
                register u32 * size_address asm("r0") =
                    INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderThirdQueueSize);
                asm("" : "+l"(size_address));
                *size_address = size;
                register u32 count asm("r2") = *count_address;
                asm("" : "+l"(count));
                if (size < count)
                    size_address = count_address;
                asm("" : "+l"(size_address));
                register u32 extra asm("r0") = *size_address;
                asm("" : "+l"(extra));
                u32 new_size = ({
                    register u32 result asm("r0") = size + extra;
                    asm("" : "+l"(result));
                    result;
                });
                register u32 bytes asm("r9");
                DmaCommand * allocation;
                if (new_size)
                {
                    register u32 allocation_bytes asm("r4") = new_size * 16;
                    asm("" : "+l"(allocation_bytes));
                    allocation = (DmaCommand *)malloc(allocation_bytes);
                    bytes = allocation_bytes;
                    asm("" : "+r"(bytes));
                    if (!allocation)
                        allocation = (DmaCommand *)func_080D3BC0(bytes);
                }
                else
                {
                    allocation = 0;
                    bytes = 0;
                    asm("" : "+r"(bytes));
                }
                register DmaCommand * output asm("r5") = allocation;
                asm("" : "+l"(output));
                (*INVENTORY_RENDER_STACK_ADDRESS(DmaCommand *, kRenderAllocation)) = output;
                register DmaCommand * input asm("r2") = queue->begin;
                asm("" : "+l"(input));
                register DmaCommand * copy_output asm("r3") = output;
                asm("" : "+l"(copy_output));
                while (input != (*INVENTORY_RENDER_STACK_ADDRESS(DmaCommand *, kRenderOldEnd)))
                {
                    if (copy_output)
                    {
                        register DmaCommand * destination asm("r0") = copy_output;
                        asm("" : "+l"(destination));
                        register DmaCommand const * source asm("r1") = input;
                        asm("" : "+l"(source));
                        register u32 reserve2 asm("r2");
                        asm("" : "=l"(reserve2));
                        register u32 reserve3 asm("r3");
                        asm("" : "=l"(reserve3));
                        register u32 reserve6 asm("r6");
                        asm("" : "=l"(reserve6));
                        *destination = *source;
                        asm("" : : "l"(reserve2), "l"(reserve3), "l"(reserve6));
                    }
                    ++input;
                    ++copy_output;
                    asm("" : "+l"(input), "+l"(copy_output));
                }
                output = copy_output;
                asm("" : "+l"(output));
                register u32 insert_count asm("r1") =
                    (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderThirdQueueCount));
                asm("" : "+l"(insert_count));
                if (insert_count == 1)
                {
                    if (output)
                    {
                        register DmaCommand * destination asm("r0") = output;
                        asm("" : "+l"(destination));
                        register DmaCommand const * source asm("r1") = value;
                        asm("" : "+l"(source));
                        register u32 reserve5 asm("r5");
                        asm("" : "=l"(reserve5));
                        register u32 reserve6 asm("r6");
                        asm("" : "=l"(reserve6));
                        register u32 reserve7 asm("r7");
                        asm("" : "=l"(reserve7));
                        *destination = *source;
                        asm("" : : "l"(reserve5), "l"(reserve6), "l"(reserve7));
                    }
                    ++output;
                    asm("" : "+l"(output));
                }
                else
                {
                    register u32 remaining asm("r3") = insert_count;
                    asm("" : "+l"(remaining));
                    register DmaCommand * tail asm("r2") = output;
                    asm("" : "+l"(tail));
                    if (remaining)
                        do
                        {
                            if (tail)
                            {
                                register DmaCommand * destination asm("r0") = tail;
                                asm("" : "+l"(destination));
                                register DmaCommand const * source asm("r1") = value;
                                asm("" : "+l"(source));
                                register u32 reserve2 asm("r2");
                                asm("" : "=l"(reserve2));
                                register u32 reserve3 asm("r3");
                                asm("" : "=l"(reserve3));
                                register u32 reserve6 asm("r6");
                                asm("" : "=l"(reserve6));
                                *destination = *source;
                                asm("" : : "l"(reserve2), "l"(reserve3), "l"(reserve6));
                            }
                            --remaining;
                            ++tail;
                            asm("" : "+l"(remaining), "+l"(tail));
                        } while (remaining);
                    output = tail;
                    asm("" : "+l"(output));
                }
                register DmaCommand * destroy_end asm("r2") = queue->end;
                asm("" : "+l"(destroy_end));
                DmaCommand * destroy_begin = ({
                    register DmaCommand * result asm("r0") = queue->begin;
                    asm("" : "+l"(result));
                    result;
                });
                register DmaCommand * it asm("r1") = destroy_begin;
                asm("" : "+l"(it));
                if (destroy_begin != destroy_end)
                    do
                    {
                        ++it;
                        asm("" : "+l"(it));
                    } while (it != destroy_end);
                if (destroy_begin)
                    free(destroy_begin);
                register u8 * new_end asm("r0") =
                    (u8 *)(*INVENTORY_RENDER_STACK_ADDRESS(DmaCommand *, kRenderAllocation));
                asm("" : "+l"(new_end));
                new_end += bytes;
                asm("" : "+l"(new_end));
                register DmaCommand * new_begin asm("r7") =
                    (*INVENTORY_RENDER_STACK_ADDRESS(DmaCommand *, kRenderAllocation));
                asm("" : "+l"(new_begin));
                queue->begin = new_begin;
                queue->end = output;
                queue->capacity_end = (DmaCommand *)new_end;
            }
        }
    }
    asm("" : "+r"(menu));
    if (menu[0x598])
    {
        if ((*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderAdvanceAnimators)))
            func_0805E8F0(menu + 0x568);
        register InventoryRenderFrame * frame asm("r6") =
            INVENTORY_RENDER_STACK_ADDRESS(InventoryRenderFrame, kRenderFrameOrPaletteHeader);
        asm("" : "+l"(frame));
        {
            register u8 * animator asm("r0") = menu + 0x568;
            asm("" : "+l"(animator));
            register void const * resource asm("r1") = *(void const **)animator;
            asm("" : "+l"(resource));
            register InventoryRenderFrameTable const * table asm("r3") =
                *(InventoryRenderFrameTable const **)resource;
            asm("" : "+l"(table));
            register u32 key_offset asm("r2") = *(u16 *)(animator + 12);
            asm("" : "+l"(key_offset));
            register u8 ** keys_field asm("r0") = (u8 **)(menu + 0x56c);
            asm("" : "+l"(keys_field));
            key_offset *= 4;
            asm("" : "+l"(key_offset));
            register u8 * keys asm("r0") = *keys_field;
            asm("" : "+l"(keys));
            keys += key_offset;
            asm("" : "+l"(keys));
            register u32 id asm("r2") = *(u16 *)keys;
            asm("" : "+l"(id));
            register InventoryRenderFrame * output asm("r0") = frame;
            asm("" : "+l"(output));
            register InventoryRenderFrameReader method asm("r3") = table->read;
            asm("" : "+l"(method));
            method(output, resource, id);
        }
        {
            register InventoryRenderWords3 * destination asm("r1") =
                (InventoryRenderWords3 *)INVENTORY_RENDER_STACK_ADDRESS(SpriteFrameDrawOptions,
                                                                        kRenderOptionsOrTileTree);
            asm("" : "+l"(destination));
            register InventoryRenderWords3 const * source asm("r0") =
                (InventoryRenderWords3 const *)(menu + 0x57c);
            asm("" : "+l"(source));
            {
                register u32 word0 asm("r2");
                register u32 word1 asm("r3");
                register u32 word2 asm("r4");
                asm volatile("ldmia %1!, {%2, %3, %4}\n\tstmia %0!, {%2, %3, %4}"
                             : "+l"(destination), "+l"(source), "=&l"(word0), "=&l"(word1),
                               "=&l"(word2)
                             :
                             : "memory");
            }
            {
                register u32 word0 asm("r2");
                register u32 word1 asm("r5");
                register u32 word2 asm("r7");
                asm volatile("ldmia %1!, {%2, %3, %4}\n\tstmia %0!, {%2, %3, %4}"
                             : "+l"(destination), "+l"(source), "=&l"(word0), "=&l"(word1),
                               "=&l"(word2)
                             :
                             : "memory");
            }
            register u32 last_word asm("r0") = *(u32 const *)source;
            asm("" : "+l"(last_word));
            *(u32 *)destination = last_word;
        }
        {
            register SpriteFrameDrawOptions * options asm("r1") =
                INVENTORY_RENDER_STACK_ADDRESS(SpriteFrameDrawOptions, kRenderOptionsOrTileTree);
            asm("" : "+l"(options));
            {
                register u16 * x_address asm("r0") = (u16 *)(menu + 0x564);
                asm("" : "+l"(x_address));
                register u32 x asm("r0") = *x_address;
                asm("" : "+l"(x));
                options->offset_x = x;
            }
            {
                register u8 * y_address asm("r0") = menu + 0x566;
                asm("" : "+l"(y_address));
                register u32 y asm("r0") = *(u16 *)y_address;
                asm("" : "+l"(y));
                options->offset_y = y;
            }
        }
        asm volatile("add r0, r1, #0" : : : "r0");
        register u32 mosaic asm("r4") = 1;
        asm("" : "+l"(mosaic));
        register u32 one_low asm("r3") = 1;
        asm("" : "+l"(one_low));
        register u32 one_saved asm("r9") = one_low;
        asm("" : "+r"(one_saved));
        {
            register u32 priority asm("r5") = one_saved;
            asm("" : "+l"(priority));
            register SpriteFrameDrawOptions * options asm("r0");
            asm volatile("" : "=l"(options));
            options->priority = priority;
        }
        {
            register u8 * handle asm("r0") = menu + 0x384;
            asm("" : "+l"(handle));
            u32 index = ({
                register u32 result asm("r0") =
                    ResourceHandle_GetIndex(handle, *(u32 *)(handle + 4));
                asm("" : "+l"(result));
                result;
            });
            register SpriteFrameDrawOptions * options asm("r1") =
                INVENTORY_RENDER_STACK_ADDRESS(SpriteFrameDrawOptions, kRenderOptionsOrTileTree);
            asm("" : "+l"(options));
            options->palette_base = index;
        }
        register u8 * tile_handle asm("r5") = menu + 0x374;
        asm("" : "+l"(tile_handle));
        {
            u32 index = ({
                register u32 result asm("r0") =
                    TileHandle_GetTileIndex(tile_handle, *(u32 *)(tile_handle + 4));
                asm("" : "+l"(result));
                result;
            });
            register SpriteFrameDrawOptions * options asm("r1") =
                INVENTORY_RENDER_STACK_ADDRESS(SpriteFrameDrawOptions, kRenderOptionsOrTileTree);
            asm("" : "+l"(options));
            options->tile_base = index;
            register SpriteFrameDrawOptions * destination asm("r0") = options;
            asm("" : "+l"(destination));
            destination->mosaic = mosaic;
        }
        {
            register void * oam asm("r0") = HardwareContext_GetOamBuffer(menu);
            asm("" : "+l"(oam));
            void const * objects = ({
                register void const * result asm("r1") =
                    (*INVENTORY_RENDER_STACK_ADDRESS(void const *, kRenderFrameOrPaletteHeader));
                asm("" : "+l"(result));
                result;
            });
            register u32 count asm("r2") = 0;
            asm("" : "+l"(count));
            if (objects)
            {
                count = frame->objects.size;
                asm("" : "+l"(count));
            }
            register SpriteFrameDrawOptions * options asm("r3") =
                INVENTORY_RENDER_STACK_ADDRESS(SpriteFrameDrawOptions, kRenderOptionsOrTileTree);
            asm("" : "+l"(options));
            func_0805E99C(oam, objects, count, options);
        }
        register DmaTransferQueue * queued asm("r4") = HardwareContext_GetDmaQueue(menu);
        asm("" : "+l"(queued));
        register void const * tiles asm("r7") =
            (*INVENTORY_RENDER_STACK_ADDRESS(void const *, kRenderTileSegmentOrPaletteComparator));
        asm("" : "+l"(tiles));
        u32 tile_word = ({
            register u32 result asm("r0") =
                TileHandle_GetTileIndex(tile_handle, *(u32 *)(tile_handle + 4));
            asm("" : "+l"(result));
            result;
        });
        register u32 tile_index asm("r2") = tile_word;
        asm("" : "+l"(tile_index));
        register InventoryRenderSegment * segment asm("r1") = INVENTORY_RENDER_STACK_ADDRESS(
            InventoryRenderSegment, kRenderTileSegmentOrPaletteComparator);
        asm("" : "+l"(segment));
        void const * tile_test = ({
            register void const * result asm("r0") = (*INVENTORY_RENDER_STACK_ADDRESS(
                void const *, kRenderTileSegmentOrPaletteComparator));
            asm("" : "+l"(result));
            result;
        });
        register u32 bytes asm("r3") = 0;
        asm("" : "+l"(bytes));
        if (tile_test)
        {
            bytes = segment->size;
            asm("" : "+l"(bytes));
        }
        register DmaTransferQueue * queue asm("r6") = queued;
        asm("" : "+l"(queue));
        tile_index *= 32;
        asm("" : "+l"(tile_index));
        register u32 base asm("r0") = 0x06010000;
        asm("" : "+l"(base));
        tile_index += base;
        asm("" : "+l"(tile_index));
        register DmaCommand * command asm("r0") =
            INVENTORY_RENDER_STACK_ADDRESS(DmaCommand, kRenderDmaCommand);
        asm("" : "+l"(command));
        register void const * source asm("r1") = tiles;
        asm("" : "+l"(source));
        DmaCommand_InitializeCopy(command, source, (void *)tile_index, bytes);
        {
            register DmaCommand const * low_value asm("r1") =
                INVENTORY_RENDER_STACK_ADDRESS(DmaCommand, kRenderDmaCommand);
            asm("" : "+l"(low_value));
            register DmaCommand const * value asm("r8") = low_value;
            asm("" : "+r"(value));
            DmaCommand * end = ({
                register DmaCommand * result asm("r1") = queue->end;
                asm("" : "+l"(result));
                result;
            });
            DmaCommand * capacity = ({
                register DmaCommand * result asm("r0") = queue->capacity_end;
                asm("" : "+l"(result));
                result;
            });
            if (end != capacity)
            {
                if (end)
                {
                    register DmaCommand * destination asm("r0") = end;
                    asm("" : "+l"(destination));
                    register DmaCommand const * source asm("r1") = value;
                    asm("" : "+l"(source));
                    register u32 reserve5 asm("r5");
                    asm("" : "=l"(reserve5));
                    register u32 reserve6 asm("r6");
                    asm("" : "=l"(reserve6));
                    register u32 reserve7 asm("r7");
                    asm("" : "=l"(reserve7));
                    *destination = *source;
                    asm("" : : "l"(reserve5), "l"(reserve6), "l"(reserve7));
                }
                register DmaCommand * next asm("r0") = queue->end;
                asm("" : "+l"(next));
                ++next;
                asm("" : "+l"(next));
                queue->end = next;
            }
            else
            {
                (*INVENTORY_RENDER_STACK_ADDRESS(DmaCommand *, kRenderOldEnd)) = end;
                register u32 * count_address asm("r1") =
                    INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderFourthQueueCount);
                asm("" : "+l"(count_address));
                register u32 one asm("r5") = one_saved;
                asm("" : "+l"(one));
                *count_address = one;
                register DmaCommand * begin asm("r0") = queue->begin;
                asm("" : "+l"(begin));
                register DmaCommand * old_end asm("r7") =
                    (*INVENTORY_RENDER_STACK_ADDRESS(DmaCommand *, kRenderOldEnd));
                asm("" : "+l"(old_end));
                register i32 difference asm("r0") = (u8 *)old_end - (u8 *)begin;
                asm("" : "+l"(difference));
                register u32 size asm("r4") = difference >> 4;
                asm("" : "+l"(size));
                register u32 * size_address asm("r0") =
                    INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderFourthQueueSize);
                asm("" : "+l"(size_address));
                *size_address = size;
                register u32 count asm("r2") = *count_address;
                asm("" : "+l"(count));
                if (size < count)
                    size_address = count_address;
                asm("" : "+l"(size_address));
                register u32 extra asm("r0") = *size_address;
                asm("" : "+l"(extra));
                u32 new_size = ({
                    register u32 result asm("r0") = size + extra;
                    asm("" : "+l"(result));
                    result;
                });
                register u32 bytes asm("r9");
                DmaCommand * allocation;
                if (new_size)
                {
                    register u32 allocation_bytes asm("r4") = new_size * 16;
                    asm("" : "+l"(allocation_bytes));
                    allocation = (DmaCommand *)malloc(allocation_bytes);
                    bytes = allocation_bytes;
                    asm("" : "+r"(bytes));
                    if (!allocation)
                        allocation = (DmaCommand *)func_080D3BC0(bytes);
                }
                else
                {
                    allocation = 0;
                    bytes = 0;
                    asm("" : "+r"(bytes));
                }
                register DmaCommand * output asm("r5") = allocation;
                asm("" : "+l"(output));
                (*INVENTORY_RENDER_STACK_ADDRESS(DmaCommand *, kRenderAllocation)) = output;
                register DmaCommand * input asm("r2") = queue->begin;
                asm("" : "+l"(input));
                register DmaCommand * copy_output asm("r3") = output;
                asm("" : "+l"(copy_output));
                while (input != (*INVENTORY_RENDER_STACK_ADDRESS(DmaCommand *, kRenderOldEnd)))
                {
                    if (copy_output)
                    {
                        register DmaCommand * destination asm("r0") = copy_output;
                        asm("" : "+l"(destination));
                        register DmaCommand const * source asm("r1") = input;
                        asm("" : "+l"(source));
                        register u32 reserve2 asm("r2");
                        asm("" : "=l"(reserve2));
                        register u32 reserve3 asm("r3");
                        asm("" : "=l"(reserve3));
                        register u32 reserve6 asm("r6");
                        asm("" : "=l"(reserve6));
                        *destination = *source;
                        asm("" : : "l"(reserve2), "l"(reserve3), "l"(reserve6));
                    }
                    ++input;
                    ++copy_output;
                    asm("" : "+l"(input), "+l"(copy_output));
                }
                output = copy_output;
                asm("" : "+l"(output));
                register u32 insert_count asm("r1") =
                    (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderFourthQueueCount));
                asm("" : "+l"(insert_count));
                if (insert_count == 1)
                {
                    if (output)
                    {
                        register DmaCommand * destination asm("r0") = output;
                        asm("" : "+l"(destination));
                        register DmaCommand const * source asm("r1") = value;
                        asm("" : "+l"(source));
                        register u32 reserve5 asm("r5");
                        asm("" : "=l"(reserve5));
                        register u32 reserve6 asm("r6");
                        asm("" : "=l"(reserve6));
                        register u32 reserve7 asm("r7");
                        asm("" : "=l"(reserve7));
                        *destination = *source;
                        asm("" : : "l"(reserve5), "l"(reserve6), "l"(reserve7));
                    }
                    ++output;
                    asm("" : "+l"(output));
                }
                else
                {
                    register u32 remaining asm("r3") = insert_count;
                    asm("" : "+l"(remaining));
                    register DmaCommand * tail asm("r2") = output;
                    asm("" : "+l"(tail));
                    if (remaining)
                        do
                        {
                            if (tail)
                            {
                                register DmaCommand * destination asm("r0") = tail;
                                asm("" : "+l"(destination));
                                register DmaCommand const * source asm("r1") = value;
                                asm("" : "+l"(source));
                                register u32 reserve2 asm("r2");
                                asm("" : "=l"(reserve2));
                                register u32 reserve3 asm("r3");
                                asm("" : "=l"(reserve3));
                                register u32 reserve6 asm("r6");
                                asm("" : "=l"(reserve6));
                                *destination = *source;
                                asm("" : : "l"(reserve2), "l"(reserve3), "l"(reserve6));
                            }
                            --remaining;
                            ++tail;
                            asm("" : "+l"(remaining), "+l"(tail));
                        } while (remaining);
                    output = tail;
                    asm("" : "+l"(output));
                }
                register DmaCommand * destroy_end asm("r2") = queue->end;
                asm("" : "+l"(destroy_end));
                DmaCommand * destroy_begin = ({
                    register DmaCommand * result asm("r0") = queue->begin;
                    asm("" : "+l"(result));
                    result;
                });
                register DmaCommand * it asm("r1") = destroy_begin;
                asm("" : "+l"(it));
                if (destroy_begin != destroy_end)
                    do
                    {
                        ++it;
                        asm("" : "+l"(it));
                    } while (it != destroy_end);
                if (destroy_begin)
                    free(destroy_begin);
                register u8 * new_end asm("r0") =
                    (u8 *)(*INVENTORY_RENDER_STACK_ADDRESS(DmaCommand *, kRenderAllocation));
                asm("" : "+l"(new_end));
                new_end += bytes;
                asm("" : "+l"(new_end));
                register DmaCommand * new_begin asm("r7") =
                    (*INVENTORY_RENDER_STACK_ADDRESS(DmaCommand *, kRenderAllocation));
                asm("" : "+l"(new_begin));
                queue->begin = new_begin;
                queue->end = output;
                queue->capacity_end = (DmaCommand *)new_end;
            }
        }
    }
    asm("" : "+r"(menu));
    if (menu[0x5d0])
    {
        if ((*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderAdvanceAnimators)))
            func_0805E8F0(menu + 0x5a0);
        register InventoryRenderFrame * frame asm("r6") =
            INVENTORY_RENDER_STACK_ADDRESS(InventoryRenderFrame, kRenderFrameOrPaletteHeader);
        asm("" : "+l"(frame));
        {
            register u8 * animator asm("r0") = menu + 0x5a0;
            asm("" : "+l"(animator));
            register void const * resource asm("r1") = *(void const **)animator;
            asm("" : "+l"(resource));
            register InventoryRenderFrameTable const * table asm("r3") =
                *(InventoryRenderFrameTable const **)resource;
            asm("" : "+l"(table));
            register u32 key_offset asm("r2") = *(u16 *)(animator + 12);
            asm("" : "+l"(key_offset));
            register u8 ** keys_field asm("r0") = (u8 **)(menu + 0x5a4);
            asm("" : "+l"(keys_field));
            key_offset *= 4;
            asm("" : "+l"(key_offset));
            register u8 * keys asm("r0") = *keys_field;
            asm("" : "+l"(keys));
            keys += key_offset;
            asm("" : "+l"(keys));
            register u32 id asm("r2") = *(u16 *)keys;
            asm("" : "+l"(id));
            register InventoryRenderFrame * output asm("r0") = frame;
            asm("" : "+l"(output));
            register InventoryRenderFrameReader method asm("r3") = table->read;
            asm("" : "+l"(method));
            method(output, resource, id);
        }
        {
            register InventoryRenderWords3 * destination asm("r1") =
                (InventoryRenderWords3 *)INVENTORY_RENDER_STACK_ADDRESS(SpriteFrameDrawOptions,
                                                                        kRenderOptionsOrTileTree);
            asm("" : "+l"(destination));
            register InventoryRenderWords3 const * source asm("r0") =
                (InventoryRenderWords3 const *)(menu + 0x5b4);
            asm("" : "+l"(source));
            {
                register u32 word0 asm("r2");
                register u32 word1 asm("r3");
                register u32 word2 asm("r4");
                asm volatile("ldmia %1!, {%2, %3, %4}\n\tstmia %0!, {%2, %3, %4}"
                             : "+l"(destination), "+l"(source), "=&l"(word0), "=&l"(word1),
                               "=&l"(word2)
                             :
                             : "memory");
            }
            {
                register u32 word0 asm("r2");
                register u32 word1 asm("r5");
                register u32 word2 asm("r7");
                asm volatile("ldmia %1!, {%2, %3, %4}\n\tstmia %0!, {%2, %3, %4}"
                             : "+l"(destination), "+l"(source), "=&l"(word0), "=&l"(word1),
                               "=&l"(word2)
                             :
                             : "memory");
            }
            register u32 last_word asm("r0") = *(u32 const *)source;
            asm("" : "+l"(last_word));
            *(u32 *)destination = last_word;
        }
        {
            register SpriteFrameDrawOptions * options asm("r1") =
                INVENTORY_RENDER_STACK_ADDRESS(SpriteFrameDrawOptions, kRenderOptionsOrTileTree);
            asm("" : "+l"(options));
            {
                register u16 * x_address asm("r0") = (u16 *)(menu + 0x59c);
                asm("" : "+l"(x_address));
                register u32 x asm("r0") = *x_address;
                asm("" : "+l"(x));
                options->offset_x = x;
            }
            {
                register u8 * y_address asm("r0") = menu + 0x59e;
                asm("" : "+l"(y_address));
                register u32 y asm("r0") = *(u16 *)y_address;
                asm("" : "+l"(y));
                options->offset_y = y;
            }
        }
        asm volatile("add r0, r1, #0" : : : "r0");
        register u32 mosaic asm("r4") = 1;
        asm("" : "+l"(mosaic));
        register u32 one_low asm("r3") = 1;
        asm("" : "+l"(one_low));
        register u32 one_saved asm("r9") = one_low;
        asm("" : "+r"(one_saved));
        {
            register u32 priority asm("r5") = one_saved;
            asm("" : "+l"(priority));
            register SpriteFrameDrawOptions * options asm("r0");
            asm volatile("" : "=l"(options));
            options->priority = priority;
        }
        {
            register u8 * handle asm("r0") = menu + 0x384;
            asm("" : "+l"(handle));
            u32 index = ({
                register u32 result asm("r0") =
                    ResourceHandle_GetIndex(handle, *(u32 *)(handle + 4));
                asm("" : "+l"(result));
                result;
            });
            register SpriteFrameDrawOptions * options asm("r1") =
                INVENTORY_RENDER_STACK_ADDRESS(SpriteFrameDrawOptions, kRenderOptionsOrTileTree);
            asm("" : "+l"(options));
            options->palette_base = index;
        }
        register u8 * tile_handle asm("r5") = menu + 0x37c;
        asm("" : "+l"(tile_handle));
        {
            u32 index = ({
                register u32 result asm("r0") =
                    TileHandle_GetTileIndex(tile_handle, *(u32 *)(tile_handle + 4));
                asm("" : "+l"(result));
                result;
            });
            register SpriteFrameDrawOptions * options asm("r1") =
                INVENTORY_RENDER_STACK_ADDRESS(SpriteFrameDrawOptions, kRenderOptionsOrTileTree);
            asm("" : "+l"(options));
            options->tile_base = index;
            register SpriteFrameDrawOptions * destination asm("r0") = options;
            asm("" : "+l"(destination));
            destination->mosaic = mosaic;
        }
        {
            register void * oam asm("r0") = HardwareContext_GetOamBuffer(menu);
            asm("" : "+l"(oam));
            void const * objects = ({
                register void const * result asm("r1") =
                    (*INVENTORY_RENDER_STACK_ADDRESS(void const *, kRenderFrameOrPaletteHeader));
                asm("" : "+l"(result));
                result;
            });
            register u32 count asm("r2") = 0;
            asm("" : "+l"(count));
            if (objects)
            {
                count = frame->objects.size;
                asm("" : "+l"(count));
            }
            register SpriteFrameDrawOptions * options asm("r3") =
                INVENTORY_RENDER_STACK_ADDRESS(SpriteFrameDrawOptions, kRenderOptionsOrTileTree);
            asm("" : "+l"(options));
            func_0805E99C(oam, objects, count, options);
        }
        register DmaTransferQueue * queued asm("r4") = HardwareContext_GetDmaQueue(menu);
        asm("" : "+l"(queued));
        register void const * tiles asm("r7") =
            (*INVENTORY_RENDER_STACK_ADDRESS(void const *, kRenderTileSegmentOrPaletteComparator));
        asm("" : "+l"(tiles));
        u32 tile_word = ({
            register u32 result asm("r0") =
                TileHandle_GetTileIndex(tile_handle, *(u32 *)(tile_handle + 4));
            asm("" : "+l"(result));
            result;
        });
        register u32 tile_index asm("r2") = tile_word;
        asm("" : "+l"(tile_index));
        register InventoryRenderSegment * segment asm("r1") = INVENTORY_RENDER_STACK_ADDRESS(
            InventoryRenderSegment, kRenderTileSegmentOrPaletteComparator);
        asm("" : "+l"(segment));
        void const * tile_test = ({
            register void const * result asm("r0") = (*INVENTORY_RENDER_STACK_ADDRESS(
                void const *, kRenderTileSegmentOrPaletteComparator));
            asm("" : "+l"(result));
            result;
        });
        register u32 bytes asm("r3") = 0;
        asm("" : "+l"(bytes));
        if (tile_test)
        {
            bytes = segment->size;
            asm("" : "+l"(bytes));
        }
        register DmaTransferQueue * queue asm("r6") = queued;
        asm("" : "+l"(queue));
        tile_index *= 32;
        asm("" : "+l"(tile_index));
        register u32 base asm("r0") = 0x06010000;
        asm("" : "+l"(base));
        tile_index += base;
        asm("" : "+l"(tile_index));
        register DmaCommand * command asm("r0") =
            INVENTORY_RENDER_STACK_ADDRESS(DmaCommand, kRenderDmaCommand);
        asm("" : "+l"(command));
        register void const * source asm("r1") = tiles;
        asm("" : "+l"(source));
        DmaCommand_InitializeCopy(command, source, (void *)tile_index, bytes);
        {
            register DmaCommand const * low_value asm("r1") =
                INVENTORY_RENDER_STACK_ADDRESS(DmaCommand, kRenderDmaCommand);
            asm("" : "+l"(low_value));
            register DmaCommand const * value asm("r8") = low_value;
            asm("" : "+r"(value));
            DmaCommand * end = ({
                register DmaCommand * result asm("r1") = queue->end;
                asm("" : "+l"(result));
                result;
            });
            DmaCommand * capacity = ({
                register DmaCommand * result asm("r0") = queue->capacity_end;
                asm("" : "+l"(result));
                result;
            });
            if (end != capacity)
            {
                if (end)
                {
                    register DmaCommand * destination asm("r0") = end;
                    asm("" : "+l"(destination));
                    register DmaCommand const * source asm("r1") = value;
                    asm("" : "+l"(source));
                    register u32 reserve5 asm("r5");
                    asm("" : "=l"(reserve5));
                    register u32 reserve6 asm("r6");
                    asm("" : "=l"(reserve6));
                    register u32 reserve7 asm("r7");
                    asm("" : "=l"(reserve7));
                    *destination = *source;
                    asm("" : : "l"(reserve5), "l"(reserve6), "l"(reserve7));
                }
                register DmaCommand * next asm("r0") = queue->end;
                asm("" : "+l"(next));
                ++next;
                asm("" : "+l"(next));
                queue->end = next;
            }
            else
            {
                (*INVENTORY_RENDER_STACK_ADDRESS(DmaCommand *, kRenderOldEnd)) = end;
                register u32 * count_address asm("r1") =
                    INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderFifthQueueCount);
                asm("" : "+l"(count_address));
                register u32 one asm("r5") = one_saved;
                asm("" : "+l"(one));
                *count_address = one;
                register DmaCommand * begin asm("r0") = queue->begin;
                asm("" : "+l"(begin));
                register DmaCommand * old_end asm("r7") =
                    (*INVENTORY_RENDER_STACK_ADDRESS(DmaCommand *, kRenderOldEnd));
                asm("" : "+l"(old_end));
                register i32 difference asm("r0") = (u8 *)old_end - (u8 *)begin;
                asm("" : "+l"(difference));
                register u32 size asm("r4") = difference >> 4;
                asm("" : "+l"(size));
                register u32 * size_address asm("r0") =
                    INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderFifthQueueSize);
                asm("" : "+l"(size_address));
                *size_address = size;
                register u32 count asm("r2") = *count_address;
                asm("" : "+l"(count));
                if (size < count)
                    size_address = count_address;
                asm("" : "+l"(size_address));
                register u32 extra asm("r0") = *size_address;
                asm("" : "+l"(extra));
                u32 new_size = ({
                    register u32 result asm("r0") = size + extra;
                    asm("" : "+l"(result));
                    result;
                });
                register u32 bytes asm("r9");
                DmaCommand * allocation;
                if (new_size)
                {
                    register u32 allocation_bytes asm("r4") = new_size * 16;
                    asm("" : "+l"(allocation_bytes));
                    allocation = (DmaCommand *)malloc(allocation_bytes);
                    bytes = allocation_bytes;
                    asm("" : "+r"(bytes));
                    if (!allocation)
                        allocation = (DmaCommand *)func_080D3BC0(bytes);
                }
                else
                {
                    allocation = 0;
                    bytes = 0;
                    asm("" : "+r"(bytes));
                }
                register DmaCommand * output asm("r5") = allocation;
                asm("" : "+l"(output));
                (*INVENTORY_RENDER_STACK_ADDRESS(DmaCommand *, kRenderAllocation)) = output;
                register DmaCommand * input asm("r2") = queue->begin;
                asm("" : "+l"(input));
                register DmaCommand * copy_output asm("r3") = output;
                asm("" : "+l"(copy_output));
                while (input != (*INVENTORY_RENDER_STACK_ADDRESS(DmaCommand *, kRenderOldEnd)))
                {
                    if (copy_output)
                    {
                        register DmaCommand * destination asm("r0") = copy_output;
                        asm("" : "+l"(destination));
                        register DmaCommand const * source asm("r1") = input;
                        asm("" : "+l"(source));
                        register u32 reserve2 asm("r2");
                        asm("" : "=l"(reserve2));
                        register u32 reserve3 asm("r3");
                        asm("" : "=l"(reserve3));
                        register u32 reserve6 asm("r6");
                        asm("" : "=l"(reserve6));
                        *destination = *source;
                        asm("" : : "l"(reserve2), "l"(reserve3), "l"(reserve6));
                    }
                    ++input;
                    ++copy_output;
                    asm("" : "+l"(input), "+l"(copy_output));
                }
                output = copy_output;
                asm("" : "+l"(output));
                register u32 insert_count asm("r1") =
                    (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderFifthQueueCount));
                asm("" : "+l"(insert_count));
                if (insert_count == 1)
                {
                    if (output)
                    {
                        register DmaCommand * destination asm("r0") = output;
                        asm("" : "+l"(destination));
                        register DmaCommand const * source asm("r1") = value;
                        asm("" : "+l"(source));
                        register u32 reserve5 asm("r5");
                        asm("" : "=l"(reserve5));
                        register u32 reserve6 asm("r6");
                        asm("" : "=l"(reserve6));
                        register u32 reserve7 asm("r7");
                        asm("" : "=l"(reserve7));
                        *destination = *source;
                        asm("" : : "l"(reserve5), "l"(reserve6), "l"(reserve7));
                    }
                    ++output;
                    asm("" : "+l"(output));
                }
                else
                {
                    register u32 remaining asm("r3") = insert_count;
                    asm("" : "+l"(remaining));
                    register DmaCommand * tail asm("r2") = output;
                    asm("" : "+l"(tail));
                    if (remaining)
                        do
                        {
                            if (tail)
                            {
                                register DmaCommand * destination asm("r0") = tail;
                                asm("" : "+l"(destination));
                                register DmaCommand const * source asm("r1") = value;
                                asm("" : "+l"(source));
                                register u32 reserve2 asm("r2");
                                asm("" : "=l"(reserve2));
                                register u32 reserve3 asm("r3");
                                asm("" : "=l"(reserve3));
                                register u32 reserve6 asm("r6");
                                asm("" : "=l"(reserve6));
                                *destination = *source;
                                asm("" : : "l"(reserve2), "l"(reserve3), "l"(reserve6));
                            }
                            --remaining;
                            ++tail;
                            asm("" : "+l"(remaining), "+l"(tail));
                        } while (remaining);
                    output = tail;
                    asm("" : "+l"(output));
                }
                register DmaCommand * destroy_end asm("r2") = queue->end;
                asm("" : "+l"(destroy_end));
                DmaCommand * destroy_begin = ({
                    register DmaCommand * result asm("r0") = queue->begin;
                    asm("" : "+l"(result));
                    result;
                });
                register DmaCommand * it asm("r1") = destroy_begin;
                asm("" : "+l"(it));
                if (destroy_begin != destroy_end)
                    do
                    {
                        ++it;
                        asm("" : "+l"(it));
                    } while (it != destroy_end);
                if (destroy_begin)
                    free(destroy_begin);
                register u8 * new_end asm("r0") =
                    (u8 *)(*INVENTORY_RENDER_STACK_ADDRESS(DmaCommand *, kRenderAllocation));
                asm("" : "+l"(new_end));
                new_end += bytes;
                asm("" : "+l"(new_end));
                register DmaCommand * new_begin asm("r7") =
                    (*INVENTORY_RENDER_STACK_ADDRESS(DmaCommand *, kRenderAllocation));
                asm("" : "+l"(new_begin));
                queue->begin = new_begin;
                queue->end = output;
                queue->capacity_end = (DmaCommand *)new_end;
            }
        }
    }
    {
        asm("" : "+r"(menu));
        register u32 one_saved asm("r9");
        if (menu[0x640])
        {
            register u8 * animator asm("r4") = menu + 0x610;
            asm("" : "+l"(animator));
            func_0805E8F0(animator);
            register InventoryRenderFrame * frame asm("r5") =
                INVENTORY_RENDER_STACK_ADDRESS(InventoryRenderFrame, kRenderFrameOrPaletteHeader);
            asm("" : "+l"(frame));
            {
                register void const * resource asm("r1") = *(void const **)animator;
                asm("" : "+l"(resource));
                register InventoryRenderFrameTable const * table asm("r3") =
                    *(InventoryRenderFrameTable const **)resource;
                asm("" : "+l"(table));
                register u32 key_offset asm("r2") = *(u16 *)(animator + 12);
                asm("" : "+l"(key_offset));
                register u8 ** keys_field asm("r0") = (u8 **)(menu + 0x614);
                asm("" : "+l"(keys_field));
                key_offset *= 4;
                asm("" : "+l"(key_offset));
                register u8 * keys asm("r0") = *keys_field;
                asm("" : "+l"(keys));
                keys += key_offset;
                asm("" : "+l"(keys));
                register u32 id asm("r2") = *(u16 *)keys;
                asm("" : "+l"(id));
                register InventoryRenderFrame * output asm("r0") = frame;
                asm("" : "+l"(output));
                register InventoryRenderFrameReader method asm("r3") = table->read;
                asm("" : "+l"(method));
                method(output, resource, id);
            }
            {
                register InventoryRenderWords3 * destination asm("r1") =
                    (InventoryRenderWords3 *)INVENTORY_RENDER_STACK_ADDRESS(
                        SpriteFrameDrawOptions, kRenderOptionsOrTileTree);
                asm("" : "+l"(destination));
                register InventoryRenderWords3 const * source asm("r0") =
                    (InventoryRenderWords3 const *)(menu + 0x624);
                asm("" : "+l"(source));
                {
                    register u32 word0 asm("r2");
                    register u32 word1 asm("r3");
                    register u32 word2 asm("r4");
                    asm volatile("ldmia %1!, {%2, %3, %4}\n\tstmia %0!, {%2, %3, %4}"
                                 : "+l"(destination), "+l"(source), "=&l"(word0), "=&l"(word1),
                                   "=&l"(word2)
                                 :
                                 : "memory");
                }
                {
                    register u32 word0 asm("r2");
                    register u32 word1 asm("r3");
                    register u32 word2 asm("r7");
                    asm volatile("ldmia %1!, {%2, %3, %4}\n\tstmia %0!, {%2, %3, %4}"
                                 : "+l"(destination), "+l"(source), "=&l"(word0), "=&l"(word1),
                                   "=&l"(word2)
                                 :
                                 : "memory");
                }
                register u32 last_word asm("r0") = *(u32 const *)source;
                asm("" : "+l"(last_word));
                *(u32 *)destination = last_word;
            }
            {
                register SpriteFrameDrawOptions * options asm("r1") =
                    INVENTORY_RENDER_STACK_ADDRESS(SpriteFrameDrawOptions,
                                                   kRenderOptionsOrTileTree);
                asm("" : "+l"(options));
                {
                    register u16 * x_address asm("r0") = (u16 *)(menu + 0x60c);
                    asm("" : "+l"(x_address));
                    register u32 x asm("r0") = *x_address;
                    asm("" : "+l"(x));
                    register u32 zero asm("r2") = 0;
                    asm("" : : "l"(zero));
                    options->offset_x = x;
                }
                {
                    register u8 * y_address asm("r0") = menu + 0x60e;
                    asm("" : "+l"(y_address));
                    register u32 y asm("r0") = *(u16 *)y_address;
                    asm("" : "+l"(y));
                    options->offset_y = y;
                }
            }
            asm volatile("add r0, r1, #0" : : : "r0");
            {
                register SpriteFrameDrawOptions * options asm("r0");
                asm volatile("" : "=l"(options));
                register u32 zero asm("r2") = 0;
                asm("" : : "l"(zero));
                options->priority = zero;
            }
            {
                register u8 * handle asm("r0") = menu + 0x39c;
                asm("" : "+l"(handle));
                u32 index = ({
                    register u32 result asm("r0") =
                        ResourceHandle_GetIndex(handle, *(u32 *)(handle + 4));
                    asm("" : "+l"(result));
                    result;
                });
                register SpriteFrameDrawOptions * options asm("r1") =
                    INVENTORY_RENDER_STACK_ADDRESS(SpriteFrameDrawOptions,
                                                   kRenderOptionsOrTileTree);
                asm("" : "+l"(options));
                options->palette_base = index;
            }
            register u8 * tile_handle asm("r4") = menu + 0x394;
            asm("" : "+l"(tile_handle));
            {
                u32 index = ({
                    register u32 result asm("r0") =
                        TileHandle_GetTileIndex(tile_handle, *(u32 *)(tile_handle + 4));
                    asm("" : "+l"(result));
                    result;
                });
                register SpriteFrameDrawOptions * options asm("r1") =
                    INVENTORY_RENDER_STACK_ADDRESS(SpriteFrameDrawOptions,
                                                   kRenderOptionsOrTileTree);
                asm("" : "+l"(options));
                options->tile_base = index;
                register SpriteFrameDrawOptions * destination asm("r0") = options;
                asm("" : "+l"(destination));
                register u32 one_low asm("r7") = 1;
                asm("" : "+l"(one_low));
                one_saved = one_low;
                asm("" : "+r"(one_saved));
                register u32 one_byte asm("r1") = one_saved;
                asm("" : "+l"(one_byte));
                destination->mosaic = one_byte;
            }
            {
                register void * oam asm("r3") = HardwareContext_GetOamBuffer(menu);
                asm("" : "+l"(oam));
                register void const * objects_word asm("r0") =
                    (*INVENTORY_RENDER_STACK_ADDRESS(void const *, kRenderFrameOrPaletteHeader));
                asm("" : "+l"(objects_word));
                void const * objects = ({
                    register void const * result asm("r1") = objects_word;
                    asm("" : "+l"(result));
                    result;
                });
                register u32 count asm("r2") = 0;
                asm("" : "+l"(count));
                if (objects)
                {
                    count = frame->objects.size;
                    asm("" : "+l"(count));
                }
                register void * destination asm("r0") = oam;
                asm("" : "+l"(destination));
                register SpriteFrameDrawOptions * options asm("r3") =
                    INVENTORY_RENDER_STACK_ADDRESS(SpriteFrameDrawOptions,
                                                   kRenderOptionsOrTileTree);
                asm("" : "+l"(options));
                func_0805E99C(destination, objects, count, options);
            }
            register DmaTransferQueue * queued asm("r5") = HardwareContext_GetDmaQueue(menu);
            asm("" : "+l"(queued));
            register void const * tiles asm("r7") = (*INVENTORY_RENDER_STACK_ADDRESS(
                void const *, kRenderTileSegmentOrPaletteComparator));
            asm("" : "+l"(tiles));
            u32 tile_word = ({
                register u32 result asm("r0") =
                    TileHandle_GetTileIndex(tile_handle, *(u32 *)(tile_handle + 4));
                asm("" : "+l"(result));
                result;
            });
            register u32 tile_index asm("r2") = tile_word;
            asm("" : "+l"(tile_index));
            register InventoryRenderSegment * segment asm("r1") = INVENTORY_RENDER_STACK_ADDRESS(
                InventoryRenderSegment, kRenderTileSegmentOrPaletteComparator);
            asm("" : "+l"(segment));
            void const * tile_test = ({
                register void const * result asm("r0") = (*INVENTORY_RENDER_STACK_ADDRESS(
                    void const *, kRenderTileSegmentOrPaletteComparator));
                asm("" : "+l"(result));
                result;
            });
            register u32 bytes asm("r3") = 0;
            asm("" : "+l"(bytes));
            if (tile_test)
            {
                bytes = segment->size;
                asm("" : "+l"(bytes));
            }
            register DmaTransferQueue * queue asm("r6") = queued;
            asm("" : "+l"(queue));
            tile_index *= 32;
            asm("" : "+l"(tile_index));
            register u32 base asm("r4") = 0x06010000;
            asm("" : "+l"(base));
            tile_index += base;
            asm("" : "+l"(tile_index));
            register DmaCommand * command asm("r0") =
                INVENTORY_RENDER_STACK_ADDRESS(DmaCommand, kRenderDmaCommand);
            asm("" : "+l"(command));
            register void const * source asm("r1") = tiles;
            asm("" : "+l"(source));
            DmaCommand_InitializeCopy(command, source, (void *)tile_index, bytes);
            {
                register DmaCommand const * low_value asm("r5") =
                    INVENTORY_RENDER_STACK_ADDRESS(DmaCommand, kRenderDmaCommand);
                asm("" : "+l"(low_value));
                register DmaCommand const * value asm("r8") = low_value;
                asm("" : "+r"(value));
                DmaCommand * end = ({
                    register DmaCommand * result asm("r1") = queue->end;
                    asm("" : "+l"(result));
                    result;
                });
                DmaCommand * capacity = ({
                    register DmaCommand * result asm("r0") = queue->capacity_end;
                    asm("" : "+l"(result));
                    result;
                });
                if (end != capacity)
                {
                    if (end)
                    {
                        register DmaCommand * destination asm("r0") = end;
                        asm("" : "+l"(destination));
                        register DmaCommand const * source asm("r1") = value;
                        asm("" : "+l"(source));
                        register u32 reserve4 asm("r4");
                        asm("" : "=l"(reserve4));
                        register u32 reserve5 asm("r5");
                        asm("" : "=l"(reserve5));
                        register u32 reserve6 asm("r6");
                        asm("" : "=l"(reserve6));
                        *destination = *source;
                        asm("" : : "l"(reserve4), "l"(reserve5), "l"(reserve6));
                    }
                    register DmaCommand * next asm("r0") = queue->end;
                    asm("" : "+l"(next));
                    ++next;
                    asm("" : "+l"(next));
                    queue->end = next;
                }
                else
                {
                    (*INVENTORY_RENDER_STACK_ADDRESS(DmaCommand *, kRenderOldEnd)) = end;
                    register u32 * count_address asm("r1") =
                        INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderSixthQueueCount);
                    asm("" : "+l"(count_address));
                    register u32 one asm("r4") = one_saved;
                    asm("" : "+l"(one));
                    *count_address = one;
                    register DmaCommand * begin asm("r0") = queue->begin;
                    asm("" : "+l"(begin));
                    register DmaCommand * old_end asm("r5") =
                        (*INVENTORY_RENDER_STACK_ADDRESS(DmaCommand *, kRenderOldEnd));
                    asm("" : "+l"(old_end));
                    register i32 difference asm("r0") = (u8 *)old_end - (u8 *)begin;
                    asm("" : "+l"(difference));
                    register u32 size asm("r4") = difference >> 4;
                    asm("" : "+l"(size));
                    register u32 * size_address asm("r0") =
                        INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderSixthQueueSize);
                    asm("" : "+l"(size_address));
                    *size_address = size;
                    register u32 count asm("r2") = *count_address;
                    asm("" : "+l"(count));
                    if (size < count)
                        size_address = count_address;
                    asm("" : "+l"(size_address));
                    register u32 extra asm("r0") = *size_address;
                    asm("" : "+l"(extra));
                    u32 new_size = ({
                        register u32 result asm("r0") = size + extra;
                        asm("" : "+l"(result));
                        result;
                    });
                    register u32 bytes asm("r9");
                    DmaCommand * allocation;
                    if (new_size)
                    {
                        register u32 allocation_bytes asm("r4") = new_size * 16;
                        asm("" : "+l"(allocation_bytes));
                        allocation = (DmaCommand *)malloc(allocation_bytes);
                        bytes = allocation_bytes;
                        asm("" : "+r"(bytes));
                        if (!allocation)
                            allocation = (DmaCommand *)func_080D3BC0(bytes);
                    }
                    else
                    {
                        allocation = 0;
                        bytes = 0;
                        asm("" : "+r"(bytes));
                    }
                    register DmaCommand * output asm("r5") = allocation;
                    asm("" : "+l"(output));
                    (*INVENTORY_RENDER_STACK_ADDRESS(DmaCommand *, kRenderAllocation)) = output;
                    register DmaCommand * input asm("r2") = queue->begin;
                    asm("" : "+l"(input));
                    register DmaCommand * copy_output asm("r3") = output;
                    asm("" : "+l"(copy_output));
                    {
                        register DmaCommand * old_end asm("r7");
                        asm volatile("ldr %0, [sp, #240]" : "=l"(old_end));
                        asm volatile("cmp %0, %2\n\tbeq .LInventoryRenderOldCopyDone2"
                                     : "+l"(input), "+l"(copy_output)
                                     : "l"(old_end)
                                     : "cc", "memory");
                    }
                    do
                    {
                        if (copy_output)
                        {
                            register DmaCommand * destination asm("r0") = copy_output;
                            asm("" : "+l"(destination));
                            register DmaCommand const * source asm("r1") = input;
                            asm("" : "+l"(source));
                            register u32 reserve2 asm("r2");
                            asm("" : "=l"(reserve2));
                            register u32 reserve3 asm("r3");
                            asm("" : "=l"(reserve3));
                            register u32 reserve6 asm("r6");
                            asm("" : "=l"(reserve6));
                            *destination = *source;
                            asm("" : : "l"(reserve2), "l"(reserve3), "l"(reserve6));
                        }
                        ++input;
                        ++copy_output;
                        asm("" : "+l"(input), "+l"(copy_output));
                    } while (input != ({
                                 register DmaCommand * old_end asm("r0");
                                 asm volatile("ldr %0, [sp, #240]" : "=l"(old_end));
                                 old_end;
                             }));
                    asm volatile(".LInventoryRenderOldCopyDone2:" : "+l"(copy_output) : : "memory");
                    output = copy_output;
                    asm("" : "+l"(output));
                    register u32 insert_count asm("r1") =
                        (*INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderSixthQueueCount));
                    asm("" : "+l"(insert_count));
                    if (insert_count == 1)
                    {
                        if (output)
                        {
                            register DmaCommand * destination asm("r0") = output;
                            asm("" : "+l"(destination));
                            register DmaCommand const * source asm("r1") = value;
                            asm("" : "+l"(source));
                            register u32 reserve5 asm("r5");
                            asm("" : "=l"(reserve5));
                            register u32 reserve6 asm("r6");
                            asm("" : "=l"(reserve6));
                            register u32 reserve7 asm("r7");
                            asm("" : "=l"(reserve7));
                            *destination = *source;
                            asm("" : : "l"(reserve5), "l"(reserve6), "l"(reserve7));
                        }
                        ++output;
                        asm("" : "+l"(output));
                    }
                    else
                    {
                        register u32 remaining asm("r3") = insert_count;
                        asm("" : "+l"(remaining));
                        register DmaCommand * tail asm("r2") = output;
                        asm("" : "+l"(tail));
                        if (remaining)
                            do
                            {
                                if (tail)
                                {
                                    register DmaCommand * destination asm("r0") = tail;
                                    asm("" : "+l"(destination));
                                    register DmaCommand const * source asm("r1") = value;
                                    asm("" : "+l"(source));
                                    register u32 reserve2 asm("r2");
                                    asm("" : "=l"(reserve2));
                                    register u32 reserve3 asm("r3");
                                    asm("" : "=l"(reserve3));
                                    register u32 reserve6 asm("r6");
                                    asm("" : "=l"(reserve6));
                                    *destination = *source;
                                    asm("" : : "l"(reserve2), "l"(reserve3), "l"(reserve6));
                                }
                                --remaining;
                                ++tail;
                                asm("" : "+l"(remaining), "+l"(tail));
                            } while (remaining);
                        output = tail;
                        asm("" : "+l"(output));
                    }
                    register DmaCommand * destroy_end asm("r2") = queue->end;
                    asm("" : "+l"(destroy_end));
                    DmaCommand * destroy_begin = ({
                        register DmaCommand * result asm("r0") = queue->begin;
                        asm("" : "+l"(result));
                        result;
                    });
                    register DmaCommand * it asm("r1") = destroy_begin;
                    asm("" : "+l"(it));
                    if (destroy_begin != destroy_end)
                        do
                        {
                            ++it;
                            asm("" : "+l"(it));
                        } while (it != destroy_end);
                    if (destroy_begin)
                        free(destroy_begin);
                    register u8 * new_end asm("r0") =
                        (u8 *)(*INVENTORY_RENDER_STACK_ADDRESS(DmaCommand *, kRenderAllocation));
                    asm("" : "+l"(new_end));
                    new_end += bytes;
                    asm("" : "+l"(new_end));
                    register DmaCommand * new_begin asm("r7") =
                        (*INVENTORY_RENDER_STACK_ADDRESS(DmaCommand *, kRenderAllocation));
                    asm("" : "+l"(new_begin));
                    queue->begin = new_begin;
                    queue->end = output;
                    queue->capacity_end = (DmaCommand *)new_end;
                }
            }
        }
    }
    {
        asm("" : "+r"(menu));
        register u32 one_saved asm("r9");
        if (menu[0x608])
        {
            register u8 * animator asm("r4") = menu + 0x5d8;
            asm("" : "+l"(animator));
            func_0805E8F0(animator);
            register InventoryRenderFrame * frame asm("r5") =
                INVENTORY_RENDER_STACK_ADDRESS(InventoryRenderFrame, kRenderFrameOrPaletteHeader);
            asm("" : "+l"(frame));
            {
                register void const * resource asm("r1") = *(void const **)animator;
                asm("" : "+l"(resource));
                register InventoryRenderFrameTable const * table asm("r3") =
                    *(InventoryRenderFrameTable const **)resource;
                asm("" : "+l"(table));
                register u32 key_offset asm("r2") = *(u16 *)(animator + 12);
                asm("" : "+l"(key_offset));
                register u8 ** keys_field asm("r0") = (u8 **)(menu + 0x5dc);
                asm("" : "+l"(keys_field));
                key_offset *= 4;
                asm("" : "+l"(key_offset));
                register u8 * keys asm("r0") = *keys_field;
                asm("" : "+l"(keys));
                keys += key_offset;
                asm("" : "+l"(keys));
                register u32 id asm("r2") = *(u16 *)keys;
                asm("" : "+l"(id));
                register InventoryRenderFrame * output asm("r0") = frame;
                asm("" : "+l"(output));
                register InventoryRenderFrameReader method asm("r3") = table->read;
                asm("" : "+l"(method));
                method(output, resource, id);
            }
            {
                register InventoryRenderWords3 * destination asm("r1") =
                    (InventoryRenderWords3 *)INVENTORY_RENDER_STACK_ADDRESS(
                        SpriteFrameDrawOptions, kRenderOptionsOrTileTree);
                asm("" : "+l"(destination));
                register InventoryRenderWords3 const * source asm("r0") =
                    (InventoryRenderWords3 const *)(menu + 0x5ec);
                asm("" : "+l"(source));
                {
                    register u32 word0 asm("r2");
                    register u32 word1 asm("r3");
                    register u32 word2 asm("r4");
                    asm volatile("ldmia %1!, {%2, %3, %4}\n\tstmia %0!, {%2, %3, %4}"
                                 : "+l"(destination), "+l"(source), "=&l"(word0), "=&l"(word1),
                                   "=&l"(word2)
                                 :
                                 : "memory");
                }
                {
                    register u32 word0 asm("r2");
                    register u32 word1 asm("r3");
                    register u32 word2 asm("r7");
                    asm volatile("ldmia %1!, {%2, %3, %4}\n\tstmia %0!, {%2, %3, %4}"
                                 : "+l"(destination), "+l"(source), "=&l"(word0), "=&l"(word1),
                                   "=&l"(word2)
                                 :
                                 : "memory");
                }
                register u32 last_word asm("r0") = *(u32 const *)source;
                asm("" : "+l"(last_word));
                *(u32 *)destination = last_word;
            }
            {
                register SpriteFrameDrawOptions * options asm("r1") =
                    INVENTORY_RENDER_STACK_ADDRESS(SpriteFrameDrawOptions,
                                                   kRenderOptionsOrTileTree);
                asm("" : "+l"(options));
                {
                    register u16 * x_address asm("r0") = (u16 *)(menu + 0x5d4);
                    asm("" : "+l"(x_address));
                    register u32 x asm("r0") = *x_address;
                    asm("" : "+l"(x));
                    register u32 zero asm("r2") = 0;
                    asm("" : : "l"(zero));
                    options->offset_x = x;
                }
                {
                    register u8 * y_address asm("r0") = menu + 0x5d6;
                    asm("" : "+l"(y_address));
                    register u32 y asm("r0") = *(u16 *)y_address;
                    asm("" : "+l"(y));
                    options->offset_y = y;
                }
            }
            asm volatile("add r0, r1, #0" : : : "r0");
            {
                register SpriteFrameDrawOptions * options asm("r0");
                asm volatile("" : "=l"(options));
                register u32 zero asm("r2") = 0;
                asm("" : : "l"(zero));
                options->priority = zero;
            }
            {
                register u8 * handle asm("r0") = menu + 0x39c;
                asm("" : "+l"(handle));
                u32 index = ({
                    register u32 result asm("r0") =
                        ResourceHandle_GetIndex(handle, *(u32 *)(handle + 4));
                    asm("" : "+l"(result));
                    result;
                });
                register SpriteFrameDrawOptions * options asm("r1") =
                    INVENTORY_RENDER_STACK_ADDRESS(SpriteFrameDrawOptions,
                                                   kRenderOptionsOrTileTree);
                asm("" : "+l"(options));
                options->palette_base = index;
            }
            register u8 * tile_handle asm("r4") = menu + 0x38c;
            asm("" : "+l"(tile_handle));
            {
                u32 index = ({
                    register u32 result asm("r0") =
                        TileHandle_GetTileIndex(tile_handle, *(u32 *)(tile_handle + 4));
                    asm("" : "+l"(result));
                    result;
                });
                register SpriteFrameDrawOptions * options asm("r1") =
                    INVENTORY_RENDER_STACK_ADDRESS(SpriteFrameDrawOptions,
                                                   kRenderOptionsOrTileTree);
                asm("" : "+l"(options));
                options->tile_base = index;
                register SpriteFrameDrawOptions * destination asm("r0") = options;
                asm("" : "+l"(destination));
                register u32 one_low asm("r7") = 1;
                asm("" : "+l"(one_low));
                one_saved = one_low;
                asm("" : "+r"(one_saved));
                register u32 one_byte asm("r1") = one_saved;
                asm("" : "+l"(one_byte));
                destination->mosaic = one_byte;
            }
            {
                register void * oam asm("r3") = HardwareContext_GetOamBuffer(menu);
                asm("" : "+l"(oam));
                register void const * objects_word asm("r0") =
                    (*INVENTORY_RENDER_STACK_ADDRESS(void const *, kRenderFrameOrPaletteHeader));
                asm("" : "+l"(objects_word));
                void const * objects = ({
                    register void const * result asm("r1") = objects_word;
                    asm("" : "+l"(result));
                    result;
                });
                register u32 count asm("r2") = 0;
                asm("" : "+l"(count));
                if (objects)
                {
                    count = frame->objects.size;
                    asm("" : "+l"(count));
                }
                register void * destination asm("r0") = oam;
                asm("" : "+l"(destination));
                register SpriteFrameDrawOptions * options asm("r3") =
                    INVENTORY_RENDER_STACK_ADDRESS(SpriteFrameDrawOptions,
                                                   kRenderOptionsOrTileTree);
                asm("" : "+l"(options));
                func_0805E99C(destination, objects, count, options);
            }
            register DmaTransferQueue * queued asm("r5") = HardwareContext_GetDmaQueue(menu);
            asm("" : "+l"(queued));
            register void const * tiles asm("r7") = (*INVENTORY_RENDER_STACK_ADDRESS(
                void const *, kRenderTileSegmentOrPaletteComparator));
            asm("" : "+l"(tiles));
            u32 tile_word = ({
                register u32 result asm("r0") =
                    TileHandle_GetTileIndex(tile_handle, *(u32 *)(tile_handle + 4));
                asm("" : "+l"(result));
                result;
            });
            register u32 tile_index asm("r2") = tile_word;
            asm("" : "+l"(tile_index));
            register InventoryRenderSegment * segment asm("r1") = INVENTORY_RENDER_STACK_ADDRESS(
                InventoryRenderSegment, kRenderTileSegmentOrPaletteComparator);
            asm("" : "+l"(segment));
            void const * tile_test = ({
                register void const * result asm("r0") = (*INVENTORY_RENDER_STACK_ADDRESS(
                    void const *, kRenderTileSegmentOrPaletteComparator));
                asm("" : "+l"(result));
                result;
            });
            register u32 bytes asm("r3") = 0;
            asm("" : "+l"(bytes));
            if (tile_test)
            {
                bytes = segment->size;
                asm("" : "+l"(bytes));
            }
            register DmaTransferQueue * queue asm("r6") = queued;
            asm("" : "+l"(queue));
            tile_index *= 32;
            asm("" : "+l"(tile_index));
            register u32 base asm("r4") = 0x06010000;
            asm("" : "+l"(base));
            tile_index += base;
            asm("" : "+l"(tile_index));
            register DmaCommand * command asm("r0") =
                INVENTORY_RENDER_STACK_ADDRESS(DmaCommand, kRenderDmaCommand);
            asm("" : "+l"(command));
            register void const * source asm("r1") = tiles;
            asm("" : "+l"(source));
            DmaCommand_InitializeCopy(command, source, (void *)tile_index, bytes);
            {
                register DmaCommand const * low_value asm("r5") =
                    INVENTORY_RENDER_STACK_ADDRESS(DmaCommand, kRenderDmaCommand);
                asm("" : "+l"(low_value));
                register DmaCommand const * value asm("r8") = low_value;
                asm("" : "+r"(value));
                DmaCommand * end = ({
                    register DmaCommand * result asm("r1") = queue->end;
                    asm("" : "+l"(result));
                    result;
                });
                DmaCommand * capacity = ({
                    register DmaCommand * result asm("r0") = queue->capacity_end;
                    asm("" : "+l"(result));
                    result;
                });
                if (end != capacity)
                {
                    if (end)
                    {
                        register DmaCommand * destination asm("r0") = end;
                        asm("" : "+l"(destination));
                        register DmaCommand const * source asm("r1") = value;
                        asm("" : "+l"(source));
                        register u32 reserve4 asm("r4");
                        asm("" : "=l"(reserve4));
                        register u32 reserve5 asm("r5");
                        asm("" : "=l"(reserve5));
                        register u32 reserve6 asm("r6");
                        asm("" : "=l"(reserve6));
                        *destination = *source;
                        asm("" : : "l"(reserve4), "l"(reserve5), "l"(reserve6));
                    }
                    register DmaCommand * next asm("r0") = queue->end;
                    asm("" : "+l"(next));
                    ++next;
                    asm("" : "+l"(next));
                    queue->end = next;
                }
                else
                {
                    (*INVENTORY_RENDER_STACK_ADDRESS(DmaCommand *, kRenderOldEnd)) = end;
                    register u32 * count_address asm("r1") =
                        INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderSeventhQueueCount);
                    asm("" : "+l"(count_address));
                    register u32 one asm("r4") = one_saved;
                    asm("" : "+l"(one));
                    *count_address = one;
                    register DmaCommand * begin asm("r0") = queue->begin;
                    asm("" : "+l"(begin));
                    register DmaCommand * old_end asm("r5") =
                        (*INVENTORY_RENDER_STACK_ADDRESS(DmaCommand *, kRenderOldEnd));
                    asm("" : "+l"(old_end));
                    register i32 difference asm("r0") = (u8 *)old_end - (u8 *)begin;
                    asm("" : "+l"(difference));
                    register u32 size asm("r4") = difference >> 4;
                    asm("" : "+l"(size));
                    register u32 * size_address asm("r0") =
                        INVENTORY_RENDER_STACK_ADDRESS(u32, kRenderSeventhQueueSize);
                    asm("" : "+l"(size_address));
                    *size_address = size;
                    register u32 count asm("r2") = *count_address;
                    asm("" : "+l"(count));
                    register u32 * saved_count asm("r10") = count_address;
                    asm("" : "+r"(saved_count));
                    if (size < count)
                        size_address = saved_count;
                    asm("" : "+l"(size_address));
                    register u32 extra asm("r0") = *size_address;
                    asm("" : "+l"(extra));
                    u32 new_size = ({
                        register u32 result asm("r0") = size + extra;
                        asm("" : "+l"(result));
                        result;
                    });
                    register u32 bytes asm("r9");
                    DmaCommand * allocation;
                    if (new_size)
                    {
                        register u32 allocation_bytes asm("r4") = new_size * 16;
                        asm("" : "+l"(allocation_bytes));
                        allocation = (DmaCommand *)malloc(allocation_bytes);
                        bytes = allocation_bytes;
                        asm("" : "+r"(bytes));
                        if (!allocation)
                            allocation = (DmaCommand *)func_080D3BC0(bytes);
                    }
                    else
                    {
                        allocation = 0;
                        bytes = 0;
                        asm("" : "+r"(bytes));
                    }
                    register DmaCommand * output asm("r5") = allocation;
                    asm("" : "+l"(output));
                    (*INVENTORY_RENDER_STACK_ADDRESS(DmaCommand *, kRenderAllocation)) = output;
                    register DmaCommand * input asm("r2") = queue->begin;
                    asm("" : "+l"(input));
                    register DmaCommand * copy_output asm("r3") = output;
                    asm("" : "+l"(copy_output));
                    {
                        register DmaCommand * old_end asm("r7");
                        asm volatile("ldr %0, [sp, #240]" : "=l"(old_end));
                        asm volatile("cmp %0, %2\n\tbeq .LInventoryRenderOldCopyDone3"
                                     : "+l"(input), "+l"(copy_output)
                                     : "l"(old_end)
                                     : "cc", "memory");
                    }
                    do
                    {
                        if (copy_output)
                        {
                            register DmaCommand * destination asm("r0") = copy_output;
                            asm("" : "+l"(destination));
                            register DmaCommand const * source asm("r1") = input;
                            asm("" : "+l"(source));
                            register u32 reserve2 asm("r2");
                            asm("" : "=l"(reserve2));
                            register u32 reserve3 asm("r3");
                            asm("" : "=l"(reserve3));
                            register u32 reserve6 asm("r6");
                            asm("" : "=l"(reserve6));
                            *destination = *source;
                            asm("" : : "l"(reserve2), "l"(reserve3), "l"(reserve6));
                        }
                        ++input;
                        ++copy_output;
                        asm("" : "+l"(input), "+l"(copy_output));
                    } while (input != ({
                                 register DmaCommand * old_end asm("r0");
                                 asm volatile("ldr %0, [sp, #240]" : "=l"(old_end));
                                 old_end;
                             }));
                    asm volatile(".LInventoryRenderOldCopyDone3:" : "+l"(copy_output) : : "memory");
                    output = copy_output;
                    asm("" : "+l"(output));
                    register u32 * low_count asm("r2") = saved_count;
                    asm("" : "+l"(low_count));
                    register u32 insert_count asm("r1") = *low_count;
                    asm("" : "+l"(insert_count));
                    if (insert_count == 1)
                    {
                        if (output)
                        {
                            register DmaCommand * destination asm("r0") = output;
                            asm("" : "+l"(destination));
                            register DmaCommand const * source asm("r1") = value;
                            asm("" : "+l"(source));
                            register u32 reserve2 asm("r2");
                            asm("" : "=l"(reserve2));
                            register u32 reserve5 asm("r5");
                            asm("" : "=l"(reserve5));
                            register u32 reserve6 asm("r6");
                            asm("" : "=l"(reserve6));
                            *destination = *source;
                            asm("" : : "l"(reserve2), "l"(reserve5), "l"(reserve6));
                        }
                        ++output;
                        asm("" : "+l"(output));
                    }
                    else
                    {
                        register u32 remaining asm("r3") = insert_count;
                        asm("" : "+l"(remaining));
                        register DmaCommand * tail asm("r2") = output;
                        asm("" : "+l"(tail));
                        if (remaining)
                            do
                            {
                                if (tail)
                                {
                                    register DmaCommand * destination asm("r0") = tail;
                                    asm("" : "+l"(destination));
                                    register DmaCommand const * source asm("r1") = value;
                                    asm("" : "+l"(source));
                                    register u32 reserve2 asm("r2");
                                    asm("" : "=l"(reserve2));
                                    register u32 reserve3 asm("r3");
                                    asm("" : "=l"(reserve3));
                                    register u32 reserve6 asm("r6");
                                    asm("" : "=l"(reserve6));
                                    *destination = *source;
                                    asm("" : : "l"(reserve2), "l"(reserve3), "l"(reserve6));
                                }
                                --remaining;
                                ++tail;
                                asm("" : "+l"(remaining), "+l"(tail));
                            } while (remaining);
                        output = tail;
                        asm("" : "+l"(output));
                    }
                    register DmaCommand * destroy_end asm("r2") = queue->end;
                    asm("" : "+l"(destroy_end));
                    DmaCommand * destroy_begin = ({
                        register DmaCommand * result asm("r0") = queue->begin;
                        asm("" : "+l"(result));
                        result;
                    });
                    register DmaCommand * it asm("r1") = destroy_begin;
                    asm("" : "+l"(it));
                    if (destroy_begin != destroy_end)
                        do
                        {
                            ++it;
                            asm("" : "+l"(it));
                        } while (it != destroy_end);
                    if (destroy_begin)
                        free(destroy_begin);
                    register u8 * new_end asm("r0") =
                        (u8 *)(*INVENTORY_RENDER_STACK_ADDRESS(DmaCommand *, kRenderAllocation));
                    asm("" : "+l"(new_end));
                    new_end += bytes;
                    asm("" : "+l"(new_end));
                    register DmaCommand * new_begin asm("r1") =
                        (*INVENTORY_RENDER_STACK_ADDRESS(DmaCommand *, kRenderAllocation));
                    asm("" : "+l"(new_begin));
                    queue->begin = new_begin;
                    queue->end = output;
                    queue->capacity_end = (DmaCommand *)new_end;
                }
            }
        }
    }
}

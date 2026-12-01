#ifndef G5_GRAPHICS_HH
#define G5_GRAPHICS_HH

#include "prelude.h"

struct FieldPlot;
struct DmaTransferQueue;
struct Unk_Something;

// Panels retain draw commands in a circular, sentinel-based doubly linked
// list. Inactive commands are destroyed and unlinked by the panel update.
// The renderer itself and the tile/number command constructors are outside G5.
struct DrawCommand;
struct CommandVtable
{
    u32 unknown_00[3];
    void (*destroy)(DrawCommand *, int);
    void (*add)(DrawCommand *, DrawCommand *);
};
struct DrawCommand
{
    u32 state;
    u32 unknown_04;
    CommandVtable * vtable;
    bool IsActive() const { return state; }
};
struct CommandNode
{
    CommandNode * next;
    CommandNode * previous;
    DrawCommand * command;
};
struct CommandList
{
    u32 allocator;
    CommandNode * sentinel;
};
struct CommandIterator
{
    CommandNode * node;
    CommandIterator(CommandNode * node) : node(node) {}
    CommandIterator(CommandIterator const & other) : node(other.node) {}
    bool operator!=(CommandIterator const & other) const { return node != other.node; }
    CommandIterator & operator++() { node = node->next; return *this; }
};

// Simple panels keep their draw owner at +0, this list at +4 and their base
// vtable at +0x210. The sentinel has links but no initialized command payload.
EC u8 * InventoryMenu_InitializePanelBase(u8 * panel, DrawCommand * draw_owner); // 0x080CADB4

// Slot captions occupy +0x28c and truncate to eight bytes, plus a terminator.
// The last selectable slot at +0x298 is retained separately from entry count.
EC u8 * InventoryMenu_InitializeSlotPanel(u8 * panel, void * owner, DrawCommand * draw_owner, u32 slots, char const * caption, u32 special_slot_enabled); // 0x080CAFC4
// Resource-backed panels initialize eight tile/palette handles and reserve
// two tile units per slot. The low byte of the flag enables the special slot.
EC u8 * InventoryMenu_InitializeResourceSlotPanel(u8 * panel, void * owner, DrawCommand * draw_owner, u32 slots, char const * caption, u32 special_slot_enabled); // 0x080CC15C

// Clear the left/right tilemap regions, queue slot count tiles, and upload an
// optional eight-character caption. Right-panel count positions shift 15 tiles.
EC void InventoryMenu_RedrawLeftSlotPanel(u8 * panel); // 0x080CB090
EC void InventoryMenu_RedrawRightSlotPanel(u8 * panel); // 0x080CC310

// Destructors also release panel resources; flags bit 0 deletes the panel.
EC void DestroyPanelDrawCommands(u8 * panel, u32 flags); // 0x080CADF0
EC void PruneInactivePanelDrawCommands(u8 * panel); // 0x080CAF6C
EC void QueuePanelTileDraw(u8 * panel, void * destination, u16 tile, u32 width, u32 height, u16 palette, u32 stride); // 0x080CAE60
EC void QueuePanelNumberDraw(u8 * panel, u32 value, void * destination, u16 style, u16 palette, u32 stride); // 0x080CAEEC
EC u8 * InventoryMenu_InitializePagedDrawPanel(u8 * panel, void * owner); // 0x080CE2FC
EC void InventoryMenu_RefreshPagedDrawPanel(u8 * panel); // 0x080CE598
EC void MapGraphics_LoadBackgroundWithFarmOverlays(u8 * renderer, DmaTransferQueue * queue); // 0x080CFC7C
EC void InventoryMenu_DrawPagedPanelSprites(u8 * panel); // 0x080CE790
EC void InventoryMenu_DrawSelectionSprite(u8 * panel); // 0x080CDDD4
EC void InventoryMenu_DrawResourceSlotCountSprites(void * panel, void * oam); // 0x080CC58C
EC void InventoryMenu_DrawConditionalCursorSprite(u8 * panel); // 0x080CECE8
EC void DestroyPagedPanelDrawCommands(u8 * panel, u32 flags); // 0x080CE3DC
EC void QueuePagedPanelTileDraw(u8 * panel, void * destination, u16 tile, u32 width, u32 height, u16 palette, u32 stride); // 0x080CE480
EC void QueuePagedPanelNumberDraw(u8 * panel, u32 value, void * destination, u16 style, u16 palette, u32 stride); // 0x080CE510
EC void MapGraphics_LoadPaletteBuffer(u8 * renderer, u32 unused, u32 buffer_index); // 0x080CFB5C
EC void MapGraphics_DrawFieldPlot(u8 * renderer, int x, int y, FieldPlot * plot, Unk_Something const * variant); // 0x080CFEA8
// Redraw the center and valid vertical neighbors after an unchecked field write.
EC void MapGraphics_UpdateFieldPlotAndVerticalNeighbors(u8 * renderer, int column, int row, FieldPlot const * value); // 0x080CFFC0

// Set the special-slot graphics and queue its tilemap and optional quantity draw.
EC void InventoryMenu_SetSpecialSlotEntry(u8 *panel, u32 tile_data, u32 palette_data, u32 value); // 0x080CBDD4
EC void InventoryMenu_SetAnimatedSpecialSlotEntry(u8 *panel, void const *data, u32 animation, u32 value); // 0x080CBAF0

// Resource-backed panels use allocated OBJ tiles/palettes and right-side counts.
EC void InventoryMenu_SetResourceSlotEntry(u8 * panel, u32 slot, u32 tile_data, u32 palette_data, u32 value); // 0x080CCA40
EC void InventoryMenu_SetAnimatedResourceSpecialSlotEntry(u8 * panel, void const * data, u32 animation, u32 value); // 0x080CCE58

// Left-side slots use fixed BG tiles/palettes; animated IDs use the low 16 bits.
EC void InventoryMenu_SetSlotEntry(u8 * panel, u32 slot, u32 tile_data, u32 palette_data, u32 value); // 0x080CB63C
EC void InventoryMenu_SetAnimatedSlotEntry(u8 * panel, u32 slot, void const * data, u32 animation, u32 value); // 0x080CB304

// Right-side entries upload into their allocated OBJ tiles and palettes.
EC void InventoryMenu_SetAnimatedResourceSlotEntry(u8 * panel, u32 slot, void const * data, u32 animation, u32 value); // 0x080CC728
EC void InventoryMenu_SetResourceSpecialSlotEntry(u8 * panel, u32 tile_data, u32 palette_data, u32 value); // 0x080CD14C

#endif

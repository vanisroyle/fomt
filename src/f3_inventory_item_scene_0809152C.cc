#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_0809152C runs the rucksack inventory scene: the grid of tools and
// articles with the equipped hand stack. Cursor navigation moves between
// panels, pressing A on an item shows its description, equips it into the
// hand when the level requirement is met, or activates the cursor to move
// it. The per-item action menu offers use/consume operations that subtract
// from the tool stack, and one action returns to the world holding the
// item. States:
//   0 navigation/input, 1 equip handoff, 2 description text,
//   3 action-menu open, 4 action-menu handling, 5-7 teardown/fade-out.
//
// Object layout:
//   +0x78/+0x7c  left/right slot panels, +0x8c navigation, +0x90 cursor
//   +0x94        paged draw panel
//   +0xfc        equipped tool stack object
//   +0x100       rucksack object, +0x104 resource panel object
//   +0x108       scene state, +0x10c cursor-sprite visible flag
//   +0x80        message window, +0x88 message window phase

EC void HardwareContext_ForceBlank(void *);
EC void HardwareContext_CommitFrame(void *);
EC void HardwareContext_UpdateKeys(void *);
EC u32 HardwareContext_GetPressedKeys(void *);
EC u32 HardwareContext_GetRepeatedKeys(void *);
EC void *HardwareContext_GetDisplayRegisters(void *);
EC void *HardwareContext_GetDmaQueue(void *);
EC void *HardwareContext_GetFrameTasks(void *);
EC void func_080CE294(void *);
EC void func_080CE2C4(void *);
EC u32 GetSize__C8Rucksack(void *);
EC void *InventoryMenu_InitializeSlotPanel(void *, void *, void *, u32, void const *, u32);
EC void *InventoryMenu_InitializeResourceSlotPanel(void *, void *, void *, u32, void const *, u32);
EC void *InventoryMenu_InitializeNavigation(void *, void *, u32);
EC void *InventoryMenu_InitializeCursor(void *, void *);
EC void InventoryMenu_RedrawLeftSlotPanel(void *);
EC void InventoryMenu_RedrawRightSlotPanel(void *);
EC void InventoryMenu_MoveSelectionLeft(void *);
EC void InventoryMenu_MoveSelectionRight(void *);
EC void InventoryMenu_MoveSelectionUp(void *);
EC void MoveInventorySelectionDown(void *);
EC void InventoryMenu_SwitchSelectionPanel(void *);
EC void InventoryMenu_DrawConditionalCursorSprite(void *);
EC void ActivateInventoryCursor(void *, void *, u32, u32);
EC void ResetInventoryCursor(void *);
EC u32 GetInventoryCursorSlot(void *);
EC u32 GetInventoryGridCellIndex(void *, u32, u32);
EC void ResourceHandle_Release(void *, u32);
EC void ResourceHandles_Destroy(void *, u32);
EC void TileHandle_Release(void *, u32);
EC void TileHeapOwner_Destroy(void *, u32);
EC void func_08090FCC(void *, u32);
EC void func_08091094(void *, u32);
EC void func_08091280(void *);
EC u8 func_080913B0(void *, u32);
EC void func_080913DC(void *, u32);
EC void func_08091420(void *, u32);
EC void func_080914A0(void *, u32);
EC void func_0800E550(void *, u32);
EC void func_0800EB2C(void *, u32);
EC void func_0800EF68(void *, u32);
EC u8 func_0800F190(void *);
EC void *GetItemAt__8RucksackUi(void *, u32);
EC void *GetToolAt__8RucksackUi(void *, u32);
EC u8 IsEmpty__C12RucksackItem(void const *);
EC u8 IsEmpty__C9ToolStack(void const *);
EC void GetTool__C9ToolStack(void *, void const *);
EC u32 GetId__C4Tool(void const *);
EC u32 GetId__C7Article(void const *);
EC u32 GetKind__C12RucksackItem(void const *);
EC void GetArticle__C12RucksackItem(void *, void const *);
EC u32 SubtractAmount__9ToolStackUi(void *, u32);
EC void AudioPlayer_StartSong(void *, u32);
EC void SetMessageWindowText(void *, void const *);
EC void SetMessageWindowPortrait(void *, u32);
EC void ClearMessageWindowPortrait(void *);
EC void ConfigureMessageWindowChoices(void *, void const *, void const *, u32, u32, u32, u32);
EC u32 GetMessageWindowSelection(void const *);
EC void FormatMessageInteger(u32, void *);
EC void DisplayFade_Initialize(void *, void *);
EC void DisplayFade_StartIn(void *, u32, u32, u32);
EC void DisplayFade_StartOut(void *, u32, u32, u32);
EC void *__builtin_new(u32);
EC void __builtin_delete(void *);

EC u8 gUnk_0810016C[];
EC u8 gUnk_08100174[];
EC u8 gUnk_0810017C[];
EC u8 gUnk_081001A4[];
EC u8 gUnk_081001D4[];
EC u8 gUnk_08100208[];
EC u8 gUnk_08100224[];
EC u8 gUnk_0810026C[];
EC u8 gUnk_0810029C[];
EC u8 gUnk_081002D8[];
EC u8 gUnk_08100314[];
EC u8 gUnk_08100350[];
EC u8 gUnk_08100360[];
EC u8 gUnk_08100368[];
EC u8 gUnk_0810037C[];
EC u8 gUnk_08100388[];
EC u8 gUnk_08100398[];
EC u8 gUnk_0810039C[];
EC u8 gUnk_081003DC[];
EC u8 gUnk_081003E0[];
EC u8 vtable_unk_080E5A28[];
EC u8 vtable_unk_080E5E14[];
EC u8 gDisplayFadeTaskVtable[];

// Destroys a panel object of the navigation family: releases its sprite
// resources and reseats the base vtable before deleting, mirroring the
// inline destruction sequence the compiler emitted at each replacement.
static SECTION(".text.f3_0809152C") void DestroyNavigationPanel(void * panel)
{
    u8 * bytes = static_cast<u8 *>(panel);
    *reinterpret_cast<void **>(bytes + 0x24) = vtable_unk_080E5A28;
    ResourceHandle_Release(bytes + 0x1c, *reinterpret_cast<u32 *>(bytes + 0x20));
    ResourceHandles_Destroy(bytes + 0x1c, 2);
    TileHandle_Release(bytes + 0x14, *reinterpret_cast<u32 *>(bytes + 0x18));
    TileHeapOwner_Destroy(bytes + 0x14, 2);
    __builtin_delete(panel);
}

static SECTION(".text.f3_0809152C") void DestroyCursorObject(void * cursor)
{
    u8 * bytes = static_cast<u8 *>(cursor);
    ResourceHandle_Release(bytes + 0x74, *reinterpret_cast<u32 *>(bytes + 0x78));
    ResourceHandles_Destroy(bytes + 0x74, 2);
    TileHandle_Release(bytes + 0x6c, *reinterpret_cast<u32 *>(bytes + 0x70));
    TileHeapOwner_Destroy(bytes + 0x6c, 2);
    *reinterpret_cast<void **>(bytes + 4) = vtable_unk_080E5A28;
    __builtin_delete(cursor);
}

// Shows an error line in the message window with the regret portrait and
// the failure jingle, then drops into state 5.
static SECTION(".text.f3_0809152C") void ShowInventoryError(void * object, u8 * self, void const * text, u32 portrait)
{
    SetMessageWindowText(self + 0x80, text);
    SetMessageWindowPortrait(self + 0x80, portrait);
    AudioPlayer_StartSong(self + 0xc, 0xc7);
    *reinterpret_cast<u32 *>(self + 0x108) = 5;
}

EC SECTION(".text.f3_0809152C") void func_0809152C(void * object)
{
    u8 * self = static_cast<u8 *>(object);

    HardwareContext_ForceBlank(object);
    func_080CE294(object);
    u32 size = GetSize__C8Rucksack(*reinterpret_cast<void **>(self + 0x100));

    void * memory = __builtin_new(0x29c);
    void * dma = HardwareContext_GetDmaQueue(object);
    void * tasks = HardwareContext_GetFrameTasks(object);
    void * panel = InventoryMenu_InitializeSlotPanel(memory, dma, tasks, size, gUnk_0810016C, 1);
    void * old = *reinterpret_cast<void **>(self + 0x78);
    if (panel != old && old != 0)
    {
        void ** vtable = *reinterpret_cast<void ***>(static_cast<u8 *>(old) + 0x210);
        (*reinterpret_cast<void (**)(void *, u32)>(vtable + 2))(old, 3);
    }
    *reinterpret_cast<void **>(self + 0x78) = panel;
    InventoryMenu_RedrawLeftSlotPanel(*reinterpret_cast<void **>(self + 0x78));
    func_08090FCC(object, size);

    memory = __builtin_new(0x32c);
    dma = HardwareContext_GetDmaQueue(object);
    tasks = HardwareContext_GetFrameTasks(object);
    panel = InventoryMenu_InitializeResourceSlotPanel(memory, dma, tasks, 8, gUnk_08100174, 0);
    old = *reinterpret_cast<void **>(self + 0x7c);
    if (panel != old && old != 0)
    {
        void ** vtable = *reinterpret_cast<void ***>(static_cast<u8 *>(old) + 0x210);
        (*reinterpret_cast<void (**)(void *, u32)>(vtable + 2))(old, 3);
    }
    *reinterpret_cast<void **>(self + 0x7c) = panel;
    InventoryMenu_RedrawRightSlotPanel(*reinterpret_cast<void **>(self + 0x7c));
    func_08091094(object, 8);

    memory = __builtin_new(0x8c);
    void * navigation = InventoryMenu_InitializeNavigation(memory, object, 1);
    old = *reinterpret_cast<void **>(self + 0x8c);
    if (navigation != old && old != 0)
    {
        DestroyNavigationPanel(old);
    }
    *reinterpret_cast<void **>(self + 0x8c) = navigation;

    memory = __builtin_new(0x88);
    void * cursor = InventoryMenu_InitializeCursor(memory, object);
    old = *reinterpret_cast<void **>(self + 0x90);
    if (cursor != old && old != 0)
    {
        DestroyCursorObject(old);
    }
    *reinterpret_cast<void **>(self + 0x90) = cursor;

    func_08091280(object);

    u16 * registers = static_cast<u16 *>(HardwareContext_GetDisplayRegisters(object));
    registers[0x50 / 2] = 0x3f;

    u8 * fade = static_cast<u8 *>(__builtin_new(0x10));
    registers = static_cast<u16 *>(HardwareContext_GetDisplayRegisters(object));
    *reinterpret_cast<u32 *>(fade) = 0;
    *reinterpret_cast<u32 *>(fade + 4) = 0;
    *reinterpret_cast<void **>(fade + 8) = gDisplayFadeTaskVtable;
    DisplayFade_Initialize(fade + 0xc, registers);
    DisplayFade_StartIn(fade + 0xc, 0x889, 1, 1);
    void * frameTasks = HardwareContext_GetFrameTasks(object);
    (*reinterpret_cast<void (**)(void *, u8 *)>(*reinterpret_cast<void ***>(*reinterpret_cast<void **>(static_cast<u8 *>(frameTasks) + 8)) + 4))(frameTasks, fade);

    u32 exiting = 0;
    for (;;)
    {
        HardwareContext_CommitFrame(object);
        HardwareContext_UpdateKeys(object);
        func_080CE2C4(object);

        if (*reinterpret_cast<u32 *>(fade) != 0)
        {
            continue;
        }
        if (exiting != 0)
        {
            break;
        }

        // Cursor sprite visibility follows the navigation object.
        if (*reinterpret_cast<u32 *>(self + 0x10c) != 0)
        {
            InventoryMenu_DrawConditionalCursorSprite(*reinterpret_cast<void **>(self + (0x86 << 1)));
        }

        u32 state = *reinterpret_cast<u32 *>(self + 0x108);
        if (state > 7)
        {
            continue;
        }

        switch (state)
        {
        case 0:
        {
            // Navigation: the d-pad moves the cursor within and across the
            // panels, and the confirm button inspects the selection.
            void * nav = *reinterpret_cast<void **>(self + 0x8c);
            u32 keys = HardwareContext_GetRepeatedKeys(object);
            if ((keys & 0x80) != 0)
            {
                MoveInventorySelectionDown(nav);
            }
            else if ((keys & 0x40) != 0)
            {
                InventoryMenu_MoveSelectionUp(nav);
            }
            keys = HardwareContext_GetRepeatedKeys(object);
            if ((keys & 0x20) != 0)
            {
                InventoryMenu_MoveSelectionRight(nav);
            }
            else if ((keys & 0x10) != 0)
            {
                InventoryMenu_MoveSelectionLeft(nav);
            }
            keys = HardwareContext_GetRepeatedKeys(object);
            if ((keys & 0x100) != 0)
            {
                InventoryMenu_SwitchSelectionPanel(nav);
                AudioPlayer_StartSong(self + 0xc, 0xc6);
            }

            if ((HardwareContext_GetPressedKeys(object) & 1) != 0)
            {
                // Confirmed: the behavior depends on where the cursor sits.
                void * navObj = *reinterpret_cast<void **>(self + 0x8c);
                u32 slot = *reinterpret_cast<u32 *>(static_cast<u8 *>(navObj) + 4);
                if (slot > 8)
                {
                    // Hand/special row: empty slots cannot be inspected.
                    u32 occupied = slot == 9 ? (func_0800F190(*reinterpret_cast<void **>(self + (0x80 << 1))) == 0 ? 1 : 0) : 1;
                    if (slot != 9)
                    {
                        void * item = GetItemAt__8RucksackUi(
                            *reinterpret_cast<void **>(self + (0x82 << 1)),
                            GetInventoryGridCellIndex(object, slot, 0));
                        occupied = IsEmpty__C12RucksackItem(item) != 0 ? 1 : 0;
                    }
                    if (occupied != 0)
                    {
                        break;
                    }
                    ShowInventoryError(object, self, gUnk_0810017C, 0xa8);
                    break;
                }

                if (slot == 0)
                {
                    // The equipped hand stack.
                    void * hand = *reinterpret_cast<void **>(self + 0xfc);
                    if (IsEmpty__C9ToolStack(hand))
                    {
                        break;
                    }
                    u8 tool[4];
                    GetTool__C9ToolStack(tool, hand);
                    if (GetId__C4Tool(tool) <= 0x2f)
                    {
                        GetTool__C9ToolStack(tool, hand);
                        if (func_080913B0(object, GetId__C4Tool(tool)) != 0)
                        {
                            ShowInventoryError(object, self, gUnk_081001A4, 0xaa);
                            break;
                        }
                        // Pick the equipped tool up with the cursor.
                        ActivateInventoryCursor(cursor, navObj, slot, 0);
                        GetTool__C9ToolStack(tool, hand);
                        u32 id = GetId__C4Tool(tool);
                        if ((id & 7) == 0)
                        {
                            u8 * equip = *reinterpret_cast<u8 **>(self + 8) + 0x00001BD8;
                            GetTool__C9ToolStack(tool, hand);
                            func_0800E550(equip, GetId__C4Tool(tool));
                        }
                        *reinterpret_cast<u32 *>(self + 0x108) = 1;
                        break;
                    }
                    ShowInventoryError(object, self, gUnk_081001D4, 0xa8);
                    break;
                }

                // Rucksack tool slots.
                void * toolStack = GetToolAt__8RucksackUi(
                    *reinterpret_cast<void **>(self + (0x82 << 1)),
                    GetInventoryGridCellIndex(object, slot, 0));
                if (IsEmpty__C9ToolStack(toolStack))
                {
                    break;
                }
                u8 tool[4];
                GetTool__C9ToolStack(tool, toolStack);
                if (func_080913B0(object, GetId__C4Tool(tool)) != 0)
                {
                    ShowInventoryError(object, self, gUnk_081001A4, 0xaa);
                    break;
                }
                ActivateInventoryCursor(cursor, navObj, slot, 0);
                *reinterpret_cast<u32 *>(self + 0x108) = 2;
                break;
            }

            if ((HardwareContext_GetPressedKeys(object) & 2) != 0)
            {
                // B backs out of the scene.
                *reinterpret_cast<u32 *>(self + 0x108) = 7;
            }
            break;
        }

        case 1:
        {
            // Equip handoff: move the cursor-held tool into the hand slot
            // when the kind and level allow it.
            void * navObj = *reinterpret_cast<void **>(self + 0x8c);
            u32 slot = *reinterpret_cast<u32 *>(static_cast<u8 *>(navObj) + 4);
            func_0800EB2C(object, slot);
            func_0800EF68(object, slot);
            SetMessageWindowText(self + 0x80, gUnk_08100224);
            SetMessageWindowPortrait(self + 0x80, 0xa9);
            ResetInventoryCursor(*reinterpret_cast<void **>(self + 0x90));
            *reinterpret_cast<u32 *>(self + 0x108) = 0;
            break;
        }

        case 2:
        {
            // Description text: compose the item summary and show it.
            func_080914A0(object, GetInventoryCursorSlot(*reinterpret_cast<void **>(self + 0x90)));
            ResetInventoryCursor(*reinterpret_cast<void **>(self + 0x90));
            *reinterpret_cast<u32 *>(self + 0x108) = 0;
            break;
        }

        case 3:
            // Open the per-item action menu.
            ClearMessageWindowPortrait(self + 0x80);
            ConfigureMessageWindowChoices(self + 0x80, gUnk_081003DC, gUnk_081003E0, 0, 0, 0, 0);
            *reinterpret_cast<u32 *>(self + 0x108) = 4;
            break;

        case 4:
        {
            if (*reinterpret_cast<u32 *>(self + 0x88) != 3)
            {
                break;
            }
            u32 selection = GetMessageWindowSelection(self + 0x80);
            void * cursorObj = *reinterpret_cast<void **>(self + 0x90);
            if (selection == 1)
            {
                // Use/consume: subtract one charge at the cursor slot.
                u32 slot = GetInventoryCursorSlot(cursorObj);
                void * toolStack = GetToolAt__8RucksackUi(
                    *reinterpret_cast<void **>(self + (0x82 << 1)),
                    GetInventoryGridCellIndex(object, slot, 0));
                SubtractAmount__9ToolStackUi(toolStack, 1);
                ResetInventoryCursor(cursorObj);
                *reinterpret_cast<u32 *>(self + 0x108) = 0;
            }
            else if (selection == 2)
            {
                // Walk out holding the item.
                DisplayFade_StartOut(fade + 0xc, 0x889, 1, 1);
                void * tasks2 = HardwareContext_GetFrameTasks(object);
                (*reinterpret_cast<void (**)(void *, u8 *)>(*reinterpret_cast<void ***>(*reinterpret_cast<void **>(static_cast<u8 *>(tasks2) + 8)) + 4))(tasks2, fade);
                exiting = 1;
            }
            else
            {
                SetMessageWindowText(self + 0x80, gUnk_0810026C);
                SetMessageWindowPortrait(self + 0x80, 0xa8);
                ResetInventoryCursor(cursorObj);
                *reinterpret_cast<u32 *>(self + 0x108) = 0;
            }
            break;
        }

        case 5:
            // Error shown: wait for the message, then rebuild and fade out.
            if (*reinterpret_cast<u32 *>(self + 0x88) == 3)
            {
                ClearMessageWindowPortrait(self + 0x80);
                func_08091280(object);
                *reinterpret_cast<u32 *>(self + 0x108) = 0;
            }
            break;

        case 6:
        case 7:
            // Teardown: fade out and leave.
            if (*reinterpret_cast<u32 *>(self + 0x88) == 3 || state == 7)
            {
                DisplayFade_StartOut(fade + 0xc, 0x889, 1, 1);
                void * tasks3 = HardwareContext_GetFrameTasks(object);
                (*reinterpret_cast<void (**)(void *, u8 *)>(*reinterpret_cast<void ***>(*reinterpret_cast<void **>(static_cast<u8 *>(tasks3) + 8)) + 4))(tasks3, fade);
                exiting = 1;
            }
            break;
        }
    }

    void * endTasks = HardwareContext_GetFrameTasks(object);
    (*reinterpret_cast<void (**)(void *, u8 *, u32)>(*reinterpret_cast<void ***>(*reinterpret_cast<void **>(static_cast<u8 *>(endTasks) + 8)) + 3))(endTasks, fade, 3);
}

#endif

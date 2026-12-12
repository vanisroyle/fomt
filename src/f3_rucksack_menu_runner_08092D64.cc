#include "prelude.h"

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_08092D64 runs the rucksack inventory menu scene: builds the left
// slot panel, right resource panel, navigation and cursor objects, fades
// in, then loops on the state word at object+0x108 — state 0 navigates the
// slots (D-pad moves, shoulders switch panels, A uses the selection, B
// opens the quit confirmation), state 1 handles the confirmation choice,
// and state 2 waits for the message window before fading out.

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
EC void MoveInventorySelectionDown(void *);
EC void InventoryMenu_MoveSelectionUp(void *);
EC void InventoryMenu_MoveSelectionRight(void *);
EC void InventoryMenu_MoveSelectionLeft(void *);
EC void InventoryMenu_SwitchSelectionPanel(void *);
EC void func_080926A4(void *, u32);
EC void func_08092754(void *, u32);
EC void func_08092940(void *, u32);
EC void func_08092A70(void *, u32);
EC void func_08092CD0(void *, u32);
EC void AudioPlayer_StartSong(void *, u32);
EC void SetMessageWindowTextOptions(void *, void const *, u32, u32);
EC void SetMessageWindowPortrait(void *, u32);
EC u32 GetMessageWindowSelection(void *);
EC void ClearMessageWindowPortrait(void *);
EC void ResourceHandle_Release(void *, u32);
EC void ResourceHandles_Destroy(void *, u32);
EC void TileHandle_Release(void *, u32);
EC void TileHeapOwner_Destroy(void *, u32);
EC void DisplayFade_Initialize(void *, void *);
EC void DisplayFade_StartIn(void *, u32, u32, u32);
EC void DisplayFade_StartOut(void *, u32, u32, u32);
EC void *__builtin_new(u32);
EC void __builtin_delete(void *);

EC u8 gUnk_08100450[];
EC u8 gUnk_08100458[];
EC u8 gUnk_08100460[];
EC u8 gUnk_08100490[];
EC u8 gUnk_081004BC[];
EC u8 vtable_unk_080E5A28[];
EC u8 gDisplayFadeTaskVtable[];

EC SECTION(".text.f3_08092D64") void func_08092D64(void * object)
{
    u8 * self = static_cast<u8 *>(object);

    HardwareContext_ForceBlank(object);
    func_080CE294(object);
    u32 size = GetSize__C8Rucksack(*reinterpret_cast<void **>(self + 0x104));

    void * memory = __builtin_new(0x29c);
    void * dma = HardwareContext_GetDmaQueue(object);
    void * tasks = HardwareContext_GetFrameTasks(object);
    u32 flags = 1;
    void * panel = InventoryMenu_InitializeSlotPanel(memory, dma, tasks, size, gUnk_08100450, flags);
    void * old = *reinterpret_cast<void **>(self + 0x78);
    if (panel != old && old != 0)
    {
        void ** vtable = *reinterpret_cast<void ***>(static_cast<u8 *>(old) + 0x210);
        (*reinterpret_cast<void (**)(void *, u32)>(vtable + 2))(old, 3);
    }
    *reinterpret_cast<void **>(self + 0x78) = panel;
    InventoryMenu_RedrawLeftSlotPanel(*reinterpret_cast<void **>(self + 0x78));
    func_080926A4(object, size);

    memory = __builtin_new(0x32c);
    dma = HardwareContext_GetDmaQueue(object);
    tasks = HardwareContext_GetFrameTasks(object);
    panel = InventoryMenu_InitializeResourceSlotPanel(memory, dma, tasks, size, gUnk_08100458, flags);
    old = *reinterpret_cast<void **>(self + 0x7c);
    if (panel != old && old != 0)
    {
        void ** vtable = *reinterpret_cast<void ***>(static_cast<u8 *>(old) + 0x210);
        (*reinterpret_cast<void (**)(void *, u32)>(vtable + 2))(old, 3);
    }
    *reinterpret_cast<void **>(self + 0x7c) = panel;
    InventoryMenu_RedrawRightSlotPanel(*reinterpret_cast<void **>(self + 0x7c));
    func_08092754(object, size);

    memory = __builtin_new(0x8c);
    void * navigation = InventoryMenu_InitializeNavigation(memory, object, 1);
    old = *reinterpret_cast<void **>(self + 0x8c);
    if (navigation != old && old != 0)
    {
        u8 * oldBytes = static_cast<u8 *>(old);
        *reinterpret_cast<void **>(oldBytes + 0x24) = vtable_unk_080E5A28;
        ResourceHandle_Release(oldBytes + 0x1c, *reinterpret_cast<u32 *>(oldBytes + 0x20));
        ResourceHandles_Destroy(oldBytes + 0x1c, 2);
        TileHandle_Release(oldBytes + 0x14, *reinterpret_cast<u32 *>(oldBytes + 0x18));
        TileHeapOwner_Destroy(oldBytes + 0x14, 2);
        __builtin_delete(old);
    }
    *reinterpret_cast<void **>(self + 0x8c) = navigation;

    memory = __builtin_new(0x88);
    void * cursor = InventoryMenu_InitializeCursor(memory, object);
    old = *reinterpret_cast<void **>(self + 0x90);
    if (cursor != old && old != 0)
    {
        u8 * oldBytes = static_cast<u8 *>(old);
        ResourceHandle_Release(oldBytes + 0x74, *reinterpret_cast<u32 *>(oldBytes + 0x78));
        ResourceHandles_Destroy(oldBytes + 0x74, 2);
        TileHandle_Release(oldBytes + 0x6c, *reinterpret_cast<u32 *>(oldBytes + 0x70));
        TileHeapOwner_Destroy(oldBytes + 0x6c, 2);
        *reinterpret_cast<void **>(oldBytes + 4) = vtable_unk_080E5A28;
        __builtin_delete(old);
    }
    *reinterpret_cast<void **>(self + 0x90) = cursor;

    void * nav = *reinterpret_cast<void **>(self + 0x8c);
    func_08092940(object, *reinterpret_cast<u32 *>(static_cast<u8 *>(nav) + 4));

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
    u32 confirmed = 0;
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

        nav = *reinterpret_cast<void **>(self + 0x8c);
        u32 selection = *reinterpret_cast<u32 *>(static_cast<u8 *>(nav) + 4);
        u32 state = *reinterpret_cast<u32 *>(self + 0x108);

        if (state == 0)
        {
            bool moved = true;
            if ((HardwareContext_GetRepeatedKeys(object) & 0x40) != 0)
            {
                MoveInventorySelectionDown(nav);
            }
            else if ((HardwareContext_GetRepeatedKeys(object) & 0x80) != 0)
            {
                InventoryMenu_MoveSelectionUp(nav);
            }
            else if ((HardwareContext_GetRepeatedKeys(object) & 0x10) != 0)
            {
                InventoryMenu_MoveSelectionRight(nav);
            }
            else if ((HardwareContext_GetRepeatedKeys(object) & 0x20) != 0)
            {
                InventoryMenu_MoveSelectionLeft(nav);
            }
            else if ((HardwareContext_GetRepeatedKeys(object) & 0x300) != 0)
            {
                InventoryMenu_SwitchSelectionPanel(*reinterpret_cast<void **>(self + 0x8c));
            }
            else
            {
                moved = false;
            }

            if (moved)
            {
                AudioPlayer_StartSong(self + 0xc, 0xcb);
            }
            else if ((HardwareContext_GetPressedKeys(object) & 1) != 0)
            {
                func_08092A70(object, *reinterpret_cast<u32 *>(static_cast<u8 *>(*reinterpret_cast<void **>(self + 0x8c)) + 4));
            }
            else if ((HardwareContext_GetPressedKeys(object) & 2) != 0)
            {
                SetMessageWindowTextOptions(self + 0x80, gUnk_08100460, 0, 0);
                SetMessageWindowPortrait(self + 0x80, 0x43);
                confirmed = 1;
                *reinterpret_cast<u32 *>(self + 0x108) = 2;
            }

            nav = *reinterpret_cast<void **>(self + 0x8c);
            if (selection != *reinterpret_cast<u32 *>(static_cast<u8 *>(nav) + 4))
            {
                func_08092940(object, *reinterpret_cast<u32 *>(static_cast<u8 *>(nav) + 4));
            }
        }
        else if (state == 1)
        {
            if (*reinterpret_cast<u32 *>(self + 0x88) != 3)
            {
                continue;
            }
            u32 choice = GetMessageWindowSelection(self + 0x80);
            if (choice == 1)
            {
                SetMessageWindowTextOptions(self + 0x80, gUnk_08100490, 0, 0);
                SetMessageWindowPortrait(self + 0x80, 0x43);
                func_08092CD0(object, *reinterpret_cast<u32 *>(static_cast<u8 *>(*reinterpret_cast<void **>(self + 0x8c)) + 4));
                confirmed = 1;
                *reinterpret_cast<u32 *>(self + 0x108) = 2;
            }
            else if (choice == 2)
            {
                SetMessageWindowTextOptions(self + 0x80, gUnk_081004BC, 0, 0);
                SetMessageWindowPortrait(self + 0x80, 0x43);
                *reinterpret_cast<u32 *>(self + 0x108) = 2;
            }
        }
        else if (state == 2)
        {
            if (*reinterpret_cast<u32 *>(self + 0x88) != 3)
            {
                continue;
            }
            ClearMessageWindowPortrait(self + 0x80);
            if (confirmed != 0)
            {
                if (*reinterpret_cast<u32 *>(fade) == 0)
                {
                    exiting = 1;
                    DisplayFade_StartOut(fade + 0xc, 0x889, 1, 1);
                    frameTasks = HardwareContext_GetFrameTasks(object);
                    (*reinterpret_cast<void (**)(void *, u8 *)>(*reinterpret_cast<void ***>(*reinterpret_cast<void **>(static_cast<u8 *>(frameTasks) + 8)) + 4))(frameTasks, fade);
                }
            }
            else
            {
                func_08092940(object, *reinterpret_cast<u32 *>(static_cast<u8 *>(*reinterpret_cast<void **>(self + 0x8c)) + 4));
            }
            *reinterpret_cast<u32 *>(self + 0x108) = 0;
        }
    }

    void ** vtable = *reinterpret_cast<void ***>(fade + 8);
    (*reinterpret_cast<void (**)(u8 *, u32)>(vtable + 3))(fade, 3);
}

#endif

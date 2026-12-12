#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_08082CEC runs the harvest-sprite hire and farm-service menu: picking
// the service, confirming the cost, consuming the required item and starting
// the NPC milestone event that performs the work.

EC void HardwareContext_ForceBlank(void *);
EC void HardwareContext_CommitFrame(void *);
EC void HardwareContext_UpdateKeys(void *);
EC u32 HardwareContext_GetPressedKeys(void *);
EC void *HardwareContext_GetDisplayRegisters(void *);
EC void *HardwareContext_GetFrameTasks(void *);
EC void InventoryMenu_InitializeDisplay(void *);
EC void InventoryMenu_UpdateInput(void *, u32);
EC void InventoryMenu_UpdateDisplay(void *);
EC void func_0808268C(void *);
EC void func_08082C14(void *, u32);
EC u32 func_08082C74(void *, u32);
EC u32 GetUpgradeLevel__C4Coop(void *);
EC u32 GetUpgradeLevel__C4Barn(void *);
EC u32 method_0800C5C4__C4Coop(void *);
EC u32 method_0800CF00__C4Barn(void *);
EC u32 method_0800CF08__C4Barn(void *);
EC void func_080CABA0(void *, void const *);
EC void func_080C8550(void *);
EC void func_0809ACC0(void *, u32);
EC void func_0800EB2C(void *, u32);
EC void func_0800EFB4(void *, u32);
EC void StartNpcMilestoneEvent(void *, u32, u32);
EC void SetMessageWindowPortrait(void *, u32);
EC void ClearMessageWindowPortrait(void *);
EC void ConfigureMessageWindowChoices(void *, void const *, void const *, u32, u32, u32, u32, u32);
EC u32 GetMessageWindowSelection(void *);
EC u8 IsEmpty__C9ToolStack(void const *);
EC u32 GetTool__C9ToolStack(void const *);
EC u32 GetId__C4Tool(u32);
EC u32 GetId__C7Article(u32);
EC u32 GetToolAt__8RucksackUi(void *, u32);
EC void *GetItemAt__8RucksackUi(void *, u32);
EC u32 GetSize__C8Rucksack(void *);
EC u32 GetFirstSlotWithArticle__C8RucksackUi(void *, u32);
EC void __12RucksackItem(void *);
EC u8 func_0800F190(void *);
EC u32 func_0800F204(void *);
EC u32 func_0800F258(void *);
EC void func_0800F390(void *);
EC void DisplayFade_Initialize(void *, void *);
EC void DisplayFade_StartIn(void *, u32, u32, u32);
EC void DisplayFade_StartOut(void *, u32, u32, u32);
EC void *__builtin_new(u32);

EC u8 gUnk_080FED8C[];
EC u8 gUnk_080FF15C[];
EC u8 gUnk_080FF178[];
EC u8 gUnk_080FF200[];
EC u8 gUnk_080FF228[];
EC u8 gUnk_080FF230[];
EC u8 gUnk_080FF240[];
EC u8 gUnk_080FF29C[];
EC u8 gDisplayFadeTaskVtable[];
EC u8 vtable_unk_080E5A28[];

EC SECTION(".text.f3_08082CEC") u32 func_08082CEC(void * object)
{
    u8 * self = static_cast<u8 *>(object);

    HardwareContext_ForceBlank(object);
    InventoryMenu_InitializeDisplay(object);

    // Build the available-service list.
    u32 * count = reinterpret_cast<u32 *>(self + 0x2a4);
    u8 * entries = self + 0x2a8;
    u8 * gameState = *reinterpret_cast<u8 **>(self + 8);

    u32 option = 0;
    for (;;)
    {
        u8 available = 0;
        switch (option)
        {
        case 0:
        case 7:
        case 8:
        case 9:
        case 0xa:
            available = 1;
            break;
        case 1:
            available = func_08082C74(object, 0x46) != 0;
            break;
        case 2:
            available = func_08082C74(object, 0x47) != 0;
            break;
        case 3:
            available = func_08082C74(object, 0x48) != 0;
            break;
        case 4:
            available = GetUpgradeLevel__C4Coop(gameState + 0x410) != 0 && method_0800C5C4__C4Coop(gameState + 0x410) == 0;
            break;
        case 5:
            available = GetUpgradeLevel__C4Barn(gameState + 0x5f0) != 0 && method_0800CF00__C4Barn(gameState + 0x5f0) == 0;
            break;
        case 6:
            available = GetUpgradeLevel__C4Barn(gameState + 0x5f0) != 0 && method_0800CF08__C4Barn(gameState + 0x5f0) == 0;
            break;
        }
        if (available && *count <= 0x27)
        {
            *reinterpret_cast<u32 *>(entries + *count * 4) = option;
            *count += 1;
        }
        option++;
        if (option > 0xa)
        {
            break;
        }
    }

    func_0808268C(object);
    func_08082C14(object, *reinterpret_cast<u32 *>(entries + *reinterpret_cast<u32 *>(self + 0x10) * 4));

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
    u32 result = 1;

    for (;;)
    {
        HardwareContext_CommitFrame(object);
        HardwareContext_UpdateKeys(object);

        if (*reinterpret_cast<u32 *>(fade) != 0)
        {
            InventoryMenu_UpdateDisplay(object);
            continue;
        }
        if (exiting != 0)
        {
            void ** vtable = *reinterpret_cast<void ***>(fade + 8);
            (*reinterpret_cast<void (**)(u8 *, u32)>(vtable + 3))(fade, 3);
            result = self[0x6a8] != 0 ? 2 : 1;
            break;
        }

        u32 * statePtr = reinterpret_cast<u32 *>(self + 0x6a4);
        u32 state = *statePtr;
        if (state > 0xc)
        {
            InventoryMenu_UpdateDisplay(object);
            continue;
        }

        u32 selection = *reinterpret_cast<u32 *>(self + 0x10);
        u32 selectedOption = *reinterpret_cast<u32 *>(entries + selection * 4);
        u32 const * descriptor = reinterpret_cast<u32 const *>(gUnk_080FED8C + selectedOption * 0x14);

        switch (state)
        {
        case 0:
        {
            if (*reinterpret_cast<u32 *>(self + 0x14) != selection)
            {
                func_08082C14(object, selectedOption);
            }
            if (self[0x6a1] != 0)
            {
                // Confirm: dispatch on the option value.
                if (selectedOption == 0)
                {
                    // plain service: pay and execute immediately
                    *statePtr = 1;
                }
                else if (selectedOption <= 3)
                {
                    *statePtr = 1;
                }
                else if (selectedOption <= 6)
                {
                    // sprite services: validate and configure the choice window
                    *statePtr = 8;
                }
                else
                {
                    *statePtr = 1;
                }
            }
            else if ((HardwareContext_GetPressedKeys(object) & 2) != 0)
            {
                if (self[0x6a8] != 0)
                {
                    func_080CABA0(object, gUnk_080FF15C);
                }
                else
                {
                    func_080CABA0(object, gUnk_080FF178);
                }
                SetMessageWindowPortrait(self + 0x348, 0xa8);
                *statePtr = 0xb;
            }
            *reinterpret_cast<u32 *>(self + 0x14) = selection;
            InventoryMenu_UpdateInput(object, *count);
            break;
        }
        case 1:
        {
            // Execute the service: pay the cost and trigger the milestone.
            func_0809ACC0(gameState + 0x1aa8, descriptor[2]);
            func_080C8550(object);
            if (IsEmpty__C9ToolStack(gameState + 0x1c34) != 0)
            {
                *statePtr = 2;
            }
            else
            {
                *statePtr = 2;
            }
            break;
        }
        case 2:
        case 3:
        {
            if (*reinterpret_cast<u32 *>(self + 0x350) == 3)
            {
                func_080CABA0(object, gUnk_080FF200);
                if (state == 2)
                {
                    SetMessageWindowPortrait(self + 0x348, 0xa8);
                }
                *statePtr = 7;
            }
            break;
        }
        case 4:
        {
            if (*reinterpret_cast<u32 *>(self + 0x350) == 3)
            {
                ClearMessageWindowPortrait(self + 0x348);
                *statePtr = 0;
                *reinterpret_cast<u32 *>(self + 0x14) = 0xffffffff;
            }
            break;
        }
        case 5:
        {
            if (*reinterpret_cast<u32 *>(self + 0x350) == 3)
            {
                ConfigureMessageWindowChoices(self + 0x348, gUnk_080FF228, gUnk_080FF230, 0, 0, 0, 0, 0);
                ClearMessageWindowPortrait(self + 0x348);
                *statePtr = 6;
            }
            break;
        }
        case 6:
        {
            if (*reinterpret_cast<u32 *>(self + 0x350) == 3)
            {
                u32 choice = GetMessageWindowSelection(self + 0x348);
                if (choice == 1)
                {
                    func_080CABA0(object, gUnk_080FF240);
                    SetMessageWindowPortrait(self + 0x348, 0xa8);
                    u32 milestoneBase = 0;
                    switch (selectedOption - 4)
                    {
                    case 0: milestoneBase = 0x23; break;
                    case 1: milestoneBase = 0x24; break;
                    case 2: milestoneBase = 0x25; break;
                    case 3: milestoneBase = 0x20; break;
                    case 4: milestoneBase = 0x21; break;
                    case 5: milestoneBase = 0x1f; break;
                    case 6: milestoneBase = 0x22; break;
                    }
                    StartNpcMilestoneEvent(gameState + 0x1dac, milestoneBase, *reinterpret_cast<u32 *>(self + 0x48e4));
                    *statePtr = 7;
                }
                else if (choice == 2)
                {
                    *statePtr = 4;
                }
            }
            break;
        }
        case 8:
        {
            // Validate the tool requirement before offering the service.
            if (*reinterpret_cast<u32 *>(self + 0x350) == 3)
            {
                u8 hasTool = 0;
                if (IsEmpty__C9ToolStack(gameState + 0x1c34) == 0)
                {
                    u8 toolBuf[4] = {};
                    *reinterpret_cast<u8 *>(toolBuf) = static_cast<u8>(GetTool__C9ToolStack(gameState + 0x1c34));
                    if (GetId__C4Tool(*reinterpret_cast<u8 *>(toolBuf)) > 0x2f)
                    {
                        hasTool = 1;
                    }
                }
                if (hasTool == 0)
                {
                    u32 slot = 0;
                    u32 size = GetSize__C8Rucksack(gameState + 0x1c38);
                    for (slot = 0; slot < size; slot++)
                    {
                        void * tool = reinterpret_cast<void *>(GetToolAt__8RucksackUi(gameState + 0x1c38, slot));
                        if (IsEmpty__C9ToolStack(tool) != 0)
                        {
                            continue;
                        }
                        u8 toolBuf[4] = {};
                        *reinterpret_cast<u8 *>(toolBuf) = static_cast<u8>(GetTool__C9ToolStack(tool));
                        if (GetId__C4Tool(*reinterpret_cast<u8 *>(toolBuf)) > 0x2f)
                        {
                            break;
                        }
                    }
                    if (slot != size)
                    {
                        hasTool = 1;
                    }
                }
                if (hasTool == 0)
                {
                    func_080CABA0(object, gUnk_080FF29C);
                    SetMessageWindowPortrait(self + 0x348, 0xa8);
                    *statePtr = 7;
                }
                else
                {
                    *statePtr = 9;
                }
            }
            break;
        }
        case 9:
        {
            // Hire execution: compute the milestone from sprite and duration.
            u32 sprite = *reinterpret_cast<u32 *>(self + 0x48d8) >> 3;
            u32 durationKind = *reinterpret_cast<u32 *>(self + 0x48dc) - 0x12;
            u32 duration = 0;
            if (durationKind == 1) duration = 1;
            else if (durationKind == 2) duration = 2;
            else if (durationKind == 3) duration = 3;
            else if (durationKind == 0xa) duration = 4;
            StartNpcMilestoneEvent(gameState + 0x1dac, sprite * 5 + duration + 1, *reinterpret_cast<u32 *>(self + 0x48e4));

            u32 teamSlot = 1;
            switch (sprite)
            {
            case 0: teamSlot = 1; break;
            case 1: teamSlot = 0; break;
            case 2: teamSlot = 2; break;
            case 3: teamSlot = 3; break;
            case 4: teamSlot = 4; break;
            case 5: teamSlot = 5; break;
            }
            if ((*reinterpret_cast<u32 *>(self + 0x48d8) & 7) == 0)
            {
                func_0800EB2C(gameState + 0x1bd8, teamSlot);
                func_0800EFB4(gameState + 0x1bd8, duration + 1);
            }
            *statePtr = 0xa;
            break;
        }
        case 0xa:
        {
            // Payment and consumption of the required item.
            u32 requiredArticle = *reinterpret_cast<u32 *>(self + 0x48dc);
            u32 consumeHeld = 0;
            if (func_0800F190(gameState + 0x1c2c) == 0 && func_0800F204(gameState + 0x1c2c) == 1)
            {
                u8 heldBuf[4] = {};
                *reinterpret_cast<u8 *>(heldBuf) = static_cast<u8>(func_0800F258(gameState + 0x1c2c));
                if (GetId__C7Article(*reinterpret_cast<u8 *>(heldBuf)) == requiredArticle)
                {
                    consumeHeld = 1;
                }
            }
            if (consumeHeld != 0)
            {
                func_0800F390(gameState + 0x1c2c);
            }
            else
            {
                u32 slot = GetFirstSlotWithArticle__C8RucksackUi(gameState + 0x1c38, requiredArticle);
                void * item = GetItemAt__8RucksackUi(gameState + 0x1c38, slot);
                u8 emptyItem[4] = {};
                __12RucksackItem(emptyItem);
                memcpy(item, emptyItem, 4);
            }
            func_0809ACC0(gameState + 0x1aa8, *reinterpret_cast<u32 *>(self + 0x48e0));
            func_080C8550(object);
            *statePtr = 0xb;
            break;
        }
        case 0xb:
        {
            if (*reinterpret_cast<u32 *>(self + 0x350) == 3 && *reinterpret_cast<u32 *>(fade) == 0)
            {
                exiting = 1;
                DisplayFade_StartOut(fade + 0xc, 0x889, 1, 1);
                frameTasks = HardwareContext_GetFrameTasks(object);
                (*reinterpret_cast<void (**)(void *, u8 *)>(*reinterpret_cast<void ***>(*reinterpret_cast<void **>(static_cast<u8 *>(frameTasks) + 8)) + 4))(frameTasks, fade);
            }
            break;
        }
        case 0xc:
        {
            exiting = 1;
            break;
        }
        }
        InventoryMenu_UpdateDisplay(object);
    }

    *reinterpret_cast<void **>(self + 0x5b4) = vtable_unk_080E5A28;
    return result;
}

#endif

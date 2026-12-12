#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_0807D218 runs the tool market purchase scene. The shop variant comes
// from gameState+0x11 bits 0-1 and decides the stock list: each variant
// offers fixed tool entries plus secret entries unlocked by shipping at
// least 100 of the milestone items. Tools are bought through the quantity
// selector, merging into the held tool stack when the hand already holds the
// same tool, then filling the rucksack, with overflow delivered to the tool
// chest.
//
// Object layout follows the scene family:
//   +0x10/+0x14 selection index and previous selection
//   +0x20      shelf row vector for the stock display
//   +0x2a4     options vector
//   +0x348     message window portrait object (via +0x70c row base)
//   +0x684     quantity selector
//   +0x6a1     input-enabled byte
//   +0x6a4     confirmation text buffer
//   +0x708     scene state

EC void HardwareContext_ForceBlank(void *);
EC void HardwareContext_CommitFrame(void *);
EC void HardwareContext_UpdateKeys(void *);
EC u32 HardwareContext_GetPressedKeys(void *);
EC void *HardwareContext_GetDisplayRegisters(void *);
EC void *HardwareContext_GetFrameTasks(void *);
EC void InventoryMenu_InitializeDisplay(void *);
EC void InventoryMenu_UpdateDisplay(void *);
EC void InventoryMenu_UpdateInput(void *, u32);
EC void InventoryMenu_OpenQuantitySelector(void *, u32, u32, u32);
EC void InventoryMenu_ClearQuantitySelector(void *);
EC void InventoryMenu_UpdateQuantitySelector(void *);
EC void *__builtin_new(u32);
EC void DisplayFade_Initialize(void *);
EC void DisplayFade_StartIn(void *, u32, u32, u32);
EC void DisplayFade_StartOut(void *, u32, u32, u32);
EC void func_08075C88(void *, u32);
EC void func_08075E24(void *, u32);
EC void func_0807D1DC(void *, u32);
EC void func_080CABA0(void *, void const *);
EC void func_080CABEC(void *, void const *);
EC void func_080C8550(void *);
EC void func_0809ACC0(void *, u32);
EC void func_0805E6CC(void *);
EC void func_0805E824(void *, void const *, u32);
EC void func_0805E860(void *, u32);
EC void SetMessageWindowPortrait(void *, u32);
EC void ClearMessageWindowPortrait(void *);
EC void FormatMessageInteger(u32, void *);
EC void DrawTallMessageNumber(void *, u32, u32, u32, u32);
EC void FillMessageTilemapRect(void *, u32, u32, u32, u32, u32);
EC u8 IsDisplayEnabled__C11ShippingBini(void const *, u32);
EC u32 GetAmountShipped__C11ShippingBini(void const *, u32);
EC u32 GetAvailableSpaceForTool__C8RucksackUi(void const *, u32);
EC u32 GetAmountOfTool__C8RucksackUi(void const *, u32);
EC u32 AddAmountOfTool__8RucksackUiUi(void *, u32, u32);
EC u32 GetAvailableSpaceFor__C9ToolChestUi(void const *, u32);
EC u32 GetAmountOf__C9ToolChestUi(void const *, u32);
EC u32 AddAmountOf__9ToolChestUiUi(void *, u32, u32);
EC u8 IsEmpty__C9ToolStack(void const *);
EC void GetTool__C9ToolStack(void *, void const *);
EC u32 GetAmount__C9ToolStack(void const *);
EC void AddAmount__9ToolStackUi(void *, u32);
EC u32 GetIconId__C4Tool(void const *);
EC u32 GetId__C4Tool(void const *);
EC u8 const *GetName__C4Tool(void const *);
EC void __4ToolUi(void *, u32);
EC void __9ToolStackG4ToolUi(void *, u32, u32);

EC u8 gDisplayFadeTaskVtable[];
EC u8 gUnk_080FDDD8[];
EC u8 gUnk_080FDE40[];
EC u8 gUnk_080FDE70[];
EC u8 gUnk_080FDE78[];
EC u8 gUnk_080FDEAC[];
EC u8 gUnk_080FDEC4[];
EC u8 gUnk_080FDEDC[];
EC u8 gUnk_080FDEF8[];
EC u8 gUnk_080FDF50[];
EC u8 gUnk_08117814[];
EC u8 gUnk_08117828[];

// Appends the NUL-terminated string at `text` to `buffer`, capped so the
// buffer stays within 0x63 bytes; mirrors the strlen+memcpy append idiom.
static SECTION(".text.f3_0807D218") void AppendToolPurchaseText(char * buffer, char const * text)
{
    u32 length = strlen(buffer);
    u32 room = 0x63 - length;
    if (room == 0)
    {
        return;
    }
    u32 copy = strlen(text);
    if (copy > room)
    {
        copy = room;
    }
    memcpy(buffer + length, text, copy);
    buffer[length + copy] = 0;
}

// Pushes one entry onto the options vector, capped at 0x27 entries.
static SECTION(".text.f3_0807D218") void PushToolShopOption(u32 * options, u32 entry)
{
    if (options[0] <= 0x27)
    {
        u32 * slot = options + 1 + options[0];
        if (slot != 0)
        {
            *slot = entry;
        }
    }
    options[0]++;
}

EC void SECTION(".text.f3_0807D218") func_0807D218(void * object)
{
    u8 * self = static_cast<u8 *>(object);
    u8 * gameState = *reinterpret_cast<u8 **>(self + 8);
    u8 * shippingBin = gameState + 0x54;
    u32 * options = reinterpret_cast<u32 *>(self + (0xa9 << 2));
    void * portraitWindow = self + 0x70c - 0x70c + (0xd2 << 2);
    u32 * confirmPhase = reinterpret_cast<u32 *>(self + (0xd4 << 2));
    void * quantity = self + 0x684;
    u32 * state = reinterpret_cast<u32 *>(self + (0xe1 << 3));

    HardwareContext_ForceBlank(object);
    InventoryMenu_InitializeDisplay(object);

    // Build the stock list for this shop variant.
    u32 variant = (*reinterpret_cast<u8 *>(gameState + 0x11) << 0x1e) >> 0x1e;
    if (variant == 0 || variant == 1 || variant == 2)
    {
        u32 fixedCount = variant == 0 ? 3 : 2;
        for (u32 entry = 0; entry < fixedCount; entry++)
        {
            PushToolShopOption(options, entry);
        }
        // Secret stock: one entry per milestone item shipped at least 100
        // times, plus a completion entry when all three are unlocked.
        u32 unlocked = 0;
        for (u32 item = 0; item < 3; item++)
        {
            if (IsDisplayEnabled__C11ShippingBini(shippingBin, item)
                && GetAmountShipped__C11ShippingBini(shippingBin, item) > 0x63)
            {
                unlocked++;
            }
        }
        if (unlocked == 3)
        {
            PushToolShopOption(options, fixedCount);
        }
    }

    // Build the shelf rows: tool icons and prices for each stock entry.
    u32 row = 0;
    for (u32 index = 0; index < options[0]; index++)
    {
        u32 entry = options[1 + index];
        u32 const * stockRow = reinterpret_cast<u32 const *>(gUnk_080FDDD8) + entry * 2;
        u8 tempTool[8];
        __4ToolUi(tempTool, stockRow[0]);
        func_0805E860(self + 0x4c - 0x4c, GetIconId__C4Tool(tempTool));
        DrawTallMessageNumber(*reinterpret_cast<void **>(*reinterpret_cast<u8 **>(self + 0x1c) + 0x18) , row * 0x40 + 0x32, stockRow[1], 0xa0, 0x20);
        FillMessageTilemapRect(*reinterpret_cast<void **>(*reinterpret_cast<u8 **>(self + 0x1c) + 0x18), 0x20, 2, 2, 0, 0x20);
        row += 2;
    }

    func_08075C88(*reinterpret_cast<void **>(self + 0x1c), *reinterpret_cast<short *>(self + 0xc));
    func_08075E24(*reinterpret_cast<void **>(self + 0x1c), static_cast<short>((row + 8) << 3));
    func_0807D1DC(object, *reinterpret_cast<u32 *>(self + 0x10));

    void * registers = HardwareContext_GetDisplayRegisters(object);
    *reinterpret_cast<u16 *>(static_cast<u8 *>(registers) + 0x50) = 0x3f;

    u32 * fade = static_cast<u32 *>(__builtin_new(0x10));
    fade[0] = 0;
    fade[1] = reinterpret_cast<u32>(HardwareContext_GetDisplayRegisters(object));
    fade[2] = reinterpret_cast<u32>(gDisplayFadeTaskVtable);
    DisplayFade_Initialize(fade + 3);
    DisplayFade_StartIn(fade + 3, 0x889, 1, 1);
    void * tasks = HardwareContext_GetFrameTasks(object);
    void ** tasksVtable = *reinterpret_cast<void ***>(reinterpret_cast<u8 *>(tasks) + 8);
    (*reinterpret_cast<void (**)(void *, u32 *)>(tasksVtable + 4))(tasks, fade);

    u32 exiting = 0;

    for (;;)
    {
        HardwareContext_CommitFrame(object);
        HardwareContext_UpdateKeys(object);

        i32 fadeActive = fade[0];
        if ((-fadeActive | fadeActive) < 0)
        {
            // Fade busy.
        }
        else if (exiting != 0)
        {
            break;
        }
        else if (*state <= 4)
        {
            switch (*state)
            {
            case 0:
            {
                if (*reinterpret_cast<u32 *>(self + 0x14) != *reinterpret_cast<u32 *>(self + 0x10))
                {
                    func_0807D1DC(object, *reinterpret_cast<u32 *>(self + 0x10));
                }

                if (*reinterpret_cast<u8 *>(self + 0x6a1) != 0)
                {
                    // Confirmed a selection.
                    u32 entry = *reinterpret_cast<u32 *>(
                        self + (0xaa << 2) + *reinterpret_cast<u32 *>(self + 0x10) * 4);
                    u32 const * stockRow = reinterpret_cast<u32 const *>(gUnk_080FDDD8) + entry * 2;
                    u32 tool = stockRow[0];
                    u32 price = stockRow[1];

                    // Space: rucksack room plus chest room, plus the held
                    // stack when it already holds the same tool.
                    u32 space = GetAvailableSpaceForTool__C8RucksackUi(gameState + 0x1c38, tool)
                              + GetAvailableSpaceFor__C9ToolChestUi(gameState + (0xe0 << 2), tool);
                    if (IsEmpty__C9ToolStack(gameState + 0x1c34))
                    {
                        space += 0x63;
                    }
                    else
                    {
                        u8 heldTool[4];
                        GetTool__C9ToolStack(heldTool, gameState + 0x1c34);
                        if (GetId__C4Tool(heldTool) == tool)
                        {
                            space = space + 0x63 - GetAmount__C9ToolStack(gameState + 0x1c34);
                        }
                    }

                    // Owned count for the confirmation text.
                    u32 owned = GetAmountOfTool__C8RucksackUi(gameState + 0x1c38, tool)
                              + GetAmountOf__C9ToolChestUi(gameState + (0xe0 << 2), tool);
                    if (!IsEmpty__C9ToolStack(gameState + 0x1c34))
                    {
                        u8 heldTool[4];
                        GetTool__C9ToolStack(heldTool, gameState + 0x1c34);
                        if (GetId__C4Tool(heldTool) == tool)
                        {
                            owned += GetAmount__C9ToolStack(gameState + 0x1c34);
                        }
                    }
                    char countText[16];
                    FormatMessageInteger(owned, countText);

                    u32 money = *reinterpret_cast<u32 *>(gameState + 0x1aa8);
                    if (money < price)
                    {
                        func_080CABA0(object, gUnk_080FDE78);
                        SetMessageWindowPortrait(portraitWindow, 0x90);
                        *state = 2;
                    }
                    else if (space == 0)
                    {
                        func_080CABA0(object, gUnk_080FDE40);
                        *state = 2;
                    }
                    else
                    {
                        InventoryMenu_OpenQuantitySelector(quantity, price, space, 5);
                        *state = 3;
                        u8 tempTool[8];
                        __4ToolUi(tempTool, tool);
                        char * text = reinterpret_cast<char *>(self + 0x6a4);
                        text[0] = 0;
                        AppendToolPurchaseText(text, reinterpret_cast<char const *>(GetName__C4Tool(tempTool)));
                        AppendToolPurchaseText(text, reinterpret_cast<char const *>(gUnk_080FDE70));
                        AppendToolPurchaseText(text, reinterpret_cast<char const *>(*reinterpret_cast<u8 **>(gUnk_08117828)));
                        AppendToolPurchaseText(text, countText);
                        AppendToolPurchaseText(text, reinterpret_cast<char const *>(*reinterpret_cast<u8 **>(gUnk_08117814)));
                        func_080CABEC(object, self + 0x6a4);
                    }
                }
                else if ((HardwareContext_GetPressedKeys(object) & 2) != 0)
                {
                    // Cancelled the menu.
                    func_080CABA0(object, gUnk_080FDEAC);
                    SetMessageWindowPortrait(portraitWindow, 0x8d);
                    *state = 4;
                }

                *reinterpret_cast<u32 *>(self + 0x14) = *reinterpret_cast<u32 *>(self + 0x10);
                InventoryMenu_UpdateInput(object, options[0]);
                break;
            }

            case 1:
                if (*confirmPhase == 3)
                {
                    func_080CABA0(object, gUnk_080FDEDC);
                    *state = 2;
                }
                break;

            case 2:
                if (*confirmPhase == 3)
                {
                    ClearMessageWindowPortrait(portraitWindow);
                    *state = 0;
                    *reinterpret_cast<u32 *>(self + 0x14) = 0xffffffff;
                }
                break;

            case 3:
                if ((HardwareContext_GetPressedKeys(object) & 1) != 0)
                {
                    // Confirmed the quantity: pay and deliver the tools.
                    u32 count = *reinterpret_cast<u32 *>(static_cast<u8 *>(quantity) + 0x14);
                    InventoryMenu_ClearQuantitySelector(quantity);
                    func_0807D1DC(object, *reinterpret_cast<u32 *>(self + 0x10));
                    u32 entry = *reinterpret_cast<u32 *>(
                        self + (0xaa << 2) + *reinterpret_cast<u32 *>(self + 0x10) * 4);
                    u32 const * stockRow = reinterpret_cast<u32 const *>(gUnk_080FDDD8) + entry * 2;
                    u32 tool = stockRow[0];
                    u32 price = stockRow[1];

                    func_0809ACC0(gameState + 0x1aa8, price * count);
                    func_080C8550(object);

                    // The held stack merges first when it holds this tool.
                    if (!IsEmpty__C9ToolStack(gameState + 0x1c34))
                    {
                        u8 heldTool[4];
                        GetTool__C9ToolStack(heldTool, gameState + 0x1c34);
                        if (GetId__C4Tool(heldTool) == tool && count != 0)
                        {
                            u32 room = 0x63 - GetAmount__C9ToolStack(gameState + 0x1c34);
                            u32 merge = count < room ? count : room;
                            AddAmount__9ToolStackUi(gameState + 0x1c34, merge);
                            count -= merge;
                        }
                    }
                    if (count != 0)
                    {
                        count = AddAmountOfTool__8RucksackUiUi(gameState + 0x1c38, tool, count);
                        if (count != 0)
                        {
                            AddAmountOf__9ToolChestUiUi(gameState + (0xe0 << 2), tool, count);
                            func_080CABA0(object, gUnk_080FDEF8);
                        }
                        else
                        {
                            func_080CABA0(object, gUnk_080FDF50);
                        }
                    }
                    else
                    {
                        func_080CABA0(object, gUnk_080FDF50);
                    }

                    SetMessageWindowPortrait(portraitWindow, 0x8e);
                    *state = 1;
                }
                else if ((HardwareContext_GetPressedKeys(object) & 2) != 0)
                {
                    InventoryMenu_ClearQuantitySelector(quantity);
                    func_0807D1DC(object, *reinterpret_cast<u32 *>(self + 0x10));
                    *state = 0;
                    *reinterpret_cast<u32 *>(self + 0x14) = 0xffffffff;
                }
                else if (*reinterpret_cast<u8 *>(static_cast<u8 *>(quantity) + 8) != 0)
                {
                    InventoryMenu_UpdateQuantitySelector(quantity);
                }
                break;

            case 4:
                if (*confirmPhase == 3)
                {
                    exiting = 1;
                    DisplayFade_StartOut(fade + 3, 0x889, 1, 1);
                    tasks = HardwareContext_GetFrameTasks(object);
                    tasksVtable = *reinterpret_cast<void ***>(reinterpret_cast<u8 *>(tasks) + 8);
                    (*reinterpret_cast<void (**)(void *, u32 *)>(tasksVtable + 4))(tasks, fade);
                }
                break;
            }
        }

        InventoryMenu_UpdateDisplay(object);
    }

    void ** removeVtable = *reinterpret_cast<void ***>(reinterpret_cast<u8 *>(tasks) + 8);
    (*reinterpret_cast<void (**)(void *, u32 *, u32)>(removeVtable + 3))(tasks, fade, 3);
}

#endif

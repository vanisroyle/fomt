#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_0807BEC8 runs the chicken coop trading scene: chicken feed bushels,
// chicken purchase and the sell-a-chicken entries. It is the coop sibling
// of the livestock trading scene func_08086A08; stock rows come from
// gUnk_080FD988 (stride 20 bytes). Feed is bought through the quantity
// selector; a purchased chicken is constructed with its name and inserted
// into the coop, after which the scene exits. Selling removes the chicken
// from the coop and pays out its price.
//
// Object layout follows the scene family:
//   +0x10/+0x14 selection index and previous selection
//   +0x2a4     options vector (0xa9 << 2)
//   +0x348     portrait message window (0xd2 << 2)
//   +0x350     message confirm phase (0xd4 << 2)
//   +0x684     quantity selector
//   +0x6a1     input-enabled byte
//   +0x6a4     scene state
//   +0x2234    sell-menu records region
//   +0x3ab4    confirm text buffer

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
EC void func_08075DB8(void *, u32);
EC u32 func_08075DD4(void *, u32);
EC u32 func_0807B188(void *);
EC void func_0807B920(void *, u32);
EC void func_080CABA0(void *, void const *);
EC void func_080CABEC(void *, void const *);
EC void func_080C8550(void *);
EC void func_0809ACC0(void *, u32);
EC void func_0809ABD8(void *, u32);
EC void SetMessageWindowPortrait(void *, u32);
EC void ClearMessageWindowPortrait(void *);
EC u32 GetMessageWindowSelection(void *);
EC void ConfigureMessageWindowPromptChoices(void *, void const *, void const *, u32, u32, u32);
EC void FormatMessageInteger(u32, void *);
EC void FillMessageTiles(u32, void *, u32, u32);
EC void DrawMessageTileStringWithColors(u32, void *, u32, u32, u32, u32, void const *, u32, u32);
EC void *HardwareContext_GetDmaQueue(void *);
EC void DmaCommand_InitializeCopy(void *, void *, void const *, void *, u32);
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
EC u32 GetId__C4Tool(void const *);
EC u8 const *GetName__C4Tool(void const *);
EC void __4ToolUi(void *, u32);
EC void __9ToolStackG4ToolUi(void *, u32, u32);
EC u32 GetStoredBushelCount__C4Coop(void const *);
EC void AddStoredBushels__4CoopUi(void *, u32);
EC u32 GetCapacity__C4Coop(void const *);
EC u32 GetIncubatorCapacity__C4Coop(void const *);
EC u32 CountChickens__C4Coop(void const *);
EC u32 Remove__4CoopUi(void *, u32);
EC void InsertChicken__4CoopRC7Chicken(void *, void const *);
EC void __7ChickenPCcRC13ActorLocationUiUi(void *, char const *, void const *, u32, u32);
EC void __7ArticleUi(void *, u32);
EC u8 const *GetName__C7Article(void const *);

EC u8 gDisplayFadeTaskVtable[];
EC u8 gUnk_080FD964[];
EC u8 gUnk_080FD988[];
EC u8 gUnk_080FDA7C[];
EC u8 gUnk_080FDAA8[];
EC u8 gUnk_080FDAD4[];
EC u8 gUnk_080FDADC[];
EC u8 gUnk_080FDB0C[];
EC u8 gUnk_080FDB38[];
EC u8 gUnk_080FDB6C[];
EC u8 gUnk_080FDB9C[];
EC u8 gUnk_080FDBE8[];
EC u8 gUnk_080FDBF8[];
EC u8 gUnk_080FDBFC[];
EC u8 gUnk_080FDC00[];
EC u8 gUnk_080FDC58[];
EC u8 gUnk_080FDCBC[];
EC u8 gUnk_080FDD04[];
EC u8 gUnk_080FDD1C[];
EC u8 gUnk_080FDD68[];
EC u8 gUnk_080FDD84[];
EC u8 gUnk_08117814[];
EC u8 gUnk_08117828[];

// Appends the NUL-terminated string at `text` to `buffer`, capped so the
// buffer stays within `cap` bytes; mirrors the strlen+memcpy append idiom.
static SECTION(".text.f3_0807BEC8") void AppendFeedPurchaseText(char * buffer, char const * text, u32 cap)
{
    u32 length = strlen(buffer);
    u32 room = cap - length;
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

// Pushes one entry onto an options vector, capped at 0x27 entries.
static SECTION(".text.f3_0807BEC8") void PushCoopShopOption(u32 * options, u32 entry)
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

EC void SECTION(".text.f3_0807BEC8") func_0807BEC8(void * object)
{
    u8 * self = static_cast<u8 *>(object);
    u8 * gameState = *reinterpret_cast<u8 **>(self + 8);
    u8 * money = gameState + 0x1aa8;
    u8 * rucksack = gameState + 0x1c38;
    u8 * hand = gameState + 0x1c34;
    u8 * toolChest = gameState + (0xe0 << 2);
    u8 * coop = gameState + (0x82 << 3);
    u32 * options = reinterpret_cast<u32 *>(self + (0xa9 << 2));
    void * portraitWindow = self + (0xd2 << 2);
    u32 * confirmPhase = reinterpret_cast<u32 *>(self + (0xd4 << 2));
    void * quantity = self + 0x684;
    u32 * state = reinterpret_cast<u32 *>(self + 0x6a4);
    char * purchaseText = reinterpret_cast<char *>(self + 0x3b34);
    char * sellText = reinterpret_cast<char *>(self + 0x3ab4);

    HardwareContext_ForceBlank(object);
    InventoryMenu_InitializeDisplay(object);

    // Fixed stock entries 0-3.
    for (u32 entry = 0; entry < 4; entry++)
    {
        PushCoopShopOption(options, entry);
    }

    // Render the visible stock rows from the shop table into the row tile
    // buffers and copy them to VRAM through the DMA queue.
    for (u32 row = 0; row <= 8; row++)
    {
        u32 const * stockRow = reinterpret_cast<u32 const *>(gUnk_080FD988) + row * 5;
        u32 rowBase = ((row * 3 * 0x40) + row) * 4 + (0xee << 3);
        FillMessageTiles(*reinterpret_cast<u32 *>(self + rowBase + 4), reinterpret_cast<void *>(self + rowBase), 0xc, 2);
        if (stockRow[3] != 0 && stockRow[3] != 2)
        {
            DrawMessageTileStringWithColors(*reinterpret_cast<u32 *>(self + rowBase + 4), reinterpret_cast<void *>(self + rowBase), 0xc, 2, 0, 1, 0, 0, 0);
        }
        void * queue = HardwareContext_GetDmaQueue(object);
        u32 vramOffset = (row * 3 + row) * 8 + 0xd0;
        u8 * vram = reinterpret_cast<u8 *>(0x06000000) + (vramOffset << 5);
        DmaCommand_InitializeCopy(queue, vram, self + rowBase + 0x774 - (0xee << 3), self + rowBase, 0xc0 << 2);
    }

    u32 scrollRows = func_0807B188(object);
    func_08075C88(*reinterpret_cast<void **>(self + 0x1c), *reinterpret_cast<short *>(self + 0xc));
    func_08075E24(*reinterpret_cast<void **>(self + 0x1c), static_cast<short>((scrollRows + 8) << 3));
    func_0807B920(object, options[1 + *reinterpret_cast<u32 *>(self + 0x10)]);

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
            continue;
        }
        if (exiting != 0)
        {
            void ** removeVtable = *reinterpret_cast<void ***>(reinterpret_cast<u8 *>(fade) + 8);
            (*reinterpret_cast<void (**)(void *, u32 *, u32)>(removeVtable + 3))(fade, fade, 3);
            return;
        }
        if (*state > 0xa)
        {
            continue;
        }

        u32 selection = *reinterpret_cast<u32 *>(self + 0x10);
        u32 const * stockRow = reinterpret_cast<u32 const *>(gUnk_080FD988) + options[1 + selection] * 5;

        switch (*state)
        {
        case 0:
        {
            // Main shop menu: redraw the chicken status panel when the
            // selection changed, then handle navigation input.
            if (*reinterpret_cast<u32 *>(self + 0x14) != selection)
            {
                func_0807B920(object, options[1 + selection]);
            }
            *reinterpret_cast<u32 *>(self + 0x14) = selection;
            InventoryMenu_UpdateInput(object, options[0]);
            if (self[0x6a1] == 0)
            {
                // Cancel: show the exit prompt, with a different line once
                // anything was bought during this visit.
                if ((HardwareContext_GetPressedKeys(object) & 2) != 0)
                {
                    if (self[0x6a3] != 0)
                    {
                        func_080CABA0(object, gUnk_080FDB9C);
                    }
                    else
                    {
                        func_080CABA0(object, gUnk_080FDAD4);
                    }
                    SetMessageWindowPortrait(portraitWindow, 0xb4);
                    *state = 9;
                    break;
                }
            }
            if (self[0x6a1] != 0)
            {
                break;
            }
            u32 kind = stockRow[4];
            if (kind == 0)
            {
                // Chicken feed: validate money and bushel storage, then
                // open the quantity selector capped by the free space.
                if (*reinterpret_cast<u32 *>(money) < stockRow[3])
                {
                    func_080CABA0(object, gUnk_080FDA7C);
                    SetMessageWindowPortrait(portraitWindow, 0xb4);
                    *state = 6;
                    break;
                }
                if (GetStoredBushelCount__C4Coop(coop) > 0x3e6)
                {
                    func_080CABA0(object, gUnk_080FDAA8);
                    *state = 6;
                    break;
                }
                u32 maxQuantity = 0x3e7 - GetStoredBushelCount__C4Coop(coop);
                char countText[16];
                FormatMessageInteger(GetStoredBushelCount__C4Coop(coop), countText);
                u8 article[8];
                __7ArticleUi(article, stockRow[0]);
                purchaseText[0] = 0;
                AppendFeedPurchaseText(purchaseText, reinterpret_cast<char const *>(GetName__C7Article(article)), 0x63);
                AppendFeedPurchaseText(purchaseText, reinterpret_cast<char const *>(gUnk_080FDADC), 0x63);
                AppendFeedPurchaseText(purchaseText, countText, 0x63);
                AppendFeedPurchaseText(purchaseText, reinterpret_cast<char const *>(gUnk_08117828), 0x63);
                AppendFeedPurchaseText(purchaseText, reinterpret_cast<char const *>(gUnk_08117814), 0x63);
                func_080CABEC(object, purchaseText);
                InventoryMenu_OpenQuantitySelector(quantity, 1, maxQuantity, 1);
                *state = 2;
            }
            else if (kind == 1)
            {
                // Chicken purchase: validate money and coop capacity
                // including the incubator slots.
                if (*reinterpret_cast<u32 *>(money) < stockRow[3])
                {
                    func_080CABA0(object, gUnk_080FDA7C);
                    SetMessageWindowPortrait(portraitWindow, 0xb4);
                    *state = 6;
                    break;
                }
                if (CountChickens__C4Coop(coop) >= GetCapacity__C4Coop(coop) + GetIncubatorCapacity__C4Coop(coop))
                {
                    func_080CABA0(object, gUnk_080FDB0C);
                    *state = 6;
                    break;
                }
                func_080CABA0(object, gUnk_080FDB38);
                SetMessageWindowPortrait(portraitWindow, 0xb4);
                *state = 8;
            }
            else if (kind == 2)
            {
                // Tool sale: validate money and storage space in the hand
                // stack, rucksack or tool chest.
                if (*reinterpret_cast<u32 *>(money) < stockRow[3])
                {
                    func_080CABA0(object, gUnk_080FDA7C);
                    SetMessageWindowPortrait(portraitWindow, 0xb4);
                    *state = 6;
                    break;
                }
                u8 tempTool[8];
                u32 space = GetAvailableSpaceForTool__C8RucksackUi(rucksack, stockRow[0]);
                if (!IsEmpty__C9ToolStack(hand))
                {
                    GetTool__C9ToolStack(tempTool, hand);
                    if (GetId__C4Tool(tempTool) == stockRow[0] && GetAmount__C9ToolStack(tempTool) < 0x63)
                    {
                        space += 0x63 - GetAmount__C9ToolStack(tempTool);
                    }
                }
                space += GetAvailableSpaceFor__C9ToolChestUi(toolChest, stockRow[0]);
                if (space == 0)
                {
                    func_080CABA0(object, gUnk_080FDB6C);
                    SetMessageWindowPortrait(portraitWindow, 0xb4);
                    *state = 6;
                    break;
                }
                __4ToolUi(tempTool, stockRow[0]);
                purchaseText[0] = 0;
                AppendFeedPurchaseText(purchaseText, reinterpret_cast<char const *>(GetName__C4Tool(tempTool)), 0x63);
                AppendFeedPurchaseText(purchaseText, reinterpret_cast<char const *>(gUnk_080FDADC), 0x63);
                AppendFeedPurchaseText(purchaseText, reinterpret_cast<char const *>(gUnk_08117828), 0x63);
                AppendFeedPurchaseText(purchaseText, reinterpret_cast<char const *>(gUnk_08117814), 0x63);
                func_080CABEC(object, purchaseText);
                InventoryMenu_OpenQuantitySelector(quantity, 1, space > 0x63 ? 0x63 : space, 1);
                *state = 2;
            }
            else if (kind == 3)
            {
                // Sell-a-chicken entry: switch to the sell submenu.
                *state = 1;
            }
            break;
        }
        case 1:
        {
            // Sell submenu: pick which chicken to sell, its price shown in
            // the confirmation prompt.
            if (*reinterpret_cast<u32 *>(self + 0x14) != selection)
            {
                func_0807B920(object, options[1 + selection]);
            }
            *reinterpret_cast<u32 *>(self + 0x14) = selection;
            InventoryMenu_UpdateInput(object, options[0]);
            if (self[0x6a1] == 0)
            {
                break;
            }
            sellText[0] = 0;
            char priceText[16];
            u32 * records = reinterpret_cast<u32 *>(self + 0x2234);
            FormatMessageInteger(records[selection * 2], priceText);
            AppendFeedPurchaseText(sellText, reinterpret_cast<char const *>(gUnk_080FDBE8), 0x7f);
            AppendFeedPurchaseText(sellText, priceText, 0x7f);
            AppendFeedPurchaseText(sellText, reinterpret_cast<char const *>(gUnk_080FDBF8), 0x7f);
            func_080CABEC(object, sellText);
            ConfigureMessageWindowPromptChoices(portraitWindow, gUnk_080FDBFC, gUnk_080FDBFC, 0, 0, 0);
            *state = 8;
            break;
        }
        case 2:
        {
            // Quantity-selector purchase execution for feed and tools.
            if ((HardwareContext_GetPressedKeys(object) & 2) != 0)
            {
                InventoryMenu_ClearQuantitySelector(quantity);
                *state = 0;
                break;
            }
            if ((HardwareContext_GetPressedKeys(object) & 1) == 0)
            {
                InventoryMenu_UpdateQuantitySelector(quantity);
                break;
            }
            u32 count = *reinterpret_cast<u32 *>(self + 0x684 + 0x1c);
            InventoryMenu_ClearQuantitySelector(quantity);
            func_0809ACC0(money, stockRow[3] * count);
            func_080C8550(object);
            self[0x6a3] = 1;
            if (stockRow[4] == 0)
            {
                AddStoredBushels__4CoopUi(coop, count);
                func_080CABA0(object, gUnk_080FDC00);
            }
            else
            {
                // Tool delivery: merge into the held stack when it already
                // holds the same tool, then the rucksack, then the chest.
                u32 remaining = count;
                if (!IsEmpty__C9ToolStack(hand))
                {
                    u8 handTool[8];
                    GetTool__C9ToolStack(handTool, hand);
                    if (GetId__C4Tool(handTool) == stockRow[0] && GetAmount__C9ToolStack(handTool) < 0x63)
                    {
                        u32 room = 0x63 - GetAmount__C9ToolStack(handTool);
                        u32 moved = remaining < room ? remaining : room;
                        AddAmount__9ToolStackUi(hand, moved);
                        remaining -= moved;
                    }
                }
                if (remaining != 0)
                {
                    u32 moved = AddAmountOfTool__8RucksackUiUi(rucksack, stockRow[0], remaining);
                    remaining -= moved;
                }
                if (remaining != 0)
                {
                    u32 moved = AddAmountOf__9ToolChestUiUi(toolChest, stockRow[0], remaining);
                    remaining -= moved;
                    if (moved != 0)
                    {
                        func_080CABA0(object, gUnk_080FDC58);
                    }
                }
                if (remaining == count)
                {
                    func_080CABA0(object, gUnk_080FDCBC);
                }
                func_080CABA0(object, gUnk_080FDD04);
            }
            SetMessageWindowPortrait(portraitWindow, 0xb4);
            *state = 7;
            break;
        }
        case 3:
        {
            // Chicken purchase: charge the price, construct the chicken
            // with its name and birth location, insert it into the coop,
            // then leave the shop.
            func_0809ACC0(money, stockRow[3]);
            func_080C8550(object);
            self[0x6a3] = 1;
            u8 animal[0x40];
            u8 location[0x10];
            __7ChickenPCcRC13ActorLocationUiUi(animal, reinterpret_cast<char const *>(gUnk_080FD964), location, 0, 0);
            InsertChicken__4CoopRC7Chicken(coop, animal);
            DisplayFade_StartOut(fade + 3, 0x889, 1, 1);
            exiting = 1;
            break;
        }
        case 4:
            func_080CABA0(object, gUnk_080FDD1C);
            SetMessageWindowPortrait(portraitWindow, 0xb4);
            *state = 8;
            break;
        case 5:
            func_080CABA0(object, gUnk_080FDD68);
            SetMessageWindowPortrait(portraitWindow, 0xb4);
            *state = 8;
            break;
        case 6:
            // Error/message display: wait for the confirmation phase.
            if (*confirmPhase == 3)
            {
                ClearMessageWindowPortrait(portraitWindow);
                *state = 0;
            }
            break;
        case 7:
        {
            // Post-purchase menu refresh: reposition the scroll window and
            // show the follow-up line.
            if (*confirmPhase == 3)
            {
                func_08075DD4(*reinterpret_cast<void **>(self + 0x1c), *reinterpret_cast<short *>(self + 0xc));
                u32 rows = func_0807B188(object);
                func_08075DB8(*reinterpret_cast<void **>(self + 0x1c), rows);
                func_08075E24(*reinterpret_cast<void **>(self + 0x1c), static_cast<short>((rows + 8) << 3));
                ClearMessageWindowPortrait(portraitWindow);
                *state = 0;
            }
            break;
        }
        case 8:
        {
            // Sell confirmation: on confirm, pay out the chicken's price
            // and remove it from the coop.
            if (*confirmPhase == 3)
            {
                u32 choice = GetMessageWindowSelection(portraitWindow);
                if (choice == 1)
                {
                    u32 * records = reinterpret_cast<u32 *>(self + 0x2234);
                    func_0809ABD8(money, records[selection * 2]);
                    func_080C8550(object);
                    Remove__4CoopUi(coop, records[selection * 2 + 1]);
                    func_080CABA0(object, gUnk_080FDD84);
                }
                else
                {
                    func_080CABA0(object, gUnk_080FDD68);
                }
                ClearMessageWindowPortrait(portraitWindow);
                *state = 7;
            }
            break;
        }
        case 9:
            // Exit confirmation accepted: fade out and finish.
            if (*confirmPhase == 3)
            {
                DisplayFade_StartOut(fade + 3, 0x889, 1, 1);
                exiting = 1;
            }
            break;
        case 10:
            exiting = 1;
            break;
        default:
            break;
        }

        InventoryMenu_UpdateDisplay(object);
    }
}

#endif

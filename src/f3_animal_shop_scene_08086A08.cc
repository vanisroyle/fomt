#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_08086A08 runs the livestock trading scene. The main menu offers
// fodder bushels, barn animals (cow/sheep), the animal tool sale and the
// sell-animal entries; the stock rows come from gUnk_080FFB90 (stride 20
// bytes, last word the entry kind: 0 fodder, 1 barn animal, 2 tool,
// 3 other animal). Fodder and tools are bought through the quantity
// selector; animals are constructed with a name and inserted into the
// barn, after which the scene exits. Selling removes the animal from the
// barn and pays out its price.
//
// Object layout:
//   +0x10/+0x14 selection index and previous selection
//   +0x2a4     options vector (0xa9 << 2)
//   +0x348     portrait message window (0xd2 << 2)
//   +0x350     message confirm phase (0xd4 << 2)
//   +0x684     quantity selector
//   +0x6a1     input-enabled byte
//   +0x6a4     scene state
//   +0x6a8     purchased-this-visit byte (0xd5 << 3)
//   +0x72c     sell-menu options vector, records stride 8 at +0x730
//   +0x3ab4    sell confirm text buffer (cap 0x7f)
//   +0x3b34    purchase confirm text buffer (cap 0x63)

EC void HardwareContext_ForceBlank(void *);
EC void HardwareContext_CommitFrame(void *);
EC void HardwareContext_UpdateKeys(void *);
EC u32 HardwareContext_GetPressedKeys(void *);
EC void *HardwareContext_GetDisplayRegisters(void *);
EC void *HardwareContext_GetFrameTasks(void *);
EC void *HardwareContext_GetDmaQueue(void *);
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
EC u32 func_08085640(void *);
EC void func_08085F08(void *, u32);
EC void func_080869A0(void *, u32);
EC void func_080CABA0(void *, void const *);
EC void func_080CABEC(void *, void const *);
EC void func_080C8550(void *);
EC void func_0809ACC0(void *, u32);
EC void func_0809ABD8(void *, u32);
EC void SetMessageWindowPortrait(void *, u32);
EC void ClearMessageWindowPortrait(void *);
EC u32 GetMessageWindowSelection(void *);
EC void FormatMessageInteger(u32, void *);
EC void FillMessageTiles(u32, void *, u32, u32);
EC void DrawMessageTileStringWithColors(u32, void *, u32, u32, u32, u32, void const *, u32, u32);
EC void DmaCommand_InitializeCopy(void *, void *, void const *, void *, u32);
EC u32 GetFirstSlotWithTool__C8RucksackUi(void const *, u32);
EC u32 GetFirstSlotWith__C9ToolChestUi(void const *, u32);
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
EC u32 GetStoredBushelCount__C4Barn(void const *);
EC void AddStoredBushels__4BarnUi(void *, u32);
EC u32 GetCapacity__C4Barn(void const *);
EC u32 CountBarnAnimals__C4Barn(void const *);
EC u32 Remove__4BarnUi(void *, u32);
EC void InsertCow__4BarnRC3Cow(void *, void const *);
EC void InsertSheep__4BarnRC5Sheep(void *, void const *);
EC void __3CowPCcRC13ActorLocationUiUi(void *, char const *, void const *, u32, u32);
EC void __5SheepPCcRC13ActorLocationUiUi(void *, char const *, void const *, u32, u32);
EC u8 const *GetName__C4Farm(void const *);
EC void method_0800D058__C4Barn(void *, u32);
EC void __7ArticleUi(void *, u32);
EC u8 const *GetName__C7Article(void const *);

EC u8 gDisplayFadeTaskVtable[];
EC u8 gUnk_080FFB60[];
EC u8 gUnk_080FFB90[];
EC u8 gUnk_080FFD3C[];
EC u8 gUnk_080FFD5C[];
EC u8 gUnk_080FFD90[];
EC u8 gUnk_080FFD98[];
EC u8 gUnk_080FFDBC[];
EC u8 gUnk_080FFDD4[];
EC u8 gUnk_080FFE50[];
EC u8 gUnk_080FFE88[];
EC u8 gUnk_080FFE9C[];
EC u8 gUnk_080FFEA8[];
EC u8 gUnk_080FFEAC[];
EC u8 gUnk_080FFEB0[];
EC u8 gUnk_080FFEB4[];
EC u8 gUnk_080FFEEC[];
EC u8 gUnk_080FFF38[];
EC u8 gUnk_080FFF84[];
EC u8 gUnk_080FFF94[];
EC u8 gUnk_080FFFC4[];
EC u8 gUnk_080FFFE8[];
EC u8 gUnk_080FFFFC[];
EC u8 gUnk_08117814[];
EC u8 gUnk_08117828[];

// Appends the NUL-terminated string at `text` to `buffer`, capped so the
// buffer stays within `cap` bytes; mirrors the strlen+memcpy append idiom.
static SECTION(".text.f3_08086A08") void AppendPurchaseText(char * buffer, char const * text, u32 cap)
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
static SECTION(".text.f3_08086A08") void PushShopOption(u32 * options, u32 entry)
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

EC void SECTION(".text.f3_08086A08") func_08086A08(void * object)
{
    u8 * self = static_cast<u8 *>(object);
    u8 * gameState = *reinterpret_cast<u8 **>(self + 8);
    u8 * money = gameState + 0x1aa8;
    u8 * rucksack = gameState + 0x1c38;
    u8 * hand = gameState + 0x1c34;
    u8 * toolChest = gameState + (0xe0 << 2);
    u8 * barn = gameState + (0xbe << 3);
    u32 * options = reinterpret_cast<u32 *>(self + (0xa9 << 2));
    void * portraitWindow = self + (0xd2 << 2);
    u32 * confirmPhase = reinterpret_cast<u32 *>(self + (0xd4 << 2));
    void * quantity = self + 0x684;
    u32 * state = reinterpret_cast<u32 *>(self + 0x6a4);
    char * purchaseText = reinterpret_cast<char *>(self + 0x3b34);
    char * sellText = reinterpret_cast<char *>(self + 0x3ab4);

    HardwareContext_ForceBlank(object);
    InventoryMenu_InitializeDisplay(object);

    // Fixed stock entries 0-5, the animal tool at entry 6 when the player
    // does not own it anywhere, then the fixed trailing entries.
    for (u32 entry = 0; entry < 6; entry++)
    {
        PushShopOption(options, entry);
    }
    u8 tempTool[8];
    u32 hasTool = 0;
    if (GetFirstSlotWithTool__C8RucksackUi(rucksack, 0x49) != 0xffffffff)
    {
        hasTool = 1;
    }
    if (!IsEmpty__C9ToolStack(hand))
    {
        GetTool__C9ToolStack(tempTool, hand);
        if (GetId__C4Tool(tempTool) == 0x49)
        {
            hasTool = 1;
        }
    }
    if (GetFirstSlotWith__C9ToolChestUi(toolChest, 0x49) != 0xffffffff)
    {
        hasTool = 1;
    }
    if (!hasTool)
    {
        PushShopOption(options, 6);
    }
    PushShopOption(options, 7);
    PushShopOption(options, 8);

    // Render the nine visible stock rows from the shop table into the row
    // tile buffers and copy them to VRAM through the DMA queue.
    for (u32 row = 0; row <= 8; row++)
    {
        u32 const * stockRow = reinterpret_cast<u32 const *>(gUnk_080FFB90) + row * 5;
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

    // Clear the per-option flag bytes.
    for (i32 i = 0xf; i >= 0; i--)
    {
        self[0x4354 - i * 0x84] = 0;
    }

    u32 scrollRows = func_08085640(object);
    func_08075C88(*reinterpret_cast<void **>(self + 0x1c), *reinterpret_cast<short *>(self + 0xc));
    func_08075E24(*reinterpret_cast<void **>(self + 0x1c), static_cast<short>((scrollRows + 8) << 3));
    func_08085F08(object, options[1 + *reinterpret_cast<u32 *>(self + 0x10)]);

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
        if (*state > 0xc)
        {
            continue;
        }

        u32 selection = *reinterpret_cast<u32 *>(self + 0x10);
        u32 const * stockRow = reinterpret_cast<u32 const *>(gUnk_080FFB90) + options[1 + selection] * 5;

        switch (*state)
        {
        case 0:
        {
            // Main shop menu: redraw the animal status panel when the
            // selection changed, then handle navigation input.
            if (*reinterpret_cast<u32 *>(self + 0x14) != selection)
            {
                func_08085F08(object, options[1 + selection]);
            }
            *reinterpret_cast<u32 *>(self + 0x14) = selection;
            InventoryMenu_UpdateInput(object, options[0]);
            if (self[0x6a1] == 0)
            {
                // Cancel: show the exit prompt, with a different line once
                // anything was bought during this visit.
                if ((HardwareContext_GetPressedKeys(object) & 2) != 0)
                {
                    if (self[0xd5 << 3] != 0)
                    {
                        func_080CABA0(object, gUnk_080FFE50);
                    }
                    else
                    {
                        func_080CABA0(object, gUnk_080FFE88);
                    }
                    SetMessageWindowPortrait(portraitWindow, 0xb4);
                    *state = 0xb;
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
                // Fodder bushels: validate money and bushel storage, then
                // open the quantity selector capped by the free space.
                if (*reinterpret_cast<u32 *>(money) < stockRow[3])
                {
                    func_080CABA0(object, gUnk_080FFD3C);
                    SetMessageWindowPortrait(portraitWindow, 0xb4);
                    *state = 8;
                    break;
                }
                if (GetStoredBushelCount__C4Barn(barn) > 0x3e6)
                {
                    func_080CABA0(object, gUnk_080FFD5C);
                    *state = 8;
                    break;
                }
                u32 maxQuantity = 0x3e7 - GetStoredBushelCount__C4Barn(barn);
                char countText[16];
                FormatMessageInteger(GetStoredBushelCount__C4Barn(barn), countText);
                u8 article[8];
                __7ArticleUi(article, stockRow[0]);
                purchaseText[0] = 0;
                AppendPurchaseText(purchaseText, reinterpret_cast<char const *>(GetName__C7Article(article)), 0x63);
                AppendPurchaseText(purchaseText, reinterpret_cast<char const *>(gUnk_080FFD90), 0x63);
                AppendPurchaseText(purchaseText, countText, 0x63);
                AppendPurchaseText(purchaseText, reinterpret_cast<char const *>(gUnk_08117828), 0x63);
                AppendPurchaseText(purchaseText, reinterpret_cast<char const *>(gUnk_08117814), 0x63);
                func_080CABEC(object, purchaseText);
                InventoryMenu_OpenQuantitySelector(quantity, 1, maxQuantity, 1);
                *state = 2;
            }
            else if (kind == 1)
            {
                // Barn animal: validate money and barn capacity.
                if (*reinterpret_cast<u32 *>(money) < stockRow[3])
                {
                    func_080CABA0(object, gUnk_080FFD3C);
                    SetMessageWindowPortrait(portraitWindow, 0xb4);
                    *state = 8;
                    break;
                }
                if (CountBarnAnimals__C4Barn(barn) >= GetCapacity__C4Barn(barn))
                {
                    func_080CABA0(object, gUnk_080FFDBC);
                    *state = 8;
                    break;
                }
                func_080869A0(object, selection);
                func_080CABA0(object, gUnk_080FFDD4);
                SetMessageWindowPortrait(portraitWindow, 0xb4);
                *state = 10;
            }
            else if (kind == 2)
            {
                // Animal tool sale: validate money and storage space in the
                // hand stack, rucksack or tool chest.
                if (*reinterpret_cast<u32 *>(money) < stockRow[3])
                {
                    func_080CABA0(object, gUnk_080FFD3C);
                    SetMessageWindowPortrait(portraitWindow, 0xb4);
                    *state = 8;
                    break;
                }
                u32 space = GetAvailableSpaceForTool__C8RucksackUi(rucksack, 0x4a);
                if (!IsEmpty__C9ToolStack(hand))
                {
                    GetTool__C9ToolStack(tempTool, hand);
                    if (GetId__C4Tool(tempTool) == 0x4a && GetAmount__C9ToolStack(tempTool) < 0x63)
                    {
                        space += 0x63 - GetAmount__C9ToolStack(tempTool);
                    }
                }
                space += GetAvailableSpaceFor__C9ToolChestUi(toolChest, 0x4a);
                if (space == 0)
                {
                    func_080CABA0(object, gUnk_080FFD98);
                    SetMessageWindowPortrait(portraitWindow, 0xb4);
                    *state = 8;
                    break;
                }
                FormatMessageInteger(stockRow[3], purchaseText + strlen(purchaseText));
                __4ToolUi(tempTool, stockRow[0]);
                purchaseText[0] = 0;
                AppendPurchaseText(purchaseText, reinterpret_cast<char const *>(GetName__C4Tool(tempTool)), 0x63);
                AppendPurchaseText(purchaseText, reinterpret_cast<char const *>(gUnk_080FFD90), 0x63);
                AppendPurchaseText(purchaseText, reinterpret_cast<char const *>(gUnk_08117828), 0x63);
                AppendPurchaseText(purchaseText, reinterpret_cast<char const *>(gUnk_08117814), 0x63);
                func_080CABEC(object, purchaseText);
                InventoryMenu_OpenQuantitySelector(quantity, 1, space > 0x63 ? 0x63 : space, 1);
                *state = 2;
            }
            else if (kind == 3)
            {
                method_0800D058__C4Barn(barn, self[0x724]);
                *state = 10;
            }
            break;
        }
        case 1:
        {
            // Sell-menu: which animal to sell, with its price in the
            // confirmation text.
            if (*reinterpret_cast<u32 *>(self + 0x14) != selection)
            {
                func_08085F08(object, *reinterpret_cast<u32 *>(self + (0xe6 << 3) + selection * 4));
            }
            *reinterpret_cast<u32 *>(self + 0x14) = selection;
            InventoryMenu_UpdateInput(object, *reinterpret_cast<u32 *>(self + 0x72c));
            if (self[0x6a1] == 0)
            {
                break;
            }
            sellText[0] = 0;
            char priceText[16];
            u32 * records = reinterpret_cast<u32 *>(self + (0xd6 << 3));
            FormatMessageInteger(records[selection * 2], priceText);
            AppendPurchaseText(sellText, reinterpret_cast<char const *>(gUnk_080FFE9C), 0x7f);
            AppendPurchaseText(sellText, priceText, 0x7f);
            AppendPurchaseText(sellText, reinterpret_cast<char const *>(gUnk_080FFEA8), 0x7f);
            func_080CABA0(object, gUnk_080FFEAC);
            func_080CABEC(object, gUnk_080FFEB0);
            *state = 10;
            break;
        }
        case 2:
        {
            // Quantity-selector purchase execution for fodder and tools.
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
            self[0xd5 << 3] = 1;
            if (stockRow[4] == 0)
            {
                AddStoredBushels__4BarnUi(barn, count);
                func_080CABA0(object, gUnk_080FFEB4);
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
                        func_080CABA0(object, gUnk_080FFEEC);
                    }
                }
                if (remaining == count)
                {
                    func_080CABA0(object, gUnk_080FFF38);
                }
                func_080CABA0(object, gUnk_080FFF84);
            }
            SetMessageWindowPortrait(portraitWindow, 0xb4);
            *state = 9;
            break;
        }
        case 3:
        {
            // Tool purchase into the hand: place the tool stack in the
            // hand when empty, otherwise deliver through the overflow
            // cascade, then charge the price.
            if (!IsEmpty__C9ToolStack(hand))
            {
                if (GetAvailableSpaceForTool__C8RucksackUi(rucksack, stockRow[0]) != 0)
                {
                    AddAmountOfTool__8RucksackUiUi(rucksack, stockRow[0], 1);
                    func_080CABA0(object, gUnk_080FFEEC);
                }
                else if (GetAvailableSpaceFor__C9ToolChestUi(toolChest, stockRow[0]) != 0)
                {
                    AddAmountOf__9ToolChestUiUi(toolChest, stockRow[0], 1);
                    func_080CABA0(object, gUnk_080FFEEC);
                }
                else
                {
                    func_080CABA0(object, gUnk_080FFD98);
                    SetMessageWindowPortrait(portraitWindow, 0xb4);
                    *state = 8;
                    break;
                }
            }
            else
            {
                u8 newTool[8];
                __4ToolUi(newTool, stockRow[0]);
                __9ToolStackG4ToolUi(hand, stockRow[0], 1);
                memcpy(hand, newTool, 4);
            }
            func_0809ACC0(money, stockRow[3]);
            func_080C8550(object);
            self[0xd5 << 3] = 1;
            func_080CABA0(object, gUnk_080FFF84);
            SetMessageWindowPortrait(portraitWindow, 0xb4);
            *state = 9;
            break;
        }
        case 4:
        {
            // Animal purchase: charge the price, construct the animal with
            // its name and birth location, insert it into the barn, then
            // leave the shop.
            func_0809ACC0(money, stockRow[3]);
            func_080C8550(object);
            self[0xd5 << 3] = 1;
            u8 animal[0x40];
            u8 location[0x10];
            if (stockRow[0] == 0)
            {
                __3CowPCcRC13ActorLocationUiUi(animal, reinterpret_cast<char const *>(gUnk_080FFB60), location, 0, 0);
                InsertCow__4BarnRC3Cow(barn, animal);
            }
            else
            {
                __5SheepPCcRC13ActorLocationUiUi(animal, reinterpret_cast<char const *>(gUnk_080FFB60), location, 0, 0);
                InsertSheep__4BarnRC5Sheep(barn, animal);
            }
            *reinterpret_cast<u32 *>(self + 0x43d8) = 0;
            DisplayFade_StartOut(fade + 3, 0x889, 1, 1);
            exiting = 1;
            break;
        }
        case 5:
        case 6:
            func_080CABA0(object, gUnk_080FFF94);
            SetMessageWindowPortrait(portraitWindow, 0xb4);
            *state = 10;
            break;
        case 7:
            func_080CABA0(object, gUnk_080FFFC4);
            SetMessageWindowPortrait(portraitWindow, 0xb4);
            *state = 10;
            break;
        case 8:
            // Error/message display: wait for the confirmation phase.
            if (*confirmPhase == 3)
            {
                ClearMessageWindowPortrait(portraitWindow);
                *state = 0;
            }
            break;
        case 9:
        {
            // Post-purchase menu refresh: reposition the scroll window and
            // show the follow-up line.
            if (*confirmPhase == 3)
            {
                func_08075DD4(*reinterpret_cast<void **>(self + 0x1c), *reinterpret_cast<short *>(self + 0xc));
                u32 rows = func_08085640(object);
                func_08075DB8(*reinterpret_cast<void **>(self + 0x1c), rows);
                func_08075E24(*reinterpret_cast<void **>(self + 0x1c), static_cast<short>((rows + 8) << 3));
                ClearMessageWindowPortrait(portraitWindow);
                *state = 0;
            }
            break;
        }
        case 10:
        {
            // Confirmation handling for the sell flow: on confirm, pay out
            // the animal's price and remove it from the barn.
            if (*confirmPhase == 3)
            {
                u32 choice = GetMessageWindowSelection(portraitWindow);
                if (choice == 1)
                {
                    u32 * records = reinterpret_cast<u32 *>(self + (0xd6 << 3));
                    func_0809ABD8(money, records[selection * 2]);
                    func_080C8550(object);
                    Remove__4BarnUi(barn, records[selection * 2 + 1]);
                    GetName__C4Farm(gameState + 0x1f4);
                    func_080CABA0(object, gUnk_080FFFE8);
                }
                else
                {
                    func_080CABA0(object, gUnk_080FFFFC);
                }
                *reinterpret_cast<u32 *>(self + 0x6ac) = choice;
                ClearMessageWindowPortrait(portraitWindow);
                *state = 9;
            }
            break;
        }
        case 11:
            // Exit confirmation accepted: fade out and finish.
            if (*confirmPhase == 3)
            {
                DisplayFade_StartOut(fade + 3, 0x889, 1, 1);
                exiting = 1;
            }
            break;
        case 12:
            *reinterpret_cast<u32 *>(self + 0x43dc) = 0;
            exiting = 1;
            break;
        default:
            break;
        }

        InventoryMenu_UpdateDisplay(object);
    }
}

#endif

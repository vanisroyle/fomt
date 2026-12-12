#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_0808114C runs the mail-order purchase scene. The menu lists the
// weekly article offers (indices 0-9, gated by NPC interaction state), the
// record player (0xa, only while the farmhouse does not own one) and the
// fixed articles 0xb-0xe. Buying single items pays the table price at once
// and delivers to the hand, rucksack or shelf; stackable articles go through
// the quantity selector and the payment is quantity times the unit price.
//
// Object layout:
//   +0x10   selection index, +0x14 previous selection
//   +0x2a4  options vector (count, then entries)
//   +0x348  message window portrait object
//   +0x350  message window confirmation phase
//   +0x684  quantity selector
//   +0x6a1  input-enabled byte
//   +0x6a4  scene state
//   +0x6a8  purchased-this-visit flag byte
//   +0x6ac  confirmation text buffer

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
EC bool IsNpcInteractionAvailable(void const *, u32);
EC void func_08080E68(void *);
EC void func_08081108(void *, u32);
EC void func_080CABA0(void *, void const *);
EC void func_080CABEC(void *, void const *);
EC void func_080C8550(void *);
EC void func_0809ACC0(void *, u32);
EC u8 func_0800F190(void *);
EC u32 func_0800F204(void *);
EC u32 func_0800F258(void *);
EC void func_0800F3E8(void *, u32);
EC void SetMessageWindowPortrait(void *, u32);
EC void ClearMessageWindowPortrait(void *);
EC void FormatMessageInteger(u32, void *);
EC u32 GetRecordPlayer__9FarmHouse(void const *);
EC void AddRecordPlayer__9FarmHouse(void *);
EC void *GetShelf__9FarmHouse(void const *);
EC u32 GetAmountOf__C5ShelfUi(void const *, u32);
EC u32 GetAvailableSpaceFor__C5ShelfUi(void const *, u32);
EC u32 AddAmountOf__5ShelfUiUi(void *, u32, u32);
EC u32 GetEmptyItemSlotCount__C8Rucksack(void const *);
EC u32 GetAmountOfArticles__C8RucksackUi(void const *, u32);
EC u32 AddAmountOfArticle__8RucksackUiUi(void *, u32, u32);
EC u32 GetId__C7Article(void const *);
EC u8 const *GetName__C7Article(void const *);
EC void __7ArticleUi(void *, u32);

EC u8 gDisplayFadeTaskVtable[];
EC u8 gUnk_080FE8FC[];
EC u8 gUnk_080FE988[];
EC u8 gUnk_080FE9A8[];
EC u8 gUnk_080FE9CC[];
EC u8 gUnk_080FE9D4[];
EC u8 gUnk_080FEA00[];
EC u8 gUnk_080FEA4C[];
EC u8 gUnk_080FEA5C[];
EC u8 gUnk_080FEAC0[];
EC u8 gUnk_08117814[];
EC u8 gUnk_08117828[];

// Appends the NUL-terminated string at `text` to `buffer`, capped so the
// buffer stays within 0x63 bytes; mirrors the strlen+memcpy append idiom.
static SECTION(".text.f3_0808114C") void AppendPurchaseText(char * buffer, char const * text)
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

EC void SECTION(".text.f3_0808114C") func_0808114C(void * object)
{
    u8 * self = static_cast<u8 *>(object);
    u8 * gameState = *reinterpret_cast<u8 **>(self + 8);
    u32 * options = reinterpret_cast<u32 *>(self + (0xa9 << 2));
    void * portraitWindow = self + (0xd2 << 2);
    u32 * confirmPhase = reinterpret_cast<u32 *>(self + (0xd4 << 2));
    void * quantity = self + 0x684;
    u32 * state = reinterpret_cast<u32 *>(self + 0x6a4);

    HardwareContext_ForceBlank(object);
    InventoryMenu_InitializeDisplay(object);

    // Build the options vector: the weekly offers first.
    for (u32 i = 0; i <= 9; i++)
    {
        if (IsNpcInteractionAvailable(gameState + 0x00001FE4, i))
        {
            if (options[0] <= 0x27)
            {
                options[1 + options[0]] = i;
            }
            options[0]++;
        }
    }
    // The record player is offered until the farmhouse owns one.
    if (GetRecordPlayer__9FarmHouse(gameState + (0xfa << 1)) == 0)
    {
        if (options[0] <= 0x27)
        {
            options[1 + options[0]] = 0xa;
        }
        options[0]++;
    }
    // The fixed article entries always follow.
    for (u32 entry = 0xb; entry <= 0xe; entry++)
    {
        if (options[0] <= 0x27)
        {
            options[1 + options[0]] = entry;
        }
        options[0]++;
    }

    func_08080E68(object);
    func_08081108(object, *reinterpret_cast<u32 *>(
        self + (0xaa << 2) + *reinterpret_cast<u32 *>(self + 0x10) * 4));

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
            // Fade still busy: keep refreshing the display.
        }
        else if (exiting != 0)
        {
            break;
        }
        else if (*state <= 5)
        {
            switch (*state)
            {
            case 0:
            {
                if (*reinterpret_cast<u32 *>(self + 0x14) != *reinterpret_cast<u32 *>(self + 0x10))
                {
                    func_08081108(object, *reinterpret_cast<u32 *>(
                        self + (0xaa << 2) + *reinterpret_cast<u32 *>(self + 0x10) * 4));
                }

                if (*reinterpret_cast<u8 *>(self + 0x6a1) != 0)
                {
                    // Confirmed a selection.
                    u32 entry = *reinterpret_cast<u32 *>(
                        self + (0xaa << 2) + *reinterpret_cast<u32 *>(self + 0x10) * 4);
                    u32 const * row = reinterpret_cast<u32 const *>(gUnk_080FE8FC) + entry * 2;
                    u32 article = row[0];
                    u32 price = row[1];

                    u32 money = *reinterpret_cast<u32 *>(gameState + 0x1aa8);
                    if (price > money)
                    {
                        func_080CABA0(object, gUnk_080FE988);
                        SetMessageWindowPortrait(portraitWindow, 0x90);
                        *state = 3;
                    }
                    else if (entry == 0xa)
                    {
                        *state = 1;
                    }
                    else if (entry >= 0xa && entry <= 0xe)
                    {
                        // Validate storage space for the article.
                        u32 handHolds = 0;
                        u32 shelfSpace = 0;
                        u32 empty = GetEmptyItemSlotCount__C8Rucksack(gameState + 0x1c38);
                        if (GetShelf__9FarmHouse(gameState + (0xfa << 1)) != 0)
                        {
                            shelfSpace = GetAvailableSpaceFor__C5ShelfUi(
                                GetShelf__9FarmHouse(gameState + (0xfa << 1)), article);
                        }
                        if (func_0800F190(gameState + 0x1c2c) != 0)
                        {
                            handHolds = 1;
                        }
                        u32 capacity = empty + handHolds + shelfSpace;
                        if (capacity == 0)
                        {
                            func_080CABA0(object, gUnk_080FE9A8);
                            SetMessageWindowPortrait(portraitWindow, 0x90);
                            *state = 3;
                        }
                        else
                        {
                            // Compose the confirmation text.
                            u32 held = GetAmountOfArticles__C8RucksackUi(gameState + 0x1c38, article);
                            u32 inShelf = 0;
                            if (GetShelf__9FarmHouse(gameState + (0xfa << 1)) != 0)
                            {
                                inShelf = GetAmountOf__C5ShelfUi(
                                    GetShelf__9FarmHouse(gameState + (0xfa << 1)), article);
                            }
                            u32 inHand = 0;
                            if (func_0800F190(gameState + 0x1c2c) == 0
                                && func_0800F204(gameState + 0x1c2c) == 1)
                            {
                                u8 equipped[4];
                                equipped[0] = static_cast<u8>(func_0800F258(gameState + 0x1c2c));
                                if (GetId__C7Article(equipped) == article)
                                {
                                    inHand = 1;
                                }
                            }
                            FormatMessageInteger(held + inHand + inShelf, self + 8 + 0x100 - 0x100);

                            u8 tempArticle[8];
                            __7ArticleUi(tempArticle, article);
                            char * text = reinterpret_cast<char *>(self + 0x6ac);
                            text[0] = 0;
                            AppendPurchaseText(text, reinterpret_cast<char const *>(GetName__C7Article(tempArticle)));
                            AppendPurchaseText(text, reinterpret_cast<char const *>(gUnk_080FE9CC));
                            AppendPurchaseText(text, reinterpret_cast<char const *>(*reinterpret_cast<u8 **>(gUnk_08117828)));
                            AppendPurchaseText(text, reinterpret_cast<char *>(self + 8));
                            AppendPurchaseText(text, reinterpret_cast<char const *>(*reinterpret_cast<u8 **>(gUnk_08117814)));
                            func_080CABEC(object, self + 0x6ac);
                            InventoryMenu_OpenQuantitySelector(quantity, price, capacity, 5);
                            *state = 4;
                        }
                    }
                    else
                    {
                        // Weekly offer entries 0-9: single-unit purchase.
                        u32 handHolds = 0;
                        u32 shelfSpace = 0;
                        u32 empty = GetEmptyItemSlotCount__C8Rucksack(gameState + 0x1c38);
                        if (GetShelf__9FarmHouse(gameState + (0xfa << 1)) != 0)
                        {
                            shelfSpace = GetAvailableSpaceFor__C5ShelfUi(
                                GetShelf__9FarmHouse(gameState + (0xfa << 1)), article);
                        }
                        if (func_0800F190(gameState + 0x1c2c) != 0)
                        {
                            handHolds = 1;
                        }
                        if (empty + handHolds + shelfSpace == 0)
                        {
                            func_080CABA0(object, gUnk_080FE9A8);
                            SetMessageWindowPortrait(portraitWindow, 0x90);
                            *state = 3;
                        }
                        else
                        {
                            *state = 1;
                        }
                    }
                }
                else if ((HardwareContext_GetPressedKeys(object) & 2) != 0)
                {
                    // Cancelled the menu.
                    func_080CABA0(object, gUnk_080FE9D4);
                    SetMessageWindowPortrait(portraitWindow, 0x8d);
                    *state = 5;
                }

                *reinterpret_cast<u32 *>(self + 0x14) = *reinterpret_cast<u32 *>(self + 0x10);
                InventoryMenu_UpdateInput(object, options[0]);
                break;
            }

            case 1:
            {
                // Single-unit purchase: pay and deliver.
                u32 entry = *reinterpret_cast<u32 *>(
                    self + (0xaa << 2) + *reinterpret_cast<u32 *>(self + 0x10) * 4);
                u32 const * row = reinterpret_cast<u32 const *>(gUnk_080FE8FC) + entry * 2;
                u32 article = row[0];
                u32 price = row[1];

                func_0809ACC0(gameState + 0x1aa8, price);
                func_080C8550(object);

                if (article == 0xa)
                {
                    AddRecordPlayer__9FarmHouse(gameState + (0xfa << 1));
                    func_080CABA0(object, gUnk_080FEA00);
                    // Remove the record player from the options vector.
                    u32 count = options[0];
                    u32 at = *reinterpret_cast<u32 *>(self + 0x10);
                    if (count != 0)
                    {
                        u32 * slot = options + 1 + at;
                        u32 * end = options + 1 + count;
                        if (slot + 1 != end && end != slot + 1)
                        {
                            memmove(slot, slot + 1, reinterpret_cast<u8 *>(end) - reinterpret_cast<u8 *>(slot + 1));
                        }
                        options[0] = count - 1;
                    }
                    func_08080E68(object);
                    *reinterpret_cast<u32 *>(self + 0x10) = 0;
                    *reinterpret_cast<u32 *>(self + 0x14) = 0xffffffff;
                }
                else
                {
                    u32 remaining = 1;
                    if (func_0800F190(gameState + 0x1c2c) != 0)
                    {
                        u8 tempArticle[8];
                        __7ArticleUi(tempArticle, article);
                        func_0800F3E8(gameState + 0x1c2c, tempArticle[0]);
                        remaining = 0;
                    }
                    if (remaining != 0)
                    {
                        if (GetEmptyItemSlotCount__C8Rucksack(gameState + 0x1c38) != 0)
                        {
                            remaining = AddAmountOfArticle__8RucksackUiUi(gameState + 0x1c38, article, 1);
                        }
                        if (remaining != 0 && GetShelf__9FarmHouse(gameState + (0xfa << 1)) != 0)
                        {
                            AddAmountOf__5ShelfUiUi(GetShelf__9FarmHouse(gameState + (0xfa << 1)), article, remaining);
                            func_080CABA0(object, gUnk_080FEA5C);
                        }
                        else if (remaining != 0)
                        {
                            func_080CABA0(object, gUnk_080FEA4C);
                        }
                    }
                }

                SetMessageWindowPortrait(portraitWindow, 0x8e);
                *state = 2;
                break;
            }

            case 2:
                if (*confirmPhase == 3)
                {
                    func_080CABA0(object, gUnk_080FEAC0);
                    *state = 3;
                }
                break;

            case 3:
                if (*confirmPhase == 3)
                {
                    ClearMessageWindowPortrait(portraitWindow);
                    *state = 0;
                    *reinterpret_cast<u32 *>(self + 0x14) = 0xffffffff;
                }
                break;

            case 4:
                if ((HardwareContext_GetPressedKeys(object) & 1) != 0)
                {
                    // Confirmed the quantity: pay quantity times the price.
                    u32 count = *reinterpret_cast<u32 *>(static_cast<u8 *>(quantity) + 0x14);
                    InventoryMenu_ClearQuantitySelector(quantity);
                    u32 entry = *reinterpret_cast<u32 *>(
                        self + (0xaa << 2) + *reinterpret_cast<u32 *>(self + 0x10) * 4);
                    u32 const * row = reinterpret_cast<u32 const *>(gUnk_080FE8FC) + entry * 2;
                    u32 article = row[0];
                    u32 price = row[1];

                    func_0809ACC0(gameState + 0x1aa8, price * count);
                    func_080C8550(object);

                    if (func_0800F190(gameState + 0x1c2c) != 0 && count != 0)
                    {
                        count--;
                        u8 tempArticle[8];
                        __7ArticleUi(tempArticle, article);
                        func_0800F3E8(gameState + 0x1c2c, tempArticle[0]);
                    }
                    if (count != 0)
                    {
                        count = AddAmountOfArticle__8RucksackUiUi(gameState + 0x1c38, article, count);
                        if (count != 0)
                        {
                            AddAmountOf__5ShelfUiUi(GetShelf__9FarmHouse(gameState + (0xfa << 1)), article, count);
                            func_080CABA0(object, gUnk_080FEA5C);
                        }
                        else
                        {
                            func_080CABA0(object, gUnk_080FEA4C);
                        }
                    }
                    else
                    {
                        func_080CABA0(object, gUnk_080FEA4C);
                    }

                    SetMessageWindowPortrait(portraitWindow, 0x8e);
                    *state = 2;
                    *reinterpret_cast<u8 *>(self + (0xd5 << 3)) = 1;
                }
                else if ((HardwareContext_GetPressedKeys(object) & 2) != 0)
                {
                    InventoryMenu_ClearQuantitySelector(quantity);
                    *state = 0;
                    *reinterpret_cast<u32 *>(self + 0x14) = 0xffffffff;
                }
                else if (*reinterpret_cast<u8 *>(static_cast<u8 *>(quantity) + 8) != 0)
                {
                    InventoryMenu_UpdateQuantitySelector(quantity);
                }
                break;

            case 5:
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

    // Release the fade task.
    void ** removeVtable = *reinterpret_cast<void ***>(reinterpret_cast<u8 *>(tasks) + 8);
    (*reinterpret_cast<void (**)(void *, u32 *, u32)>(removeVtable + 3))(tasks, fade, 3);
}

#endif

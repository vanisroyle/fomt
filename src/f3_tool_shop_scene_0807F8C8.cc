#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_0807F8C8 is the tool and article purchase scene: it lists the shelf
// stock, validates the purchase against money, rucksack and shelf space,
// then delivers the bought goods into the rucksack or the shelf and shows
// the shopkeeper dialogue.  Shares the scene runner family shape with the
// food purchase scene.  The exact roles of the gUnk_080FE4xx message
// tables are approximate.

EC void HardwareContext_ForceBlank(void);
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
EC void func_0807F684(void *, u32);
EC void func_0807F6E8(void *);
EC void func_080CABA0(void *, void const *);
EC void func_080CABEC(void *, void const *);
EC void func_080C8550(void *);
EC void func_0809ACC0(void *, u32);
EC void func_0800ED20(void *, u32);
EC u8 func_0800F190(void *);
EC u8 func_0800E940(void *);
EC void func_0800F3E8(void *, u32);
EC void SetMessageWindowPortrait(void *, u32);
EC void FormatMessageInteger(u32, void *);
EC u32 GetShelf__9FarmHouse(void const *);
EC u32 GetFirstSlotWith__C5ShelfUi(void const *, u32);
EC u32 GetAvailableSpaceFor__C5ShelfUi(void const *, u32);
EC u32 AddAmountOf__5ShelfUiUi(void *, u32, u32);
EC u32 GetEmptyItemSlotCount__C8Rucksack(void const *);
EC u32 GetAvailableSpaceForTool__C8RucksackUi(void const *, u32);
EC u32 GetAmountOfTool__C8RucksackUi(void const *, u32);
EC u32 AddAmountOfArticle__8RucksackUiUi(void *, u32, u32);
EC u32 GetAmountOf__C9ToolChestUi(void const *, u32);
EC u32 GetAvailableSpaceFor__C9ToolChestUi(void const *, u32);
EC u8 IsEmpty__C9ToolStack(void const *);
EC u32 GetTool__C9ToolStack(void const *);
EC u32 GetAmount__C9ToolStack(void const *);
EC u32 GetId__C4Tool(void const *);
EC u8 const *GetName__C4Tool(void const *);
EC void __4ToolUi(void *, u32);
EC void __7ArticleUi(void *, u32);

EC u8 gUnk_086678A0[];
EC u8 gDisplayFadeTaskVtable[];
EC u8 gUnk_080FE484[];
EC u8 gUnk_080FE4D4[];
EC u8 gUnk_080FE50C[];
EC u8 gUnk_080FE540[];
EC u8 gUnk_080FE548[];
EC u8 gUnk_080FE5C8[];
EC u8 gUnk_080FE63C[];
EC u8 gUnk_080FE66C[];
EC u8 gUnk_080FE6B0[];
EC u8 gUnk_080FE6E4[];
EC u8 gUnk_080FE708[];

EC SECTION(".text.f3_0807F8C8") void func_0807F8C8(void * object)
{
    u8 * self = static_cast<u8 *>(object);
    u32 * options = reinterpret_cast<u32 *>(self + 0x2a4);
    u32 * state = reinterpret_cast<u32 *>(self + 0x708);
    u32 * confirm = reinterpret_cast<u32 *>(self + 0x350);
    u8 * gameState = *reinterpret_cast<u8 **>(self + 8);
    u8 * money = gameState + 0x1aa8;
    u8 * rucksack = gameState + 0x1c38;
    u8 * equipped = gameState + 0x1c2c;
    u8 const * farmHouse = gameState + 0x1f4;

    HardwareContext_ForceBlank();
    InventoryMenu_InitializeDisplay(object);

    // The shelf stock listing: one option per stocked article, gated by
    // the household upgrade bits.  Exact gating arithmetic is approximate.
    u32 stockLimit = 3;
    for (u32 article = 0; article < stockLimit; article++)
    {
        if (GetShelf__9FarmHouse(farmHouse) == 0)
        {
            break;
        }
        if (GetFirstSlotWith__C5ShelfUi(reinterpret_cast<void *>(GetShelf__9FarmHouse(farmHouse)), article) == 0)
        {
            continue;
        }
        if (options[0] <= 0x27)
        {
            options[1 + options[0]] = article;
            options[0]++;
        }
    }

    func_0807F6E8(object);
    func_08075C88(*reinterpret_cast<void **>(self + 0x1c),
                  static_cast<u32>(*reinterpret_cast<short *>(self + 0xc)) & 0xffff);
    func_08075E24(*reinterpret_cast<void **>(self + 0x1c), options[0] * 2 + 8);
    func_0807F684(object, *reinterpret_cast<u32 *>(self + 0x10));

    void * registers = HardwareContext_GetDisplayRegisters(object);
    *reinterpret_cast<u8 *>(static_cast<u8 *>(registers) + 0x50) = 0x3f;
    u32 * fade = static_cast<u32 *>(__builtin_new(0x10));
    fade[0] = reinterpret_cast<u32>(static_cast<u8 *>(registers));
    fade[1] = fade[0];
    fade[2] = reinterpret_cast<u32>(gDisplayFadeTaskVtable);
    DisplayFade_Initialize(fade + 3);
    DisplayFade_StartIn(fade + 3, 0x889, 1, 1);

    *state = 0;
    bool running = true;
    while (running)
    {
        HardwareContext_CommitFrame(object);
        HardwareContext_UpdateKeys(object);
        switch (*state)
        {
        case 0:
        {
            u32 keys = HardwareContext_GetPressedKeys(object);
            if ((keys & 1) != 0)
            {
                // A: validate the purchase of the selected article.
                u32 article = options[1 + *reinterpret_cast<u32 *>(self + 0x10)];
                u32 space = GetEmptyItemSlotCount__C8Rucksack(rucksack);
                if (GetShelf__9FarmHouse(farmHouse) != 0)
                {
                    space += GetAvailableSpaceFor__C5ShelfUi(
                        reinterpret_cast<void *>(GetShelf__9FarmHouse(farmHouse)), article);
                }
                if (func_0800F190(equipped) != 0)
                {
                    space += 1;
                }
                if (space == 0)
                {
                    func_080CABA0(object, gUnk_080FE4D4);
                    SetMessageWindowPortrait(self + 0x348, 0x79);
                    *state = 2;
                }
                else
                {
                    InventoryMenu_OpenQuantitySelector(self + 0x684, article, space, 5);
                    *state = 1;
                }
            }
            else if ((keys & 2) != 0)
            {
                *state = 4;
            }
            *reinterpret_cast<u32 *>(self + 0x14) = *reinterpret_cast<u32 *>(self + 0x10);
            InventoryMenu_UpdateInput(object, options[0]);
            break;
        }
        case 1:
        {
            u32 keys = HardwareContext_GetPressedKeys(object);
            if ((keys & 1) != 0)
            {
                // A: confirm the quantity and pay.
                u32 * selector = reinterpret_cast<u32 *>(self + 0x684);
                u32 quantity = selector[5];
                InventoryMenu_ClearQuantitySelector(selector);
                func_0807F684(object, *reinterpret_cast<u32 *>(self + 0x10));
                u32 article = options[1 + *reinterpret_cast<u32 *>(self + 0x10)];

                // Assemble the confirmation message with the article name.
                u8 tool[1];
                __4ToolUi(tool, article);
                u8 const * name = GetName__C4Tool(tool);
                u8 * message = self + 0x6a4;
                u32 capacity = 0x40;
                u32 used = strlen(reinterpret_cast<char *>(message));
                u32 length = strlen(reinterpret_cast<char const *>(name));
                if (length > capacity - used)
                {
                    length = capacity - used;
                }
                memcpy(message + used, name, length);

                func_0809ACC0(money, quantity * 0x35);
                func_080C8550(object);
                func_0800ED20(gameState, article);

                if (func_0800F190(equipped) != 0)
                {
                    quantity--;
                    func_0800F3E8(equipped, article);
                }
                if (quantity != 0)
                {
                    u32 remaining = AddAmountOfArticle__8RucksackUiUi(rucksack, article, quantity);
                    if (remaining != 0 && GetShelf__9FarmHouse(farmHouse) != 0)
                    {
                        AddAmountOf__5ShelfUiUi(
                            reinterpret_cast<void *>(GetShelf__9FarmHouse(farmHouse)), article, remaining);
                    }
                    func_080CABA0(object, gUnk_080FE5C8);
                }
                else
                {
                    func_080CABA0(object, gUnk_080FE63C);
                }
                SetMessageWindowPortrait(self + 0x348, 0x79);
                *state = 1;
                *reinterpret_cast<u8 *>(self + 0x70c) = 1;
            }
            else if ((keys & 2) != 0)
            {
                InventoryMenu_ClearQuantitySelector(self + 0x684);
                func_0807F684(object, *reinterpret_cast<u32 *>(self + 0x10));
                *state = 0;
            }
            else if (*reinterpret_cast<u8 *>(self + 0x68c) != 0)
            {
                InventoryMenu_UpdateQuantitySelector(self + 0x684);
            }
            break;
        }
        case 2:
            if (*confirm == 3)
            {
                func_080CABA0(object, gUnk_080FE66C);
                SetMessageWindowPortrait(self + 0x348, 0x79);
                *state = 2;
            }
            break;
        case 3:
            if (*confirm == 3)
            {
                *state = 0;
                *reinterpret_cast<u32 *>(self + 0x14) = 0xffffffff;
            }
            break;
        case 4:
            if (*confirm == 3)
            {
                *state = 0;
                DisplayFade_StartOut(fade + 3, 0x889, 1, 1);
                running = false;
            }
            break;
        default:
            break;
        }
        InventoryMenu_UpdateDisplay(object);
    }
}

#endif

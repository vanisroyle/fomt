#include "prelude.h"
#include <string.h>
#include <stdlib.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_08084228 is the carpenter upgrade scene: it lists the house and farm
// construction options, validates each against the current upgrade levels
// (window, doghouse and mailbox styles) and the player's money, then takes
// payment and starts the construction.  The exact style comparison tables
// are approximate.

EC void HardwareContext_ForceBlank(void);
EC void HardwareContext_CommitFrame(void *);
EC void HardwareContext_UpdateKeys(void *);
EC u32 HardwareContext_GetPressedKeys(void *);
EC void *HardwareContext_GetDisplayRegisters(void *);
EC void *HardwareContext_GetFrameTasks(void *);
EC void *HardwareContext_GetDmaQueue(void *);
EC void InventoryMenu_InitializeDisplay(void *);
EC void InventoryMenu_UpdateDisplay(void *);
EC void InventoryMenu_UpdateInput(void *, u32);
EC void InventoryMenu_ClearQuantitySelector(void *);
EC void InventoryMenu_UpdateQuantitySelector(void *);
EC void *__builtin_new(u32);
EC void DisplayFade_Initialize(void *);
EC void DisplayFade_StartIn(void *, u32, u32, u32);
EC void DisplayFade_StartOut(void *, u32, u32, u32);
EC void func_08075C88(void *, u32);
EC void func_08075DB8(void *, u32);
EC void func_08075DD4(void *, u32);
EC void func_08075E24(void *, u32);
EC void func_08083C64(void *, u32);
EC void func_080840F4(void *, u32);
EC void func_080CABA0(void *, void const *);
EC void func_080C8550(void *);
EC void func_0809ACC0(void *, u32);
EC u8 func_0800F190(void *);
EC void func_0800F3E8(void *, u32);
EC void func_080D3BC0(u32);
EC void SetMessageWindowPortrait(void *, u32);
EC void ClearMessageWindowPortrait(void *);
EC void ConfigureMessageWindowChoices(void *, u32);
EC u32 GetMessageWindowSelection(void *);
EC void StartNpcConstruction(void *, u32);
EC void DmaCommand_InitializeCopy(void *, void const *, u32, u32);
EC void FillMessageTiles(void *, void const *, u32, u32);
EC void DrawMessageTileStringWithColors(void *, void const *, u32, u8 const *, u32, u32, u32);
EC u32 GetShelf__9FarmHouse(void const *);
EC u32 GetWindowStyle__C9FarmHouse(void const *);
EC u32 GetDoghouseStyle__C9FarmHouse(void const *);
EC u32 GetMailboxStyle__C9FarmHouse(void const *);
EC u32 GetUnk10__C4Farm(void const *);
EC void method_08009B68__4FarmUi(void *, u32);
EC void method_08009BAC__4FarmUi(void *, u32);
EC u32 AddAmountOfArticle__8RucksackUiUi(void *, u32, u32);
EC u32 AddAmountOf__5ShelfUiUi(void *, u32, u32);
EC void __7ArticleUi(void *, u32);
EC void sub_080854D8(void *);

EC u8 gUnk_086678A0[];
EC u8 gDisplayFadeTaskVtable[];
EC u8 gUnk_080FF6A8[];
EC u8 gUnk_080FF858[];
EC u8 gUnk_080FF944[];
EC u8 gUnk_080FF968[];
EC u8 gUnk_080FF998[];
EC u8 gUnk_080FF9B8[];
EC u8 gUnk_080FF9CC[];
EC u8 gUnk_080FF9F4[];
EC u8 gUnk_080FFA24[];
EC u8 gUnk_080FFA70[];
EC u8 gUnk_080FFABC[];
EC u8 gUnk_080FFACC[];
EC u8 gUnk_080FFAD4[];
EC u8 gUnk_080FFAE0[];
EC u8 gUnk_080FFAE8[];
EC u8 gUnk_080FFAF8[];
EC u8 gUnk_080FFB2C[];
EC u8 gUnk_080FFB3C[];
EC u8 gUnk_08117828[];

EC SECTION(".text.f3_08084228") void func_08084228(void * object)
{
    u8 * self = static_cast<u8 *>(object);
    u32 * options = reinterpret_cast<u32 *>(self + 0x2a4);
    u32 * state = reinterpret_cast<u32 *>(self + 0x708);
    u32 * confirm = reinterpret_cast<u32 *>(self + 0x350);
    u8 * gameState = *reinterpret_cast<u8 **>(self + 8);
    u8 * money = gameState + 0x1aa8;
    u8 const * farmHouse = gameState + 0x1f4;
    u8 * farm = gameState + 0x98;

    HardwareContext_ForceBlank();
    InventoryMenu_InitializeDisplay(object);

    // The construction options: each is offered while its upgrade chain has
    // not reached the top style.  Exact ordering and upgrade ids follow the
    // assembly tables approximately.
    u32 option = 0;
    if (GetWindowStyle__C9FarmHouse(farmHouse) < 8 && options[0] <= 0x27)
    {
        options[1 + options[0]] = option;
        options[0]++;
    }
    option++;
    if (GetDoghouseStyle__C9FarmHouse(farmHouse) < 2 && options[0] <= 0x27)
    {
        options[1 + options[0]] = option;
        options[0]++;
    }
    option++;
    if (GetMailboxStyle__C9FarmHouse(farmHouse) < 2 && options[0] <= 0x27)
    {
        options[1 + options[0]] = option;
        options[0]++;
    }

    func_080840F4(object, 0);
    func_08083C64(object, 0);
    func_08075C88(*reinterpret_cast<void **>(self + 0x1c),
                  static_cast<u32>(*reinterpret_cast<short *>(self + 0xc)) & 0xffff);
    func_08075E24(*reinterpret_cast<void **>(self + 0x1c), options[0] * 2 + 8);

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
                // A: validate the selected construction against money.
                u32 project = options[1 + *reinterpret_cast<u32 *>(self + 0x10)];
                u32 cost = GetUnk10__C4Farm(farm) + project;
                if (*reinterpret_cast<u32 *>(money) < cost)
                {
                    func_080CABA0(object, gUnk_080FF858);
                    SetMessageWindowPortrait(self + 0x348, 0x79);
                    *state = 2;
                }
                else
                {
                    // Ask for confirmation with the choice dialog.
                    ConfigureMessageWindowChoices(self + 0x348, 2);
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
            // Waiting for the yes/no confirmation.
            if (*confirm == 3)
            {
                if (GetMessageWindowSelection(self + 0x348) == 0)
                {
                    u32 project = options[1 + *reinterpret_cast<u32 *>(self + 0x10)];
                    u32 cost = GetUnk10__C4Farm(farm) + project;
                    StartNpcConstruction(gameState, project);
                    func_0809ACC0(money, cost);
                    func_080C8550(object);
                    method_08009BAC__4FarmUi(farm, project);
                    func_080CABA0(object, gUnk_080FF968);
                    SetMessageWindowPortrait(self + 0x348, 0x79);
                    *state = 3;
                }
                else
                {
                    func_080CABA0(object, gUnk_080FF998);
                    SetMessageWindowPortrait(self + 0x348, 0x79);
                    *state = 2;
                }
            }
            break;
        case 2:
            if (*confirm == 3)
            {
                ClearMessageWindowPortrait(self + 0x348);
                *state = 0;
            }
            break;
        case 3:
            if (*confirm == 3)
            {
                method_08009B68__4FarmUi(farm, 0);
                *state = 0;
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

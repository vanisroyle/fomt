#include "prelude.h"
#include "item.hh"
#include "rucksack_item.hh"
#include "held_item.hh"
#include "rucksack.hh"

EC Article func_0800F258(HeldItem const *);
EC void func_080CABA0(void *, char const *);
EC void SetMessageWindowPortrait(void *, u32);
EC char const gUnk_080FEE68[];
EC char const gUnk_080FEED8[];
EC char const gUnk_080FEF44[];
EC char const gUnk_080FEF78[];
EC char const gUnk_080FEFAC[];
EC char const gUnk_080FF040[];

struct F3ExchangeSaveData
{
    u8 pad0000[0x1AA8];
    u32 funds;
    u8 pad1AAC[0x1C2C - 0x1AAC];
    HeldItem heldItem;
    u8 pad1C30[0x1C38 - 0x1C2C - sizeof(HeldItem)];
    Rucksack rucksack;

    u32 GetFunds() const { return funds; }
    HeldItem * HeldItemAt(u32 offset) { return reinterpret_cast<HeldItem *>(reinterpret_cast<u8 *>(this) + offset); }
};

struct F3ExchangeMenu
{
    enum
    {
        ARTICLE_SPECIAL = 0x17,
        PORTRAIT_REFUSE = 0xA8,
        PORTRAIT_OFFER = 0xA9
    };

    u8 pad0000[8];
    F3ExchangeSaveData * save;
    u8 pad000C[0x348 - 0x0C];
    u8 messageWindow[0x6A4 - 0x348];
    u32 promptState;
    u8 pad06A8[0x48DC - 0x6A8];
    u32 offeredArticle;
    u32 offeredPrice;
    u32 offeredAmount;

    bool HoldsArticle(u32 articleId) const
    {
        return func_0800F258(&save->heldItem).GetId() == articleId;
    }

    bool CannotAfford(u32 price) const
    {
        return price > save->GetFunds();
    }

};

// Offers to trade the player's article for `price`, or explains why the trade is impossible.
EC SECTION(".text.f3_08082A9C") void func_08082A9C(F3ExchangeMenu * menu, u32 articleId, u32 price) // 0x08082A9C
{
    bool owned = false;
    if (menu->save->rucksack.GetFirstSlotWithArticle(articleId) != (u32) -1)
        owned = true;
    else
    {
        // The held item is addressed through one shared offset, as the original does.
        F3ExchangeSaveData * save = menu->save;
        u32 held = offsetof(F3ExchangeSaveData, heldItem);
        if (!func_0800F190(save->HeldItemAt(held)) && func_0800F204(menu->save->HeldItemAt(held)) == HeldItem::KIND_ARTICLE)
        {
            if (func_0800F258(menu->save->HeldItemAt(held)).GetId() == articleId)
                owned = true;
        }
    }
    if (owned)
    {
        if (menu->CannotAfford(price))
        {
            if (articleId == F3ExchangeMenu::ARTICLE_SPECIAL)
                func_080CABA0(menu, gUnk_080FEE68);
            else
                func_080CABA0(menu, gUnk_080FEED8);
            SetMessageWindowPortrait(menu->messageWindow, F3ExchangeMenu::PORTRAIT_REFUSE);
            menu->promptState = 3;
        }
        else
        {
            menu->offeredArticle = articleId;
            if (articleId == F3ExchangeMenu::ARTICLE_SPECIAL)
            {
                menu->offeredAmount = 5;
                menu->offeredPrice = price;
                func_080CABA0(menu, gUnk_080FEF44);
            }
            else
            {
                menu->offeredAmount = 1;
                menu->offeredPrice = price;
                func_080CABA0(menu, gUnk_080FEF78);
            }
            SetMessageWindowPortrait(menu->messageWindow, F3ExchangeMenu::PORTRAIT_OFFER);
            menu->promptState = 5;
        }
    }
    else
    {
        if (articleId == F3ExchangeMenu::ARTICLE_SPECIAL)
            func_080CABA0(menu, gUnk_080FEFAC);
        else
            func_080CABA0(menu, gUnk_080FF040);
        SetMessageWindowPortrait(menu->messageWindow, F3ExchangeMenu::PORTRAIT_REFUSE);
        menu->promptState = 2;
    }
}

struct F3Wave4UiEntry
{
    u32 unk00;
    u32 tile;
    u32 palette;

    bool IsBlank() const { return tile == 0 || palette == 0; }
};

struct RucksackUi;

EC F3Wave4UiEntry * GetLeftInventoryUiEntry(void *, u32);
EC F3Wave4UiEntry * GetRightInventoryUiEntry(void *, u32);
EC int GetInventoryGridCellIndex(void *, int, int);
EC RucksackItem const * GetItemAt__8RucksackUi(RucksackUi *, u32);
EC void ConfigureMessageWindowPromptChoices(void *, char const *, char const *, char const *, u32, u32, u32);
EC void SetMessageWindowTextOptions(void *, char const *, u32, u32);
EC void AudioPlayer_StartSong(void *, u32);
EC char const * const gUnk_08117ABC;
EC char const * const gUnk_08117ADC;
EC char const gUnk_08100084[];
EC char const gUnk_08100088[];

struct F3StoreMenu
{
    u8 pad00[0x0C];
    u8 audio[0x6C];
    void * leftPanel;
    void * rightPanel;
    u8 messageWindow[0x7C];
    HeldItem * heldItem;
    RucksackUi * rucksack;
    u32 pad104;
    u32 promptState;

    void Refuse()
    {
        SetMessageWindowTextOptions(messageWindow, gUnk_08117ADC, 0, 0);
        promptState = 4;
        AudioPlayer_StartSong(audio, 0xC7);
    }

    void AskToConfirm()
    {
        ConfigureMessageWindowPromptChoices(messageWindow, gUnk_08117ABC, gUnk_08100084, gUnk_08100088, 0, 0, 0);
        promptState = 3;
    }
};

// Asks to confirm moving the chosen slot, or refuses for articles that cannot be given up.
EC SECTION(".text.f3_0808A2F4") void func_0808A2F4(F3StoreMenu * menu, int index) // 0x0808A2F4
{
    if (index == 0)
    {
        if (!func_0800F190(menu->heldItem))
        {
            switch (func_0800F204(menu->heldItem))
            {
            case HeldItem::KIND_FOOD:
                menu->AskToConfirm();
                break;
            case HeldItem::KIND_ARTICLE:
                if (!func_0800F258(menu->heldItem).CanBeDiscarded())
                    menu->Refuse();
                else
                    menu->AskToConfirm();
                break;
            default:
                menu->Refuse();
                break;
            }
        }
    }
    else if (index <= 8)
    {
        if (!GetLeftInventoryUiEntry(menu->leftPanel, GetInventoryGridCellIndex(menu, index, 0))->IsBlank())
        {
            RucksackItem item = *GetItemAt__8RucksackUi(menu->rucksack, GetInventoryGridCellIndex(menu, index, 0));
            if (item.GetKind() == RucksackItem::KIND_ARTICLE)
            {
                if (!item.GetArticle().CanBeDiscarded())
                    menu->Refuse();
                else
                    menu->AskToConfirm();
            }
            else
                menu->AskToConfirm();
        }
    }
    else
    {
        if (!GetRightInventoryUiEntry(menu->rightPanel, GetInventoryGridCellIndex(menu, index, 0))->IsBlank())
            menu->AskToConfirm();
    }
}

#include "coop.hh"
#include "dog.hh"

EC Food func_0800F20C(HeldItem const *);
EC int func_0800F344(HeldItem const *);
EC void InventoryMenu_SetAnimatedSlotEntry(void *, u32, void *, u32, u32);
EC void InventoryMenu_SetAnimatedSpecialSlotEntry(void *, void *, u32, u32);
EC u8 gUnk_086678A0[];
EC u8 gUnk_0858BA28[];

struct F3StoreSaveData
{
    Coop * GetCoop() { return reinterpret_cast<Coop *>(reinterpret_cast<u8 *>(this) + 0x410); }
    Dog * GetDog() { return reinterpret_cast<Dog *>(reinterpret_cast<u8 *>(this) + 0x1c70); }
};

struct F3StoreMenuScene
{
    STRUCT_PAD(0x000, 0x008);
    F3StoreSaveData * saveData;
    STRUCT_PAD(0x00C, 0x078);
    void * slotMenu;
    STRUCT_PAD(0x07C, 0x0FC);
    HeldItem * heldItem;
    Rucksack * rucksack;
};

enum
{
    F3_WAVE4_ICON_WRAPPED = 0x160,
};

// Two menus fill the rucksack slots and the held-item slot with their animated icons the same way.
#define F3_STORE_MENU_SHOW_ICONS(NAME, SEC) \
EC SECTION(SEC) void NAME(F3StoreMenuScene * self, u32 count) \
{ \
    for (u32 i = 0; i < count; i++) \
    { \
        RucksackItem item = self->rucksack->GetItemAt(i); \
        if (item.IsEmpty()) \
            continue; \
        u16 icon = 0; \
        switch (item.GetKind()) \
        { \
            case RucksackItem::KIND_FOOD: \
                icon = item.GetFood().GetIconId(); \
                break; \
            case RucksackItem::KIND_ARTICLE: \
                icon = item.GetArticle().GetIconId(); \
                break; \
        } \
        if (item.IsWrapped()) \
            icon = F3_WAVE4_ICON_WRAPPED; \
        InventoryMenu_SetAnimatedSlotEntry(self->slotMenu, i, gUnk_086678A0, icon, 1); \
    } \
    if (func_0800F190(self->heldItem)) \
        return; \
    u16 icon; \
    switch (func_0800F204(self->heldItem)) \
    { \
        case HeldItem::KIND_FOOD: \
        { \
            icon = func_0800F20C(self->heldItem).GetIconId(); \
            if (func_0800F294(self->heldItem).IsWrapped()) \
                icon = F3_WAVE4_ICON_WRAPPED; \
            InventoryMenu_SetAnimatedSpecialSlotEntry(self->slotMenu, gUnk_086678A0, icon, 1); \
            break; \
        } \
        case HeldItem::KIND_ARTICLE: \
        { \
            icon = func_0800F258(self->heldItem).GetIconId(); \
            if (func_0800F294(self->heldItem).IsWrapped()) \
                icon = F3_WAVE4_ICON_WRAPPED; \
            InventoryMenu_SetAnimatedSpecialSlotEntry(self->slotMenu, gUnk_086678A0, icon, 1); \
            break; \
        } \
        case HeldItem::KIND_2: \
            if (self->saveData->GetDog()->GetGrowthStage() == 0) \
                InventoryMenu_SetAnimatedSpecialSlotEntry(self->slotMenu, gUnk_0858BA28, 0x3da, 1); \
            else \
                InventoryMenu_SetAnimatedSpecialSlotEntry(self->slotMenu, gUnk_0858BA28, 0x374, 1); \
            break; \
        case HeldItem::KIND_3: \
        { \
            int index = func_0800F344(self->heldItem); \
            Chicken * chicken = self->saveData->GetCoop()->GetChicken(index); \
            if (chicken == nullptr) \
                break; \
            if (chicken->GetGrowthStage() == 0) \
                InventoryMenu_SetAnimatedSpecialSlotEntry(self->slotMenu, gUnk_0858BA28, 0x73d, 1); \
            else \
                InventoryMenu_SetAnimatedSpecialSlotEntry(self->slotMenu, gUnk_0858BA28, 0x734, 1); \
            break; \
        } \
        case HeldItem::KIND_4: \
            InventoryMenu_SetAnimatedSpecialSlotEntry(self->slotMenu, gUnk_086678A0, 0x35, 1); \
            break; \
        case HeldItem::KIND_5: \
            break; \
    } \
}

F3_STORE_MENU_SHOW_ICONS(func_08088318, ".text.f3_08088318") // 0x08088318
F3_STORE_MENU_SHOW_ICONS(func_0808C664, ".text.f3_0808C664") // 0x0808C664

EC void InventoryMenu_SetAnimatedResourceSlotEntry(void *, u32, void *, u32, u32);
EC void InventoryMenu_SetAnimatedResourceSpecialSlotEntry(void *, void *, u32, u32);

struct F3ResourceMenuScene
{
    STRUCT_PAD(0x000, 0x008);
    F3StoreSaveData * saveData;
    STRUCT_PAD(0x00C, 0x07C);
    void * slotMenu;
    STRUCT_PAD(0x080, 0x100);
    HeldItem * heldItem;
    Rucksack * rucksack;
};

// Fills the rucksack slots and the held-item slot with their animated resource icons.
EC SECTION(".text.f3_0808BDA0") void func_0808BDA0(F3ResourceMenuScene * self, u32 count) // 0x0808BDA0
{
    for (u32 i = 0; i < count; i++)
    {
        RucksackItem item = self->rucksack->GetItemAt(i);
        if (item.IsEmpty())
            continue;
        u16 icon = 0;
        switch (item.GetKind())
        {
            case RucksackItem::KIND_FOOD:
                icon = item.GetFood().GetIconId();
                break;
            case RucksackItem::KIND_ARTICLE:
                icon = item.GetArticle().GetIconId();
                break;
        }
        if (item.IsWrapped())
            icon = F3_WAVE4_ICON_WRAPPED;
        InventoryMenu_SetAnimatedResourceSlotEntry(self->slotMenu, i, gUnk_086678A0, icon, 1);
    }
    if (func_0800F190(self->heldItem))
        return;
    switch (func_0800F204(self->heldItem))
    {
        case HeldItem::KIND_FOOD:
        {
            u16 icon = func_0800F20C(self->heldItem).GetIconId();
            if (func_0800F294(self->heldItem).IsWrapped())
                icon = F3_WAVE4_ICON_WRAPPED;
            InventoryMenu_SetAnimatedResourceSpecialSlotEntry(self->slotMenu, gUnk_086678A0, icon, 1);
            break;
        }
        case HeldItem::KIND_ARTICLE:
        {
            u16 icon = func_0800F258(self->heldItem).GetIconId();
            if (func_0800F294(self->heldItem).IsWrapped())
                icon = F3_WAVE4_ICON_WRAPPED;
            InventoryMenu_SetAnimatedResourceSpecialSlotEntry(self->slotMenu, gUnk_086678A0, icon, 1);
            break;
        }
        case HeldItem::KIND_2:
            if (self->saveData->GetDog()->GetGrowthStage() == 0)
                InventoryMenu_SetAnimatedResourceSpecialSlotEntry(self->slotMenu, gUnk_0858BA28, 0x3da, 1);
            else
                InventoryMenu_SetAnimatedResourceSpecialSlotEntry(self->slotMenu, gUnk_0858BA28, 0x374, 1);
            break;
        case HeldItem::KIND_3:
        {
            int index = func_0800F344(self->heldItem);
            Chicken * chicken = self->saveData->GetCoop()->GetChicken(index);
            if (chicken == nullptr)
                break;
            if (chicken->GetGrowthStage() == 0)
                InventoryMenu_SetAnimatedResourceSpecialSlotEntry(self->slotMenu, gUnk_0858BA28, 0x73d, 1);
            else
                InventoryMenu_SetAnimatedResourceSpecialSlotEntry(self->slotMenu, gUnk_0858BA28, 0x734, 1);
            break;
        }
        case HeldItem::KIND_4:
            InventoryMenu_SetAnimatedResourceSpecialSlotEntry(self->slotMenu, gUnk_086678A0, 0x35, 1);
            break;
        case HeldItem::KIND_5:
            break;
    }
}

struct ShelfUi;

EC ArticleStack const * GetArticleStackAt__5ShelfUi(ShelfUi *, u32);
EC char const gUnk_08100120[];
EC char const gUnk_08100124[];

struct F3ShelfPager
{
    u8 pad00[0xBC];
    u32 page;
};

struct F3ShelfMenu
{
    u8 pad00[0x0C];
    u8 audio[0x6C];
    void * leftPanel;
    void * rightPanel;
    u8 messageWindow[0x14];
    F3ShelfPager * pager;
    u8 pad98[0x64];
    HeldItem * heldItem;
    RucksackUi * rucksack;
    ShelfUi * shelf;
    u32 promptState;

    void Refuse()
    {
        SetMessageWindowTextOptions(messageWindow, gUnk_08117ADC, 0, 0);
        promptState = 4;
        AudioPlayer_StartSong(audio, 0xC7);
    }

    void AskToConfirm()
    {
        ConfigureMessageWindowPromptChoices(messageWindow, gUnk_08117ABC, gUnk_08100120, gUnk_08100124, 0, 0, 0);
        promptState = 3;
    }
};

// Asks to confirm moving the chosen slot between the rucksack and the shelf, or refuses for
// articles that cannot be given up.
EC SECTION(".text.f3_0808E444") void func_0808E444(F3ShelfMenu * menu, int index) // 0x0808E444
{
    if (index == 0)
    {
        if (!func_0800F190(menu->heldItem))
        {
            switch (func_0800F204(menu->heldItem))
            {
            case HeldItem::KIND_FOOD:
                menu->AskToConfirm();
                break;
            case HeldItem::KIND_ARTICLE:
                if (!func_0800F258(menu->heldItem).CanBeDiscarded())
                    menu->Refuse();
                else
                    menu->AskToConfirm();
                break;
            default:
                menu->Refuse();
                break;
            }
        }
    }
    else if (index <= 8)
    {
        if (!GetLeftInventoryUiEntry(menu->leftPanel, GetInventoryGridCellIndex(menu, index, 0))->IsBlank())
        {
            RucksackItem item = *GetItemAt__8RucksackUi(menu->rucksack, GetInventoryGridCellIndex(menu, index, 0));
            if (item.GetKind() == RucksackItem::KIND_ARTICLE)
            {
                if (!item.GetArticle().CanBeDiscarded())
                    menu->Refuse();
                else
                    menu->AskToConfirm();
            }
            else
                menu->AskToConfirm();
        }
    }
    else
    {
        ArticleStack stack = *GetArticleStackAt__5ShelfUi(menu->shelf, GetInventoryGridCellIndex(menu, index, menu->pager->page));
        if (!GetRightInventoryUiEntry(menu->rightPanel, GetInventoryGridCellIndex(menu, index, 0))->IsBlank())
        {
            if (!stack.GetArticle().CanBeDiscarded())
                menu->Refuse();
            else
                menu->AskToConfirm();
        }
    }
}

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

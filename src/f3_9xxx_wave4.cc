#include "prelude.h"
#include "sprite_rendering.hh"
#include "coop.hh"
#include "dog.hh"
#include "farm_house.hh"
#include "held_item.hh"
#include "item.hh"
#include "rucksack.hh"
#include "rucksack_item.hh"

EC Food func_0800F20C(HeldItem const *);
EC Article func_0800F258(HeldItem const *);
EC int func_0800F344(HeldItem const *);
EC void InventoryMenu_SetAnimatedResourceSlotEntry(void *, u32, void *, u32, u32);
EC void InventoryMenu_SetAnimatedResourceSpecialSlotEntry(void *, void *, u32, u32);
EC u8 gUnk_086678A0[];
EC u8 gUnk_0858BA28[];

struct F3ItemSaveData
{
    Coop * GetCoop() { return reinterpret_cast<Coop *>(reinterpret_cast<u8 *>(this) + 0x410); }
    Dog * GetDog() { return reinterpret_cast<Dog *>(reinterpret_cast<u8 *>(this) + 0x1c70); }
};

struct F3ItemMenuScene
{
    STRUCT_PAD(0x000, 0x008);
    F3ItemSaveData * saveData;
    STRUCT_PAD(0x00C, 0x07C);
    void * slotMenu;
    STRUCT_PAD(0x080, 0x100);
    HeldItem * heldItem;
    Rucksack * rucksack;
};

enum
{
    F3_ICON_WRAPPED = 0x160,
};

EC SECTION(".text.f3_08091094") void func_08091094(F3ItemMenuScene * self, u32 count)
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
            icon = F3_ICON_WRAPPED;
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
                icon = F3_ICON_WRAPPED;
            InventoryMenu_SetAnimatedResourceSpecialSlotEntry(self->slotMenu, gUnk_086678A0, icon, 1);
            break;
        }
        case HeldItem::KIND_ARTICLE:
        {
            u16 icon = func_0800F258(self->heldItem).GetIconId();
            if (func_0800F294(self->heldItem).IsWrapped())
                icon = F3_ICON_WRAPPED;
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

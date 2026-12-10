#include "prelude.h"
#include "sprite_rendering.hh"
#include "coop.hh"
#include "dog.hh"
#include "farm_house.hh"
#include "held_item.hh"
#include "item.hh"
#include "rucksack.hh"
#include "rucksack_item.hh"

EC void func_0809A3E0(void *);
EC u32 TileHandle_GetTileIndex(void *, u32);
EC u16 ResourceHandle_GetIndex(void *, u32);
EC SpriteOamBuffer * HardwareContext_GetOamBuffer(void *);

struct F3TileOwner
{
    void * registry;
    u32 handle;
};

struct F3GridSprite
{
    i32 y : 8;
    u32 affine_mode : 2;
    u32 object_mode : 2;
    u32 mosaic : 1;
    u32 color_mode : 1;
    u32 shape : 2;
    i32 x : 9;
    u32 affine_index_low : 3;
    u32 horizontal_flip : 1;
    u32 vertical_flip : 1;
    u32 size : 2;
    u32 tile : 10;
    u32 priority : 2;
    u32 palette : 4;
    u32 affine_parameter : 16;
};

struct F3StorageScene
{
    STRUCT_PAD(0x000, 0x300);
    F3TileOwner gridTiles;
    F3TileOwner gridPalette;
};

static inline u32 F3TileIndex(F3TileOwner * owner)
{
    return TileHandle_GetTileIndex(owner, owner->handle);
}

static inline u16 F3PaletteIndex(F3TileOwner * owner)
{
    return ResourceHandle_GetIndex(owner, owner->handle);
}

static inline void F3AppendSprite(SpriteOamBuffer * oam, F3GridSprite const & sprite)
{
    u32 count = oam->sprite_count;
    if (count < ARRAY_COUNT(oam->sprites))
    {
        SpriteAttributes * destination = &oam->sprites[count];
        destination->words[0] = reinterpret_cast<u32 const *>(&sprite)[0];
        reinterpret_cast<u16 *>(destination)[2] = reinterpret_cast<u16 const *>(&sprite)[2];
        oam->sprite_count = count + 1;
    }
}

EC SECTION(".text.f3_08099000") void func_08099000(F3StorageScene * self, u8 drawGrid)
{
    func_0809A3E0(self);
    if (drawGrid == 1)
    {
        F3GridSprite sprite;
        sprite.affine_mode = 0;
        sprite.object_mode = 0;
        sprite.mosaic = 1;
        sprite.color_mode = 0;
        sprite.shape = 2;
        sprite.affine_index_low = 0;
        sprite.horizontal_flip = 0;
        sprite.vertical_flip = 0;
        sprite.size = 0;
        sprite.palette = F3PaletteIndex(&self->gridPalette);
        sprite.affine_parameter = 0;
        sprite.priority = 1;
        for (int row = 0; row <= 4; row++)
        {
            for (int column = 0; column <= 9; column++)
            {
                sprite.x = column * 8 + 0x98;
                sprite.y = static_cast<u8>(row * 16 + 16);
                sprite.tile = static_cast<u16>(F3TileIndex(&self->gridTiles) + (row * 20 + column * 2));
                F3AppendSprite(HardwareContext_GetOamBuffer(self), sprite);
            }
        }
    }
}

struct F3CookingResult
{
    u16 dish;
    u16 staminaBonus;
    i8 fatigueBonus;
    STRUCT_PAD(0x05, 0x14);
};

struct F3CookingState
{
    FarmHouse * GetFarmHouse() { return reinterpret_cast<FarmHouse *>(reinterpret_cast<u8 *>(this) + 0x1f4); }
    HeldItem * GetHeldItem() { return reinterpret_cast<HeldItem *>(reinterpret_cast<u8 *>(this) + 0x1c2c); }
    Rucksack * GetRucksack() { return reinterpret_cast<Rucksack *>(reinterpret_cast<u8 *>(this) + 0x1c38); }
};

struct F3CookingScene
{
    STRUCT_PAD(0x0000, 0x008C);
    F3CookingState * state;
    STRUCT_PAD(0x0090, 0x0348);
    u16 dish;
    STRUCT_PAD(0x034A, 0x2BB0);
    RucksackItem ingredients[8];
    STRUCT_PAD(0x2BD0, 0x33D2);
    u8 inputState;
    STRUCT_PAD(0x33D3, 0x33D4);
    u16 message;
    STRUCT_PAD(0x33D6, 0x33DC);
    u16 lastDish;
};

EC u16 func_080977A0(F3CookingScene *, u16 *, F3CookingResult *);
EC i16 func_08096FB4(F3CookingScene *, RucksackItem const *);
EC i16 func_08097800(F3CookingScene *, F3CookingResult *);
EC void func_0800F3B0(HeldItem *, Food);
EC void func_0800F3E8(HeldItem *, Article);

EC SECTION(".text.f3_080975F4") i16 func_080975F4(F3CookingScene * self)
{
    F3CookingResult result;
    self->dish = func_080977A0(self, &self->dish, &result);
    Fridge * fridge = self->state->GetFarmHouse()->GetFridge();
    int none = -1;
    for (int i = 0; i < 8; i++)
    {
        RucksackItem * ingredient = &self->ingredients[i];
        if (ingredient->IsEmpty())
            continue;
        int slot = func_08096FB4(self, ingredient);
        if (slot == none)
            continue;
        if (slot < 8)
            self->state->GetRucksack()->GetItemAt(slot) = RucksackItem();
        else
            fridge->GetFoodStackAt(slot - 8)->SubtractAmount(1);
    }
    if (self->dish < 0xac)
    {
        Food food(self->dish - 1);
        food.AddBonuses(result.staminaBonus, result.fatigueBonus);
        func_0800F3B0(self->state->GetHeldItem(), food);
    }
    else
    {
        Article article(self->dish - 0xac);
        func_0800F3E8(self->state->GetHeldItem(), article);
    }
    i16 outcome = func_08097800(self, &result);
    if (outcome != 0)
        self->lastDish = self->dish;
    switch (outcome)
    {
        case 0:
            self->message = 3;
            break;
        case 1:
            self->message = 4;
            break;
        case 2:
            self->message = 5;
            break;
        case 3:
            self->message = 6;
            break;
    }
    self->inputState = 0;
    return outcome;
}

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

EC SECTION(".text.f3_08092754") void func_08092754(F3ItemMenuScene * self, u32 count)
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

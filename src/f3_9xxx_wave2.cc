#include "prelude.h"
#include "item.hh"
#include "rucksack_item.hh"

EC u32 func_08096EE8(void * self, RucksackItem * out, u32 page, u32 slot);
EC void ClearInventorySlotCount(void *, u32);

struct F3StorageMenu
{
    u8 pad00[0x78];
    void * slotMenu;
    u8 pad7C[0x2BA7 - 0x7C];
    u8 matchBits[9];
    RucksackItem pending[8];
};

EC void F3ReadFood(Food *, RucksackItem const *) asm("GetFood__C12RucksackItem");

static inline bool F3SameId(u32 a, u32 b)
{
    return a == b;
}

#define F3_FOOD_ID(RESULT, ITEM, PTR) \
    (PTR = reinterpret_cast<Food *>(food), F3ReadFood(PTR, ITEM), RESULT = PTR->GetId())

#define F3_ITEM_ID(RESULT, ITEM, PTR) \
    if (kind == RucksackItem::KIND_FOOD) \
        F3_FOOD_ID(RESULT, ITEM, PTR); \
    else \
        RESULT = (ITEM)->GetArticle().GetId()

EC SECTION(".text.f3_08096FB4") int func_08096FB4(F3StorageMenu * self, RucksackItem const * item)
{
    RucksackItem current;
    u8 food[sizeof(Food)];
    i16 first = -1;
    u32 kind = item->GetKind();
    Food * itemFood, * rucksackFood, * fridgeFood;
    u32 id;
    F3_ITEM_ID(id, item, itemFood);

    for (int i = 0; i < 8; i++)
    {
        func_08096EE8(self, &current, 0, i);
        if (current.IsEmpty() || current.GetKind() != kind)
            continue;
        u32 currentId;
        F3_ITEM_ID(currentId, &current, rucksackFood);
        if (currentId == id)
        {
            self->matchBits[0] |= 1 << i;
            first = first == -1 ? i : first;
        }
    }
    if (kind == RucksackItem::KIND_FOOD)
    {
        for (int i = 8; i < 72; i++)
        {
            func_08096EE8(self, &current, i / 8, i % 8);
            if (current.IsEmpty())
                continue;
            u32 currentId;
            F3_FOOD_ID(currentId, &current, fridgeFood);
            if (F3SameId(id, currentId))
            {
                self->matchBits[i / 8] |= 1 << (i % 8);
                first = first == -1 ? i : first;
            }
        }
    }
    return first;
}

EC SECTION(".text.f3_08097114") void func_08097114(F3StorageMenu * self, RucksackItem const * item)
{
    RucksackItem current;
    u8 food[sizeof(Food)];
    u32 kind = item->GetKind();
    Food * itemFood, * rucksackFood, * fridgeFood, * pendingFood;
    u32 id;
    F3_ITEM_ID(id, item, itemFood);

    for (int i = 0; i < 8; i++)
    {
        func_08096EE8(self, &current, 0, i);
        if (current.IsEmpty() || current.GetKind() != kind)
            continue;
        u32 currentId;
        F3_ITEM_ID(currentId, &current, rucksackFood);
        if (currentId == id)
            self->matchBits[0] &= ~(1 << i);
    }
    if (kind == RucksackItem::KIND_FOOD)
    {
        for (int i = 8; i < 72; i++)
        {
            func_08096EE8(self, &current, i / 8, i % 8);
            if (current.IsEmpty())
                continue;
            u32 currentId;
            F3_FOOD_ID(currentId, &current, fridgeFood);
            if (F3SameId(id, currentId))
                self->matchBits[i / 8] &= ~(1 << (i % 8));
        }
    }
    int i = 0;
    RucksackItem * pending = self->pending;
    for (; i < 8; pending++, i++)
    {
        current = *pending;
        if (current.IsEmpty() || current.GetKind() != kind)
            continue;
        u32 currentId;
        F3_ITEM_ID(currentId, &current, pendingFood);
        if (currentId == id)
        {
            RucksackItem empty;
            *pending = empty;
            ClearInventorySlotCount(self->slotMenu, i);
        }
    }
}

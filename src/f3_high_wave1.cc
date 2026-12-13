#include "prelude.h"
#include "smart_ptr.hh"
#include "item.hh"
#include "rucksack.hh"
#include "held_item.hh"
#include "g5_inventory.hh"

struct F3RecordEntry
{
    u16 id;
    u16 values[8];
    u16 count : 12;
    u16 flag : 1;

    F3RecordEntry() : id(0), count(0), flag(0)
    {
        for (int i = 0; i < 8; i++)
            values[i] = 0;
    }
};

struct F3RecordSource
{
    u16 id;
    u8 unk02[0x12];
};

EC const F3RecordSource gUnk_0810110C[];

struct F3RecordTable
{
    F3RecordEntry entries[128];
    u8 unkA00;
    u8 unkA01;
    u8 unkA02;
    u8 unkA03;
    u8 unkA04;
    u8 unkA05;
    u8 count;

    F3RecordTable() asm("func_0809A8AC") SECTION(".text.f3_0809A8AC");
};

F3RecordTable::F3RecordTable()
{
    unkA00 = 0;
    unkA01 = 0;
    unkA02 = 0;
    unkA03 = 0;
    unkA04 = 0;
    unkA05 = 0;
    u16 previous = 0;
    u16 total = 0;
    for (const F3RecordSource * source = gUnk_0810110C; source->id != 0; source++)
    {
        if (source->id != previous)
        {
            entries[total].id = source->id;
            total++;
            previous = source->id;
        }
    }
    count = total;
}

struct F3SceneFactory
{
    virtual ~F3SceneFactory();
};

typedef SmartPtr<F3SceneFactory> F3SceneFactoryOwner;

extern u8 const vtable_unk_080E7CF4[];

struct F3FlaggedSceneFactory
{
    F3FlaggedSceneFactory(F3SceneFactoryOwner next, u8 * saveData, bool flag)
        : vtable(vtable_unk_080E7CF4), next(next.Move()), saveData(saveData), flag(flag) {}

    void const * vtable;
    F3SceneFactory * next;
    u8 * saveData;
    bool flag;
};

struct F3SceneStep08083B2C
{
    void * vtable;
    void * scene;
    F3SceneFactoryOwner next;
    u32 unk0C[4];
    u8 * saveData;
};

EC u32 func_08082CEC(void *);

F3SceneFactoryOwner F3SceneStep08083B2C_Finish(F3SceneStep08083B2C * self) asm("func_08083B2C") SECTION(".text.f3_08083B2C");

F3SceneFactoryOwner F3SceneStep08083B2C_Finish(F3SceneStep08083B2C * self)
{
    u32 result = func_08082CEC(self->scene);
    if (result == 0)
        return self->next;
    if (result == 1)
        return F3SceneFactoryOwner(reinterpret_cast<F3SceneFactory *>(new F3FlaggedSceneFactory(self->next, self->saveData, false)));
    return F3SceneFactoryOwner(reinterpret_cast<F3SceneFactory *>(new F3FlaggedSceneFactory(self->next, self->saveData, true)));
}

EC bool func_0800F190(HeldItem const *);
EC int GetInventoryGridCellIndex(void *, int, int);
EC char const * InventoryMenu_GetRucksackItemDescription(void *, char *, RucksackItem);
EC void SetMessageWindowTextOptions(void *, char const *, u32, u32);
EC char const gUnk_08100168[];
EC char const gUnk_081003F0[];
EC char const gUnk_081000B0[];

struct F3ToolMenu
{
    u8 pad00[0x80];
    u8 messageWindow[0x18];
    char description[0x64];
    ToolStack * heldTool;
    HeldItem * heldItem;
    Rucksack * rucksack;
};

static inline char const * F3ToolMenu_GetToolText(F3ToolMenu * menu, char * description, Tool const & tool, u32 showCondition)
{
    return InventoryMenu_GetToolDescription(reinterpret_cast<u8 *>(menu), description, &tool, showCondition);
}

// Three menus share this slot-description routine and differ only in the fallback text.
#define F3_TOOL_MENU_SHOW_SLOT_DESCRIPTION(NAME, SEC, EMPTY_TEXT) \
EC SECTION(SEC) void NAME(F3ToolMenu * menu, int index) \
{ \
    char const * text = 0; \
    char * description = menu->description; \
    description[0] = 0; \
    switch (index) \
    { \
    case 0: \
        if (!menu->heldTool->IsEmpty()) \
            text = F3ToolMenu_GetToolText(menu, description, menu->heldTool->GetTool(), 1); \
        break; \
    case 9: \
        if (!func_0800F190(menu->heldItem)) \
            text = InventoryMenu_GetHeldItemDescription(reinterpret_cast<u8 *>(menu), description, menu->heldItem); \
        break; \
    default: \
        if (index <= 8) \
        { \
            Rucksack *& rucksack = menu->rucksack; \
            if (!rucksack->GetToolAt(GetInventoryGridCellIndex(menu, index, 0)).IsEmpty()) \
            { \
                char * toolDescription = menu->description; \
                asm("" : : "r"(toolDescription)); \
                text = F3ToolMenu_GetToolText(menu, toolDescription, rucksack->GetToolAt(GetInventoryGridCellIndex(menu, index, 0)).GetTool(), 0); \
            } \
        } \
        else \
        { \
            RucksackItem item = menu->rucksack->GetItemAt(GetInventoryGridCellIndex(menu, index, 0)); \
            if (!item.IsEmpty()) \
                text = InventoryMenu_GetRucksackItemDescription(menu, description, item); \
        } \
        break; \
    } \
    if (text != 0) \
        SetMessageWindowTextOptions(menu->messageWindow, text, 0, 0); \
    else \
        SetMessageWindowTextOptions(menu->messageWindow, EMPTY_TEXT, 0, 0); \
}

F3_TOOL_MENU_SHOW_SLOT_DESCRIPTION(func_0808BF8C, ".text.f3_0808BF8C", gUnk_081000B0)
F3_TOOL_MENU_SHOW_SLOT_DESCRIPTION(func_08091280, ".text.f3_08091280", gUnk_08100168)
F3_TOOL_MENU_SHOW_SLOT_DESCRIPTION(func_08092940, ".text.f3_08092940", gUnk_081003F0)

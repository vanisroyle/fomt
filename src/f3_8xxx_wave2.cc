#include "prelude.h"

// Owning pointer used by the scene-step code in this unit. It behaves like
// SmartPtr; the handoff refers to the released slot as an untyped pointer,
// which is what lets agbcc drop the temporary's initial store here.
template <typename T>
struct F3Wave2Handoff
{
    F3Wave2Handoff(void * & source, T * value) : source(source), value(value) {}

    T * Take() const
    {
        T * ptr = value;
        source = nullptr;
        return ptr;
    }

    void * & source;
    T * value;
};

template <typename T>
struct F3Wave2Owner
{
    explicit F3Wave2Owner(T * ptr = nullptr) : inner(ptr) {}

    F3Wave2Owner(F3Wave2Owner & other) : inner(other.Move()) {}

    F3Wave2Owner(F3Wave2Handoff<T> const & handoff) : inner(handoff.Take()) {}

    operator F3Wave2Handoff<T>() { return F3Wave2Handoff<T>(*reinterpret_cast<void **>(&inner), inner); }

    ~F3Wave2Owner() { delete inner; }

    T * Move()
    {
        T * tmp = inner;
        inner = nullptr;
        return tmp;
    }

private:
    T * inner;
};

struct F3Wave2SceneFactory
{
    virtual ~F3Wave2SceneFactory();
};

typedef F3Wave2Owner<F3Wave2SceneFactory> F3Wave2SceneFactoryOwner;

extern u8 const vtable_unk_080E5D94[];
extern u8 const vtable_unk_080E5C64[];

struct F3Wave2ArgumentSceneFactory
{
    F3Wave2ArgumentSceneFactory(F3Wave2SceneFactoryOwner next, u8 * saveData, u32 argument)
        : vtable(vtable_unk_080E5D94), next(next.Move()), saveData(saveData), argument(argument) {}

    void const * vtable;
    F3Wave2SceneFactory * next;
    u8 * saveData;
    u32 argument;
};

struct F3Wave2FlaggedArgumentSceneFactory
{
    F3Wave2FlaggedArgumentSceneFactory(F3Wave2SceneFactoryOwner next, u8 * saveData, u32 argument, u32 flags)
        : vtable(vtable_unk_080E5C64), next(next.Move()), saveData(saveData), argument(argument), flags(flags) {}

    void const * vtable;
    F3Wave2SceneFactory * next;
    u8 * saveData;
    u32 argument;
    u8 flags;
};

struct F3SceneStep080881EC
{
    void * vtable;
    void * scene;
    F3Wave2SceneFactoryOwner next;
    u32 unk0C;
    u8 * saveData;
};

EC int func_08086A08(void *);
EC u32 func_08085EEC(void *);

F3Wave2SceneFactoryOwner F3SceneStep080881EC_Finish(F3SceneStep080881EC * self) asm("func_080881EC") SECTION(".text.f3_080881EC");

// Chooses the follow-up scene after the selection menu closes.
F3Wave2SceneFactoryOwner F3SceneStep080881EC_Finish(F3SceneStep080881EC * self)
{
    int chosen = func_08086A08(self->scene);
    if (chosen != -1)
    {
        u32 alternate = func_08085EEC(self->scene);
        u32 mode = alternate ? 2 : 1;
        F3Wave2SceneFactoryOwner inner(reinterpret_cast<F3Wave2SceneFactory *>(new F3Wave2ArgumentSceneFactory(self->next, self->saveData, alternate ? 2 : 1)));
        return F3Wave2SceneFactoryOwner(reinterpret_cast<F3Wave2SceneFactory *>(new F3Wave2FlaggedArgumentSceneFactory(inner, self->saveData, mode, chosen)));
    }
    return self->next;
}

#include "item.hh"
#include "rucksack_item.hh"
#include "held_item.hh"

struct F3Wave2UiEntry
{
    u32 unk00;
    u32 tile;
    u32 palette;

    bool IsBlank() const { return tile == 0 || palette == 0; }
};

struct RucksackUi;

EC F3Wave2UiEntry * GetLeftInventorySpecialUiEntry(void *);
EC F3Wave2UiEntry * GetLeftInventoryUiEntry(void *, u32);
EC F3Wave2UiEntry * GetRightInventoryUiEntry(void *, u32);
EC int GetInventoryGridCellIndex(void *, int, int);
EC Article func_0800F258(HeldItem const *);
EC RucksackItem const * GetItemAt__8RucksackUi(RucksackUi *, u32);
EC void ConfigureMessageWindowPromptChoices(void *, char const *, char const *, char const *, u32, u32, u32);
EC void SetMessageWindowTextOptions(void *, char const *, u32, u32);
EC void AudioPlayer_StartSong(void *, u32);
EC char const * const gUnk_08117ABC;
EC char const * const gUnk_08117ADC;
EC char const gUnk_081000A8[];
EC char const gUnk_081000AC[];

struct F3DiscardMenu
{
    u8 pad00[0x0C];
    u8 audio[0x6C];
    void * leftPanel;
    void * rightPanel;
    u8 messageWindow[0x80];
    HeldItem * heldItem;
    RucksackUi * rucksack;
    u32 promptState;
};

static inline void F3DiscardMenu_Refuse(F3DiscardMenu * menu)
{
    SetMessageWindowTextOptions(menu->messageWindow, gUnk_08117ADC, 0, 0);
    menu->promptState = 2;
    AudioPlayer_StartSong(menu->audio, 0xC7);
}

static inline void F3DiscardMenu_AskToConfirm(F3DiscardMenu * menu)
{
    ConfigureMessageWindowPromptChoices(menu->messageWindow, gUnk_08117ABC, gUnk_081000A8, gUnk_081000AC, 0, 0, 0);
    menu->promptState = 1;
}

// Asks to confirm discarding the chosen slot, or refuses for tools and key items.
EC SECTION(".text.f3_0808BA60") void func_0808BA60(F3DiscardMenu * menu, int index)
{
    if (index <= 8)
    {
        F3Wave2UiEntry * entry;
        if (index == 0)
            entry = GetLeftInventorySpecialUiEntry(menu->leftPanel);
        else
            entry = GetLeftInventoryUiEntry(menu->leftPanel, GetInventoryGridCellIndex(menu, index, 0));
        if (!entry->IsBlank())
            F3DiscardMenu_Refuse(menu);
    }
    else if (index == 9)
    {
        if (!func_0800F190(menu->heldItem))
        {
            switch (func_0800F204(menu->heldItem))
            {
            case HeldItem::KIND_FOOD:
                F3DiscardMenu_AskToConfirm(menu);
                break;
            case HeldItem::KIND_ARTICLE:
                if (!func_0800F258(menu->heldItem).CanBeDiscarded())
                    F3DiscardMenu_Refuse(menu);
                else
                    F3DiscardMenu_AskToConfirm(menu);
                break;
            default:
                F3DiscardMenu_Refuse(menu);
                break;
            }
        }
    }
    else
    {
        if (!GetRightInventoryUiEntry(menu->rightPanel, GetInventoryGridCellIndex(menu, index, 0))->IsBlank())
        {
            RucksackItem item = *GetItemAt__8RucksackUi(menu->rucksack, GetInventoryGridCellIndex(menu, index, 0));
            if (item.GetKind() == RucksackItem::KIND_ARTICLE)
            {
                if (!item.GetArticle().CanBeDiscarded())
                    F3DiscardMenu_Refuse(menu);
                else
                    F3DiscardMenu_AskToConfirm(menu);
            }
            else
                F3DiscardMenu_AskToConfirm(menu);
        }
    }
}

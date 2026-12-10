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

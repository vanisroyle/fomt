// Harvest Sprite minigame wrapper construction, destruction, and scene transitions.
#include "prelude.h"
#include "scene.hh"
#include <new>

struct MinigameWrapper
{
    void * vtable;
    void * state;
};

struct MinigameStateVtable
{
    u32 unknown_00[2];
    void (*destroy)(void *, u32);
};

struct MinigameState
{
    u32 unknown_00;
    MinigameStateVtable * vtable;
};

struct SpriteSceneResult
{
    struct Transfer
    {
        SpriteSceneResult * source;
        AUnk_0800080C * value;
        Transfer(SpriteSceneResult * owner, AUnk_0800080C * ptr) : source(owner), value(ptr) {}
    };

    mutable AUnk_0800080C * inner;

    explicit SpriteSceneResult(AUnk_0800080C * value = nullptr) : inner(value) {}
    SpriteSceneResult(SpriteSceneResult const & other) : inner(other.inner) { other.inner = nullptr; }
    SpriteSceneResult(Transfer const & transfer)
    {
        AUnk_0800080C * value = transfer.value;
        transfer.source->inner = nullptr;
        inner = value;
    }
    ~SpriteSceneResult() { delete inner; }

    Transfer Move()
    {
        return Transfer(this, inner);
    }
};

EC u8 vtable_unk_080E8544[];
EC u8 vtable_unk_080E8560[];
EC void * InitializeSpriteHarvestingScene(void *, void const *);
EC void * func_080C0DCC(void *, void const *);
EC void Scene_DestroyBase(void *, u32);
EC SpriteSceneResult func_080BCCE0(void *);
EC SpriteSceneResult RunSpriteWateringScene(void *);

EC SECTION(".text.g4_080C0D1C") MinigameWrapper * CreateSpriteHarvestingWrapper(
    MinigameWrapper * self, void const * settings) // 0x080C0D1C
{
    self->vtable = vtable_unk_080E8544;
    self->state = InitializeSpriteHarvestingScene(operator new(0x620), settings);
    return self;
}

EC SECTION(".text.g4_080C0D1C") void DestroySpriteHarvestingWrapper(MinigameWrapper * self, u32 flags) // 0x080C0D44
{
    self->vtable = vtable_unk_080E8544;
    MinigameState * state = (MinigameState *) self->state;
    if (state != nullptr)
        state->vtable->destroy(state, 3);
    Scene_DestroyBase(self, flags);
}

EC SECTION(".text.g4_080C0D90") SpriteSceneResult RunSpriteHarvestingWrapper(MinigameWrapper * self) // 0x080C0D90
{
    SpriteSceneResult result = func_080BCCE0(self->state);
    return result.Move();
}

EC SECTION(".text.g4_080C7EA8") MinigameWrapper * CreateSpriteWateringWrapper(
    MinigameWrapper * self, void const * settings) // 0x080C7EA8
{
    self->vtable = vtable_unk_080E8560;
    self->state = func_080C0DCC(operator new(0x98c), settings);
    return self;
}

EC SECTION(".text.g4_080C7EA8") void DestroySpriteWateringWrapper(MinigameWrapper * self, u32 flags) // 0x080C7ED0
{
    self->vtable = vtable_unk_080E8560;
    MinigameState * state = (MinigameState *) self->state;
    if (state != nullptr)
        state->vtable->destroy(state, 3);
    Scene_DestroyBase(self, flags);
}

EC SECTION(".text.g4_080C7F1C") SpriteSceneResult RunSpriteWateringWrapper(MinigameWrapper * self) // 0x080C7F1C
{
    SpriteSceneResult result = RunSpriteWateringScene(self->state);
    return result.Move();
}

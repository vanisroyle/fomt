#include "g1_minigame.hh"

EC void Scene_DestroyBase(void *, int);
EC char const vtable_unk_080E8288[];
EC char const vtable_unk_080E8298[];
EC char const vtable_unk_080E82A8[];
EC char const vtable_unk_080E82B8[];

EC SECTION(".text.g1_080A3BF4") void DestroySpriteWateringMinigameScene(G1SpriteMinigameScene * self, int flags)
{
    self->vtable = vtable_unk_080E8288;
    delete self->next_scene;
    Scene_DestroyBase(self, flags);
}

EC SECTION(".text.g1_080A3C40") void DestroySpriteHarvestMinigameScene(G1SpriteMinigameScene * self, int flags)
{
    self->vtable = vtable_unk_080E8298;
    delete self->next_scene;
    Scene_DestroyBase(self, flags);
}

EC SECTION(".text.g1_080A3C8C") void DestroySpriteFeedingMinigameScene(G1SpriteMinigameScene * self, int flags)
{
    self->vtable = vtable_unk_080E82A8;
    delete self->next_scene;
    Scene_DestroyBase(self, flags);
}

EC SECTION(".text.g1_080A3C24") void * InitializeSpriteWateringMinigameScene(void * storage, void * factory, void * context, u32 argument)
{
    u8 * output = static_cast<u8 *>(storage);
    u8 * source = static_cast<u8 *>(factory);
    *reinterpret_cast<char const **>(output) = vtable_unk_080E8288;
    void * next = *reinterpret_cast<void **>(source);
    *reinterpret_cast<void **>(source) = 0;
    *reinterpret_cast<void **>(output + 4) = next;
    *reinterpret_cast<void **>(output + 8) = context;
    *reinterpret_cast<u32 *>(output + 12) = argument;
    return storage;
}

EC SECTION(".text.g1_080A3C70") void * InitializeSpriteHarvestMinigameScene(void * storage, void * factory, void * context, u32 argument)
{
    u8 * output = static_cast<u8 *>(storage);
    u8 * source = static_cast<u8 *>(factory);
    *reinterpret_cast<char const **>(output) = vtable_unk_080E8298;
    void * next = *reinterpret_cast<void **>(source);
    *reinterpret_cast<void **>(source) = 0;
    *reinterpret_cast<void **>(output + 4) = next;
    *reinterpret_cast<void **>(output + 8) = context;
    *reinterpret_cast<u32 *>(output + 12) = argument;
    return storage;
}

EC SECTION(".text.g1_080A3CBC") void * InitializeSpriteFeedingMinigameScene(void * storage, void * factory, void * context, u32 argument)
{
    u8 * output = static_cast<u8 *>(storage);
    u8 * source = static_cast<u8 *>(factory);
    *reinterpret_cast<char const **>(output) = vtable_unk_080E82A8;
    void * next = *reinterpret_cast<void **>(source);
    *reinterpret_cast<void **>(source) = 0;
    *reinterpret_cast<void **>(output + 4) = next;
    *reinterpret_cast<void **>(output + 8) = context;
    *reinterpret_cast<u32 *>(output + 12) = argument;
    return storage;
}

EC SECTION(".text.g1_080A3CD8") void * InitializeSpriteMinigameScriptScene(void * storage, void * factory, void * context)
{
    u8 * output = static_cast<u8 *>(storage);
    u8 * source = static_cast<u8 *>(factory);
    *reinterpret_cast<char const **>(output) = vtable_unk_080E82B8;
    void * next = *reinterpret_cast<void **>(source);
    *reinterpret_cast<void **>(source) = 0;
    *reinterpret_cast<void **>(output + 4) = next;
    *reinterpret_cast<void **>(output + 8) = context;
    return storage;
}

#include "scene.hh"
#include <stdlib.h>
#include <string.h>
#include "dma_queue.hh"

struct TileResource
{
    u32 owner;
    u32 handle;
};

struct CopyableMapSpriteResource
{
    u32 graphics;
    TileResource tiles;
    u16 size;
    u32 commandCount;
    u8 commands[16];
    void const * vtable;
};

struct MapSpriteWithPlayback
{
    CopyableMapSpriteResource resource;
    u32 playback[5];
    u8 flags[4];
    u32 frame;
    u16 tileIndex;
    u32 resourceId;
    u8 state;
    u8 delay;
};

struct CursorTile
{
    u32 const * pixels;
    TileResource tile;
    u8 needsUpload;
};

struct MessageCursorTiles
{
    void const * vtable;
    u32 unknown;
    CursorTile * banks[3];
    u8 padding[5];
    u8 pendingLayout;
    u8 pendingUpload;
};

struct ScriptDmaCommandList
{
    u32 count;
    DmaCommand commands[0];
};

struct ScriptDmaCommandTask
{
    u32 task[3];
    ScriptDmaCommandList * list;
};

struct MessageArticleSubstitution
{
    u8 hasArticle;
    u8 padding[3];
    char name[32];
};

struct MessageItemChoice
{
    u32 padding;
    u16 itemId;
    u8 firstName;
    u8 secondName;
};

struct MenuResourceKey
{
    u32 index;
    u32 resource;
};

struct MenuResourceNode
{
    u8 color;
    MenuResourceNode * parent;
    MenuResourceNode * left;
    MenuResourceNode * right;
    MenuResourceKey item;
};

struct MenuResourceIndex
{
    u32 compare;
    MenuResourceNode * header;
    u32 size;
};

struct CategoryMenuInsertion
{
    MenuResourceNode * node;
    u8 inserted;
};

typedef void (*ResourceDestroy)(void *, u32);

EC MenuResourceNode * RetreatMenuResourceIndex(MenuResourceNode *);

EC void TileHeapOwner_Destroy(TileResource *, u32);
EC void TileHandle_Release(TileResource *, u32);
EC void ResourceHandles_Destroy(TileResource *, u32);
EC void ResourceHandle_Release(TileResource *, u32);
EC void DestroyMessageWindow(void *, u32);
EC void HardwareContext_Destroy(void *, u32);
EC void CpuFastSet(u32 const *, u32 *, u32);
EC void __builtin_delete(void *);
EC void ConstructArticle(void *, u32) asm("__7ArticleUi");
EC char const * GetArticleName(void const *) asm("GetName__C7Article");
EC void SetActivityAnimation(void *, u32) asm("func_0805E860");
EC u32 UpdateActivityNpcWandering(void *, void *, u32);
EC void PlaySideEntitySong(void *, u32);
EC i32 RollEntityMovementRandom(i32);
EC u32 GetActivityAnimationFlags(void *) asm("func_0805E8F0");
EC u8 const vtable_unk_080E681C[];
EC u8 const vtable_unk_080E7568[];
EC u8 const vtable_unk_080E7908[];
EC u8 const gEntityVtable[] asm("__vt_7AEntity");
EC CopyableMapSpriteResource * CopyMapSpriteTileResource(CopyableMapSpriteResource *, CopyableMapSpriteResource const *);
EC u32 TileHandle_GetTileIndex(TileResource *);
EC char const gUnk_08100AD2[][29];
EC char const gUnk_08100BD7[][29];
EC void ConstructFood(void *, u32) asm("__4FoodUi");
EC char const * GetFoodName(void const *) asm("GetName__C4Food");
EC void DestroyPanelDrawCommands(void *, u32);
EC u8 const vtable_unk_080E85AC[];
EC u8 const vtable_unk_080E76F8[];
EC u8 const vtable_unk_080E5A28[];
EC void DisplayFade_Destroy(void *, u32);
EC void DestroyScriptEngine(void *, u32) asm("_._13AScriptEngine");
EC void Scene_DestroyBase(void *, u32);
EC u8 const vtable_unk_080E7708[];
EC u8 const vtable_unk_080E7714[];
EC u8 const vtable_unk_080E7728[];
EC void RebalanceMenuResourceIndex(MenuResourceNode *, MenuResourceNode **);
EC void * RetryAllocationWithFailureHandler(u32);
EC void TaskList_Destroy(void *, u32);
EC void VBlankDispatcher_Destroy(void *, u32);
EC u8 const vtable_unk_080E5C08[];

inline void ReleaseTileResource(TileResource * resource)
{
    TileHandle_Release(resource, resource->handle);
    TileHeapOwner_Destroy(resource, 2);
}

inline void ReleaseOwnedResource(TileResource * resource)
{
    ResourceHandle_Release(resource, resource->handle);
    ResourceHandles_Destroy(resource, 2);
}

#define LINKONCE_END(section) asm(".pushsection " section ",\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.before_animal_assignment.080D3C78") void DestroyGameSceneGraphicsResources(u8 * scene, u32 flags)
{
    {
        register u32 offset asm("r0") = 0x6d20;
        asm("" : "+l"(offset));
        ReleaseOwnedResource(reinterpret_cast<TileResource *>(scene + offset));
    }

    {
        register u32 offset asm("r1") = 0x6d18;
        asm("" : "+l"(offset));
        ReleaseTileResource(reinterpret_cast<TileResource *>(scene + offset));
    }

    {
        register u32 offset asm("r2") = 0x6d10;
        asm("" : "+l"(offset));
        ReleaseOwnedResource(reinterpret_cast<TileResource *>(scene + offset));
    }

    {
        register u32 offset asm("r0") = 0x6d08;
        asm("" : "+l"(offset));
        ReleaseTileResource(reinterpret_cast<TileResource *>(scene + offset));
    }

    {
        register u32 offset asm("r1") = 0x6d00;
        asm("" : "+l"(offset));
        ReleaseOwnedResource(reinterpret_cast<TileResource *>(scene + offset));
    }

    {
        register u32 offset asm("r2") = 0x6cf8;
        asm("" : "+l"(offset));
        ReleaseTileResource(reinterpret_cast<TileResource *>(scene + offset));
    }

    {
        register u32 offset asm("r0") = 0x6cf0;
        asm("" : "+l"(offset));
        ReleaseTileResource(reinterpret_cast<TileResource *>(scene + offset));
    }

    {
        register u32 offset asm("r1") = 0x6ce8;
        asm("" : "+l"(offset));
        ReleaseOwnedResource(reinterpret_cast<TileResource *>(scene + offset));
    }

    {
        register u32 offset asm("r2") = 0x6ce0;
        asm("" : "+l"(offset));
        ReleaseTileResource(reinterpret_cast<TileResource *>(scene + offset));
    }

    {
        register u32 offset asm("r0") = 0x6cd8;
        asm("" : "+l"(offset));
        ReleaseTileResource(reinterpret_cast<TileResource *>(scene + offset));
    }

    {
        register u32 offset asm("r1") = 0x6cd0;
        asm("" : "+l"(offset));
        ReleaseTileResource(reinterpret_cast<TileResource *>(scene + offset));
    }

    {
        register u32 offset asm("r2") = 0x6cc8;
        asm("" : "+l"(offset));
        ReleaseOwnedResource(reinterpret_cast<TileResource *>(scene + offset));
    }

    {
        register u32 offset asm("r0") = 0x6cc0;
        asm("" : "+l"(offset));
        ReleaseTileResource(reinterpret_cast<TileResource *>(scene + offset));
    }

    {
        register u32 offset asm("r1") = 0x6cb8;
        asm("" : "+l"(offset));
        ReleaseOwnedResource(reinterpret_cast<TileResource *>(scene + offset));
    }

    {
        register u32 offset asm("r2") = 0x6cb0;
        asm("" : "+l"(offset));
        ReleaseTileResource(reinterpret_cast<TileResource *>(scene + offset));
    }

    {
        register u32 offset asm("r0") = 0x6ca8;
        asm("" : "+l"(offset));
        ReleaseTileResource(reinterpret_cast<TileResource *>(scene + offset));
    }

    {
        register u32 offset asm("r1") = 0x6ca0;
        asm("" : "+l"(offset));
        ReleaseOwnedResource(reinterpret_cast<TileResource *>(scene + offset));
    }

    {
        register u32 offset asm("r2") = 0x6c98;
        asm("" : "+l"(offset));
        ReleaseTileResource(reinterpret_cast<TileResource *>(scene + offset));
    }

    {
        register u32 offset asm("r0") = 0x6c90;
        asm("" : "+l"(offset));
        ReleaseOwnedResource(reinterpret_cast<TileResource *>(scene + offset));
    }

    {
        register u32 offset asm("r1") = 0x6c88;
        asm("" : "+l"(offset));
        ReleaseTileResource(reinterpret_cast<TileResource *>(scene + offset));
    }

    {
        register u32 offset asm("r2") = 0x6c80;
        asm("" : "+l"(offset));
        ReleaseOwnedResource(reinterpret_cast<TileResource *>(scene + offset));
    }

    {
        register u32 offset asm("r0") = 0x6c78;
        asm("" : "+l"(offset));
        ReleaseTileResource(reinterpret_cast<TileResource *>(scene + offset));
    }

    register u32 resourceOffset asm("r1") = 0x6C74;
    asm("" : "+l"(resourceOffset));
    ResourceHandles_Destroy(reinterpret_cast<TileResource *>(scene + resourceOffset), 2);
    register u32 tileOffset asm("r2") = 0x6C70;
    asm("" : "+l"(tileOffset));
    TileHeapOwner_Destroy(reinterpret_cast<TileResource *>(scene + tileOffset), 2);
    register u32 firstWindow asm("r1") = 0x6A70;
    asm("" : "+l"(firstWindow));
    register void const ** window asm("r0") = reinterpret_cast<void const **>(scene + firstWindow);
    asm("" : "+l"(window));
    register void const * table asm("r1") = vtable_unk_080E5A28;
    asm("" : "+l"(table));
    *window = table;
    register u32 nextWindow asm("r2") = 0x6A40;
    asm("" : "+l"(nextWindow));
    *reinterpret_cast<void const **>(scene + nextWindow) = table;
    nextWindow -= 0x30;
    asm("" : "+l"(nextWindow));
    window = reinterpret_cast<void const **>(scene + nextWindow);
    asm("" : "+l"(window));
    *window = table;
    HardwareContext_Destroy(scene, flags);
}
LINKONCE_END(".text.linkonce.before_animal_assignment.080D3C78")

EC SECTION(".text.linkonce.before_animal_assignment.080D4130") u8* ResetGameScenePositionEntry(u8 * entry)
{
    register u8 * record asm("r0") = entry;
    asm("" : "+l"(record));
    register u32 initialFlags asm("r2") = record[0];
    asm("" : "+l"(initialFlags), "+l"(record));
    register u32 inactiveMask asm("r1") = ~3U;
    asm("" : "+l"(inactiveMask));
    inactiveMask &= initialFlags;
    asm("" : "+l"(inactiveMask));
    record[0] = inactiveMask;
    register u8 * packed asm("r4") = record + 2;
    asm("" : "+l"(packed));
    register u32 defaultLocation asm("r5") = 0x234;
    asm("" : "+l"(defaultLocation));
    register u32 firstWord asm("r2") = *reinterpret_cast<u16 *>(record + 2);
    asm("" : "+l"(firstWord));
    register u32 highMask asm("r3") = ~0x3FFU;
    asm("" : "+l"(highMask));
    register u32 update asm("r1") = highMask;
    asm("" : "+l"(update));
    update &= firstWord;
    update |= defaultLocation;
    *reinterpret_cast<u16 *>(record + 2) = update;
    register u32 control asm("r5") = packed[1];
    asm("" : "+l"(control));
    register u32 lowMask asm("r2") = 3;
    asm("" : "+l"(lowMask));
    update = lowMask;
    asm("" : "+l"(update));
    update &= control;
    packed[1] = update;
    control = *reinterpret_cast<u16 *>(packed + 2);
    asm("" : "+l"(control));
    update = highMask;
    asm("" : "+l"(update));
    update &= control;
    *reinterpret_cast<u16 *>(packed + 2) = update;
    update = packed[3];
    asm("" : "+l"(update));
    lowMask &= update;
    packed[3] = lowMask;
    update = *reinterpret_cast<u16 *>(packed + 4);
    asm("" : "+l"(update));
    highMask &= update;
    *reinterpret_cast<u16 *>(packed + 4) = highMask;
    return record;
}
LINKONCE_END(".text.linkonce.before_animal_assignment.080D4130")

EC SECTION(".text.linkonce.before_npc_wrappers.080DB0EC") void DestroyScriptSceneTaskOwner(u8 * scene, u32 flags)
{
    *reinterpret_cast<void const **>(scene + 0xF4) = vtable_unk_080E5C08;
    __builtin_delete(*reinterpret_cast<void **>(scene + 0xF0));
    void * buffer = *reinterpret_cast<void **>(scene + 0xD0);
    if (buffer)
        free(buffer);

    {
        u8 * child = *reinterpret_cast<u8 **>(scene + 184);
        if (child)
            (*reinterpret_cast<ResourceDestroy **>(child + 4))[2](child, 3);
    }

    {
        u8 * child = *reinterpret_cast<u8 **>(scene + 180);
        if (child)
            (*reinterpret_cast<ResourceDestroy **>(child + 4))[2](child, 3);
    }

    {
        u8 * child = *reinterpret_cast<u8 **>(scene + 176);
        if (child)
            (*reinterpret_cast<ResourceDestroy **>(child))[2](child, 3);
    }

    {
        u8 * child = *reinterpret_cast<u8 **>(scene + 172);
        if (child)
            DestroyMessageWindow(child, 3);
    }

    {
        u8 * child = *reinterpret_cast<u8 **>(scene + 168);
        if (child)
            (*reinterpret_cast<ResourceDestroy **>(child))[2](child, 3);
    }

    {
        u8 * child = *reinterpret_cast<u8 **>(scene + 164);
        if (child)
            (*reinterpret_cast<ResourceDestroy **>(child))[2](child, 3);
    }

    {
        u8 * child = *reinterpret_cast<u8 **>(scene + 160);
        if (child)
            DisplayFade_Destroy(child, 3);
    }

    TaskList_Destroy(scene + 0x6C, 2);
    VBlankDispatcher_Destroy(scene + 0x68, 2);
    register u8 * end asm("r1") = *reinterpret_cast<u8 **>(scene + 4);
    asm("" : "+l"(end));
    for (u8 * current = *reinterpret_cast<u8 **>(scene); current != end; current += 0x10)
        asm("" : "+l"(current));
    register void * entries asm("r0") = *reinterpret_cast<void **>(scene);
    asm("" : "+l"(entries));
    if (entries)
        free(entries);
    if (flags & 1)
        __builtin_delete(scene);
}
LINKONCE_END(".text.linkonce.before_npc_wrappers.080DB0EC")

struct FloatingParticleCollection
{
    u32 count;
    MapSpriteWithPlayback sprites[5];
};

struct FloatingParticleAnimation
{
    u16 clip[2];
    u8 variant;
    u8 padding[3];
};

struct NpcFloatingParticles;
struct GameObject;
struct MapSpriteAnimationOwner;
struct MapSpriteAnimationMethods
{
    void * slots[31];
    void * (*animationBank)(MapSpriteAnimationOwner *);
};

struct MapSpriteAnimationOwner
{
    MapSpriteAnimationMethods const * methods;
};

EC MapSpriteWithPlayback * CopyMapSpritePlaybackState(MapSpriteWithPlayback *, MapSpriteWithPlayback const *);
EC void DestroyMapSpriteResource(MapSpriteWithPlayback *, u32);
EC FloatingParticleAnimation const gUnk_080F1684[];
EC u8 const gUnk_080F1672[];
EC u32 const gUnk_080F1678[];

// Add the byte offset to the animation table base in place.
#define INDEX_STYLE(offset, base, result) \
    asm(".syntax unified\n\tadds %0, %0, %1\n\t.syntax divided" : "+l"(offset) : "l"(base)); \
    FloatingParticleAnimation const * result = reinterpret_cast<FloatingParticleAnimation const *>(offset)

EC SECTION(".text.linkonce.after_npc_wrappers.080DCB7C") NpcFloatingParticles * InitializeNpcFloatingParticles(NpcFloatingParticles * output, GameObject * owner, u32 alternateBank)
{
    register FloatingParticleCollection * collection asm("r8") = reinterpret_cast<FloatingParticleCollection *>(output);
    register MapSpriteAnimationOwner * graphics asm("sl") = reinterpret_cast<MapSpriteAnimationOwner *>(owner);
    register u32 alternate asm("r2") = alternateBank;
    asm("" : "+h"(collection), "+h"(graphics));
    asm("" : "+l"(alternate));
    struct OutgoingArguments
    {
        u32 palettes;
        u32 tiles;
        u8 special;
    };
    struct SpriteFrame
    {
        OutgoingArguments args;
        MapSpriteWithPlayback playback;
        u32 alternateBank;
        u32 index;
        u8 * activeAddress;
        u8 * flagAddress;
    };
    SpriteFrame frame;
    frame.alternateBank = static_cast<u8>(alternate);
    asm("" : "+m"(frame.alternateBank));
    register u32 zero asm("r0") = 0;
    asm("" : "+l"(zero));
    register FloatingParticleCollection * list asm("r1") = collection;
    asm("" : "+l"(list));
    list->count = zero;
    register MapSpriteWithPlayback * sprite asm("r5");
    // Address the temporary sprite in its original stack slot.
    asm("add %0, sp, #12" : "=l"(sprite) : "m"(frame.index));
    register MapSpriteAnimationOwner * graphicsObject asm("r2") = graphics;
    asm("" : "+l"(graphicsObject));
    register void const * bank asm("r1") = graphicsObject->methods->animationBank(graphics);
    asm("" : "+l"(bank));
    register u32 alternateStyle asm("r3") = frame.alternateBank;
    asm("" : "+l"(alternateStyle));
    register u32 clip asm("r2");
    if (alternateStyle)
        clip = gUnk_080F1684[0].clip[1];
    else
        clip = gUnk_080F1684[0].clip[0];
    register u8 * initialFlag asm("r4");
    // Set the palette, tile, and mode stack arguments; keep the mode byte address for later particles.
    asm volatile(
        "mov r0, #6\n\tstr r0, [sp]\n\tmov r0, #29\n\tstr r0, [sp, #4]\n\t"
        "add %2, sp, #8\n\tmov r0, #0\n\tstrb r0, [%2]\n\tadd r0, %4, #0\n\tmov r3, %5\n\tbl InitializeAnimatedMapSpriteSinglePalette"
        : "+l"(bank), "+l"(clip), "=l"(initialFlag)
        : "2"(initialFlag), "l"(sprite), "h"(graphics)
        : "r0", "r3", "lr", "cc", "memory");
    sprite->frame = 200 << 15;
    register u16 * firstSpeed asm("r1") = &sprite->tileIndex;
    asm("" : "+l"(firstSpeed));
    register u32 speedValue asm("r0") = 0x96;
    asm("" : "+l"(speedValue));
    *firstSpeed = speedValue << 1;
    sprite->resourceId = 0x2666;
    register FloatingParticleAnimation const * initialStyle asm("r0") = gUnk_080F1684;
    asm("" : "+l"(initialStyle));
    register u32 variant asm("r1") = initialStyle->variant;
    asm("" : "+l"(variant));
    register u8 * variantField asm("r0") = &sprite->state;
    asm("" : "+l"(variantField));
    *variantField = variant;
    register u8 * activeField asm("r1") = &sprite->delay;
    asm("" : "+l"(activeField));
    *activeField = 1;
    register FloatingParticleCollection * firstList asm("r0") = collection;
    asm("" : "+l"(firstList));
    register u32 firstCount asm("r1") = firstList->count;
    asm("" : "+l"(firstCount));
    frame.flagAddress = initialFlag;
    asm("" : "+m"(frame.flagAddress));
    if (firstCount <= 4)
    {
        MapSpriteWithPlayback * slot = collection->sprites + firstCount;
        if (slot)
        {
            register MapSpriteWithPlayback * source asm("r1");
            // Address the temporary sprite in its original stack slot.
            asm("add %0, sp, #12" : "=l"(source) : "m"(frame.index));
            CopyMapSpritePlaybackState(slot, source);
        }
        list = collection;
        asm("" : "+l"(list));
        ++list->count;
    }
    {
        register MapSpriteWithPlayback * toDestroy asm("r0");
        // Address the temporary sprite in its original stack slot.
        asm("add %0, sp, #12" : "=l"(toDestroy) : "m"(frame.index));
        DestroyMapSpriteResource(toDestroy, 2);
    }
    register u32 firstIndex asm("r2") = 0;
    asm("" : "+l"(firstIndex));
    frame.index = firstIndex;
    asm("" : "+m"(frame.index));
    MapSpriteWithPlayback * nextSprite;
    // Address the temporary sprite in its original stack slot.
    asm("add %0, sp, #12" : "=l"(nextSprite) : "m"(frame.index));
    register u8 * activeAddress asm("r3");
    // Keep the temporary sprite's active byte address for the particle loop.
    asm("mov %0, sp\n\tadd %0, #89" : "=l"(activeAddress) : "m"(frame.index));
    frame.activeAddress = activeAddress;
    asm("" : "+m"(frame.activeAddress));
    register u32 nextIndex asm("r2");
    {
        // Back edge for the randomized particles.
        asm volatile("3:" : : : "memory");
        register i32 animation asm("r6") = rand() % 3;
        asm("" : "+l"(animation));
        register u32 position asm("r5") = static_cast<u32>(rand()) % 480;
        asm("" : "+l"(position));
        register u8 const * speeds asm("r4") = gUnk_080F1672;
        asm("" : "+l"(speeds));
        register i32 speedIndex asm("r0") = rand() % 3;
        asm("" : "+l"(speedIndex));
        // Address the selected speed-table byte.
        asm(".syntax unified\n\tadds %0, %0, %1\n\t.syntax divided" : "+l"(speedIndex) : "l"(speeds));
        register u8 const * speedAddress asm("r0") = reinterpret_cast<u8 const *>(speedIndex);
        asm("" : "+l"(speedAddress));
        register u32 speed asm("r4") = *speedAddress;
        asm("" : "+l"(speed));
        register u32 accelerationOffset asm("r0") = (rand() % 3) * 4;
        asm("" : "+l"(accelerationOffset));
        register u32 const * accelerations asm("r1") = gUnk_080F1678;
        asm("" : "+l"(accelerations));
        // Address the selected acceleration-table word.
        asm(".syntax unified\n\tadds %0, %0, %1\n\t.syntax divided" : "+l"(accelerationOffset) : "l"(accelerations));
        register u32 acceleration asm("sb") = *reinterpret_cast<u32 const *>(accelerationOffset);
        asm("" : "+h"(acceleration));
        graphicsObject = graphics;
        asm("" : "+l"(graphicsObject));
        bank = graphicsObject->methods->animationBank(graphics);
        asm("" : "+l"(bank));
        alternateStyle = frame.alternateBank;
        asm("" : "+l"(alternateStyle));
        if (alternateStyle)
        {
            register u32 animationOffset asm("r0") = animation * 8;
            asm("" : "+l"(animationOffset));
            register FloatingParticleAnimation const * styles asm("r2") = gUnk_080F1684;
            asm("" : "+l"(styles));
            INDEX_STYLE(animationOffset, styles, style);
            clip = style->clip[1];
        }
        else
        {
            register u32 animationOffset asm("r0") = animation * 8;
            asm("" : "+l"(animationOffset));
            register FloatingParticleAnimation const * styles asm("r3") = gUnk_080F1684;
            asm("" : "+l"(styles));
            INDEX_STYLE(animationOffset, styles, style);
            clip = style->clip[0];
        }
        // Reuse the mode byte slot while initializing the randomized particle.
        asm volatile(
        "mov r0, #6\n\tstr r0, [sp]\n\tmov r0, #29\n\tstr r0, [sp, #4]\n\t"
        "mov r0, #0\n\tldr r3, [sp, #104]\n\tstrb r0, [r3]\n\tadd r0, %3, #0\n\tmov r3, %4\n\tbl InitializeAnimatedMapSpriteSinglePalette"
        : "+l"(bank), "+l"(clip)
        : "m"(frame.flagAddress), "l"(nextSprite), "h"(graphics)
        : "r0", "r3", "lr", "cc", "memory");
        register u32 fixedPosition asm("r0") = position << 16;
        asm("" : "+l"(fixedPosition));
        asm("" : "+l"(nextSprite));
        // Store the particle's fixed-point position.
        asm("str %1, [%0, #64]" : : "l"(nextSprite), "l"(fixedPosition) : "memory");
        register u16 * nextSpeed asm("r0") = &nextSprite->tileIndex;
        asm("" : "+l"(nextSpeed));
        *nextSpeed = speed;
        register u32 fixedAcceleration asm("r0") = acceleration;
        // Store the particle's fixed-point acceleration.
        asm("str %1, [%0, #72]" : : "l"(nextSprite), "l"(fixedAcceleration) : "memory");
        register u32 animationOffset asm("r0") = animation * 8;
        asm("" : "+l"(animationOffset));
        register FloatingParticleAnimation const * styles asm("r1") = gUnk_080F1684;
        asm("" : "+l"(styles));
        INDEX_STYLE(animationOffset, styles, style);
        variant = style->variant;
        asm("" : "+l"(variant));
        variantField = &nextSprite->state;
        asm("" : "+l"(variantField));
        *variantField = variant;
        register u32 active asm("r0") = 1;
        asm("" : "+l"(active));
        register u8 * nextActive asm("r2") = frame.activeAddress;
        asm("" : "+l"(nextActive));
        *nextActive = active;
        register FloatingParticleCollection * nextList asm("r3") = collection;
        asm("" : "+l"(nextList));
        register u32 nextCount asm("r1") = nextList->count;
        asm("" : "+l"(nextCount));
        if (nextCount <= 4)
        {
            MapSpriteWithPlayback * slot = collection->sprites + nextCount;
            if (slot)
            {
                register MapSpriteWithPlayback * source asm("r1");
                // Address the temporary sprite in its original stack slot.
                asm("add %0, sp, #12" : "=l"(source) : "m"(frame.index));
                CopyMapSpritePlaybackState(slot, source);
            }
            list = collection;
            asm("" : "+l"(list));
            ++list->count;
        }
        {
            register MapSpriteWithPlayback * toDestroy asm("r0");
            // Address the temporary sprite in its original stack slot.
            asm("add %0, sp, #12" : "=l"(toDestroy) : "m"(frame.index));
            DestroyMapSpriteResource(toDestroy, 2);
        }
        nextIndex = frame.index + 1;
        asm("" : "+l"(nextIndex));
        frame.index = nextIndex;
        asm("" : : "m"(frame.index));
        // Generate four randomized particles with a backward unsigned branch.
        asm volatile("cmp %0, #3\n\tbls 3b" : : "l"(nextIndex) : "cc", "memory");
    }
    return reinterpret_cast<NpcFloatingParticles *>(collection);
}
#undef INDEX_STYLE


EC SECTION(".text.linkonce.after_npc_wrappers.080DCD2C") MapSpriteWithPlayback* CopyMapSpritePlaybackState(MapSpriteWithPlayback * sprite, MapSpriteWithPlayback const * source)
{
    CopyMapSpriteTileResource(&sprite->resource, &source->resource);
    sprite->resource.vtable = vtable_unk_080E681C;
    struct PlaybackWords { u32 words[5]; };
    *reinterpret_cast<PlaybackWords *>(sprite->playback) =
        *reinterpret_cast<PlaybackWords const *>(source->playback);
    sprite->flags[0] = source->flags[0];
    sprite->flags[1] = source->flags[1];
    sprite->flags[2] = source->flags[2];
    sprite->flags[3] = source->flags[3];
    sprite->frame = source->frame;
    sprite->tileIndex = source->tileIndex;
    sprite->resourceId = source->resourceId;
    sprite->state = source->state;
    sprite->delay = source->delay;
    return sprite;
}
LINKONCE_END(".text.linkonce.after_npc_wrappers.080DCD2C")

EC SECTION(".text.linkonce.after_npc_wrappers.080DCF4C") void DestroyNpcSpriteLayerController(u8 * controller, u32 flags)
{
    struct ControllerFields
    {
        u32 padding[4];
        u8 * layers;
        void const * vtable;
        u8 * updates;
    };
    register void const * derivedVtable asm("r0") = vtable_unk_080E7568;
    asm("" : "+l"(derivedVtable));
    register ControllerFields * fields asm("r1") = reinterpret_cast<ControllerFields *>(controller);
    asm("" : "+l"(fields));
    fields->vtable = derivedVtable;
    register u8 * layers asm("r0") = fields->layers;
    asm("" : "+l"(layers));
    if (layers)
    {
        register u8 * updateBase asm("r1") = fields->updates;
        asm("" : "+l"(updateBase));
        register u32 index asm("r6") = 0;
        asm("" : "+l"(index));
        u32 count = *reinterpret_cast<u32 *>(layers + 8);
        if (index < count)
        {
            register u8 * update asm("r5") = updateBase;
            register void ** layer asm("r4") = reinterpret_cast<void **>(layers + 0xC);
            asm("" : "+l"(update), "+l"(layer));
            do
            {
                void * item = *layer;
                if (item)
                {
                    typedef void (*UpdateLayer)(void *, u8 *);
                    (*reinterpret_cast<UpdateLayer **>(static_cast<u8 *>(item) + 0x4C))[5](item, update);
                }
                update += 0x10;
                ++layer;
                ++index;
            } while (index < count);
        }
    }
    register void const * baseVtable asm("r0") = gEntityVtable;
    asm("" : "+l"(baseVtable));
    register ControllerFields * base asm("r2") = reinterpret_cast<ControllerFields *>(controller);
    asm("" : "+l"(base));
    base->vtable = baseVtable;
    u8 * owned = base->layers;
    if (owned)
        (*reinterpret_cast<ResourceDestroy **>(owned + 4))[2](owned, 3);
    if (flags & 1)
        __builtin_delete(controller);
}
LINKONCE_END(".text.linkonce.after_npc_wrappers.080DCF4C")

EC SECTION(".text.linkonce.after_npc_wrappers.080DD460") void UpdateSingingActivitySpriteVariant11(u8 * actor)
{
    i8 * state = reinterpret_cast<i8 *>(actor + 0x62);
    switch (*state)
    {
    case 0:
    {
        if ((rand() >> 4) & 3)
            PlaySideEntitySong(actor, 0xCF);
        register i32 frames asm("r1") = (RollEntityMovementRandom(2) + 6) * 60;
        asm("" : "+l"(frames));
        *reinterpret_cast<i16 *>(actor + 0x60) = frames;
        *state = 1;
        break;
    }
    case 1:
        if (--*reinterpret_cast<i16 *>(actor + 0x60) < 0)
            *state = 0;
        break;
    }
    u8 * initialFrame = actor + 0x47;
    if (!*initialFrame)
    {
        register i32 secondBit asm("r0") = GetActivityAnimationFlags(actor + 0x30) << 30;
        asm("" : "+l"(secondBit));
        if (secondBit < 0)
            actor[0x44] = 1;
    }
    else
        *initialFrame = 0;
}
LINKONCE_END(".text.linkonce.after_npc_wrappers.080DD460")

EC SECTION(".text.linkonce.after_npc_wrappers.080DD7E4") void UpdateActivitySpriteWanderingVariant8(u8 * actor)
{
    if (!UpdateActivityNpcWandering(actor, actor + 0x50, 0x8000))
        return;
    register i32 facing asm("r6") = static_cast<i8>(actor[0x62]);
    asm("" : "+l"(facing));
    u32 animation;
    register u8 * state asm("r0");
    register u8 active asm("r1");
    if (facing == 0)
    {
        animation = *reinterpret_cast<u32 *>(actor + 0x50) + 0x658;
        if (*reinterpret_cast<u16 *>(actor + 4) == animation)
            return;
        SetActivityAnimation(actor + 0x30, animation);
        state = actor + 0x44;
        active = 1;
        asm("" : "+l"(state), "+l"(active));
        state[0] = active;
        state += 2;
        *state = facing;
    }
    else
    {
        animation = *reinterpret_cast<u32 *>(actor + 0x50) + 0x65C;
        if (*reinterpret_cast<u16 *>(actor + 4) == animation)
            return;
        SetActivityAnimation(actor + 0x30, animation);
        state = actor + 0x44;
        register u8 initialFrame asm("r2") = 0;
        asm("" : "+l"(initialFrame));
        active = 1;
        asm("" : "+l"(state), "+l"(active));
        state[0] = active;
        state += 2;
        *state = initialFrame;
    }
    asm("" : "+l"(state), "+l"(active));
    ++state;
    asm("" : "+l"(state));
    *state = active;
    *reinterpret_cast<u16 *>(actor + 4) = animation;
}
LINKONCE_END(".text.linkonce.after_npc_wrappers.080DD7E4")

EC SECTION(".text.linkonce.after_npc_wrappers.080DD8BC") void UpdateActivitySpriteWanderingVariant7(u8 * actor)
{
    if (!UpdateActivityNpcWandering(actor, actor + 0x50, 0x8000))
        return;
    register i32 facing asm("r6") = static_cast<i8>(actor[0x62]);
    asm("" : "+l"(facing));
    u32 animation;
    register u8 * state asm("r0");
    register u8 active asm("r1");
    if (facing == 0)
    {
        animation = *reinterpret_cast<u32 *>(actor + 0x50) + 0x877;
        if (*reinterpret_cast<u16 *>(actor + 4) == animation)
            return;
        SetActivityAnimation(actor + 0x30, animation);
        state = actor + 0x44;
        active = 1;
        asm("" : "+l"(state), "+l"(active));
        state[0] = active;
        state += 2;
        *state = facing;
    }
    else
    {
        animation = *reinterpret_cast<u32 *>(actor + 0x50) + 0x87B;
        if (*reinterpret_cast<u16 *>(actor + 4) == animation)
            return;
        SetActivityAnimation(actor + 0x30, animation);
        state = actor + 0x44;
        register u8 initialFrame asm("r2") = 0;
        asm("" : "+l"(initialFrame));
        active = 1;
        asm("" : "+l"(state), "+l"(active));
        state[0] = active;
        state += 2;
        *state = initialFrame;
    }
    asm("" : "+l"(state), "+l"(active));
    ++state;
    asm("" : "+l"(state));
    *state = active;
    *reinterpret_cast<u16 *>(actor + 4) = animation;
}
LINKONCE_END(".text.linkonce.after_npc_wrappers.080DD8BC")

EC SECTION(".text.linkonce.after_npc_wrappers.080E0908") void DestroyScriptSceneBase(void * owner, u32 flags)
{
    u8 * scene = static_cast<u8 *>(owner);
    *reinterpret_cast<void const **>(scene + 8) = vtable_unk_080E7708;
    *reinterpret_cast<void const **>(scene + 0x358) = vtable_unk_080E7714;
    *reinterpret_cast<void const **>(scene) = vtable_unk_080E7728;

        {
            register u32 offset asm("r1") = 904;
            asm("" : "+l"(offset));
            register void ** slot asm("r0") = reinterpret_cast<void **>(scene + offset);
            asm("" : "+l"(slot));
            void * child = *slot;
            if (child)
                free(child);
        }

        {
            register u32 offset asm("r1") = 880;
            asm("" : "+l"(offset));
            register void ** slot asm("r0") = reinterpret_cast<void **>(scene + offset);
            asm("" : "+l"(slot));
            void * child = *slot;
            if (child)
                DisplayFade_Destroy(child, 3);
        }

        {
            register u32 offset asm("r1") = 876;
            asm("" : "+l"(offset));
            register void ** slot asm("r0") = reinterpret_cast<void **>(scene + offset);
            asm("" : "+l"(slot));
            void * child = *slot;
            if (child)
                DestroyMessageWindow(child, 3);
        }

        {
            register u32 offset asm("r1") = 872;
            asm("" : "+l"(offset));
            register void ** slot asm("r0") = reinterpret_cast<void **>(scene + offset);
            asm("" : "+l"(slot));
            void * child = *slot;
            if (child)
                (*reinterpret_cast<ResourceDestroy **>(child))[2](child, 3);
        }

        {
            register u32 offset asm("r1") = 860;
            asm("" : "+l"(offset));
            register void ** slot asm("r0") = reinterpret_cast<void **>(scene + offset);
            asm("" : "+l"(slot));
            void * child = *slot;
            if (child)
                (*reinterpret_cast<ResourceDestroy **>(child))[2](child, 3);
        }

    DestroyScriptEngine(scene + 0xC, 0);
    HardwareContext_Destroy(scene + 4, 0);
    Scene_DestroyBase(scene, flags);
}
LINKONCE_END(".text.linkonce.after_npc_wrappers.080E0908")

EC SECTION(".text.linkonce.after_script_search.080E0F90") u32 UploadDirtyMessageCursorTiles(ScriptDmaCommandTask * task)
{
    register MessageCursorTiles * cursor asm("r8") = reinterpret_cast<MessageCursorTiles *>(task->list);
    asm("" : "+h"(cursor));
    register i32 group asm("r1") = 0;
    do
    {
        i32 index = 0;
        asm("" : "+l"(index), "+l"(group));
        register u32 offset asm("r0") = group * 4;
        asm("" : "+l"(offset), "+l"(group));
        ++group;
        register i32 nextGroup asm("r9") = group;
        asm("" : "+h"(nextGroup));
        register MessageCursorTiles * base asm("r1") = cursor;
        asm("" : "+l"(base));
        register CursorTile ** bank asm("r6") = reinterpret_cast<CursorTile **>(offset + reinterpret_cast<u32>(base));
        asm("" : "+l"(bank));
        bank += 2;
        asm("" : "+l"(bank));
        do
        {
            register CursorTile * tiles asm("r0") = *bank;
            asm("" : "+l"(tiles));
            register u32 tileOffset asm("r1") = index * sizeof(CursorTile);
            asm("" : "+l"(tileOffset));
            CursorTile * tile = reinterpret_cast<CursorTile *>(reinterpret_cast<u8 *>(tiles) + tileOffset);
            if (tile->needsUpload)
            {
                register TileResource * resource asm("r2") = &tile->tile;
                asm("" : "+l"(resource));
                register u32 handle asm("r1") = resource->handle;
                asm("" : "+l"(handle));
                if (static_cast<i32>(-handle | handle) < 0)
                {
                    u32 const * data = tile->pixels + 1;
                    asm("" : "+l"(data));
                    u32 index = TileHandle_GetTileIndex(resource);
                    CpuFastSet(data, reinterpret_cast<u32 *>(0x06010000 + index * 32), 0x40);
                }
                tile->needsUpload = 0;
            }
            ++index;
        } while (index <= 6);
        group = nextGroup;
    } while (group <= 2);
    register MessageCursorTiles * first asm("r1") = cursor;
    asm("" : "+l"(first));
    if (first->pendingLayout)
        first->pendingLayout = 0;
    register MessageCursorTiles * second asm("r1") = cursor;
    asm("" : "+l"(second));
    if (second->pendingUpload)
        second->pendingUpload = 0;
    return 0;
}
LINKONCE_END(".text.linkonce.after_script_search.080E0F90")

EC SECTION(".text.linkonce.after_script_search.080E105C") void DestroyMessageCursorTiles(MessageCursorTiles * cursor, u32 flags)
{
    CursorTile ** first = cursor->banks;
    asm("" : "+l"(first));
    if (first)
    {
        CursorTile ** bank = cursor->banks + 3;
        if (first != bank)
        {
            do
            {
                register CursorTile * tiles asm("r0") = *--bank;
                asm("" : "+l"(tiles));
                register u32 offset asm("r1") = 8;
                asm("" : "+l"(offset));
                register CursorTile ** firstBank asm("r1") =
                    reinterpret_cast<CursorTile **>(offset + reinterpret_cast<u32>(cursor));
                asm("" : "+l"(firstBank));
                register CursorTile ** start asm("r9") = firstBank;
                asm("" : "+h"(start));
                if (tiles)
                {
                    CursorTile * firstTile = tiles;
                    CursorTile * tile = firstTile + 7;
                    asm("" : "+l"(firstTile));
                    asm("" : "+l"(tile));
                    while (firstTile != tile)
                    {
                        --tile;
                        ReleaseTileResource(&tile->tile);
                        __builtin_delete(const_cast<u32 *>(tile->pixels));
                    }
                    __builtin_delete(firstTile);
                }
                first = start;
            } while (first != bank);
        }
    }
    cursor->vtable = vtable_unk_080E7908;
    if (flags & 1)
        __builtin_delete(cursor);
}
LINKONCE_END(".text.linkonce.after_script_search.080E105C")

EC SECTION(".text.linkonce.after_farm_report.080E2EA4") MenuResourceNode** InsertCategoryMenuResourceNode(MenuResourceNode ** result, MenuResourceIndex * tree, MenuResourceNode * hint, MenuResourceNode * position, MenuResourceKey const * input, u32 forceRight)
{
    register MenuResourceKey const * item asm("r4") = input;
    asm("" : "+l"(item));
    register MenuResourceNode * parent asm("r5") = position;
    asm("" : "+l"(parent));
    MenuResourceNode * node;
    if (parent == tree->header)
        goto insertLeft;
    if (forceRight)
        goto insertRight;
    if (hint)
        goto insertLeft;
    {
        register MenuResourceKey const * parentKey asm("r2") = &parent->item;
        asm("" : "+l"(parentKey));
        register u32 less asm("r3") = 0;
        asm("" : "+l"(less));
        register u32 category asm("r1") = reinterpret_cast<u8 const *>(item)[0];
        register u32 parentCategory asm("r0") = reinterpret_cast<u8 const *>(&parent->item)[0];
        asm("" : "+l"(category), "+l"(parentCategory));
        if (category < parentCategory)
            goto keyIsLess;
        else
        {
            asm("" : "+l"(category), "+l"(parentCategory));
            if (!(parentCategory < category) &&
                reinterpret_cast<u8 const *>(item)[1] < reinterpret_cast<u8 const *>(parentKey)[1])
                goto keyIsLess;
        }
        goto keyCompared;
    keyIsLess:
        less = 1;
    keyCompared:
        if (less)
            goto insertLeft;
    }
    goto insertRight;
    if (true)
    {
    insertLeft:
        register MenuResourceNode * allocated asm("r1") = static_cast<MenuResourceNode *>(malloc(sizeof(MenuResourceNode)));
        asm("" : "+l"(allocated));
        if (!allocated)
            allocated = static_cast<MenuResourceNode *>(RetryAllocationWithFailureHandler(sizeof(MenuResourceNode)));
        register MenuResourceKey * value asm("r2") = &allocated->item;
        asm("" : "+l"(value));
        if (value)
        {
            allocated->item.index = item->index;
            reinterpret_cast<u8 *>(value)[4] = reinterpret_cast<u8 const *>(item)[4];
        }
        node = allocated;
        parent->left = node;
        if (parent == tree->header)
        {
            parent->parent = node;
            tree->header->right = node;
        }
        else if (parent == tree->header->left)
            tree->header->left = node;
    }
    else
    {
    insertRight:
        register MenuResourceNode * allocated asm("r1") = static_cast<MenuResourceNode *>(malloc(sizeof(MenuResourceNode)));
        asm("" : "+l"(allocated));
        if (!allocated)
            allocated = static_cast<MenuResourceNode *>(RetryAllocationWithFailureHandler(sizeof(MenuResourceNode)));
        register MenuResourceKey * value asm("r2") = &allocated->item;
        asm("" : "+l"(value));
        if (value)
        {
            allocated->item.index = item->index;
            reinterpret_cast<u8 *>(value)[4] = reinterpret_cast<u8 const *>(item)[4];
        }
        node = allocated;
        parent->right = node;
        if (parent == tree->header->right)
            tree->header->right = node;
    }
    node->parent = parent;
    node->left = 0;
    node->right = 0;
    RebalanceMenuResourceIndex(node, &tree->header->parent);
    ++tree->size;
    *result = node;
    return result;
}
LINKONCE_END(".text.linkonce.after_farm_report.080E2EA4")

EC SECTION(".text.linkonce.after_farm_report.080E2F74") CategoryMenuInsertion * InsertUniqueCategoryMenuResource(CategoryMenuInsertion * output, MenuResourceIndex * index, MenuResourceKey const * value)
{
    CategoryMenuInsertion * result = output;
    register MenuResourceIndex * tree asm("r8") = index;
    register MenuResourceKey const * item asm("r6") = value;
    asm("" : "+h"(tree), "+l"(item));
    MenuResourceNode * parent = index->header;
    MenuResourceNode * hint = parent->parent;
    u32 less = 1;
    if (hint)
    {
        register u32 key asm("r2") = reinterpret_cast<u8 const *>(item)[0];
        asm("" : "+l"(key));
        do
        {
            parent = hint;
            register u8 const * current asm("r1") = reinterpret_cast<u8 const *>(&parent->item);
            asm("" : "+l"(current));
            register u32 before asm("r3") = 0;
            asm("" : "+l"(before));
            u32 other = reinterpret_cast<u8 const *>(&parent->item)[0];
            if (key < other || (!(other < key) && reinterpret_cast<u8 const *>(item)[1] < current[1]))
                before = 1;
            less = before;
            asm("" : "+l"(less));
            asm("" : "+l"(hint));
            hint = less ? hint->left : hint->right;
        } while (hint);
    }
    struct InsertFrame
    {
        MenuResourceKey const * key;
        u32 forceRight;
        MenuResourceNode * previous;
        MenuResourceNode * firstOrInserted;
        MenuResourceNode * insertedAtStart;
    };
    InsertFrame frame;
    frame.previous = parent;
    MenuResourceNode * insertedNode;
    register u8 inserted asm("r1");
    register u32 precedes asm("r0");
    register MenuResourceNode * predecessor asm("ip");
    asm("" : "+m"(frame.previous));
    if (less)
    {
        register MenuResourceIndex * currentIndex asm("r1") = tree;
        asm("" : "+l"(currentIndex));
        frame.firstOrInserted = currentIndex->header->left;
        asm("" : : "m"(frame.firstOrInserted));
        u32 isFirst = 0;
        asm("" : "+l"(isFirst));
        if (parent == frame.firstOrInserted)
            isFirst = 1;
        if (isFirst)
        {
            {
                register MenuResourceKey const * keyForCall asm("r6") = item;
                register MenuResourceNode * hintForCall asm("r4") = hint;
                register MenuResourceNode * parentForCall asm("r5") = parent;
                // Pass the key and forceRight flag on the stack; return the leftmost node in insertedAtStart.
                asm volatile("str %0, [sp]\n\tmov r0, #0\n\tstr r0, [sp, #4]\n\tadd r0, sp, #16\n\tmov r1, %1\n\tadd r2, %2, #0\n\tadd r3, %3, #0\n\tbl InsertCategoryMenuResourceNode"
                    :
                    : "l"(keyForCall), "h"(tree), "l"(hintForCall), "l"(parentForCall)
                    : "r0", "r1", "r2", "r3", "lr", "cc", "memory");
                asm("" : "=m"(frame.insertedAtStart));
            }
            inserted = true;
            asm("" : "+l"(inserted));
            insertedNode = frame.insertedAtStart;
            goto setResult;
        }
        frame.previous = RetreatMenuResourceIndex(parent);
    }
    {
        register MenuResourceNode * previous asm("r0") = frame.previous;
        asm("" : "+l"(previous));
        register u8 const * key asm("r3") = reinterpret_cast<u8 const *>(&previous->item);
        asm("" : "+l"(key));
        register u32 before asm("sb") = 0;
        asm("" : "+h"(before));
        register u32 previousFirst asm("r2") = reinterpret_cast<u8 const *>(&previous->item)[0];
        register u32 itemFirst asm("r1") = reinterpret_cast<u8 const *>(item)[0];
        asm("" : "+l"(previousFirst), "+l"(itemFirst));
        predecessor = previous;
        asm("" : "+h"(predecessor));
        if (previousFirst < itemFirst || (!(itemFirst < previousFirst) && key[1] < reinterpret_cast<u8 const *>(item)[1]))
            before = 1;
        asm("" : "+h"(before));
        precedes = before;
        asm("" : "+l"(precedes), "+h"(predecessor));
    }
    if (precedes)
    {
        {
            register MenuResourceKey const * keyForCall asm("r6") = item;
            register MenuResourceNode * hintForCall asm("r4") = hint;
            register MenuResourceNode * parentForCall asm("r5") = parent;
            // Pass the key and forceRight flag on the stack; return the new node in firstOrInserted.
            asm volatile("str %0, [sp]\n\tmov r0, #0\n\tstr r0, [sp, #4]\n\tadd r0, sp, #12\n\tmov r1, %1\n\tadd r2, %2, #0\n\tadd r3, %3, #0\n\tbl InsertCategoryMenuResourceNode"
                :
                : "l"(keyForCall), "h"(tree), "l"(hintForCall), "l"(parentForCall)
                : "r0", "r1", "r2", "r3", "lr", "cc", "memory");
            asm("" : "=m"(frame.firstOrInserted));
        }

        inserted = true;
        asm("" : "+l"(inserted));
        insertedNode = frame.firstOrInserted;
    setResult:
        result->node = insertedNode;
        result->inserted = inserted;
    }
    else
    {
        result->node = predecessor;
        result->inserted = precedes;
    }
    return result;
}
LINKONCE_END(".text.linkonce.after_farm_report.080E2F74")

EC SECTION(".text.linkonce.after_farm_report.080E3B80") MessageArticleSubstitution* BuildJoybusItemNameSubstitution(MessageArticleSubstitution * result, MessageItemChoice const * item, i32 selector)
{
    char text[32];
    register char const * name asm("r5");
    register char const * nameForLength asm("r0");
    switch (selector)
    {
    case 0xF0:
    {
        register u32 index asm("r0") = item->firstName;
        asm("" : "+l"(index));
        register u32 offset asm("r1") = index * 29;
        asm("" : "+l"(offset));
        register char const * table asm("r0") = reinterpret_cast<char const *>(gUnk_08100AD2);
        asm("" : "+l"(table));
        name = reinterpret_cast<char const *>(offset + reinterpret_cast<u32>(table));
        asm("" : "+l"(name));
        nameForLength = name;
        asm("" : "+l"(nameForLength));
        goto copyName;
    }
    case 0xF1:
    {
        register u32 index asm("r0") = item->secondName;
        asm("" : "+l"(index));
        register u32 offset asm("r1") = index * 29;
        asm("" : "+l"(offset));
        register char const * table asm("r0") = reinterpret_cast<char const *>(gUnk_08100BD7);
        asm("" : "+l"(table));
        name = reinterpret_cast<char const *>(offset + reinterpret_cast<u32>(table));
        asm("" : "+l"(name));
        nameForLength = name;
        asm("" : "+l"(nameForLength));
        goto copyName;
    }
    case 0xFF:
        if (item->itemId <= 0xAB)
        {
            u32 food;
            ConstructFood(&food, item->itemId - 1);
            nameForLength = GetFoodName(&food);
        }
        else
        {
            u32 article;
            ConstructArticle(&article, item->itemId - 0xAC);
            nameForLength = GetArticleName(&article);
        }
        name = nameForLength;
        asm("" : "+l"(name) : "l"(nameForLength));
        break;
    default:
        goto noName;
    }
    copyName:
    {
        u32 size = strlen(nameForLength);
        if (size > 31)
            size = 31;
        memcpy(text, name, size);
        text[size] = 0;
        result->hasArticle = 1;
        strcpy(result->name, text);
        asm("" : : "r"(size));
        return result;
    }
    noName:
    text[0] = 0;
    result->hasArticle = 0;
    strcpy(result->name, text);
    return result;
}
LINKONCE_END(".text.linkonce.after_farm_report.080E3B80")

EC SECTION(".text.linkonce.after_farm_report.080E3C3C") void DestroyJoybusItemExchangeScene(u8 * data, u32 flags)
{
    *reinterpret_cast<void const **>(data + 0x33D8) = vtable_unk_080E76F8;

        {
            register u32 offset asm("r1") = 808;
            asm("" : "+l"(offset));
            ReleaseTileResource(reinterpret_cast<TileResource *>(data + offset));
        }

        {
            register u32 offset asm("r2") = 800;
            asm("" : "+l"(offset));
            ReleaseOwnedResource(reinterpret_cast<TileResource *>(data + offset));
        }

        {
            register u32 offset asm("r0") = 792;
            asm("" : "+l"(offset));
            ReleaseTileResource(reinterpret_cast<TileResource *>(data + offset));
        }

        {
            register u32 offset asm("r1") = 784;
            asm("" : "+l"(offset));
            ReleaseTileResource(reinterpret_cast<TileResource *>(data + offset));
        }

        {
            register u32 offset asm("r2") = 776;
            asm("" : "+l"(offset));
            ReleaseOwnedResource(reinterpret_cast<TileResource *>(data + offset));
        }

        {
            register u32 offset asm("r0") = 768;
            asm("" : "+l"(offset));
            ReleaseTileResource(reinterpret_cast<TileResource *>(data + offset));
        }

        {
            register u32 offset asm("r1") = 760;
            asm("" : "+l"(offset));
            ReleaseOwnedResource(reinterpret_cast<TileResource *>(data + offset));
        }

        {
            register u32 offset asm("r2") = 752;
            asm("" : "+l"(offset));
            ReleaseTileResource(reinterpret_cast<TileResource *>(data + offset));
        }

        {
            register u32 offset asm("r0") = 744;
            asm("" : "+l"(offset));
            ReleaseOwnedResource(reinterpret_cast<TileResource *>(data + offset));
        }

        {
            register u32 offset asm("r1") = 736;
            asm("" : "+l"(offset));
            ReleaseTileResource(reinterpret_cast<TileResource *>(data + offset));
        }

    register u32 offset asm("r2") = 0x128;
    asm("" : "+l"(offset));
    register void const ** finalWindow asm("r0") = reinterpret_cast<void const **>(data + offset);
    asm("" : "+l"(finalWindow));
    register void const * baseTable asm("r4") = vtable_unk_080E5A28;
    asm("" : "+l"(baseTable));
    *finalWindow = baseTable;
    register u8 * window asm("r0") = data + 0xF8;
    asm("" : "+l"(window));
    *reinterpret_cast<void const **>(window) = baseTable;
    window -= 0x30;
    asm("" : "+l"(window));
    *reinterpret_cast<void const **>(window) = baseTable;
    window -= 0x30;
    asm("" : "+l"(window));
    *reinterpret_cast<void const **>(window) = baseTable;
    DestroyMessageWindow(window - 0x18, 2);
    register u8 * child asm("r1");

        child = *reinterpret_cast<u8 **>(data + 124);
        asm("" : "+l"(child));
        if (child)
        {
            register u32 offset asm("r2") = 0x84 << 2;
            asm("" : "+l"(offset));
            register u8 * slot asm("r0") = child + offset;
            asm("" : "+l"(slot));
            (*reinterpret_cast<ResourceDestroy **>(slot))[2](child, 3);
        }

        child = *reinterpret_cast<u8 **>(data + 120);
        asm("" : "+l"(child));
        if (child)
        {
            register u32 offset asm("r2") = 0x84 << 2;
            asm("" : "+l"(offset));
            register u8 * slot asm("r0") = child + offset;
            asm("" : "+l"(slot));
            (*reinterpret_cast<ResourceDestroy **>(slot))[2](child, 3);
        }

    *reinterpret_cast<void const **>(data + 0x10) = baseTable;
    HardwareContext_Destroy(data, flags);
}
LINKONCE_END(".text.linkonce.after_farm_report.080E3C3C")

EC SECTION(".text.linkonce.after_farm_report.080E5898") void DestroyPanelTileAndDrawBuffers(u8 * owner, u32 destructionFlags)
{
    register u8 * panel asm("r5") = owner;
    register u32 flags asm("r8") = destructionFlags;
    asm("" : "+l"(panel), "+h"(flags));
    *reinterpret_cast<void const **>(panel + 0x210) = vtable_unk_080E85AC;
    register u32 ownedOffset asm("r1") = 0x2EC;
    asm("" : "+l"(ownedOffset));
    register u8 * ownedStart asm("r0") = panel + ownedOffset;
    asm("" : "+l"(ownedStart));
    if (ownedStart)
    {
        ownedOffset += 0x40;
        asm("" : "+l"(ownedOffset));
        u8 * end = panel + ownedOffset;
        if (ownedStart != end)
        {
            u8 * first = panel + 0x2EC;
            asm("" : "+l"(first));
            do
            {
                end -= 8;
                ReleaseOwnedResource(reinterpret_cast<TileResource *>(end));
            } while (first != end);
        }
    }
    register u32 tileOffset asm("r1") = 0x2AC;
    asm("" : "+l"(tileOffset));
    register u8 * tileStart asm("r0") = panel + tileOffset;
    asm("" : "+l"(tileStart));
    tileOffset -= 0x94;
    asm("" : "+l"(tileOffset));
    u8 * commands = panel + tileOffset;
    asm("" : "+l"(commands));
    if (tileStart)
    {
        tileOffset += 0xD4;
        asm("" : "+l"(tileOffset));
        u8 * end = panel + tileOffset;
        if (tileStart != end)
        {
            u8 * first = panel + 0x2AC;
            asm("" : "+l"(first));
            do
            {
                end -= 8;
                ReleaseTileResource(reinterpret_cast<TileResource *>(end));
            } while (first != end);
        }
    }
    register u32 resourceOffset asm("r1") = 0x2A4;
    asm("" : "+l"(resourceOffset));
    ReleaseOwnedResource(reinterpret_cast<TileResource *>(panel + resourceOffset));
    register u32 tilesOffset asm("r0") = 0x29C;
    asm("" : "+l"(tilesOffset));
    ReleaseTileResource(reinterpret_cast<TileResource *>(panel + tilesOffset));
    register u32 vectorOffset asm("r1") = 0x214;
    asm("" : "+l"(vectorOffset));
    register u8 * commandVector asm("r2") = panel + vectorOffset;
    asm("" : "+l"(commandVector));
    register u32 count asm("r1") = *reinterpret_cast<u32 *>(commandVector);
    asm("" : "+l"(count));
    u8 * end = commandVector + 4 + count * 12;
    for (u8 * current = commands; current != end; current += 12)
        asm("" : "+l"(current));
    DestroyPanelDrawCommands(panel, flags);
}
LINKONCE_END(".text.linkonce.after_farm_report.080E5898")

#undef LINKONCE_END

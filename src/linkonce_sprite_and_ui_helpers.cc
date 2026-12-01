#include "scene.hh"
#include <stddef.h>
#include <stdlib.h>

struct MessageWindow;
struct MapSpriteResource;
EC void DestroyMessageWindow(MessageWindow *, u32);
EC void DestroyMapSpriteResource(MapSpriteResource *, u32);
EC void HardwareContext_Destroy(void *, u32);
EC u8 const gBaseTextSubstitutionsVTable[] asm("vtable_unk_080E76F8");
EC u8 const gBaseReactionSpriteVTable[] asm("vtable_unk_080E65E0");
EC u8 const gBaseMapSpriteResourceVTable[] asm("vtable_unk_080E61A0");
EC u8 const gBaseEntityVTable[] asm("__vt_7AEntity");
EC u8 const vtable_unk_080E5A28[];
EC void DestroyNpcEntityBase(void *, u32) asm("_._10ANpcEntity");
EC void DestroySceneFactoryBase(void *, u32) asm("_._13AUnk_0800080C");
EC void * __builtin_new(u32);

struct LinkonceSceneFactory
{
    void const * vtable;
    SmartPtr<AUnk_0800080C> next;
    void * context;
    u32 arguments[4];
    u8 argument;
};

struct LinkonceOwnedHandle
{
    void * owner;
    u32 handle;
};

struct PortraitPrintContext
{
    STRUCT_PAD(0x00, 0x10);
    void const * vtable;
    STRUCT_PAD(0x14, 0xA8);
    LinkonceOwnedHandle tiles;
    LinkonceOwnedHandle resource;
};

struct LinkonceCacheNode
{
    u8 color;
    LinkonceCacheNode * parent;
    LinkonceCacheNode * left;
    LinkonceCacheNode * right;
    u32 key;
    u32 value;
};

struct LinkonceCacheTree
{
    u32 bookkeeping;
    LinkonceCacheNode * header;
    u32 size;
};

struct LinkonceMapBuffers
{
    STRUCT_PAD(0x00, 0xA4);
    LinkonceCacheTree tree;
};

struct LayerSetMethods
{
    u32 prefix[2];
    void (*destroy)(void *, u32);
    void (*update)(void *);
};

struct LinkonceResourcePanel
{
    STRUCT_PAD(0x00, 0x08);
    void * resource;
    void const * vtable;
    STRUCT_PAD(0x10, 0x124);
    u32 count;
    u64 entries[0];
};

struct OwnedRenderObject
{
    u32 prefix;
    LayerSetMethods const * methods;
};

struct LinkonceTextMenu
{
    STRUCT_PAD(0x00, 0x10);
    void const * vtable;
    STRUCT_PAD(0x14, 0x78);
    void * first;
    void * second;
    u8 window[1];
};

struct SavedActivitySprite
{
    STRUCT_PAD(0x00, 0x50);
    u32 direction;
    i16 x;
    i16 y;
};
struct SavedActivityPosition
{
    u8 kind : 4;
    u8 flags : 4;
    u32 direction;
    i16 x;
    i16 y;
};

typedef SmartPtr<AScene> LinkonceSceneResult;
inline void * operator new(size_t, LinkonceSceneResult * address) { return address; }

EC AScene * InitializeParameterizedNestedScriptScene(void *, AUnk_0800080C **, void *, u8, u32, u32, u32, u32) asm("func_08083A7C");
EC AScene * InitializeOwnedScriptSceneWithContextPair(void *, AUnk_0800080C **, void *, u32) asm("func_0806D8C8");
EC void ResourceHandle_Release(LinkonceOwnedHandle *, u32);
EC void ResourceHandles_Destroy(LinkonceOwnedHandle *, u32);
EC void TileHandle_Release(LinkonceOwnedHandle *, u32);
EC void TileHeapOwner_Destroy(LinkonceOwnedHandle *, u32);
EC void DestroyMapTileCacheSubtree(LinkonceCacheTree *, LinkonceCacheNode *);
EC void DestroyMapBuffers(LinkonceMapBuffers *, u32);

inline void WalkReportEntries(u8 * base)
{
    u8 * vector = base + 0x124;
    u64 * end = reinterpret_cast<u64 *>(vector + sizeof(u32) + *reinterpret_cast<u32 *>(vector) * sizeof(u64));
    u64 * first = reinterpret_cast<u64 *>(base + 0x128);
    while (first != end)
        ++first;
}

#define LINKONCE_END(section) asm(".pushsection " section ",\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.before_npc_wrappers.080DB404") LinkonceSceneResult * CreateOwnedScriptSceneWithContextPair(LinkonceSceneResult * result, LinkonceSceneFactory * factory)
{
    AUnk_0800080C * next = factory->next.Move();
    LinkonceSceneResult scene(InitializeOwnedScriptSceneWithContextPair(__builtin_new(8), &next, factory->context, factory->arguments[0]));
    new (result) LinkonceSceneResult(static_cast<LinkonceSceneResult::MoveReference>(scene));
    return result;
}
LINKONCE_END(".text.linkonce.before_npc_wrappers.080DB404")

#define DESTROY_SCRIPT_SCENE_FACTORY(section, name) \
    EC SECTION(section) void name(LinkonceSceneFactory * factory, u32 flags) \
    { \
        factory->next.~SmartPtr<AUnk_0800080C>(); \
        DestroySceneFactoryBase(factory, flags); \
    } \
    LINKONCE_END(section)

DESTROY_SCRIPT_SCENE_FACTORY(".text.linkonce.before_npc_wrappers.080DB44C", DestroyScriptSceneFactoryWithContextPair)
DESTROY_SCRIPT_SCENE_FACTORY(".text.linkonce.before_npc_wrappers.080DB4C8", DestroyScriptSceneFactoryWithByteArgument)
DESTROY_SCRIPT_SCENE_FACTORY(".text.linkonce.before_npc_wrappers.080DB540", DestroyScriptSceneFactoryWithWordArgument)
DESTROY_SCRIPT_SCENE_FACTORY(".text.linkonce.before_npc_wrappers.080DB5B8", DestroyAlternateScriptSceneFactoryWithWordArgument)

#undef DESTROY_SCRIPT_SCENE_FACTORY

EC SECTION(".text.linkonce.before_npc_wrappers.080DC068") LinkonceSceneResult * CreateParameterizedNestedScriptScene(LinkonceSceneResult * result, LinkonceSceneFactory * factory)
{
    AUnk_0800080C * next = factory->next.Move();
    LinkonceSceneResult scene(InitializeParameterizedNestedScriptScene(__builtin_new(32), &next, factory->context,
        factory->argument, factory->arguments[0], factory->arguments[1], factory->arguments[2], factory->arguments[3]));
    new (result) LinkonceSceneResult(static_cast<LinkonceSceneResult::MoveReference>(scene));
    return result;
}
LINKONCE_END(".text.linkonce.before_npc_wrappers.080DC068")

#define DESTROY_MAP_SPRITE_RESOURCE(section, name) \
    EC SECTION(section) void name(MapSpriteResource * self, u32 flags) \
    { \
        DestroyMapSpriteResource(self, flags); \
    } \
    LINKONCE_END(section)

DESTROY_MAP_SPRITE_RESOURCE(".text.linkonce.before_npc_wrappers.080DC5A8", DestroyMapSpriteResourceFromRenderInterface)
DESTROY_MAP_SPRITE_RESOURCE(".text.linkonce.before_npc_wrappers.080DC834", DestroyMapSpriteResourceFromEffectInterface)

#undef DESTROY_MAP_SPRITE_RESOURCE

#define DESTROY_BASE_MAP_SPRITE_RESOURCE(section, name) \
    EC SECTION(section) void name(u8 * self, u32 flags) \
    { \
        *reinterpret_cast<void const **>(self + 0) = gBaseMapSpriteResourceVTable; \
        if (flags & 1) \
            delete self; \
    } \
    LINKONCE_END(section)

DESTROY_BASE_MAP_SPRITE_RESOURCE(".text.linkonce.before_npc_wrappers.080DC5B4", DestroyMapSpriteResourceBase)
DESTROY_BASE_MAP_SPRITE_RESOURCE(".text.linkonce.before_npc_wrappers.080DC5D4", DestroyAlternateMapSpriteResourceBase)

#undef DESTROY_BASE_MAP_SPRITE_RESOURCE

#define DESTROY_TWO_LAYER_REACTION_SPRITE(section, name) \
    EC SECTION(section) void name(u8 * sprite, u32 flags) \
    { \
        DestroyMapSpriteResource(reinterpret_cast<MapSpriteResource *>(sprite + 0x48), 2); \
        DestroyMapSpriteResource(reinterpret_cast<MapSpriteResource *>(sprite + 8), 2); \
        *reinterpret_cast<void const **>(sprite + 4) = gBaseReactionSpriteVTable; \
        if (flags & 1) \
            delete sprite; \
    } \
    LINKONCE_END(section)

DESTROY_TWO_LAYER_REACTION_SPRITE(".text.linkonce.before_npc_wrappers.080DC5F4", DestroyTwoLayerReactionSprite)
DESTROY_TWO_LAYER_REACTION_SPRITE(".text.linkonce.before_npc_wrappers.080DC890", DestroyTwoLayerReactionSpriteWithTileCopy)
DESTROY_TWO_LAYER_REACTION_SPRITE(".text.linkonce.before_npc_wrappers.080DC8F8", DestroyAlternateTwoLayerReactionSprite)

#undef DESTROY_TWO_LAYER_REACTION_SPRITE

#define DESTROY_NPC_GRAPHICS_OWNER(section, name) \
    EC SECTION(section) void name(u8 * owner, u32 flags) \
    { \
        *reinterpret_cast<void const **>(owner + 0x14) = gBaseEntityVTable; \
        OwnedRenderObject * graphics = *reinterpret_cast<OwnedRenderObject **>(owner + 0x10); \
        if (graphics) \
            graphics->methods->destroy(graphics, 3); \
        if (flags & 1) \
            delete owner; \
    } \
    LINKONCE_END(section)

DESTROY_NPC_GRAPHICS_OWNER(".text.linkonce.before_npc_wrappers.080DC628", DestroyBaseNpcGraphicsOwner)
DESTROY_NPC_GRAPHICS_OWNER(".text.linkonce.before_npc_wrappers.080DC6F0", DestroyItemDisplayNpcGraphicsOwner)
DESTROY_NPC_GRAPHICS_OWNER(".text.linkonce.before_npc_wrappers.080DC7CC", DestroyFarmerEffectNpcGraphicsOwner)
DESTROY_NPC_GRAPHICS_OWNER(".text.linkonce.before_npc_wrappers.080DC800", DestroyAlternateFarmerEffectNpcGraphicsOwner)
DESTROY_NPC_GRAPHICS_OWNER(".text.linkonce.before_npc_wrappers.080DC8C4", DestroyTileCopyNpcGraphicsOwner)

#undef DESTROY_NPC_GRAPHICS_OWNER

EC SECTION(".text.linkonce.before_npc_wrappers.080DC65C") void DestroyReactionSpriteBase(u8 * self, u32 flags)
{
    *reinterpret_cast<void const **>(self + 4) = gBaseReactionSpriteVTable;
    if (flags & 1)
        delete self;
}
LINKONCE_END(".text.linkonce.before_npc_wrappers.080DC65C")

EC SECTION(".text.linkonce.before_npc_wrappers.080DC764") void DestroyReactionSpriteWithAttachedLayers(u8 * sprite, u32 flags)
{
    u8 * vector = sprite + 0xCC;
    u32 count = *reinterpret_cast<u32 *>(vector);
    u8 * end = vector + (4 + 0x48 * count);
    for (u8 * layer = sprite + 0xD0; layer != end; layer += 0x48)
        DestroyMapSpriteResource(reinterpret_cast<MapSpriteResource *>(layer + 4), 2);
    DestroyMapSpriteResource(reinterpret_cast<MapSpriteResource *>(sprite + 0x8C), 2);
    DestroyMapSpriteResource(reinterpret_cast<MapSpriteResource *>(sprite + 0x48), 2);
    DestroyMapSpriteResource(reinterpret_cast<MapSpriteResource *>(sprite + 8), 2);
    *reinterpret_cast<void const **>(sprite + 4) = gBaseReactionSpriteVTable;
    if (flags & 1)
        delete sprite;
}
LINKONCE_END(".text.linkonce.before_npc_wrappers.080DC764")

EC SECTION(".text.linkonce.before_npc_wrappers.080DC92C") void DestroyThreeLayerReactionSprite(u8 * sprite, u32 flags)
{
    DestroyMapSpriteResource(reinterpret_cast<MapSpriteResource *>(sprite + 0x8C), 2);

    DestroyMapSpriteResource(reinterpret_cast<MapSpriteResource *>(sprite + 0x48), 2);
    DestroyMapSpriteResource(reinterpret_cast<MapSpriteResource *>(sprite + 8), 2);
    *reinterpret_cast<void const **>(sprite + 4) = gBaseReactionSpriteVTable;
    if (flags & 1)
        delete sprite;
}
LINKONCE_END(".text.linkonce.before_npc_wrappers.080DC92C")

#define DESTROY_SCHEDULED_NPC(section, name) \
    EC SECTION(section) void name(void * self, u32 flags) \
    { \
        DestroyNpcEntityBase(self, flags); \
    } \
    LINKONCE_END(section)

DESTROY_SCHEDULED_NPC(".text.linkonce.before_npc_wrappers.080DC9A8", DestroyScheduledNpcFromBase)
DESTROY_SCHEDULED_NPC(".text.linkonce.before_npc_wrappers.080DC9B4", DestroyAlternateScheduledNpcFromBase)

#undef DESTROY_SCHEDULED_NPC

EC SECTION(".text.linkonce.after_npc_wrappers.080DD384") void SaveActivitySpriteVariant12(SavedActivitySprite * sprite, SavedActivityPosition * saved)
{
    saved->kind = 12;
    saved->direction = sprite->direction;
    saved->x = sprite->x;
    saved->y = sprite->y;
}
LINKONCE_END(".text.linkonce.after_npc_wrappers.080DD384")

EC SECTION(".text.linkonce.after_npc_wrappers.080DE260") void DestroyScriptValueSubstitutionsBase(u8 * self, u32 flags)
{
    *reinterpret_cast<void const **>(self + 0) = gBaseTextSubstitutionsVTable;
    if (flags & 1)
        delete self;
}
LINKONCE_END(".text.linkonce.after_npc_wrappers.080DE260")

#define EMPTY_MESSAGE_RESULT(section, name) \
    EC SECTION(section) u32 name(void *) \
    { \
        return 0; \
    } \
    LINKONCE_END(section)

EMPTY_MESSAGE_RESULT(".text.linkonce.after_script_search.080E10F0", MessageChoicePrintContext_NoSecondaryResult)
EMPTY_MESSAGE_RESULT(".text.linkonce.after_script_search.080E10F4", MessageChoicePrintContext_NoPrimaryResult)
EMPTY_MESSAGE_RESULT(".text.linkonce.after_script_search.080E1118", MessagePrintContext_NoResult)

#undef EMPTY_MESSAGE_RESULT

#define IGNORE_CALLBACK(section, name) \
    EC SECTION(section) void name(void *) \
    { \
         \
    } \
    LINKONCE_END(section)

IGNORE_CALLBACK(".text.linkonce.after_script_search.080E111C", MessagePrintContext_IgnoreFirstEvent)
IGNORE_CALLBACK(".text.linkonce.after_script_search.080E1120", MessagePrintContext_IgnoreSecondEvent)
IGNORE_CALLBACK(".text.linkonce.after_script_search.080E1124", MessagePrintContext_IgnoreThirdEvent)
IGNORE_CALLBACK(".text.linkonce.after_farm_report.080E3798", IgnoreAlternateJoybusSceneTransferTick)

#undef IGNORE_CALLBACK

EC SECTION(".text.linkonce.after_script_search.080E1148") void DestroyPortraitPrintContext(PortraitPrintContext * context, u32 flags)
{
    LinkonceOwnedHandle * resource = &context->resource;
    ResourceHandle_Release(resource, resource->handle);
    ResourceHandles_Destroy(resource, 2);
    LinkonceOwnedHandle * tiles = &context->tiles;
    TileHandle_Release(tiles, tiles->handle);
    TileHeapOwner_Destroy(tiles, 2);
    context->vtable = vtable_unk_080E5A28;
    HardwareContext_Destroy(context, flags);
}
LINKONCE_END(".text.linkonce.after_script_search.080E1148")

#define DESTROY_INDEXED_FARM_REPORT_PANEL(section, name) \
    EC SECTION(section) void name(LinkonceResourcePanel * panel, u32 flags) \
    { \
        u8 * base = reinterpret_cast<u8 *>(panel); \
        WalkReportEntries(base); \
        panel->vtable = vtable_unk_080E5A28; \
        void * resource = panel->resource; \
        if (resource) \
            (*reinterpret_cast<LayerSetMethods const **>(static_cast<u8 *>(resource) + 0x5B4))->destroy(resource, 3); \
        HardwareContext_Destroy(panel, flags); \
    } \
    LINKONCE_END(section)

DESTROY_INDEXED_FARM_REPORT_PANEL(".text.linkonce.after_farm_report.080E1DD4", DestroyFirstIndexedFarmReportPanel)
DESTROY_INDEXED_FARM_REPORT_PANEL(".text.linkonce.after_farm_report.080E211C", DestroySecondIndexedFarmReportPanel)

#undef DESTROY_INDEXED_FARM_REPORT_PANEL

EC SECTION(".text.linkonce.after_farm_report.080E2354") LinkonceCacheNode * RetreatMenuResourceIndex(LinkonceCacheNode * node)
{
    if (node->color == 0 && node->parent->parent == node)
        node = node->right;
    else if (node->left)
    {
        LinkonceCacheNode * previous = node->left;
        while (previous->right)
            previous = previous->right;
        node = previous;
    }
    else
    {
        LinkonceCacheNode * parent;
        while (node == (parent = node->parent)->left)
            node = parent;
        node = parent;
    }
    return node;
}
LINKONCE_END(".text.linkonce.after_farm_report.080E2354")

EC SECTION(".text.linkonce.after_farm_report.080E2E34") void DestroyFarmReportResourcePanel(u8 * panel, u32 flags)
{
    *reinterpret_cast<void const **>(panel + 0xC) = vtable_unk_080E5A28;
    void * resource = *reinterpret_cast<void **>(panel + 8);
    if (resource)
        (*reinterpret_cast<LayerSetMethods const **>(static_cast<u8 *>(resource) + 0x5B4))->destroy(resource, 3);
    HardwareContext_Destroy(panel, flags);
}
LINKONCE_END(".text.linkonce.after_farm_report.080E2E34")

EC SECTION(".text.linkonce.after_farm_report.080E2E6C") void DestroyFarmReportHardwareContext(void * self, u32 flags)
{
    HardwareContext_Destroy(self, flags);
}
LINKONCE_END(".text.linkonce.after_farm_report.080E2E6C")

EC SECTION(".text.linkonce.after_farm_report.080E43B8") void DestroyMapBuffersWithTileCache(LinkonceMapBuffers * map, u32 flags)
{
    LinkonceCacheTree * tree = &map->tree;
    if (tree->size)
    {
        DestroyMapTileCacheSubtree(tree, tree->header->parent);
        tree->header->left = tree->header;
        tree->header->parent = 0;
        tree->header->right = tree->header;
        tree->size = 0;
    }
    if (tree->header)
        free(tree->header);
    DestroyMapBuffers(map, flags);
}
LINKONCE_END(".text.linkonce.after_farm_report.080E43B8")

EC SECTION(".text.linkonce.after_farm_report.080E596C") void DestroyTextMenuWithResources(LinkonceTextMenu * menu, u32 flags)
{
    DestroyMessageWindow(reinterpret_cast<MessageWindow *>(menu->window), 2);
    void * second = menu->second;
    if (second)
        (*reinterpret_cast<LayerSetMethods const **>(static_cast<u8 *>(second) + 0x210))->destroy(second, 3);
    void * first = menu->first;
    if (first)
        (*reinterpret_cast<LayerSetMethods const **>(static_cast<u8 *>(first) + 0x210))->destroy(first, 3);
    menu->vtable = vtable_unk_080E5A28;
    HardwareContext_Destroy(menu, flags);
}
LINKONCE_END(".text.linkonce.after_farm_report.080E596C")

#undef LINKONCE_END

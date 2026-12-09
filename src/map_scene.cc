#include "prelude.h"

#include "actor.hh"
#include "fixed_sprite_overlay.hh"
#include "g5_graphics.hh"
#include "sprite_animation.hh"
#include "unknown_types.hh"

#include <string.h>

struct MapUpdateState;
struct G1MapState;
struct Location;
struct MapSceneEntity;

struct MapSceneFrame
{
    u32 frameState;
    u8 flags;
};

struct MapSceneEntityMethods
{
    STRUCT_PAD(0x00, 0x08);
    void (* destroy)(MapSceneEntity &, int);
    STRUCT_PAD(0x0C, 0x10);
    void (* finishMapChange)(MapSceneEntity &);
    void (* prepareMapChange)(MapSceneEntity &);
    STRUCT_PAD(0x18, 0x2C);
    void (* update)(MapSceneEntity &, MapSceneFrame const &);
};

struct MapSceneEntity
{
    STRUCT_PAD(0x00, 0x14);
    MapSceneEntityMethods const * methods;
};

struct SpriteAnimationClipHeader;

struct MapSceneAnimationSlot
{
    void const * methods;
    SpriteAnimationClipHeader const * clips;
    STRUCT_PAD(0x08, 0x30);
};

struct GameStateSpriteCache;
struct MapTileEffectQueue;

struct MapSceneEffect
{
    STRUCT_PAD(0x00, 0x24);
    void (* const * methods)(MapSceneEffect &, unsigned);
    SpriteAnimator animator;
    u8 redraw;
    STRUCT_PAD(0x3D, 0x3F);
    u8 skipAnimationFrame;
};

struct MapSceneEffectSlot
{
    MapSceneEffect * effect;
    u32 position;
    bool timed;
    u8 remainingFrames;
    u8 phase;
};

struct MapSceneObjectPalette
{
    u16 colors[16];
    STRUCT_PAD(0x20, 0x81);
    bool flag;
    bool overridden;
    u8 overrideParameter;
};

struct MapScene
{
    STRUCT_PAD(0x00, 0x04);
    MapUpdateState * map;
    MapSceneEntity * entities[100];
    STRUCT_PAD(0x198, 0x1BC);
    MapSceneObjectPalette objectPalettes[22];
    STRUCT_PAD(0xD14, 0xDB0);
    MapSceneAnimationSlot animations[13];
    STRUCT_PAD(0x1020, 0x1024);
    FixedSpriteOverlay * overlay;
    MapTileEffectQueue * tileEffects;
    MapSceneEffectSlot effect;
};

EC void ScheduleMapTileEffect(MapTileEffectQueue *, int, int, u32);
EC i32 AssignMapSceneSpriteCacheSlot(GameStateSpriteCache &, u32);

struct MapSceneTerrainSource
{
    u32 mapId;
    u32 graphicsId;
    STRUCT_PAD(0x08, 0x2C);
    TerrainInfo const * terrain;
};

struct MapSceneTerrainGrid
{
    TerrainInfo const * terrain;
    u8 const * indices;
    u16 width;
    u16 height;
};

struct MapSceneOwner
{
    MapScene * scene;
};

EC void * func_080CFB28(u8 *);
EC MapData const * GetMapData(u32 graphicsId);
EC void ApplyMapBuildingDoorPatch(G1MapState * map, u32 useUpperPosition);
EC void ApplyMapRow17PatchB(G1MapState * map);
EC void ApplyMapRow17PatchA(G1MapState * map);
EC void ApplyMapIndexedFixturePatch(G1MapState * map, u32 columnIndex);
EC void ApplyMapIndexedOverlayPatch(G1MapState * map, u32 tileIndex);
EC void ApplyMapRow2PatchB(G1MapState * map);
EC void ApplyMapRow2PatchA(G1MapState * map);
EC void ApplyMapRow3PatchB(G1MapState * map);
EC void ApplyMapRow3PatchA(G1MapState * map);
EC void ApplyMapRow15PatchB(G1MapState * map);
EC void ApplyMapRow15PatchA(G1MapState * map);
EC void StartMapTransitionDelay(u8 * self);
EC bool IsMapTransitionIdle(u8 * self);
EC void DestroyMapTileEffectQueue(MapTileEffectQueue *, unsigned);
EC void LoadMapAtLocation(G1MapState *, Location const *, void *, void *, void *);
EC MapTileEffectQueue * func_080AAFC8(void *, MapScene *, unsigned);
EC void UpdateMapTileEffectQueue(MapTileEffectQueue &);

EC SECTION(".text.080ACAF0") void UpdateMapSceneEntitiesAndEffects(MapScene & inputScene, u32 const & inputFrameState)
{
    register MapScene * scene asm("r6") = &inputScene;
    register u32 const * frameSource asm("r1") = &inputFrameState;
    asm ("" : "+l" (scene), "+l" (frameSource));
    u32 const * frameState = frameSource;
    typedef void (* UpdateMap)(MapUpdateState *);
    MapUpdateState * map = scene->map;
    (*reinterpret_cast<UpdateMap const **>(reinterpret_cast<u8 *>(map) + 0x90))[3](map);
    MapTileEffectQueue * queue = scene->tileEffects;
    if (queue)
        UpdateMapTileEffectQueue(*queue);

    register unsigned effectOffset asm("r0") = offsetof(MapScene, effect);
    asm ("" : "+l" (effectOffset));
    register MapSceneEffectSlot * effectSlot asm("r1") = reinterpret_cast<MapSceneEffectSlot *>(reinterpret_cast<u8 *>(scene) + effectOffset);
    asm ("" : "+l" (effectSlot));
    register MapSceneEffect * effect asm("r4") = effectSlot->effect;
    asm ("" : "+l" (effect));
    register unsigned address asm("r4") = reinterpret_cast<unsigned>(effect);
    register unsigned negativeAddress asm("r0") = -address;
    asm ("" : "+l" (negativeAddress));
    asm ("orr %0, %1" : "+l" (negativeAddress) : "l" (address) : "cc");
    if (i32(negativeAddress) < 0)
    {
        register MapSceneEffectSlot * activeSlot asm("r5") = effectSlot;
        asm ("" : "+l" (activeSlot));
        MapSceneEffectSlot & slot = *activeSlot;
        if (slot.timed)
        {
            register unsigned remaining asm("r0") = slot.remainingFrames - 1;
            asm ("" : "+l" (remaining));
            register unsigned zero asm("r2") = 0;
            asm ("" : "+l" (zero), "+l" (remaining));
            slot.remainingFrames = remaining;
            if (static_cast<u8>(remaining) == 0)
            {
                register MapSceneEffect * previous asm("r1") = slot.effect;
                asm ("" : "+l" (previous));
                if (zero != reinterpret_cast<unsigned>(previous) && previous)
                    previous->methods[2](*previous, 3);
                slot.effect = 0;
            }
            else
            {
                register MapSceneEffect * active asm("r4") = slot.effect;
                asm ("" : "+l" (active));
                register u8 * skip asm("r1") = &active->skipAnimationFrame;
                asm ("" : "+l" (skip));
                if (!*skip)
                {
                    if (i32(AdvanceSpriteAnimator(&active->animator) << 30) < 0)
                    {
                        register u8 * redraw asm("r1") = &active->redraw;
                        asm ("" : "+l" (redraw));
                        *redraw = 1;
                    }
                }
                else
                    *skip = zero;
            }
            slot.phase = (slot.phase + 1) & 7;
        }
        else
        {
            register u32 changes asm("r0");
            register u8 * skip asm("r1") = &effect->skipAnimationFrame;
            asm ("" : "+l" (skip));
            if (!*skip)
            {
                register u32 animationChanges asm("r2") = AdvanceSpriteAnimator(&effect->animator);
                asm ("" : "+l" (animationChanges));
                if (i32(animationChanges << 30) < 0)
                {
                    register u8 * redraw asm("r1") = &effect->redraw;
                    asm ("" : "+l" (redraw));
                    *redraw = 1;
                }
                changes = animationChanges;
            }
            else
            {
                *skip = slot.timed;
                changes = SpriteAnimator::FRAME_CHANGED;
            }
            asm ("" : "+l" (changes));
            if (i32(changes << 29) < 0)
            {
                MapSceneEffect * cleared = 0;
                asm ("" : "+l" (cleared));
                MapSceneEffect * previous = slot.effect;
                if (cleared != previous && previous)
                    previous->methods[2](*previous, 3);
                slot.effect = cleared;
            }
        }
    }

    MapSceneEntity ** entry = scene->entities;
    register unsigned entitiesEndOffset asm("r1") = offsetof(MapScene, entities) + sizeof(scene->entities);
    asm ("" : "+l" (entitiesEndOffset));
    register MapSceneEntity ** end asm("r5") = reinterpret_cast<MapSceneEntity **>(reinterpret_cast<u8 *>(scene) + entitiesEndOffset);
    asm ("" : "+l" (end));
    MapSceneFrame frame;
    register MapSceneFrame * frameOutput asm("r0") = &frame;
    asm ("" : "+l" (frameOutput));
    frame.frameState = *frameState;
    frameOutput->flags = 0;
    if (entry != end)
    {
        do
        {
            MapSceneEntity * entity = *entry;
            if (entity)
                entity->methods->update(*entity, frame);
            ++entry;
        }
        while (entry != end);
    }
}

struct MapSceneStartPosition
{
    u16 mapIdAndXFraction;
    u16 xAndYFraction;
    u16 yAndPadding;
};

EC u8 vtable_unk_080E8440[];
EC u8 vtable_unk_080E8344[];

struct ResourceHandleOwner;

struct MapSceneResourceSlot
{
    u32 ownerStorage;
    u32 handle;
    u8 status;
    u8 palette;
    u8 flags;
};

struct MapSceneContents
{
    MapUpdateState * map;
    MapSceneEntity * entities[100];
    void * entityAttachment;
    STRUCT_PAD(0x198, 0x1B8);
    MapSceneObjectPalette palettes[22];
    MapSceneResourceSlot resources[13];
    u8 resourceFlags[2];
    MapSceneAnimationSlot animations[13];
    FixedSpriteOverlay * overlay;
    MapTileEffectQueue * tileEffects;
    MapSceneEffectSlot effect;
};

EC ResourceHandleOwner * ResourceHandles_Initialize(ResourceHandleOwner *);
EC void ResourceHandles_Destroy(ResourceHandleOwner *, u32);
EC void ResourceHandle_Release(ResourceHandleOwner *, u32);
EC u8 vtable_unk_080E5A28[];
EC u32 ResourceHandle_Allocate(ResourceHandleOwner *);
EC u8 ResourceHandle_GetIndex(ResourceHandleOwner *);
EC SpriteAnimationData * InitSpriteAnimationData(SpriteAnimationData *, void const *);
EC u8 const gUnk_0858BA28[], gUnk_086678A0[], gUnk_0871EF00[], gUnk_086FAA80[], gUnk_0871D51C[];
EC u8 const gUnk_0871EDD4[], gUnk_0871ECAC[], gUnk_08667060[], gUnk_08727A74[], gUnk_08726CCC[];
EC u8 const gUnk_08727368[], gUnk_08725DA0[], gUnk_086F2FAC[];

EC SECTION(".text.080AC674") MapSceneContents * InitializeMapSceneContents(MapSceneContents * inputContents, MapUpdateState ** inputMap)
{
    register MapSceneContents * contents asm("r5") = inputContents;
    asm volatile ("" : "+l" (contents) : : "r7");
    register MapUpdateState ** source asm("sl") = inputMap;
    asm ("" : "+h" (source));
    register MapUpdateState * initialMap asm("r0") = *inputMap;
    asm ("" : "+l" (initialMap));
    register MapUpdateState * emptyMap asm("r1") = 0;
    asm ("" : "+l" (emptyMap));
    register MapUpdateState * volatile * released asm("r2") = source;
    asm ("" : "+l" (released));
    *released = emptyMap;
    contents->map = initialMap;
    register unsigned attachmentOffset asm("r7") = offsetof(MapSceneContents, entityAttachment);
    asm ("" : "+l" (attachmentOffset));
    register void ** attachment asm("r0") = reinterpret_cast<void **>(reinterpret_cast<u8 *>(contents) + attachmentOffset);
    asm ("" : "+l" (attachment));
    *attachment = emptyMap;
    register unsigned cacheOffset asm("r0") = offsetof(MapSceneContents, entityAttachment) + 4;
    asm ("" : "+l" (cacheOffset));
    register u8 * cache asm("r3") = reinterpret_cast<u8 *>(contents) + cacheOffset;
    asm ("" : "+l" (cache));
    register int palette asm("r2") = 21;
    asm ("" : "+l" (palette));
    register unsigned paletteMaskLow asm("r1") = 0xFF;
    asm ("" : "+l" (paletteMaskLow));
    register unsigned paletteMask asm("ip") = paletteMaskLow;
    asm ("" : "+h" (paletteMask));
    register unsigned paletteZero asm("r4") = 0;
    asm ("" : "+l" (paletteZero));
    register unsigned paletteEnabledLow asm("r7") = 1;
    asm ("" : "+l" (paletteEnabledLow));
    register unsigned paletteEnabled asm("r8") = paletteEnabledLow;
    asm ("" : "+h" (paletteEnabled));
    register int endPalette asm("r6") = -1;
    asm ("" : "+l" (endPalette));
    cacheOffset += 0xA0;
    asm ("" : "+l" (cacheOffset));
    register u8 * paletteState asm("r1") = reinterpret_cast<u8 *>(contents) + cacheOffset;
    asm ("" : "+l" (paletteState));
    do
    {
        register unsigned status asm("r0") = paletteState[0];
        asm ("" : "+l" (status));
        register unsigned mask asm("r7") = paletteMask;
        asm ("" : "+l" (mask));
        paletteState[0] = status | mask;
        paletteState[1] = paletteZero;
        paletteState[2] = paletteZero;
        register unsigned enabled asm("r0") = paletteEnabled;
        asm ("" : "+l" (enabled));
        paletteState[3] = enabled;
        paletteState += sizeof(MapSceneObjectPalette);
    }
    while (--palette != endPalette);
    struct Temporary
    {
        MapSceneEntity * volatile current;
        MapSceneEntity ** volatile entries;
        u16 * volatile effectPosition;
        MapSceneEntity ** volatile end;
    } temporary;
    register unsigned resourcesOffset asm("r1") = 0xB78;
    asm ("" : "+l" (resourcesOffset));
    register MapSceneResourceSlot * resource asm("r4") = reinterpret_cast<MapSceneResourceSlot *>(cache + resourcesOffset);
    asm ("" : "+l" (resource));
    register int slot asm("r6") = 12;
    asm ("" : "+l" (slot));
    register unsigned firstFlagOffset asm("r2") = 0xC14;
    asm ("" : "+l" (firstFlagOffset));
    u8 * firstFlag = cache + firstFlagOffset;
    asm ("" : "+l" (firstFlag));
    register unsigned secondFlagOffset asm("r0") = 0xC15;
    asm ("" : "+l" (secondFlagOffset));
    asm ("add %0, %0, %1" : "+l" (secondFlagOffset) : "l" (cache));
    register u8 * secondFlagLow asm("r0") = reinterpret_cast<u8 *>(secondFlagOffset);
    register u8 * secondFlag asm("r8") = secondFlagLow;
    asm ("" : "+h" (secondFlag));
    register unsigned effectPositionOffset asm("r1") = offsetof(MapSceneContents, effect) + offsetof(MapSceneEffectSlot, position);
    asm ("" : "+l" (effectPositionOffset));
    register u16 * effectPositionInit asm("r1") = reinterpret_cast<u16 *>(reinterpret_cast<u8 *>(contents) + effectPositionOffset);
    asm ("" : "+l" (effectPositionInit));
    temporary.effectPosition = effectPositionInit;
    register MapSceneEntity ** firstEntry asm("r2") = contents->entities;
    asm ("" : "+l" (firstEntry));
    temporary.entries = firstEntry;
    register unsigned endOffset asm("r0") = offsetof(MapSceneContents, entityAttachment);
    asm ("" : "+l" (endOffset));
    temporary.end = reinterpret_cast<MapSceneEntity **>(reinterpret_cast<u8 *>(contents) + endOffset);
    register unsigned resourceZeroLow asm("r1") = 0;
    asm ("" : "+l" (resourceZeroLow));
    register unsigned resourceZero asm("sb") = resourceZeroLow;
    asm ("" : "+h" (resourceZero));
    do
    {
        ResourceHandles_Initialize(reinterpret_cast<ResourceHandleOwner *>(resource));
        register unsigned handle asm("r1") = ResourceHandle_Allocate(reinterpret_cast<ResourceHandleOwner *>(resource));
        asm ("" : "+l" (handle));
        resource->handle = handle;
        resource->status = ResourceHandle_GetIndex(reinterpret_cast<ResourceHandleOwner *>(resource));
        resource->palette = 0xFF;
        register unsigned flags asm("r2") = resourceZero;
        asm ("" : "+l" (flags));
        resource->flags = flags;
        ++resource;
        asm ("" : "+l" (resource));
        --slot;
        asm ("" : "+l" (slot));
        register int endSlot asm("r0") = -1;
        asm ("" : "+l" (endSlot));
        if (slot == endSlot)
            break;
    }
    while (true);
    register unsigned clear asm("r4") = 0;
    asm ("" : "+l" (clear));
    asm ("strb %0, [%1]" : : "l" (clear), "l" (firstFlag) : "memory");
    register u8 * secondFlagTarget asm("r7") = secondFlag;
    asm ("" : "+l" (secondFlagTarget));
    asm ("strb %0, [%1]" : : "l" (clear), "l" (secondFlagTarget) : "memory");
    InitSpriteAnimationData(reinterpret_cast<SpriteAnimationData *>(&contents->animations[0]), gUnk_0858BA28);
    register unsigned secondaryAnimationOffset asm("r2") = offsetof(MapSceneContents, animations) + 1 * sizeof(MapSceneAnimationSlot);
    asm ("" : "+l" (secondaryAnimationOffset));
    InitSpriteAnimationData(reinterpret_cast<SpriteAnimationData *>(reinterpret_cast<u8 *>(contents) + secondaryAnimationOffset), gUnk_086678A0);
    register unsigned animationOffset asm("r7") = offsetof(MapSceneContents, animations) + sizeof(MapSceneAnimationSlot) * 2;
    asm ("" : "+l" (animationOffset));
    InitSpriteAnimationData(reinterpret_cast<SpriteAnimationData *>(reinterpret_cast<u8 *>(contents) + animationOffset), gUnk_0871EF00);
    InitSpriteAnimationData(reinterpret_cast<SpriteAnimationData *>(&contents->animations[3]), gUnk_086FAA80);
    secondaryAnimationOffset = offsetof(MapSceneContents, animations) + 4 * sizeof(MapSceneAnimationSlot);
    asm ("" : "+l" (secondaryAnimationOffset));
    InitSpriteAnimationData(reinterpret_cast<SpriteAnimationData *>(reinterpret_cast<u8 *>(contents) + secondaryAnimationOffset), gUnk_0871D51C);
    animationOffset += sizeof(MapSceneAnimationSlot) * 3;
    asm ("" : "+l" (animationOffset));
    InitSpriteAnimationData(reinterpret_cast<SpriteAnimationData *>(reinterpret_cast<u8 *>(contents) + animationOffset), gUnk_0871EDD4);
    InitSpriteAnimationData(reinterpret_cast<SpriteAnimationData *>(&contents->animations[6]), gUnk_0871ECAC);
    secondaryAnimationOffset = offsetof(MapSceneContents, animations) + 7 * sizeof(MapSceneAnimationSlot);
    asm ("" : "+l" (secondaryAnimationOffset));
    InitSpriteAnimationData(reinterpret_cast<SpriteAnimationData *>(reinterpret_cast<u8 *>(contents) + secondaryAnimationOffset), gUnk_08667060);
    animationOffset += sizeof(MapSceneAnimationSlot) * 3;
    asm ("" : "+l" (animationOffset));
    InitSpriteAnimationData(reinterpret_cast<SpriteAnimationData *>(reinterpret_cast<u8 *>(contents) + animationOffset), gUnk_08727A74);
    InitSpriteAnimationData(reinterpret_cast<SpriteAnimationData *>(&contents->animations[9]), gUnk_08726CCC);
    secondaryAnimationOffset = offsetof(MapSceneContents, animations) + 10 * sizeof(MapSceneAnimationSlot);
    asm ("" : "+l" (secondaryAnimationOffset));
    InitSpriteAnimationData(reinterpret_cast<SpriteAnimationData *>(reinterpret_cast<u8 *>(contents) + secondaryAnimationOffset), gUnk_08727368);
    animationOffset += sizeof(MapSceneAnimationSlot) * 3;
    asm ("" : "+l" (animationOffset));
    InitSpriteAnimationData(reinterpret_cast<SpriteAnimationData *>(reinterpret_cast<u8 *>(contents) + animationOffset), gUnk_08725DA0);
    InitSpriteAnimationData(reinterpret_cast<SpriteAnimationData *>(&contents->animations[12]), gUnk_086F2FAC);
    register unsigned overlayOffset asm("r2") = offsetof(MapSceneContents, overlay);
    asm ("" : "+l" (overlayOffset));
    register FixedSpriteOverlay ** overlay asm("r0") = reinterpret_cast<FixedSpriteOverlay **>(reinterpret_cast<u8 *>(contents) + overlayOffset);
    asm ("" : "+l" (overlay));
    *overlay = reinterpret_cast<FixedSpriteOverlay *>(clear);
    animationOffset += offsetof(MapSceneContents, tileEffects) - (offsetof(MapSceneContents, animations) + 11 * sizeof(MapSceneAnimationSlot));
    asm ("" : "+l" (animationOffset));
    *reinterpret_cast<MapTileEffectQueue **>(reinterpret_cast<u8 *>(contents) + animationOffset) = reinterpret_cast<MapTileEffectQueue *>(clear);
    register unsigned effectOffset asm("r0") = offsetof(MapSceneContents, effect);
    asm ("" : "+l" (effectOffset));
    register MapSceneEffectSlot * effect asm("r1") = reinterpret_cast<MapSceneEffectSlot *>(reinterpret_cast<u8 *>(contents) + effectOffset);
    asm ("" : "+l" (effect));
    effect->effect = reinterpret_cast<MapSceneEffect *>(clear);
    register unsigned noFrames asm("r0") = 0;
    asm ("" : "+l" (noFrames));
    register u16 * effectPosition asm("r2") = temporary.effectPosition;
    asm ("" : "+l" (effectPosition));
    effectPosition[0] = clear;
    effectPosition[1] = clear;
    effect->remainingFrames = noFrames;
    temporary.current = reinterpret_cast<MapSceneEntity *>(clear);
    MapSceneEntity ** entries = temporary.entries;
    MapSceneEntity ** end = temporary.end;
    if (entries != end)
    {
        do
        {
            *entries++ = 0;
        }
        while (entries != end);
    }
    register MapUpdateState ** remainingSource asm("r7") = source;
    asm ("" : "+l" (remainingSource));
    MapUpdateState * pending = *remainingSource;
    if (pending)
    {
        typedef void (* Destroy)(MapUpdateState *, unsigned);
        (*reinterpret_cast<Destroy const **>(reinterpret_cast<u8 *>(pending) + 0x90))[2](pending, 3);
    }
    return contents;
}

EC SECTION(".text.080AC85C") void DestroyMapSceneContents(MapSceneContents * inputContents, unsigned flags)
{
    register MapSceneContents * receivedContents asm("r0") = inputContents;
    register MapSceneContents * contents asm("r5");
    register unsigned receivedFlags asm("r1") = flags;
    unsigned destructionFlags;
    asm ("add %0, %2, #0\n\tadd %1, %3, #0" : "=l" (contents), "=l" (destructionFlags) : "l" (receivedContents), "l" (receivedFlags));
    register unsigned index asm("r6") = 0;
    asm ("" : "+l" (index));
    register MapSceneEntity ** entry asm("r4") = contents->entities;
    asm ("" : "+l" (entry));
    do
    {
        register MapSceneEntity * entity asm("r1") = *entry;
        asm ("" : "+l" (entity));
        if (entity)
            entity->methods->destroy(*entity, 3);
        ++entry;
        asm ("" : "+l" (entry));
        ++index;
    }
    while (index < 100);
    register unsigned effectOffset asm("r1") = offsetof(MapSceneContents, effect);
    asm ("" : "+l" (effectOffset));
    register MapSceneEffectSlot * effectSlot asm("r0") = reinterpret_cast<MapSceneEffectSlot *>(reinterpret_cast<u8 *>(contents) + effectOffset);
    asm ("" : "+l" (effectSlot));
    register MapSceneEffect * effect asm("r1") = effectSlot->effect;
    asm ("" : "+l" (effect));
    if (effect)
        effect->methods[2](*effect, 3);
    register unsigned queueOffset asm("r2") = offsetof(MapSceneContents, tileEffects);
    asm ("" : "+l" (queueOffset));
    register MapTileEffectQueue ** queueSlot asm("r0") = reinterpret_cast<MapTileEffectQueue **>(reinterpret_cast<u8 *>(contents) + queueOffset);
    asm ("" : "+l" (queueSlot));
    MapTileEffectQueue * queue = *queueSlot;
    if (queue)
        DestroyMapTileEffectQueue(queue, 3);
    register unsigned overlayOffset asm("r1") = offsetof(MapSceneContents, overlay);
    asm ("" : "+l" (overlayOffset));
    register FixedSpriteOverlay ** overlaySlot asm("r0") = reinterpret_cast<FixedSpriteOverlay **>(reinterpret_cast<u8 *>(contents) + overlayOffset);
    asm ("" : "+l" (overlaySlot));
    FixedSpriteOverlay * overlay = *overlaySlot;
    if (overlay)
        DestroyFixedSpriteOverlay(overlay, 3);
    register unsigned animationOffset asm("r2") = offsetof(MapSceneContents, animations) + 12 * sizeof(MapSceneAnimationSlot);
    asm ("" : "+l" (animationOffset));
    register MapSceneAnimationSlot * animation asm("r0") = reinterpret_cast<MapSceneAnimationSlot *>(reinterpret_cast<u8 *>(contents) + animationOffset);
    asm ("" : "+l" (animation));
    register void const * animationMethods asm("r1") = vtable_unk_080E5A28;
    asm ("" : "+l" (animationMethods));
    animation->methods = animationMethods;
    animationOffset -= sizeof(MapSceneAnimationSlot);
    asm ("" : "+l" (animationOffset));
    animation = reinterpret_cast<MapSceneAnimationSlot *>(reinterpret_cast<u8 *>(contents) + animationOffset);
    asm ("" : "+l" (animation));
    animation->methods = animationMethods;
    animationOffset -= sizeof(MapSceneAnimationSlot);
    asm ("" : "+l" (animationOffset));
    animation = reinterpret_cast<MapSceneAnimationSlot *>(reinterpret_cast<u8 *>(contents) + animationOffset);
    asm ("" : "+l" (animation));
    animation->methods = animationMethods;
    animationOffset -= sizeof(MapSceneAnimationSlot);
    asm ("" : "+l" (animationOffset));
    animation = reinterpret_cast<MapSceneAnimationSlot *>(reinterpret_cast<u8 *>(contents) + animationOffset);
    asm ("" : "+l" (animation));
    animation->methods = animationMethods;
    animationOffset -= sizeof(MapSceneAnimationSlot);
    asm ("" : "+l" (animationOffset));
    animation = reinterpret_cast<MapSceneAnimationSlot *>(reinterpret_cast<u8 *>(contents) + animationOffset);
    asm ("" : "+l" (animation));
    animation->methods = animationMethods;
    animationOffset -= sizeof(MapSceneAnimationSlot);
    asm ("" : "+l" (animationOffset));
    animation = reinterpret_cast<MapSceneAnimationSlot *>(reinterpret_cast<u8 *>(contents) + animationOffset);
    asm ("" : "+l" (animation));
    animation->methods = animationMethods;
    animationOffset -= sizeof(MapSceneAnimationSlot);
    asm ("" : "+l" (animationOffset));
    animation = reinterpret_cast<MapSceneAnimationSlot *>(reinterpret_cast<u8 *>(contents) + animationOffset);
    asm ("" : "+l" (animation));
    animation->methods = animationMethods;
    animationOffset -= sizeof(MapSceneAnimationSlot);
    asm ("" : "+l" (animationOffset));
    animation = reinterpret_cast<MapSceneAnimationSlot *>(reinterpret_cast<u8 *>(contents) + animationOffset);
    asm ("" : "+l" (animation));
    animation->methods = animationMethods;
    animationOffset -= sizeof(MapSceneAnimationSlot);
    asm ("" : "+l" (animationOffset));
    animation = reinterpret_cast<MapSceneAnimationSlot *>(reinterpret_cast<u8 *>(contents) + animationOffset);
    asm ("" : "+l" (animation));
    animation->methods = animationMethods;
    animationOffset -= sizeof(MapSceneAnimationSlot);
    asm ("" : "+l" (animationOffset));
    animation = reinterpret_cast<MapSceneAnimationSlot *>(reinterpret_cast<u8 *>(contents) + animationOffset);
    asm ("" : "+l" (animation));
    animation->methods = animationMethods;
    animationOffset -= sizeof(MapSceneAnimationSlot);
    asm ("" : "+l" (animationOffset));
    animation = reinterpret_cast<MapSceneAnimationSlot *>(reinterpret_cast<u8 *>(contents) + animationOffset);
    asm ("" : "+l" (animation));
    animation->methods = animationMethods;
    animationOffset -= sizeof(MapSceneAnimationSlot);
    asm ("" : "+l" (animationOffset));
    animation = reinterpret_cast<MapSceneAnimationSlot *>(reinterpret_cast<u8 *>(contents) + animationOffset);
    asm ("" : "+l" (animation));
    animation->methods = animationMethods;
    animationOffset -= sizeof(MapSceneAnimationSlot);
    asm ("" : "+l" (animationOffset));
    animation = reinterpret_cast<MapSceneAnimationSlot *>(reinterpret_cast<u8 *>(contents) + animationOffset);
    asm ("" : "+l" (animation));
    animation->methods = animationMethods;
    register MapSceneResourceSlot * first asm("r6") = contents->resources;
    asm ("" : "+l" (first));
    if (first)
    {
        register unsigned endOffset asm("r1") = offsetof(MapSceneContents, resourceFlags);
        asm ("" : "+l" (endOffset));
        register MapSceneResourceSlot * resource asm("r4") = reinterpret_cast<MapSceneResourceSlot *>(reinterpret_cast<u8 *>(contents) + endOffset);
        asm ("" : "+l" (resource));
        while (first != resource)
        {
            --resource;
            asm ("" : "+l" (resource));
            ResourceHandle_Release(reinterpret_cast<ResourceHandleOwner *>(resource), resource->handle);
            ResourceHandles_Destroy(reinterpret_cast<ResourceHandleOwner *>(resource), 2);
        }
    }
    MapUpdateState * map = contents->map;
    if (map)
    {
        typedef void (* Destroy)(MapUpdateState *, unsigned);
        (*reinterpret_cast<Destroy const **>(reinterpret_cast<u8 *>(map) + 0x90))[2](map, 3);
    }
    register unsigned deleteBit asm("r0") = 1;
    unsigned shouldDelete;
    asm ("and %0, %2" : "=l" (shouldDelete) : "0" (deleteBit), "l" (destructionFlags));
    if (shouldDelete)
        operator delete(contents);
}

EC MapSceneEntity * NewItemDisplayEntity(MapScene *);
EC MapSceneEntity * InitializeReactionEntity(void *, MapScene *, Location const &);
EC void InitializeMapSceneActor(void *, MapScene *, ActorLocation const &, u32, u32)
    asm("__12AActorEntityP10GameObjectRC13ActorLocationUiUi");
EC MapSceneEntityMethods const vtable_unk_080E8404;

EC SECTION(".text.080AD49C") void ResetMapSceneEntitySlot(MapScene & inputScene, unsigned inputSlot)
{
    MapScene * scene = &inputScene;
    register MapScene * receivedScene asm("r0") = scene;
    asm ("" : "+l" (receivedScene));
    scene = receivedScene;
    register unsigned slot asm("sb") = inputSlot;
    asm ("" : "+h" (slot));
    register MapSceneEntity ** entries asm("r1") = scene->entities;
    asm ("" : "+l" (entries));
    register unsigned slotIndex asm("r2") = slot;
    asm ("" : "+l" (slotIndex));
    register unsigned slotOffset asm("r0") = slotIndex * sizeof(*entries);
    asm ("" : "+l" (slotOffset));
    MapSceneEntity ** entitySlot = reinterpret_cast<MapSceneEntity **>(reinterpret_cast<u8 *>(entries) + slotOffset);
    MapSceneEntity * previous = *entitySlot;
    if (previous)
    {
        previous->methods->destroy(*previous, 3);
        *entitySlot = 0;
    }
    struct DisplayLocation
    {
        ActorLocation actor;
        Location offMap;
    } location;
    register MapSceneEntity * entity asm("r5") = 0;
    asm ("" : "+l" (entity));
    switch (slot)
    {
    case 94:
        entity = NewItemDisplayEntity(scene);
        break;
    case 95:
    case 96:
    case 97:
    {
        entity = static_cast<MapSceneEntity *>(operator new(0x30));
        asm ("" : "+l" (entity));
        register Location * offMap asm("r1") = &location.offMap;
        asm ("" : "+l" (offMap));
        register unsigned mapId asm("r4") = MAP_NONE;
        asm ("" : "+l" (mapId));
        register unsigned zero asm("r8") = 0;
        asm ("" : "+h" (zero));
        register unsigned mapWord asm("r2") = *reinterpret_cast<u16 *>(offMap);
        asm ("" : "+l" (mapWord));
        register unsigned fieldMask asm("r3") = ~0x3FFu;
        asm ("" : "+l" (fieldMask));
        *reinterpret_cast<u16 *>(offMap) = (fieldMask & mapWord) | mapId;
        register unsigned facing asm("r6") = 0;
        asm ("" : "+l" (facing));
        register u8 * bytes asm("r1") = reinterpret_cast<u8 *>(offMap);
        register unsigned fraction asm("r4") = bytes[1];
        register unsigned fractionMask asm("r2") = 3;
        bytes[1] = fractionMask & fraction;
        register unsigned xWord asm("r4") = reinterpret_cast<u16 *>(offMap)[1];
        reinterpret_cast<u16 *>(offMap)[1] = fieldMask & xWord;
        register unsigned yLow asm("r0") = bytes[3];
        fractionMask &= yLow;
        bytes[3] = fractionMask;
        register unsigned yWord asm("r0") = reinterpret_cast<u16 *>(offMap)[2];
        fieldMask &= yWord;
        reinterpret_cast<u16 *>(offMap)[2] = fieldMask;
        register ActorLocation * actor asm("r4") = &location.actor;
        asm ("" : "+l" (actor));
        memcpy(actor, offMap, sizeof(Location));
        actor->facing = facing;
        register unsigned animation asm("r2") = zero;
        asm ("" : "+l" (animation));
        InitializeMapSceneActor(entity, scene, location.actor, 2, animation);
        entity->methods = &vtable_unk_080E8404;
        break;
    }
    case 98:
    case 99:
    {
        register void * memory asm("r0") = operator new(0x18);
        asm ("" : "+l" (memory));
        register Location * offMap asm("r2") = &location.actor;
        asm ("" : "+l" (offMap));
        register unsigned mapId asm("r5") = MAP_NONE;
        asm ("" : "+l" (mapId));
        register unsigned mapWord asm("r3") = *reinterpret_cast<u16 *>(offMap);
        asm ("" : "+l" (mapWord));
        register unsigned fieldMask asm("r4") = ~0x3FFu;
        asm ("" : "+l" (fieldMask));
        *reinterpret_cast<u16 *>(offMap) = (fieldMask & mapWord) | mapId;
        register u8 * bytes asm("r2") = reinterpret_cast<u8 *>(offMap);
        register unsigned fraction asm("r5") = bytes[1];
        register unsigned fractionMask asm("r3") = 3;
        bytes[1] = fractionMask & fraction;
        register unsigned xWord asm("r5") = reinterpret_cast<u16 *>(offMap)[1];
        reinterpret_cast<u16 *>(offMap)[1] = fieldMask & xWord;
        register unsigned yLow asm("r1") = bytes[3];
        fractionMask &= yLow;
        bytes[3] = fractionMask;
        register unsigned yWord asm("r1") = reinterpret_cast<u16 *>(offMap)[2];
        fieldMask &= yWord;
        reinterpret_cast<u16 *>(offMap)[2] = fieldMask;
        asm ("" : "+l" (memory), "+l" (offMap));
        entity = InitializeReactionEntity(memory, scene, *offMap);
        break;
    }
    }
    if (entity)
    {
        register MapSceneEntity ** entries asm("r0") = scene->entities;
        asm ("" : "+l" (entries));
        slotIndex = slot;
        asm ("" : "+l" (slotIndex));
        register unsigned slotOffset asm("r1") = slotIndex * sizeof(*entries);
        asm ("" : "+l" (slotOffset));
        entries = reinterpret_cast<MapSceneEntity **>(reinterpret_cast<u8 *>(entries) + slotOffset);
        asm ("" : "+l" (entries));
        *entries = entity;
        entity->methods->finishMapChange(*entity);
    }
}

EC SECTION(".text.080AC9EC") MapScene * ConstructMapScene(void * memory, void ** inputResource)
{
    register MapScene * scene asm("r6") = static_cast<MapScene *>(memory);
    register void ** incomingResource asm("r1") = inputResource;
    asm ("" : "+l" (scene), "+l" (incomingResource));
    void * volatile * resource = incomingResource;
    *reinterpret_cast<void * volatile *>(scene) = vtable_unk_080E8440;
    register void * sceneMethods asm("r1") = vtable_unk_080E8344;
    asm ("" : "+l" (sceneMethods));
    register void ** base asm("r0") = reinterpret_cast<void **>(scene);
    asm ("" : "+l" (base));
    *base++ = sceneMethods;
    asm ("" : "+l" (base));
    register void * transferred asm("r2") = *resource;
    asm ("" : "+l" (transferred));
    *resource = 0;
    void * owned = transferred;
    InitializeMapSceneContents(reinterpret_cast<MapSceneContents *>(base), reinterpret_cast<MapUpdateState **>(&owned));

    MapSceneStartPosition start;
    asm ("" : "=m" (start));
    register MapUpdateState * map asm("r0") = scene->map;
    asm ("" : "+l" (map));
    register MapSceneStartPosition * position asm("r1") = &start;
    asm ("" : "+l" (position));
    register unsigned startMapId asm("r5") = 48;
    asm ("" : "+l" (startMapId));
    register unsigned mapWord asm("r3") = position->mapIdAndXFraction;
    asm ("" : "+l" (mapWord));
    register unsigned coordinatePadding asm("r4") = ~0x3FFu;
    asm ("" : "+l" (coordinatePadding));
    position->mapIdAndXFraction = (coordinatePadding & mapWord) | startMapId;
    register u8 * bytes asm("r1") = reinterpret_cast<u8 *>(position);
    register unsigned xFractionByte asm("r5") = bytes[1];
    asm ("" : "+l" (xFractionByte));
    register unsigned fractionMask asm("r3") = 3;
    asm ("" : "+l" (fractionMask));
    bytes[1] = fractionMask & xFractionByte;
    register unsigned xWord asm("r5") = position->xAndYFraction;
    asm ("" : "+l" (xWord));
    position->xAndYFraction = coordinatePadding & xWord;
    register unsigned yFractionByte asm("r2") = bytes[3];
    asm ("" : "+l" (yFractionByte));
    register unsigned clearedFraction asm("r3") = fractionMask & yFractionByte;
    asm ("" : "+l" (clearedFraction));
    bytes[3] = clearedFraction;
    register unsigned yWord asm("r2") = position->yAndPadding;
    asm ("" : "+l" (yWord));
    register unsigned clearedY asm("r4") = coordinatePadding & yWord;
    asm ("" : "+l" (clearedY));
    position->yAndPadding = clearedY;
    asm ("" : "+l" (map), "+l" (position));
    LoadMapAtLocation(reinterpret_cast<G1MapState *>(map), reinterpret_cast<Location const *>(position), 0, 0, reinterpret_cast<void *>(30));

    register FixedSpriteOverlay * overlay asm("r0") = InitializeFixedSpriteOverlay(
        operator new(sizeof(FixedSpriteOverlay)), reinterpret_cast<OverlaySpriteResources *>(scene));
    asm ("" : "+l" (overlay));
    register FixedSpriteOverlay ** overlaySlot asm("r5") = &scene->overlay;
    asm ("" : "+l" (overlaySlot));
    FixedSpriteOverlay * nextOverlay = overlay;
    asm ("" : "+l" (nextOverlay));
    if (nextOverlay != *overlaySlot && *overlaySlot)
        DestroyFixedSpriteOverlay(*overlaySlot, 3);
    *overlaySlot = nextOverlay;

    register unsigned queueOffset asm("r0") = offsetof(MapScene, tileEffects);
    asm ("" : "+l" (queueOffset));
    register MapTileEffectQueue ** queueSlot asm("r4") = reinterpret_cast<MapTileEffectQueue **>(reinterpret_cast<u8 *>(scene) + queueOffset);
    asm ("" : "+l" (queueSlot));
    register MapTileEffectQueue * emptyQueue asm("r5") = 0;
    asm ("" : "+l" (emptyQueue));
    if (emptyQueue != *queueSlot && *queueSlot)
        DestroyMapTileEffectQueue(*queueSlot, 3);
    *queueSlot = emptyQueue;

    void * queueMemory = operator new(4);
    unsigned graphicsId = reinterpret_cast<MapSceneTerrainSource const *>(scene->map)->graphicsId;
    register MapTileEffectQueue * queue asm("r0") = func_080AAFC8(queueMemory, scene, graphicsId);
    asm ("" : "+l" (queue));
    register MapTileEffectQueue ** targetQueue asm("r5") = &scene->tileEffects;
    asm ("" : "+l" (targetQueue));
    MapTileEffectQueue * nextQueue = queue;
    asm ("" : "+l" (nextQueue));
    if (nextQueue != *targetQueue && *targetQueue)
        DestroyMapTileEffectQueue(*targetQueue, 3);
    *targetQueue = nextQueue;

    for (unsigned slot = 0; slot < 100; ++slot)
        ResetMapSceneEntitySlot(*scene, slot);

    void * pending = *resource;
    if (pending)
    {
        typedef void (* Destroy)(void *, unsigned);
        (*reinterpret_cast<Destroy const **>(static_cast<u8 *>(pending) + 0x90))[2](pending, 3);
    }
    return scene;
}

EC SECTION(".text.080AD3B0") void ReloadMapSceneResources(MapScene & scene, Location const * location)
{
    MapSceneEntity ** entry = scene.entities;
    MapSceneEntity ** end = entry + 100;
    if (entry != end)
    {
        do
        {
            register MapSceneEntity * entity asm("r2") = *entry;
            asm ("" : "+l" (entity));
            if (entity)
                entity->methods->prepareMapChange(*entity);
            ++entry;
        }
        while (entry != end);
    }
    register unsigned overlayOffset asm("r1") = offsetof(MapScene, overlay);
    asm ("" : "+l" (overlayOffset));
    register FixedSpriteOverlay ** overlaySlot asm("r4") = reinterpret_cast<FixedSpriteOverlay **>(reinterpret_cast<u8 *>(&scene) + overlayOffset);
    asm ("" : "+l" (overlaySlot));
    register FixedSpriteOverlay * emptyOverlay asm("r5") = 0;
    asm ("" : "+l" (emptyOverlay));
    if (emptyOverlay != *overlaySlot && *overlaySlot)
        DestroyFixedSpriteOverlay(*overlaySlot, 3);
    *overlaySlot = emptyOverlay;
    register unsigned queueOffset asm("r0") = offsetof(MapScene, tileEffects);
    asm ("" : "+l" (queueOffset));
    register MapTileEffectQueue ** queueSlot asm("r4") = reinterpret_cast<MapTileEffectQueue **>(reinterpret_cast<u8 *>(&scene) + queueOffset);
    asm ("" : "+l" (queueSlot));
    register MapTileEffectQueue * emptyQueue asm("r5") = 0;
    asm ("" : "+l" (emptyQueue));
    if (emptyQueue != *queueSlot && *queueSlot)
        DestroyMapTileEffectQueue(*queueSlot, 3);
    *queueSlot = emptyQueue;
    LoadMapAtLocation(reinterpret_cast<G1MapState *>(scene.map), location, 0, 0, reinterpret_cast<void *>(30));
    register FixedSpriteOverlay * overlay asm("r0") = InitializeFixedSpriteOverlay(
        operator new(sizeof(FixedSpriteOverlay)), reinterpret_cast<OverlaySpriteResources *>(&scene));
    asm ("" : "+l" (overlay));
    register FixedSpriteOverlay ** targetOverlay asm("r5") = &scene.overlay;
    asm ("" : "+l" (targetOverlay));
    FixedSpriteOverlay * nextOverlay = overlay;
    asm ("" : "+l" (nextOverlay));
    if (nextOverlay != *targetOverlay && *targetOverlay)
        DestroyFixedSpriteOverlay(*targetOverlay, 3);
    *targetOverlay = nextOverlay;
    void * queueMemory = operator new(4);
    unsigned graphicsId = reinterpret_cast<MapSceneTerrainSource const *>(scene.map)->graphicsId;
    register MapTileEffectQueue * queue asm("r0") = func_080AAFC8(queueMemory, &scene, graphicsId);
    asm ("" : "+l" (queue));
    register MapTileEffectQueue ** targetQueue asm("r5") = &scene.tileEffects;
    asm ("" : "+l" (targetQueue));
    MapTileEffectQueue * nextQueue = queue;
    asm ("" : "+l" (nextQueue));
    if (nextQueue != *targetQueue && *targetQueue)
        DestroyMapTileEffectQueue(*targetQueue, 3);
    *targetQueue = nextQueue;
    entry = scene.entities;
    end = entry + 100;
    if (entry != end)
    {
        do
        {
            register MapSceneEntity * entity asm("r2") = *entry;
            asm ("" : "+l" (entity));
            if (entity)
                entity->methods->finishMapChange(*entity);
            ++entry;
        }
        while (entry != end);
    }
}

EC SECTION(".text.080AD5D8") unsigned ReserveMapSceneObjectPaletteSlot(MapScene & scene, unsigned paletteKind)
{
    unsigned slot;
    u8 * flagAddress;
    switch (paletteKind)
    {
    case 0:
        return 0;
    case 1:
    case 2:
    case 4:
        return 1;
    case 3:
    case 5:
        return 2;
    case 14:
        return 3;
    case 15:
    case 16:
    case 17:
    case 18:
        return 4;
    case 6:
    case 7:
    case 8:
    case 26:
        return 5;
    }

    goto search;
reserveSlot:
    *reinterpret_cast<bool *>(flagAddress) = true;
    return slot;
search:
    slot = 6;
    flagAddress = reinterpret_cast<u8 *>(&scene.objectPalettes)
        + 6 * sizeof(MapSceneObjectPalette) + offsetof(MapSceneObjectPalette, flag);
    do
    {
        if (!*reinterpret_cast<bool *>(flagAddress))
            goto reserveSlot;
        flagAddress += sizeof(MapSceneObjectPalette);
        ++slot;
        asm ("" : "+l" (slot));
        unsigned endSlot = ARRAY_COUNT(scene.objectPalettes);
        if (slot >= endSlot)
            break;
    } while (true);
    return ARRAY_COUNT(scene.objectPalettes) - 1;
}

EC SECTION(".text.080AD69C") MapSceneTerrainGrid & GetMapSceneTerrainGrid(MapSceneTerrainGrid & result, MapScene const & scene, u32 requestedMap)
{
    register MapSceneTerrainGrid * output asm("r5") = &result;
    register MapScene const * state asm("sb") = &scene;
    register u32 mapId asm("r4") = requestedMap;
    asm ("" : "+l" (output), "+h" (state), "+l" (mapId));
    if (mapId > 563)
    {
        output->terrain = 0;
        output->indices = 0;
        output->width = 0;
        output->height = 0;
    }
    else
    {
        register MapScene const * source asm("r1") = state;
        asm ("" : "+l" (source));
        register MapSceneTerrainSource const * current asm("r0") = reinterpret_cast<MapSceneTerrainSource const *>(source->map);
        asm ("" : "+l" (current));
        u32 currentMap = current->mapId;
        asm ("" : "+l" (currentMap));
        u32 graphicsId = currentMap == mapId ? current->graphicsId : GetMapGraphicsVariantId(mapId, 1, 0, 0, 0);
        register MapData const * data asm("r0") = GetMapData(graphicsId);
        asm ("" : "+l" (data));
        register unsigned width asm("r6") = data->width;
        asm ("" : "+l" (width));
        register unsigned heightValue asm("r1") = data->height;
        asm ("" : "+l" (heightValue));
        register unsigned height asm("r8") = heightValue;
        asm ("" : "+h" (height));
        if (currentMap == mapId)
        {
            MapSceneTerrainSource const * active = reinterpret_cast<MapSceneTerrainSource const *>(state->map);
            GetMapData(active->graphicsId);
            register unsigned noIndices asm("r1") = 0;
            asm ("" : "+l" (noIndices));
            output->terrain = active->terrain;
            output->indices = reinterpret_cast<u8 const *>(noIndices);
            output->width = width;
            register unsigned liveHeight asm("r1") = height;
            asm ("" : "+l" (liveHeight));
            output->height = liveHeight;
        }
        else
        {
            register u8 const * indices asm("r1") = data->terrain_map;
            asm ("" : "+l" (indices));
            output->terrain = data->terrain_info;
            output->indices = indices;
            output->width = width;
            output->height = height;
        }
    }
    return *output;
}

EC SECTION(".text.080AD724") MapSceneOwner * InitializeMapSceneOwner(MapSceneOwner * owner)
{
    struct SceneTemporary
    {
        MapScene * volatile owned;
        void * resource;
        MapScene * volatile * volatile source;
        MapScene * volatile transferred;
    } temporary;
    temporary.resource = func_080CFB28(static_cast<u8 *>(operator new(0x1E4)));
    MapScene * scene = ConstructMapScene(operator new(0x1038), &temporary.resource);
    temporary.owned = scene;
    register MapScene * volatile * source asm("r1") = &temporary.owned;
    asm ("" : "+l" (source));
    temporary.source = source;
    temporary.transferred = scene;
    register MapScene * volatile * released asm("r2") = source;
    asm ("" : "+l" (released));
    *released = 0;
    owner->scene = scene;
    MapScene * pending = temporary.owned;
    if (pending)
    {
        typedef void (* DestroyScene)(MapScene *, unsigned);
        reinterpret_cast<DestroyScene const * const *>(pending)[0][2](pending, 3);
    }
    return owner;
}

EC SECTION(".text.080AD774") u32 func_080AD774(void * self)
{
    return *reinterpret_cast<u32 *>(static_cast<u8 *>(self) + 4);
}

EC SECTION(".text.080AD778") u32 func_080AD778(void * self)
{
    return *reinterpret_cast<u32 *>(static_cast<u8 *>(self) + 4);
}

EC void Dma3_Copy(void const *, void *, u32);

// 0x080AAF9C
EC void SECTION(".text.080AAF9C") func_080AAF9C(void * self, void * destination)
{
    u8 * object = static_cast<u8 *>(self);
    if (destination != nullptr && *reinterpret_cast<u32 *>(object) == 2)
        Dma3_Copy(*reinterpret_cast<void **>(object + 0x2C), destination, 0xB000);
}

// 0x080AAFB8
EC bool SECTION(".text.080AAFB8") func_080AAFB8(void * self)
{
    return GetMapData(*reinterpret_cast<u32 *>(static_cast<u8 *>(self) + 4))->is_interior;
}

EC SECTION(".text.080ADB3C") u32 func_080ADB3C(void * self, u32 index)
{
    u8 * object = static_cast<u8 *>(self) + 8;
    return *reinterpret_cast<u32 *>(object + (index << 2));
}

EC SECTION(".text.080ADB48") u32 func_080ADB48(void * self, u32 index)
{
    u8 * object = static_cast<u8 *>(self) + 8;
    return *reinterpret_cast<u32 *>(object + (index << 2));
}
asm(".section .text.080ADB48\n\t.short 0");

EC SECTION(".text.080AD8C4") void QueueMapSceneTileEffect(MapScene & scene, int tileX, int tileY, u32 effectId)
{
    register MapScene * state asm("r5") = &scene;
    register int column asm("r6") = tileX;
    int row = tileY;
    register u32 effect asm("r4") = effectId;
    asm ("" : "+l" (state), "+l" (column), "+l" (row), "+l" (effect));
    register int offsetX asm("r2") = 0;
    register int offsetY asm("r3") = 0;
    switch (effect)
    {
    case 0:
    case 1:
    case 2:
    case 3:
        offsetX = 8;
        offsetY = 16;
        break;
    case 4:
        offsetX = 8;
        offsetY = 11;
        break;
    case 6:
    case 7:
    case 8:
        offsetX = 16;
        offsetY = 32;
        break;
    }
    register u32 queueOffset asm("r1") = offsetof(MapScene, tileEffects);
    asm ("" : "+l" (queueOffset));
    register MapTileEffectQueue ** queueSlot asm("r0") = reinterpret_cast<MapTileEffectQueue **>(reinterpret_cast<u8 *>(state) + queueOffset);
    asm ("" : "+l" (queueSlot));
    register MapTileEffectQueue * queue asm("r0") = *queueSlot;
    asm ("" : "+l" (queue), "+l" (offsetX), "+l" (offsetY));
    register int pixelX asm("r1") = column * 16 + offsetX;
    asm ("" : "+l" (pixelX));
    register int pixelY asm("r2") = row * 16;
    asm ("" : "+l" (pixelY));
    offsetY += 56;
    asm ("" : "+l" (offsetY));
    ScheduleMapTileEffect(queue, pixelX, pixelY + offsetY, effect);
}

EC SECTION(".text.080ADAFC") i32 GetMapSceneCachedSpriteSlot(MapScene & scene, u32 slot)
{
    u8 * cache = reinterpret_cast<u8 *>(&scene) + 0x19c;
    u8 & cached = cache[slot];
    i32 spriteSlot = cached - 0x10;
    if (spriteSlot < 0)
    {
        spriteSlot = AssignMapSceneSpriteCacheSlot(*reinterpret_cast<GameStateSpriteCache *>(cache), slot);
        cached = spriteSlot + 0x10;
    }
    return spriteSlot;
}

struct MapTileEffectResource
{
    u32 metadata;
    u32 handle;
};

struct MapTileEffectAssets
{
    u8 active;
    u8 loaded;
    STRUCT_PAD(2, 0x44);
    MapTileEffectResource resources[2];
};

struct MapTileEffect
{
    i16 x;
    i16 y;
    u8 active;
    u8 frames;
    u8 type;
    u8 padding;
};

struct MapTileEffectDisplayOwner;

struct MapTileEffectState
{
    MapTileEffectDisplayOwner * displayOwner;
    STRUCT_PAD(4, 5);
    u8 assetsChanged;
    u8 effectQueued;
    STRUCT_PAD(7, 8);
    MapTileEffectAssets assets[10];
    STRUCT_PAD(0x350, 0x354);
    u8 displaySlot;
    STRUCT_PAD(0x355, 0x364);
    u8 lastQueuedType;
    STRUCT_PAD(0x365, 0x368);
    MapTileEffect effects[16];
};

struct MapTileEffectQueue
{
    MapTileEffectState * state;
};

EC void TileHandle_Release(MapTileEffectResource &, u32);
EC u32 TileHandle_Allocate(MapTileEffectResource *, u32);

EC SECTION(".text.080AB68C") void ScheduleMapTileEffect(MapTileEffectQueue * queue, int x, int y, u32 type)
{
    register int pixelY asm("r5") = y;
    register u32 effectType asm("r2") = type;
    MapTileEffectState * state = queue->state;
    register unsigned index asm("r4") = 0;
    do
    {
        register unsigned offset asm("r0") = index * sizeof(MapTileEffect);
        register unsigned effectsOffset asm("r3") = offsetof(MapTileEffectState, effects);
        offset += effectsOffset;
        asm ("" : "+l" (offset));
        register MapTileEffect * effect asm("r3") = reinterpret_cast<MapTileEffect *>(reinterpret_cast<u8 *>(state) + offset);
        if (effect->active)
            goto nextEffect;
        {
            effect->x = x;
            effect->y = pixelY;
            effect->active = 1;
            effect->frames = 12;
            effect->type = effectType;
            register unsigned stride asm("r0") = sizeof(MapTileEffectAssets);
            asm ("" : "+l" (stride));
            stride *= effectType;
            register u8 * assetBase asm("r0");
            asm ("add %0, %1, %2" : "=l" (assetBase) : "l" (stride), "l" (state) : "cc");
            register unsigned active asm("r0") = assetBase[offsetof(MapTileEffectState, assets)];
            register unsigned typeOffset asm("r1") = offsetof(MapTileEffectState, lastQueuedType);
            asm ("" : "+l" (typeOffset));
            register u8 * lastType asm("sb") = reinterpret_cast<u8 *>(state) + typeOffset;
            asm ("" : "+h" (lastType));
            if (!active)
            {
                register unsigned tileCount asm("r1");
                switch (effectType)
                {
                case 1:
                case 2:
                    tileCount = 2;
                    break;
                case 0:
                default:
                    tileCount = 3;
                    break;
                case 6:
                case 7:
                    tileCount = 5;
                    break;
                case 8:
                    tileCount = 4;
                    break;
                case 9:
                    tileCount = 6;
                    break;
                }
                asm ("" : "+l" (tileCount));
                register unsigned assetStride asm("r0") = sizeof(MapTileEffectAssets);
                asm ("" : "+l" (assetStride));
                register unsigned assetOffset asm("r5") = effectType;
                assetOffset *= assetStride;
                asm ("" : "+l" (assetOffset));
                register u8 * assetAddress asm("r5");
                asm ("add %0, %1, %2" : "=l" (assetAddress) : "l" (assetOffset), "l" (state) : "cc");
                assetAddress += offsetof(MapTileEffectState, assets);
                asm ("" : "+l" (assetAddress));
                register unsigned allocationCount asm("r8") = tileCount;
                register unsigned resourceIndex asm("r6") = 0;
                register unsigned secondTypeOffset asm("r3") = offsetof(MapTileEffectState, lastQueuedType);
                asm ("" : "+l" (secondTypeOffset));
                lastType = reinterpret_cast<u8 *>(state) + secondTypeOffset;
                asm ("" : "+h" (lastType));
                MapTileEffectAssets * assets = reinterpret_cast<MapTileEffectAssets *>(assetAddress);
                register MapTileEffectResource * resource asm("r4") = assets->resources;
                asm ("" : "+l" (resource));
                do
                {
                    register u32 previousHandle asm("r1") = resource->handle;
                    register MapTileEffectResource * releaseResource asm("r0") = resource;
                    asm ("" : "+l" (releaseResource));
                    volatile u32 savedType = effectType;
                    TileHandle_Release(*releaseResource, previousHandle);
                    register u32 handle asm("r0") = TileHandle_Allocate(resource, allocationCount);
                    resource->handle = handle;
                    register u32 negatedHandle asm("r1") = -handle;
                    asm ("" : "+l" (negatedHandle));
                    negatedHandle |= handle;
                    effectType = savedType;
                    asm ("" : "+l" (effectType));
                    if (static_cast<i32>(negatedHandle) >= 0)
                        goto markAssetChange;
                    ++resource;
                    ++resourceIndex;
                } while (resourceIndex <= 1);
                assets->active = 1;
                assets->loaded = 1;
            markAssetChange:
                {
                    register unsigned changed asm("r0") = 1;
                    asm ("" : "+l" (changed));
                    state->assetsChanged = changed;
                }
            }
            register unsigned queued asm("r0") = 1;
            asm ("" : "+l" (queued));
            state->effectQueued = queued;
            *lastType = effectType;
            goto done;
        }
    nextEffect:
        ++index;
    } while (index <= 15);
done:
    return;
}

struct MapTileEffectDisplayMethods
{
    STRUCT_PAD(0, 0x4C);
    void (* releaseSlot)(MapTileEffectDisplayOwner *, unsigned);
};
struct MapTileEffectDisplayOwner
{
    MapTileEffectDisplayMethods const * methods;
};
EC void TileHeapOwner_Destroy(MapTileEffectResource *, unsigned);

EC SECTION(".text.080AB2E4") void DestroyMapTileEffectQueue(MapTileEffectQueue * inputQueue, unsigned flags)
{
    register MapTileEffectQueue * input asm("r0") = inputQueue;
    register MapTileEffectQueue * queue asm("sl");
    asm ("mov %0, %1" : "=h" (queue) : "l" (input));
    volatile unsigned savedFlags = flags;
    register MapTileEffectState * initialState asm("r0") = input->state;
    asm ("" : "+l" (initialState));
    if (initialState)
    {
        register MapTileEffectState * state asm("r8");
        asm ("mov %0, %1" : "=h" (state) : "l" (initialState));
        register MapTileEffectDisplayOwner * owner asm("r0") = initialState->displayOwner;
        asm ("" : "+l" (owner));
        register MapTileEffectDisplayMethods const * methods asm("r2") = owner->methods;
        asm ("" : "+l" (methods));
        register unsigned assetsEnd asm("r4") = offsetof(MapTileEffectState, assets) + sizeof(state->assets);
        asm ("" : "+l" (assetsEnd));
        asm ("add %0, %1" : "+l" (assetsEnd) : "h" (state));
        register unsigned slotOffset asm("r1") = offsetof(MapTileEffectState, displaySlot);
        asm ("" : "+l" (slotOffset));
        asm ("add %0, %1" : "+l" (slotOffset) : "h" (state));
        register unsigned slot asm("r1") = *reinterpret_cast<u8 *>(slotOffset);
        asm ("" : "+l" (slot));
        register void (* release)(MapTileEffectDisplayOwner *, unsigned) asm("r2") = methods->releaseSlot;
        asm ("" : "+l" (release));
        release(owner, slot);

        register u8 * firstAsset asm("r0") = reinterpret_cast<u8 *>(state);
        asm ("" : "+l" (firstAsset));
        firstAsset += offsetof(MapTileEffectState, assets);
        asm ("" : "+l" (firstAsset));
        if (firstAsset)
        {
            register u8 * asset asm("r6") = reinterpret_cast<u8 *>(assetsEnd);
            asm ("" : "+l" (asset));
            if (firstAsset != asset)
            {
                register unsigned resourcesStart asm("r5") = offsetof(MapTileEffectState, assets) + sizeof(state->assets) + offsetof(MapTileEffectAssets, resources);
                asm ("" : "+l" (resourcesStart));
                asm ("add %0, %1" : "+l" (resourcesStart) : "h" (state));
                register u8 * resources asm("r5") = reinterpret_cast<u8 *>(resourcesStart);
                do
                {
                    resources -= sizeof(MapTileEffectAssets);
                    asm ("" : "+l" (resources));
                    asset -= sizeof(MapTileEffectAssets);
                    asm ("" : "+l" (asset));
                    register unsigned offset asm("r0") = offsetof(MapTileEffectState, assets);
                    asm ("" : "+l" (offset));
                    asm ("add %0, %1" : "+l" (offset) : "h" (state));
                    register u8 * assetsStart asm("sb") = reinterpret_cast<u8 *>(offset);
                    asm ("" : "+h" (assetsStart));
                    if (resources)
                    {
                        register u8 * assetEnd asm("r4") = asset;
                        asm ("" : "+l" (assetEnd));
                        assetEnd += sizeof(MapTileEffectAssets);
                        asm ("" : "+l" (assetEnd));
                        if (resources != assetEnd)
                        {
                            MapTileEffectResource * firstResource = reinterpret_cast<MapTileEffectResource *>(resources);
                            asm ("" : "+l" (firstResource));
                            register MapTileEffectResource * resource asm("r4") = reinterpret_cast<MapTileEffectResource *>(assetEnd);
                            do
                            {
                                --resource;
                                asm ("" : "+l" (resource));
                                register unsigned handle asm("r1") = resource->handle;
                                asm ("" : "+l" (handle));
                                TileHandle_Release(*resource, handle);
                                TileHeapOwner_Destroy(resource, 2);
                            } while (firstResource != resource);
                        }
                    }
                    asm ("" : : "h" (assetsStart), "l" (asset));
                    if (assetsStart == asset)
                        break;
                } while (true);
            }
        }
        operator delete(state);
    }

    register unsigned deleteFlag asm("r0") = 1;
    asm ("" : "+l" (deleteFlag));
    register unsigned destructorFlags asm("r1") = savedFlags;
    asm ("" : "+l" (destructorFlags));
    if (deleteFlag & destructorFlags)
        operator delete(queue);
}

EC SECTION(".text.080AB380") void UpdateMapTileEffectQueue(MapTileEffectQueue & queue)
{
    register MapTileEffectState * state asm("r8") = queue.state;
    asm ("" : "+h" (state));
    unsigned active = 0;
    unsigned expired = 0;
    unsigned index = 0;
    register unsigned inactive asm("r5") = 0;
    asm ("" : "+l" (inactive));
    MapTileEffect * effect = state->effects;
    do
    {
        if (effect->active)
        {
            ++active;
            if (effect->frames > 1)
                --effect->frames;
            else
            {
                effect->active = inactive;
                ++expired;
            }
        }
        ++effect;
    }
    while (++index < 16);

    if (active != 0 && expired == active)
    {
        unsigned type = 0;
        do
        {
            register unsigned offset asm("r0") = sizeof(MapTileEffectAssets);
            asm ("" : "+l" (offset));
            offset *= type;
            asm ("" : "+l" (offset));
            offset += offsetof(MapTileEffectState, assets);
            asm ("" : "+l" (offset));
            register MapTileEffectState * base asm("r2") = state;
            asm ("" : "=l" (base) : "0" (base));
            register MapTileEffectAssets * assets asm("r5") = reinterpret_cast<MapTileEffectAssets *>(reinterpret_cast<u8 *>(base) + offset);
            asm ("" : "+l" (assets));
            register unsigned loaded asm("r0") = assets->active;
            asm ("" : "+l" (loaded));
            unsigned nextType = type + 1;
            asm ("" : "+l" (nextType));
            if (loaded)
            {
                register unsigned resource asm("r6") = 0;
                asm ("" : "+l" (resource));
                u32 zero = 0;
                asm ("" : "+l" (zero) : "l" (resource));
                u32 * handle = &assets->resources[0].handle;
                do
                {
                    asm ("" : : "l" (resource));
                    register unsigned resourceOffset asm("r0") = resource * sizeof(MapTileEffectResource);
                    asm ("" : "+l" (resourceOffset));
                    register u8 * record asm("r0");
                    asm ("add %0, %1, %2" : "=l" (record) : "l" (resourceOffset), "l" (assets) : "cc");
                    TileHandle_Release(*reinterpret_cast<MapTileEffectResource *>(record + offsetof(MapTileEffectAssets, resources)), *handle);
                    *handle = zero;
                    handle += sizeof(MapTileEffectResource) / sizeof(u32);
                    ++resource;
                    asm ("" : "+l" (resource));
                }
                while (resource < 2);
                register unsigned reset asm("r0") = 0;
                asm ("" : "+l" (reset));
                assets->active = reset;
                assets->loaded = reset;
            }
            type = nextType;
        }
        while (type < 10);
    }
}

EC u8 const gUnk_081074F6[27];
EC u8 const * func_080E0E80(u8 const *, u8 const *, unsigned const *, unsigned, unsigned);

EC SECTION(".text.080ADBB4") bool IsMapEventCalendarDate(u8 const * packedDate)
{
    register u32 date asm("r2") = *packedDate;
    asm ("" : "+l" (date));
    register u32 season asm("r1") = (date << 30) >> 30;
    asm ("" : "+l" (season));
    u32 day = (date << 25) >> 27;
    unsigned yearDay = season * 30 + day;
    register u8 const * dates asm("r0") = gUnk_081074F6;
    asm ("" : "+l" (dates));
    u8 const * end = dates + 27;
    u8 const * event = func_080E0E80(dates, end, &yearDay, 0, 0);
    return event != end && yearDay >= *event;
}

EC SECTION(".text.080ADA78") FixedSpriteOverlay * GetMapSceneOverlay(MapScene const & scene)
{
    return scene.overlay;
}

EC SECTION(".text.080ADACC") void SetMapSceneObjectPalette(MapScene & scene, u16 const * colors, int slot, u8 overrideParameter)
{
    MapSceneObjectPalette * palettes = scene.objectPalettes;
    asm ("" : "+l" (palettes));
    MapSceneObjectPalette & palette = palettes[slot];
    memcpy(palette.colors, colors, sizeof palette.colors);
    palette.overridden = true;
    palette.overrideParameter = overrideParameter;
}

EC SECTION(".text.080ADB24") void ClearMapSceneObjectPaletteFlag(MapScene & scene, int slot)
{
    scene.objectPalettes[slot].flag = false;
}
EC void StartMapCameraPan(MapUpdateState & map, int x, int y, u32 pixelsPerStep);
EC void SetMapCameraPosition(MapUpdateState & map, int x, int y);

EC SECTION(".text.080AD938") void SetMapGridCell(MapScene & scene, int column, int row, u32 const & value)
{
    MapGraphics_UpdateFieldPlotAndVerticalNeighbors(reinterpret_cast<u8 *>(scene.map), column, row, reinterpret_cast<FieldPlot const *>(&value));
}

EC SECTION(".text.080AD944") void ApplyMapPatchAtX1(MapScene & scene, u32 useUpperPosition)
{
    ApplyMapBuildingDoorPatch(reinterpret_cast<G1MapState *>(scene.map), useUpperPosition);
}

EC SECTION(".text.080AD950") int ApplyMapPatchAtY17VariantA(MapScene & scene)
{
    ApplyMapRow17PatchB(reinterpret_cast<G1MapState *>(scene.map));
    return 0;
}

EC SECTION(".text.080AD960") int ApplyMapPatchAtY17VariantB(MapScene & scene)
{
    ApplyMapRow17PatchA(reinterpret_cast<G1MapState *>(scene.map));
    return 0;
}

EC SECTION(".text.080AD970") void ApplyMapPatchFromColumnIndex(MapScene & scene, u32 columnIndex)
{
    ApplyMapIndexedFixturePatch(reinterpret_cast<G1MapState *>(scene.map), columnIndex);
}

EC SECTION(".text.080AD97C") void ApplyMapPatchFromTileIndex(MapScene & scene, u32 tileIndex)
{
    ApplyMapIndexedOverlayPatch(reinterpret_cast<G1MapState *>(scene.map), tileIndex);
}

EC SECTION(".text.080AD988") void ApplyMapPatchAtY2VariantB(MapScene & scene)
{
    ApplyMapRow2PatchB(reinterpret_cast<G1MapState *>(scene.map));
}

EC SECTION(".text.080AD994") void ApplyMapPatchAtY2VariantA(MapScene & scene)
{
    ApplyMapRow2PatchA(reinterpret_cast<G1MapState *>(scene.map));
}

EC SECTION(".text.080AD9A0") void ApplyMapPatchAtY3VariantB(MapScene & scene)
{
    ApplyMapRow3PatchB(reinterpret_cast<G1MapState *>(scene.map));
}

EC SECTION(".text.080AD9AC") void ApplyMapPatchAtY3VariantA(MapScene & scene)
{
    ApplyMapRow3PatchA(reinterpret_cast<G1MapState *>(scene.map));
}

EC SECTION(".text.080AD9B8") void ApplyMapPatchAtY15VariantB(MapScene & scene)
{
    ApplyMapRow15PatchB(reinterpret_cast<G1MapState *>(scene.map));
}

EC SECTION(".text.080AD9C4") void ApplyMapPatchAtY15VariantA(MapScene & scene)
{
    ApplyMapRow15PatchA(reinterpret_cast<G1MapState *>(scene.map));
}

EC SECTION(".text.080AD9D0") void StartMapTileAnimationDelay(MapScene & scene)
{
    StartMapTransitionDelay(reinterpret_cast<u8 *>(scene.map));
}


EC SECTION(".text.080AD9DC") SpriteAnimationClipHeader const * const & GetMapSceneAnimationSlot12(MapScene const & scene)
{
    return scene.animations[12].clips;
}

EC SECTION(".text.080AD9E8") SpriteAnimationClipHeader const * const & GetMapSceneAnimationSlot11(MapScene const & scene)
{
    return scene.animations[11].clips;
}

EC SECTION(".text.080AD9F4") SpriteAnimationClipHeader const * const & GetMapSceneAnimationSlot10(MapScene const & scene)
{
    return scene.animations[10].clips;
}

EC SECTION(".text.080ADA00") SpriteAnimationClipHeader const * const & GetMapSceneAnimationSlot9(MapScene const & scene)
{
    return scene.animations[9].clips;
}

EC SECTION(".text.080ADA0C") SpriteAnimationClipHeader const * const & GetMapSceneAnimationSlot8(MapScene const & scene)
{
    return scene.animations[8].clips;
}

EC SECTION(".text.080ADA18") SpriteAnimationClipHeader const * const & GetMapSceneAnimationSlot7(MapScene const & scene)
{
    return scene.animations[7].clips;
}

EC SECTION(".text.080ADA24") SpriteAnimationClipHeader const * const & GetMapSceneAnimationSlot6(MapScene const & scene)
{
    return scene.animations[6].clips;
}

EC SECTION(".text.080ADA30") SpriteAnimationClipHeader const * const & GetMapSceneAnimationSlot5(MapScene const & scene)
{
    return scene.animations[5].clips;
}

EC SECTION(".text.080ADA3C") SpriteAnimationClipHeader const * const & GetMapSceneAnimationSlot4(MapScene const & scene)
{
    return scene.animations[4].clips;
}

EC SECTION(".text.080ADA48") SpriteAnimationClipHeader const * const & GetMapSceneAnimationSlot3(MapScene const & scene)
{
    return scene.animations[3].clips;
}

EC SECTION(".text.080ADA54") SpriteAnimationClipHeader const * const & GetMapSceneAnimationSlot2(MapScene const & scene)
{
    return scene.animations[2].clips;
}

EC SECTION(".text.080ADA60") SpriteAnimationClipHeader const * const & GetMapSceneAnimationSlot1(MapScene const & scene)
{
    return scene.animations[1].clips;
}

EC SECTION(".text.080ADA6C") SpriteAnimationClipHeader const * const & GetMapSceneAnimationSlot0(MapScene const & scene)
{
    return scene.animations[0].clips;
}

EC SECTION(".text.080ADB78") bool IsMapScrollIdle(MapScene & scene)
{
    return IsMapTransitionIdle(reinterpret_cast<u8 *>(scene.map));
}

EC SECTION(".text.080ADB9C") void ScrollMapTowardPixel(MapScene & scene, int x, int y, u32 pixelsPerStep)
{
    StartMapCameraPan(*scene.map, x, y, pixelsPerStep);
}

EC SECTION(".text.080ADBA8") void CenterMapScrollOnPixel(MapScene & scene, int x, int y)
{
    SetMapCameraPosition(*scene.map, x, y);
}

EC SECTION(".text.080ADA84") u32 GetDefaultMapPixelHeight(MapScene const &, u32 mapId)
{
    return GetMapData(GetMapGraphicsVariantId(mapId, 1, 0, 0, 0))->height * 8;
}

EC SECTION(".text.080ADAA8") u32 GetDefaultMapPixelWidth(MapScene const &, u32 mapId)
{
    return GetMapData(GetMapGraphicsVariantId(mapId, 1, 0, 0, 0))->width * 8;
}

EC SECTION(".text.080ADB54") void ClearMapSceneEntitySlot(MapScene & scene, u32 index)
{
    MapSceneEntity ** entities = scene.entities;
    asm("" : "+l"(entities));
    MapSceneEntity * & slot = entities[index];
    if (slot != nullptr)
    {
        slot->methods->destroy(*slot, 3);
        slot = nullptr;
    }
}

struct MapScrollFields
{
    u32 mapId;
    STRUCT_PAD(0x04, 0x0A);
    i16 scrollPixelX;
    STRUCT_PAD(0x0C, 0x0E);
    i16 scrollPixelY;
};

EC SECTION(".text.080ADB84") int GetSceneMapScrollY(MapScene const & scene)
{
    return reinterpret_cast<MapScrollFields const *>(scene.map)->scrollPixelY;
}

EC SECTION(".text.080ADB8C") int GetSceneMapScrollX(MapScene const & scene)
{
    return reinterpret_cast<MapScrollFields const *>(scene.map)->scrollPixelX;
}

EC SECTION(".text.080ADB94") u32 GetSceneMapId(MapScene const & scene)
{
    return reinterpret_cast<MapScrollFields const *>(scene.map)->mapId;
}

struct MapSceneReactionMethods
{
    STRUCT_PAD(0, 0x34);
    MapSceneTerrainGrid & (* terrainGrid)(MapSceneTerrainGrid &, MapScene &, u32);
    STRUCT_PAD(0x38, 0x64);
    SpriteAnimationData const * (* animationBank)(MapScene &);
};

struct MapSceneEffectPosition
{
    i16 x;
    i16 y;
};

EC bool AreEntityFootTilesMarked(MapSceneTerrainGrid const &, int, int);
EC MapSceneEffect * InitializeAnimatedMapSpriteSinglePalette(void *, SpriteAnimationData const *, u32,
    MapScene *, u32, u32, bool);

inline void ReplaceMapSceneReactionEffect(MapSceneEffectSlot * slot, MapSceneEffect * next)
{
    register MapSceneEffectSlot * effectSlot asm("r4") = slot;
    asm ("" : "+l" (effectSlot));
    register MapSceneEffect * previous asm("r1") = effectSlot->effect;
    asm ("" : "+l" (previous));
    if (next != previous && previous)
        previous->methods[2](*previous, 3);
    effectSlot->effect = next;
}

EC SECTION(".text.080AD77C") int SetMapSceneReactionEffect(MapScene & inputScene,
    MapSceneStartPosition const & location, u32 animation)
{
    register MapScene * scene asm("r6") = &inputScene;
    register MapSceneStartPosition const * position asm("r4") = &location;
    asm ("" : "+l" (scene), "+l" (position));
    register unsigned inputAnimation asm("r2") = animation;
    asm ("" : "+l" (inputAnimation));
    inputAnimation = static_cast<u16>(inputAnimation);
    asm ("" : "+l" (inputAnimation));
    register unsigned selectedAnimation asm("sb") = inputAnimation;
    asm ("" : "+h" (selectedAnimation));
    MapSceneTerrainGrid terrain;
    register MapSceneReactionMethods const * methods asm("r1") = *reinterpret_cast<MapSceneReactionMethods const **>(scene);
    asm ("" : "+l" (methods));
    register unsigned mapId asm("r2") = position->mapIdAndXFraction;
    asm ("" : "+l" (mapId));
    mapId = mapId << 22 >> 22;
    asm ("" : "+l" (mapId));
    register MapSceneTerrainGrid * terrainOutput asm("r0") = &terrain;
    asm ("" : "+l" (terrainOutput));
    methods->terrainGrid(*terrainOutput, *scene, mapId);

    register unsigned xFraction asm("r0");
    asm ("ldrb %0, [%1, #1]" : "=l" (xFraction) : "l" (position) : "memory");
    xFraction >>= 2;
    asm ("" : "+l" (xFraction));
    register unsigned xWord asm("r1") = position->xAndYFraction;
    asm ("" : "+l" (xWord));
    register unsigned coordinateMask asm("r5") = 0x3FF;
    asm ("" : "+l" (coordinateMask));
    asm ("and %0, %1" : "+l" (xWord) : "l" (coordinateMask) : "cc");
    register int x asm("r1") = static_cast<i16>((xWord << 6) | xFraction);
    asm ("" : "+l" (x));
    register unsigned yFraction asm("r0");
    asm ("ldrb %0, [%1, #3]" : "=l" (yFraction) : "l" (position) : "memory");
    yFraction >>= 2;
    asm ("" : "+l" (yFraction));
    register unsigned yWord asm("r2") = position->yAndPadding;
    asm ("" : "+l" (yWord));
    asm ("and %0, %1" : "+l" (yWord) : "l" (coordinateMask) : "cc");
    register int y asm("r2") = static_cast<i16>((yWord << 6) | yFraction);
    asm ("" : "+l" (y));
    register bool footTilesMarked asm("r0") = AreEntityFootTilesMarked(terrain, x, y);
    register unsigned marked asm("r0");
    asm ("" : "=l" (marked) : "0" (footTilesMarked));
    register unsigned invert asm("r1") = 1;
    asm ("" : "+l" (invert));
    marked ^= invert;
    asm ("" : "+l" (marked));
    register unsigned canShowReaction asm("r8") = static_cast<u8>(marked);
    asm ("" : "+h" (canShowReaction));

    asm ("ldrb %0, [%1, #1]" : "=l" (xFraction) : "l" (position) : "memory");
    xFraction >>= 2;
    asm ("" : "+l" (xFraction));
    xWord = position->xAndYFraction;
    asm ("and %0, %1" : "+l" (xWord) : "l" (coordinateMask) : "cc");
    register unsigned packedX asm("r1") = (xWord << 6) | xFraction;
    asm ("" : "+l" (packedX));
    register unsigned secondYFraction asm("r2");
    asm ("ldrb %0, [%1, #3]" : "=l" (secondYFraction) : "l" (position) : "memory");
    secondYFraction >>= 2;
    asm ("" : "+l" (secondYFraction));
    register unsigned secondYWord asm("r0") = position->yAndPadding;
    asm ("" : "+l" (secondYWord));
    asm ("and %0, %1" : "+l" (secondYWord) : "l" (coordinateMask) : "cc");
    register int packedY asm("r0") = static_cast<i16>((secondYWord << 6) | secondYFraction);
    asm ("" : "+l" (packedY));
    union
    {
        MapSceneEffectPosition coordinates;
        u32 packed;
    } effectPosition;
    register MapSceneEffectPosition * coordinates asm("r2") = &effectPosition.coordinates;
    asm ("" : "+l" (coordinates));
    coordinates->x = packedX;
    coordinates->y = packedY;
    asm ("" : "+m" (effectPosition));
    register MapSceneReactionMethods const * animationMethods asm("r0") = *reinterpret_cast<MapSceneReactionMethods const **>(scene);
    asm ("" : "+l" (animationMethods));
    register SpriteAnimationData const * bankResult asm("r0") = animationMethods->animationBank(*scene);
    asm ("" : "+l" (bankResult));
    register unsigned effectOffset asm("r1") = offsetof(MapScene, effect);
    asm ("" : "+l" (effectOffset));
    register MapSceneEffectSlot * slot asm("r4") = reinterpret_cast<MapSceneEffectSlot *>(reinterpret_cast<u8 *>(scene) + effectOffset);
    asm ("" : "+l" (slot));
    register SpriteAnimationData const * animationBank;
    asm ("mov %0, %1" : "=&l" (animationBank) : "l" (bankResult), "l" (slot) : "r1", "r2", "r3", "r5", "r6");
    slot->position = effectPosition.packed;
    register MapSceneEffect * empty asm("r5") = 0;
    asm ("" : "+l" (empty));
    ReplaceMapSceneReactionEffect(slot, empty);
    *reinterpret_cast<u8 *>(&slot->timed) = canShowReaction;
    register unsigned timed asm("r5") = canShowReaction;
    asm ("" : "+l" (timed));
    if (timed)
    {
        void * storage = operator new(sizeof(MapSceneEffect));
        register MapSceneEffect * next asm("r5") = InitializeAnimatedMapSpriteSinglePalette(
            storage, animationBank, selectedAnimation, scene, 2, 3, false);
        asm ("" : "+l" (next));
        ReplaceMapSceneReactionEffect(slot, next);
        slot->remainingFrames = 16;
        slot->phase = 0;
        return 16;
    }

    register void * storage asm("r0") = operator new(sizeof(MapSceneEffect));
    register MapSceneEffect * initialized asm("r0");
    asm volatile (
        "movs r1, #2\n\t"
        "str r1, [sp]\n\t"
        "movs r1, #3\n\t"
        "str r1, [sp, #4]\n\t"
        "add r1, sp, #8\n\t"
        "strb %2, [r1]\n\t"
        "add r1, %3, #0\n\t"
        "ldr r2, =%5\n\t"
        "add r3, %4, #0\n\t"
        "bl InitializeAnimatedMapSpriteSinglePalette"
        : "=l" (initialized)
        : "0" (storage), "l" (timed), "l" (animationBank), "l" (scene), "i" (0x1A9)
        : "r1", "r2", "r3", "ip", "lr", "cc", "memory");
    register MapSceneEffect * next asm("r5") = initialized;
    asm ("" : "+l" (next));
    ReplaceMapSceneReactionEffect(slot, next);
    return 0;
}

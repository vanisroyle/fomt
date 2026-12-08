#include "prelude.h"

struct MessageWindow;
struct MapSpriteResource;
struct FarmReportPanel;

EC void ClearMessageWindowIndicator(MessageWindow *);
EC void ClearMessageWindowPortrait(MessageWindow *);
EC void ClearMessageWindowSpeakerName(MessageWindow *);
EC void DestroyMapSpriteResource(MapSpriteResource *, u32);
EC void DestroyFarmRecordsPanel(FarmReportPanel *, u32) asm("func_08070C88");
EC void DestroyFarmReportPanel(void *, u32) asm("func_08076E0C");
EC void DrawFarmReportPanel(void *) asm("func_08076EA8");

EC u8 const gBaseSpriteVTable[] asm("vtable_unk_080E5A28");
EC u8 const gBaseTextSubstitutionsVTable[] asm("vtable_unk_080E76F8");
EC u8 const gBaseMessageChoicePrintContextVTable[] asm("vtable_unk_080E78F0");
EC u8 const gBaseReactionSpriteVTable[] asm("vtable_unk_080E65E0");
EC u8 const gBaseVBlankScanlineHandlerVTable[] asm("vtable_unk_080E5B54");
EC u8 const gBaseMenuScanlineHandlerVTable[] asm("vtable_unk_080E8594");
EC u8 const gBaseEntityVTable[] asm("__vt_7AEntity");

struct PolymorphicObject
{
    void const * vtable;
};

struct ScanlineHandler
{
    void ** previousHandler;
    void const * vtable;
};

EC void ** gVBlankScanlineHandler asm("gUnk_03000410");
EC void ** gMenuScanlineHandler asm("gUnk_03000414");

struct GameScriptWindow
{
    STRUCT_PAD(0x00, 0xAC);
    MessageWindow * window;
};

struct AllocationTreeLeafPair
{
    u8 full;
    u8 empty;
    i32 firstLeafBits;
    i32 secondLeafBits;
};

struct ReactionSprite
{
    u32 link;
    void const * vtable;
};

struct PositionedActivitySprite
{
    STRUCT_PAD(0x00, 0x54);
    i16 x;
    i16 y;
};

struct ActivityDrawCamera;
struct ActivityDrawSprite;
EC void DrawActivityNpcSprite(ActivityDrawSprite *, ActivityDrawCamera *, void *, void *, i32, i32, i32, u32);

struct EntityOwnedTransition;
struct EntityOwnedTransitionVTable
{
    u32 prefix[2];
    void (*destroy)(EntityOwnedTransition *, u32);
};

struct EntityOwnedTransition
{
    u32 link;
    EntityOwnedTransitionVTable const * vtable;
};

struct EntityWithTransition
{
    STRUCT_PAD(0x00, 0x10);
    EntityOwnedTransition * transition;
    void const * vtable;
};

#define LINKONCE_END(section) asm(".pushsection " section ",\"ax\",%progbits\n.balign 4,0\n.popsection");

#define RESTORE_VTABLE_DESTRUCTOR(section, name, baseVtable) \
    EC SECTION(section) void name(PolymorphicObject * object, u32 flags) \
    { \
        object->vtable = baseVtable; \
        if (flags & 1) \
            delete reinterpret_cast<u8 *>(object); \
    } \
    LINKONCE_END(section)

RESTORE_VTABLE_DESTRUCTOR(".text.linkonce.before_animal_assignment.080D3ED4", DestroyBaseSprite, gBaseSpriteVTable)
RESTORE_VTABLE_DESTRUCTOR(".text.linkonce.after_script_search.080E103C", DestroyMessageWindowPrintContext, gBaseMessageChoicePrintContextVTable)
RESTORE_VTABLE_DESTRUCTOR(".text.linkonce.after_script_search.080E10F8", DestroyMessageChoicePrintContext, gBaseMessageChoicePrintContextVTable)
RESTORE_VTABLE_DESTRUCTOR(".text.linkonce.after_script_search.080E1498", DestroyArticleNameSubstitutions, gBaseTextSubstitutionsVTable)
RESTORE_VTABLE_DESTRUCTOR(".text.linkonce.after_script_search.080E1824", DestroyHorseRaceTextSubstitutions, gBaseTextSubstitutionsVTable)
RESTORE_VTABLE_DESTRUCTOR(".text.linkonce.after_medal_exchange.080E1964", DestroyMedalExchangeTextSubstitutions, gBaseTextSubstitutionsVTable)
RESTORE_VTABLE_DESTRUCTOR(".text.linkonce.after_medal_exchange.080E1984", DestroySpriteAnimationData, gBaseSpriteVTable)
RESTORE_VTABLE_DESTRUCTOR(".text.linkonce.after_childhood_memory.080E1A28", DestroyChildhoodMemoryFarmerNameSubstitutions, gBaseTextSubstitutionsVTable)
RESTORE_VTABLE_DESTRUCTOR(".text.linkonce.after_farm_report.080E3D94", DestroyItemEffectTextSubstitutions, gBaseTextSubstitutionsVTable)
RESTORE_VTABLE_DESTRUCTOR(".text.linkonce.after_farm_report.080E4190", DestroyNpcCalendarTextSubstitutions, gBaseTextSubstitutionsVTable)

#undef RESTORE_VTABLE_DESTRUCTOR

#define SCANLINE_HANDLER_DESTRUCTOR(section, name, baseVtable, activeHandler) \
    EC SECTION(section) void name(ScanlineHandler * handler, u32 flags) \
    { \
        handler->vtable = baseVtable; \
        activeHandler = handler->previousHandler; \
        if (flags & 1) \
            delete reinterpret_cast<u8 *>(handler); \
    } \
    LINKONCE_END(section)

SCANLINE_HANDLER_DESTRUCTOR(".text.linkonce.after_animal_assignment.080D7AAC", DestroyBaseVBlankScanlineHandler, gBaseVBlankScanlineHandlerVTable, gVBlankScanlineHandler)
SCANLINE_HANDLER_DESTRUCTOR(".text.linkonce.after_animal_assignment.080D7B04", DestroyVBlankScanlineHandler, gBaseVBlankScanlineHandlerVTable, gVBlankScanlineHandler)
SCANLINE_HANDLER_DESTRUCTOR(".text.linkonce.after_farm_report.080E581C", DestroyBaseMenuScanlineHandler, gBaseMenuScanlineHandlerVTable, gMenuScanlineHandler)
SCANLINE_HANDLER_DESTRUCTOR(".text.linkonce.after_farm_report.080E5844", DestroyMenuScanlineHandler, gBaseMenuScanlineHandlerVTable, gMenuScanlineHandler)

#undef SCANLINE_HANDLER_DESTRUCTOR

#define REACTION_SPRITE_DESTRUCTOR(section, name) \
    EC SECTION(section) void name(ReactionSprite * sprite, u32 flags) \
    { \
        DestroyMapSpriteResource(reinterpret_cast<MapSpriteResource *>(sprite + 1), 2); \
        sprite->vtable = gBaseReactionSpriteVTable; \
        if (flags & 1) \
            delete reinterpret_cast<u8 *>(sprite); \
    } \
    LINKONCE_END(section)

REACTION_SPRITE_DESTRUCTOR(".text.linkonce.after_npc_wrappers.080DCE94", DestroyNpcTransitionEffectSprite)
REACTION_SPRITE_DESTRUCTOR(".text.linkonce.after_npc_wrappers.080DCEC0", DestroyNpcReactionTimerSprite)
REACTION_SPRITE_DESTRUCTOR(".text.linkonce.after_npc_wrappers.080DCF20", DestroyNpcReactionEffectSprite)

#undef REACTION_SPRITE_DESTRUCTOR

#define TRANSITION_ENTITY_DESTRUCTOR(section, name) \
    EC SECTION(section) void name(EntityWithTransition * entity, u32 flags) \
    { \
        entity->vtable = gBaseEntityVTable; \
        EntityOwnedTransition * transition = entity->transition; \
        if (transition) \
            transition->vtable->destroy(transition, 3); \
        if (flags & 1) \
            delete reinterpret_cast<u8 *>(entity); \
    } \
    LINKONCE_END(section)

TRANSITION_ENTITY_DESTRUCTOR(".text.linkonce.after_npc_wrappers.080DCE60", DestroyNpcTransitionEntity)
TRANSITION_ENTITY_DESTRUCTOR(".text.linkonce.after_npc_wrappers.080DCEEC", DestroyNpcReactionEntity)
TRANSITION_ENTITY_DESTRUCTOR(".text.linkonce.after_farm_report.080E4510", DestroyMapSceneReactionEntity)

#undef TRANSITION_ENTITY_DESTRUCTOR

#define ACTIVITY_SPRITE_DRAW(section, name, elevation) \
    EC SECTION(section) void name(PositionedActivitySprite * sprite, ActivityDrawCamera * camera, void * sprites, void * tiles) \
    { \
        DrawActivityNpcSprite(reinterpret_cast<ActivityDrawSprite *>(sprite), camera, sprites, tiles, sprite->x, sprite->y, elevation, 2); \
    } \
    LINKONCE_END(section)

ACTIVITY_SPRITE_DRAW(".text.linkonce.after_npc_wrappers.080DD3A8", DrawPairedActivitySprite, 0)
ACTIVITY_SPRITE_DRAW(".text.linkonce.after_npc_wrappers.080DD434", DrawWalkingActivitySpriteVariant11, 0)
ACTIVITY_SPRITE_DRAW(".text.linkonce.after_npc_wrappers.080DD514", DrawWalkingActivitySpriteVariant10, 0)
ACTIVITY_SPRITE_DRAW(".text.linkonce.after_npc_wrappers.080DD5B8", DrawWalkingActivitySpriteVariant9, 0)
ACTIVITY_SPRITE_DRAW(".text.linkonce.after_npc_wrappers.080DD7B8", DrawWalkingActivitySpriteVariant8, 0)
ACTIVITY_SPRITE_DRAW(".text.linkonce.after_npc_wrappers.080DD890", DrawWalkingActivitySpriteVariant7, 0)
ACTIVITY_SPRITE_DRAW(".text.linkonce.after_npc_wrappers.080DDE98", DrawTimedActivitySprite, 0)
ACTIVITY_SPRITE_DRAW(".text.linkonce.after_npc_wrappers.080DE080", DrawWalkingActivitySpriteVariant1, 0)
ACTIVITY_SPRITE_DRAW(".text.linkonce.after_npc_wrappers.080DDF3C", DrawWalkingActivitySpriteVariant4, 8)
ACTIVITY_SPRITE_DRAW(".text.linkonce.after_npc_wrappers.080DDFE0", DrawWalkingActivitySpriteVariant3, 8)

#undef ACTIVITY_SPRITE_DRAW

EC SECTION(".text.linkonce.after_animal_assignment.080D6E98") void AllocationTreeLeafPair_MarkFull(AllocationTreeLeafPair * pair)
{
    pair->firstLeafBits = -1;
    pair->secondLeafBits = -1;
    pair->full = 1;
    pair->empty = 0;
}
LINKONCE_END(".text.linkonce.after_animal_assignment.080D6E98")

EC SECTION(".text.linkonce.after_animal_assignment.080D6F0C") void AllocationTreeLeafPair_MarkEmpty(AllocationTreeLeafPair * pair)
{
    pair->secondLeafBits = 0;
    pair->firstLeafBits = 0;
    pair->full = 0;
    pair->empty = 1;
}
LINKONCE_END(".text.linkonce.after_animal_assignment.080D6F0C")

EC SECTION(".text.linkonce.before_npc_wrappers.080D7F60") void GameScript_ClearIndicator(GameScriptWindow * script)
{
    if (script->window)
        ClearMessageWindowIndicator(script->window);
}
LINKONCE_END(".text.linkonce.before_npc_wrappers.080D7F60")

EC SECTION(".text.linkonce.before_npc_wrappers.080D7F74") void GameScript_ClearPortrait(GameScriptWindow * script)
{
    if (script->window)
        ClearMessageWindowPortrait(script->window);
}
LINKONCE_END(".text.linkonce.before_npc_wrappers.080D7F74")

EC SECTION(".text.linkonce.before_npc_wrappers.080D7F88") void GameScript_ClearSpeakerName(GameScriptWindow * script)
{
    if (script->window)
        ClearMessageWindowSpeakerName(script->window);
}
LINKONCE_END(".text.linkonce.before_npc_wrappers.080D7F88")

EC void func_080D7F60(GameScriptWindow *) ALIAS(GameScript_ClearIndicator);
EC void func_080D7F74(GameScriptWindow *) ALIAS(GameScript_ClearPortrait);
EC void func_080D7F88(GameScriptWindow *) ALIAS(GameScript_ClearSpeakerName);

EC SECTION(".text.linkonce.after_childhood_memory.080E1A48") bool RunToolLevelReportPanel(void * panel)
{
    DrawFarmReportPanel(panel);
    return true;
}
LINKONCE_END(".text.linkonce.after_childhood_memory.080E1A48")

EC SECTION(".text.linkonce.after_childhood_memory.080E1A54") void DestroyToolLevelReportPanel(u8 * panel, u32 flags)
{
    reinterpret_cast<PolymorphicObject *>(panel + 0x9C4)->vtable = gBaseSpriteVTable;
    DestroyFarmReportPanel(panel, flags);
}
LINKONCE_END(".text.linkonce.after_childhood_memory.080E1A54")

EC SECTION(".text.linkonce.after_farm_report.080E20F8") void DestroyOtherRecordsReportPanel(FarmReportPanel * panel, u32 flags)
{
    DestroyFarmRecordsPanel(panel, flags);
}
LINKONCE_END(".text.linkonce.after_farm_report.080E20F8")

EC SECTION(".text.linkonce.after_farm_report.080E2104") void DestroyFishingReportPanel(FarmReportPanel * panel, u32 flags)
{
    DestroyFarmRecordsPanel(panel, flags);
}
LINKONCE_END(".text.linkonce.after_farm_report.080E2104")

EC SECTION(".text.linkonce.after_farm_report.080E2110") void DestroyShippingReportPanel(FarmReportPanel * panel, u32 flags)
{
    DestroyFarmRecordsPanel(panel, flags);
}
LINKONCE_END(".text.linkonce.after_farm_report.080E2110")

#undef LINKONCE_END

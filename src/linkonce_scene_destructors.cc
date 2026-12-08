#include "prelude.h"

struct SceneObject
{
    struct Vtable
    {
        u32 prefix[2];
        void (*destroy)(SceneObject *, u32);
    };

    Vtable const * vtable;
};

struct SceneOwner
{
    SceneObject base;
    SceneObject * ownedObject;
};

struct SceneOwnerWithContext
{
    SceneObject base;
    void const * context;
    SceneObject * ownedObject;
};

EC void DestroySceneBase(SceneObject * scene, u32 flags) asm("Scene_DestroyBase");
EC void DestroySceneTransitionBase(SceneObject * transition, u32 flags) asm("func_0800080C");

static inline void DeleteOwnedSceneObject(SceneObject * ownedObject)
{
    if (ownedObject)
        ownedObject->vtable->destroy(ownedObject, 3);
}

#define LINKONCE_END(section) asm(".pushsection " section ",\"ax\",%progbits\n.balign 4,0\n.popsection");

#define SCENE_OWNER_DESTRUCTOR(section, name, Owner, destroyBase) \
    EC SECTION(section) void name(Owner * owner, u32 flags) \
    { \
        DeleteOwnedSceneObject(owner->ownedObject); \
        destroyBase(&owner->base, flags); \
    } \
    LINKONCE_END(section)

SCENE_OWNER_DESTRUCTOR(".text.linkonce.before_npc_wrappers.080DB2EC", DestroyGameStateModeFlagSceneFactory, SceneOwnerWithContext, DestroySceneTransitionBase)
SCENE_OWNER_DESTRUCTOR(".text.linkonce.before_npc_wrappers.080DB36C", DestroyGameScriptSceneVariant20Factory, SceneOwner, DestroySceneTransitionBase)
SCENE_OWNER_DESTRUCTOR(".text.linkonce.before_npc_wrappers.080DB3DC", DestroyGameScriptSceneVariant29Factory, SceneOwner, DestroySceneTransitionBase)
SCENE_OWNER_DESTRUCTOR(".text.linkonce.before_npc_wrappers.080DB630", DestroyGameScriptSceneVariant21Factory, SceneOwner, DestroySceneTransitionBase)
SCENE_OWNER_DESTRUCTOR(".text.linkonce.before_npc_wrappers.080DB6A4", DestroyGameScriptSceneVariant24Factory, SceneOwner, DestroySceneTransitionBase)
SCENE_OWNER_DESTRUCTOR(".text.linkonce.before_npc_wrappers.080DB714", DestroyGameScriptSceneVariant19Factory, SceneOwner, DestroySceneTransitionBase)
SCENE_OWNER_DESTRUCTOR(".text.linkonce.before_npc_wrappers.080DB784", DestroyGameScriptSceneVariant1BFactory, SceneOwner, DestroySceneTransitionBase)
SCENE_OWNER_DESTRUCTOR(".text.linkonce.before_npc_wrappers.080DB7F4", DestroyGameScriptSceneVariant1CFactory, SceneOwner, DestroySceneTransitionBase)
SCENE_OWNER_DESTRUCTOR(".text.linkonce.before_npc_wrappers.080DB864", DestroyGameScriptSceneVariant1AFactory, SceneOwner, DestroySceneTransitionBase)
SCENE_OWNER_DESTRUCTOR(".text.linkonce.before_npc_wrappers.080DB8D4", DestroyGameScriptSceneVariant2BFactory, SceneOwner, DestroySceneTransitionBase)
SCENE_OWNER_DESTRUCTOR(".text.linkonce.before_npc_wrappers.080DB944", DestroyGameScriptSceneVariant28Factory, SceneOwner, DestroySceneTransitionBase)
SCENE_OWNER_DESTRUCTOR(".text.linkonce.before_npc_wrappers.080DB9B4", DestroyGameScriptSceneVariant27Factory, SceneOwner, DestroySceneTransitionBase)
SCENE_OWNER_DESTRUCTOR(".text.linkonce.before_npc_wrappers.080DBA24", DestroyGameScriptSceneVariant26Factory, SceneOwner, DestroySceneTransitionBase)
SCENE_OWNER_DESTRUCTOR(".text.linkonce.before_npc_wrappers.080DBA94", DestroyGameScriptSceneVariant25Factory, SceneOwner, DestroySceneTransitionBase)
SCENE_OWNER_DESTRUCTOR(".text.linkonce.before_npc_wrappers.080DBB04", DestroyGameScriptSceneVariant1EOr1FFactory, SceneOwner, DestroySceneTransitionBase)
SCENE_OWNER_DESTRUCTOR(".text.linkonce.before_npc_wrappers.080DBB74", DestroyGameScriptSceneVariant18Factory, SceneOwner, DestroySceneTransitionBase)
SCENE_OWNER_DESTRUCTOR(".text.linkonce.before_npc_wrappers.080DBBE4", DestroyGameScriptSceneVariant16Factory, SceneOwner, DestroySceneTransitionBase)
SCENE_OWNER_DESTRUCTOR(".text.linkonce.before_npc_wrappers.080DBC50", DestroyGameStateNestedSceneFactory, SceneOwner, DestroySceneTransitionBase)
SCENE_OWNER_DESTRUCTOR(".text.linkonce.before_npc_wrappers.080DBCC0", DestroyGameScriptSceneVariant17Factory, SceneOwner, DestroySceneTransitionBase)
SCENE_OWNER_DESTRUCTOR(".text.linkonce.before_npc_wrappers.080DBD30", DestroyGameScriptSceneVariant11Factory, SceneOwner, DestroySceneTransitionBase)
SCENE_OWNER_DESTRUCTOR(".text.linkonce.before_npc_wrappers.080DBDA0", DestroyGameScriptSceneVariant14Factory, SceneOwner, DestroySceneTransitionBase)
SCENE_OWNER_DESTRUCTOR(".text.linkonce.before_npc_wrappers.080DBE10", DestroyGameScriptSceneVariant12Factory, SceneOwner, DestroySceneTransitionBase)
SCENE_OWNER_DESTRUCTOR(".text.linkonce.before_npc_wrappers.080DBE80", DestroyGameScriptSceneVariant13Factory, SceneOwner, DestroySceneTransitionBase)
SCENE_OWNER_DESTRUCTOR(".text.linkonce.before_npc_wrappers.080DBEF0", DestroyGameScriptSceneVariant10Factory, SceneOwner, DestroySceneTransitionBase)
SCENE_OWNER_DESTRUCTOR(".text.linkonce.before_npc_wrappers.080DBF60", DestroyGameScriptSceneVariant0CFactory, SceneOwner, DestroySceneTransitionBase)
SCENE_OWNER_DESTRUCTOR(".text.linkonce.before_npc_wrappers.080DBFD0", DestroyGameScriptSceneVariant0DFactory, SceneOwner, DestroySceneTransitionBase)
SCENE_OWNER_DESTRUCTOR(".text.linkonce.before_npc_wrappers.080DC040", DestroyGameScriptSceneVariant0FFactory, SceneOwner, DestroySceneTransitionBase)
SCENE_OWNER_DESTRUCTOR(".text.linkonce.before_npc_wrappers.080DC0C0", DestroyGameScriptSceneVariant0EFactory, SceneOwner, DestroySceneTransitionBase)
SCENE_OWNER_DESTRUCTOR(".text.linkonce.before_npc_wrappers.080DC130", DestroyGameScriptSceneVariant0BFactory, SceneOwner, DestroySceneTransitionBase)
SCENE_OWNER_DESTRUCTOR(".text.linkonce.before_npc_wrappers.080DC1A0", DestroyGameScriptSceneVariant0AFactory, SceneOwner, DestroySceneTransitionBase)
SCENE_OWNER_DESTRUCTOR(".text.linkonce.before_npc_wrappers.080DC21C", DestroyGameScriptSceneVariant1DFactory, SceneOwnerWithContext, DestroySceneTransitionBase)
SCENE_OWNER_DESTRUCTOR(".text.linkonce.before_npc_wrappers.080DC404", DestroyNestedGameStateScene, SceneOwner, DestroySceneBase)
SCENE_OWNER_DESTRUCTOR(".text.linkonce.before_npc_wrappers.080DC474", DestroyNestedSceneWithContextFactory, SceneOwnerWithContext, DestroySceneTransitionBase)
SCENE_OWNER_DESTRUCTOR(".text.linkonce.before_npc_wrappers.080DC4E4", DestroyMenuSceneFactory080E5EA4, SceneOwner, DestroySceneTransitionBase)
SCENE_OWNER_DESTRUCTOR(".text.linkonce.before_npc_wrappers.080DC554", DestroyFarmReportSceneFactory, SceneOwner, DestroySceneTransitionBase)
EC SECTION(".text.linkonce.after_npc_wrappers.080E09B0") void DestroySceneWithHardware(SceneObject * scene, u32 flags)
{
    DestroySceneBase(scene, flags);
}
LINKONCE_END(".text.linkonce.after_npc_wrappers.080E09B0")

SCENE_OWNER_DESTRUCTOR(".text.linkonce.after_npc_wrappers.080E09BC", DestroyScriptSceneFactory, SceneOwner, DestroySceneTransitionBase)
SCENE_OWNER_DESTRUCTOR(".text.linkonce.after_farm_report.080E34DC", DestroyMenuSceneFactory080E7CF4, SceneOwner, DestroySceneTransitionBase)
SCENE_OWNER_DESTRUCTOR(".text.linkonce.after_farm_report.080E41E8", DestroyChickenFestivalScene, SceneOwner, DestroySceneBase)
SCENE_OWNER_DESTRUCTOR(".text.linkonce.after_farm_report.080E4210", DestroyAnimalNamingScene, SceneOwner, DestroySceneBase)

#undef SCENE_OWNER_DESTRUCTOR
#undef LINKONCE_END

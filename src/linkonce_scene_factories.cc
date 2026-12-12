#include "scene.hh"
#include <stddef.h>

EC void * __builtin_new(u32);
struct OwnedScriptSceneFactory
{
    void const * vtable;
    SmartPtr<AUnk_0800080C> nextSceneFactory;
    u32 sceneArgument;
    union
    {
        u32 parameter;
        u8 byteParameter;
    };
};
struct OwnedScriptSceneWithContextFactory
{
    void const * vtable;
    void * context;
    SmartPtr<AUnk_0800080C> nextSceneFactory;
    u32 mode;
};
EC AScene * NewGameSetupScene_Initialize(void *);
EC AScene * NewGameMenuScene_Initialize(void *) asm("func_08004B58");
EC AScene * IntroScene_Initialize(void *) asm("func_080036F8");
EC AScene * InitChildhoodMemoryScene(void *, AUnk_0800080C **, u32);
EC AScene * InitializeSpriteFeedingSceneWrapper(void *, AUnk_0800080C **, u32);
EC AScene * InitializeGameScriptSceneVariant1B(void *, AUnk_0800080C **, u32) asm("func_0808AB38");
EC AScene * InitializeGameScriptSceneVariant1C(void *, AUnk_0800080C **, u32) asm("func_0808ECD8");
EC AScene * InitializeGameScriptSceneVariant1A(void *, AUnk_0800080C **, u32) asm("func_08090E54");
EC AScene * InitializeGameScriptSceneVariant2B(void *, AUnk_0800080C **, u32) asm("func_0808C56C");
EC AScene * InitializeFestivalResultsController(void *, AUnk_0800080C **, u32);
EC AScene * InitializeFrisbeeController(void *, AUnk_0800080C **, u32, u8);
EC AScene * InitMedalExchangeScene(void *, AUnk_0800080C **, u32);
EC AScene * InitHorseRaceScene(void *, AUnk_0800080C **, u32, u8);
EC AScene * InitializeGameScriptSceneVariant25(void *, AUnk_0800080C **, u32, u8) asm("func_0809A4D4");
EC AScene * InitializeGameScriptSceneVariant1EOr1F(void *, AUnk_0800080C **, u32, u32) asm("func_0807B038");
EC AScene * InitializeGameScriptSceneVariant18(void *, AUnk_0800080C **, u32) asm("func_08081A40");
EC AScene * InitializeGameScriptSceneVariant17(void *, AUnk_0800080C **, u32) asm("func_080931B0");
EC AScene * InitializeGameScriptSceneVariant11(void *, AUnk_0800080C **, u32, u32) asm("func_08088168");
EC AScene * InitializeGameScriptSceneVariant14(void *, AUnk_0800080C **, u32, u32) asm("func_0807D070");
EC AScene * InitializeGameScriptSceneVariant12(void *, AUnk_0800080C **, u32) asm("func_08080D94");
EC AScene * InitializeGameScriptSceneVariant13(void *, AUnk_0800080C **, u32) asm("func_0807F580");
EC AScene * InitializeGameScriptSceneVariant10(void *, AUnk_0800080C **, u32) asm("func_08082114");
EC AScene * InitializeGameScriptSceneVariant0C(void *, AUnk_0800080C **, u32) asm("func_0808045C");
EC AScene * InitializeGameScriptSceneVariant0D(void *, AUnk_0800080C **, u32) asm("func_080854F4");
EC AScene * InitializeGameScriptSceneVariant0F(void *, AUnk_0800080C **, u32) asm("func_0807EE14");
EC AScene * InitializeGameScriptSceneVariant0B(void *, AUnk_0800080C **, u32, u32) asm("func_0807E438");
EC AScene * InitializeGameScriptSceneVariant0A(void *, AUnk_0800080C **, u32) asm("func_0807DD38");
EC AScene * InitializeMenuScene080E5EA4(void *, AUnk_0800080C **, u32) asm("func_080755EC");
EC AScene * InitializeFarmReportScene(void *, AUnk_0800080C **, u32, u8) asm("func_08069E14");
EC AScene * InitializeMenuScene080E7CF4(void *, AUnk_0800080C **, u32, u8) asm("func_08092570");
EC AScene * InitializeGameStateModeFlagScene(void *, void *, AUnk_0800080C **, bool) asm("func_0807865C");
EC AScene * InitializeGameScriptSceneVariant1D(void *, void *, AUnk_0800080C **) asm("func_08004B94");
EC AScene * InitializeNestedSceneWithContext(void *, void *, AUnk_0800080C **) asm("func_080701BC");

struct GameSceneEntrySpec
{
    explicit GameSceneEntrySpec(u32 variant) : variant(variant) {}

    u32 variant;
    u8 arguments[8];
};

struct SceneSpecFactory
{
    void const * vtable;
    void * context;
    GameSceneEntrySpec spec;
};
EC AScene * GameScript_InitializeWithSceneSpec(void *, void *, GameSceneEntrySpec const *);

typedef SmartPtr<AScene> SceneResult;
inline void * operator new(size_t, SceneResult * address) { return address; }

#define LINKONCE_END(section) asm(".pushsection " section ",\"ax\",%progbits\n.balign 4,0\n.popsection");

#define CREATE_SCENE(section, name, size, initialize) \
    EC SECTION(section) SceneResult * name(SceneResult * result, void *) \
    { \
        SceneResult scene(initialize(__builtin_new(size))); \
        new (result) SceneResult(static_cast<SceneResult::MoveReference>(scene)); \
        return result; \
    } \
    LINKONCE_END(section)

CREATE_SCENE(".text.linkonce.before_animal_assignment.080D3BE8", CreateNewGameSetupScene, 4, NewGameSetupScene_Initialize)
CREATE_SCENE(".text.linkonce.before_animal_assignment.080D3C24", CreateNewGameMenuScene, 8, NewGameMenuScene_Initialize)
CREATE_SCENE(".text.linkonce.before_animal_assignment.080D4004", CreateIntroScene, 8, IntroScene_Initialize)

#undef CREATE_SCENE

#define CREATE_OWNED_SCENE(section, name, size, initialize) \
    EC SECTION(section) SceneResult * name(SceneResult * result, OwnedScriptSceneFactory * factory) \
    { \
        AUnk_0800080C * next = factory->nextSceneFactory.Move(); \
        SceneResult scene(initialize(__builtin_new(size), &next, factory->sceneArgument)); \
        new (result) SceneResult(static_cast<SceneResult::MoveReference>(scene)); \
        return result; \
    } \
    LINKONCE_END(section)

CREATE_OWNED_SCENE(".text.linkonce.before_npc_wrappers.080DB394", CreateChildhoodMemoryScriptScene, 12, InitChildhoodMemoryScene)
CREATE_OWNED_SCENE(".text.linkonce.before_npc_wrappers.080DB6CC", CreateSpriteFeedingScriptScene, 12, InitializeSpriteFeedingSceneWrapper)
CREATE_OWNED_SCENE(".text.linkonce.before_npc_wrappers.080DB73C", CreateGameScriptSceneVariant1B, 12, InitializeGameScriptSceneVariant1B)
CREATE_OWNED_SCENE(".text.linkonce.before_npc_wrappers.080DB7AC", CreateGameScriptSceneVariant1C, 12, InitializeGameScriptSceneVariant1C)
CREATE_OWNED_SCENE(".text.linkonce.before_npc_wrappers.080DB81C", CreateGameScriptSceneVariant1A, 12, InitializeGameScriptSceneVariant1A)
CREATE_OWNED_SCENE(".text.linkonce.before_npc_wrappers.080DB88C", CreateGameScriptSceneVariant2B, 12, InitializeGameScriptSceneVariant2B)
CREATE_OWNED_SCENE(".text.linkonce.before_npc_wrappers.080DB8FC", CreateFestivalResultsScriptScene, 12, InitializeFestivalResultsController)
CREATE_OWNED_SCENE(".text.linkonce.before_npc_wrappers.080DB9DC", CreateMedalExchangeScriptScene, 12, InitMedalExchangeScene)
CREATE_OWNED_SCENE(".text.linkonce.before_npc_wrappers.080DBB9C", CreateGameScriptSceneVariant18, 12, InitializeGameScriptSceneVariant18)
CREATE_OWNED_SCENE(".text.linkonce.before_npc_wrappers.080DBC78", CreateGameScriptSceneVariant17, 12, InitializeGameScriptSceneVariant17)
CREATE_OWNED_SCENE(".text.linkonce.before_npc_wrappers.080DBDC8", CreateGameScriptSceneVariant12, 12, InitializeGameScriptSceneVariant12)
CREATE_OWNED_SCENE(".text.linkonce.before_npc_wrappers.080DBE38", CreateGameScriptSceneVariant13, 12, InitializeGameScriptSceneVariant13)
CREATE_OWNED_SCENE(".text.linkonce.before_npc_wrappers.080DBEA8", CreateGameScriptSceneVariant10, 12, InitializeGameScriptSceneVariant10)
CREATE_OWNED_SCENE(".text.linkonce.before_npc_wrappers.080DBF18", CreateGameScriptSceneVariant0C, 12, InitializeGameScriptSceneVariant0C)
CREATE_OWNED_SCENE(".text.linkonce.before_npc_wrappers.080DBF88", CreateGameScriptSceneVariant0D, 12, InitializeGameScriptSceneVariant0D)
CREATE_OWNED_SCENE(".text.linkonce.before_npc_wrappers.080DBFF8", CreateGameScriptSceneVariant0F, 12, InitializeGameScriptSceneVariant0F)
CREATE_OWNED_SCENE(".text.linkonce.before_npc_wrappers.080DC158", CreateGameScriptSceneVariant0A, 12, InitializeGameScriptSceneVariant0A)
CREATE_OWNED_SCENE(".text.linkonce.before_npc_wrappers.080DC49C", CreateMenuScene080E5EA4, 12, InitializeMenuScene080E5EA4)

#undef CREATE_OWNED_SCENE

#define CREATE_OWNED_SCENE_WITH_PARAMETER(section, name, size, initialize, parameterField) \
    EC SECTION(section) SceneResult * name(SceneResult * result, OwnedScriptSceneFactory * factory) \
    { \
        AUnk_0800080C * next = factory->nextSceneFactory.Move(); \
        SceneResult scene(initialize(__builtin_new(size), &next, factory->sceneArgument, factory->parameterField)); \
        new (result) SceneResult(static_cast<SceneResult::MoveReference>(scene)); \
        return result; \
    } \
    LINKONCE_END(section)

CREATE_OWNED_SCENE_WITH_PARAMETER(".text.linkonce.before_npc_wrappers.080DB96C", CreateFrisbeeScriptScene, 12, InitializeFrisbeeController, byteParameter)
CREATE_OWNED_SCENE_WITH_PARAMETER(".text.linkonce.before_npc_wrappers.080DBA4C", CreateHorseRaceScriptScene, 12, InitHorseRaceScene, byteParameter)
CREATE_OWNED_SCENE_WITH_PARAMETER(".text.linkonce.before_npc_wrappers.080DBABC", CreateGameScriptSceneVariant25, 12, InitializeGameScriptSceneVariant25, byteParameter)
CREATE_OWNED_SCENE_WITH_PARAMETER(".text.linkonce.before_npc_wrappers.080DBB2C", CreateGameScriptSceneVariant1EOr1F, 12, InitializeGameScriptSceneVariant1EOr1F, parameter)
CREATE_OWNED_SCENE_WITH_PARAMETER(".text.linkonce.before_npc_wrappers.080DBCE8", CreateGameScriptSceneVariant11, 20, InitializeGameScriptSceneVariant11, parameter)
CREATE_OWNED_SCENE_WITH_PARAMETER(".text.linkonce.before_npc_wrappers.080DBD58", CreateGameScriptSceneVariant14, 20, InitializeGameScriptSceneVariant14, parameter)
CREATE_OWNED_SCENE_WITH_PARAMETER(".text.linkonce.before_npc_wrappers.080DC0E8", CreateGameScriptSceneVariant0B, 12, InitializeGameScriptSceneVariant0B, parameter)
CREATE_OWNED_SCENE_WITH_PARAMETER(".text.linkonce.before_npc_wrappers.080DC50C", CreateFarmReportScene, 12, InitializeFarmReportScene, byteParameter)
CREATE_OWNED_SCENE_WITH_PARAMETER(".text.linkonce.after_farm_report.080E3494", CreateMenuScene080E7CF4, 12, InitializeMenuScene080E7CF4, byteParameter)

#undef CREATE_OWNED_SCENE_WITH_PARAMETER

#define CREATE_CONTEXT_SCENE(section, name, initialize) \
    EC SECTION(section) SceneResult * name(SceneResult * result, OwnedScriptSceneWithContextFactory * factory) \
    { \
        AUnk_0800080C * next = factory->nextSceneFactory.Move(); \
        SceneResult scene(initialize(__builtin_new(8), factory->context, &next)); \
        new (result) SceneResult(static_cast<SceneResult::MoveReference>(scene)); \
        return result; \
    } \
    LINKONCE_END(section)

CREATE_CONTEXT_SCENE(".text.linkonce.before_npc_wrappers.080DC1D4", CreateGameScriptSceneVariant1D, InitializeGameScriptSceneVariant1D)
CREATE_CONTEXT_SCENE(".text.linkonce.before_npc_wrappers.080DC42C", CreateNestedSceneWithContext, InitializeNestedSceneWithContext)

#undef CREATE_CONTEXT_SCENE


struct ScriptEntrySceneFactory
{
    enum Mode { LoadSavedScene, LoadAlternateScene, LoadPackedLocation };
    void const * methods;
    u8 map;
    u16 packedPosition;
    u32 packedArguments;
    u8 * saveData;
    i32 mode;
};

// 0x080DB238
EC SceneResult * CreateScriptSceneFromEntryMode(SceneResult *, ScriptEntrySceneFactory const *) asm("func_080DB238");
EC SECTION(".text.linkonce.before_npc_wrappers.080DB238") SceneResult * CreateScriptSceneFromEntryMode(SceneResult * input_result, ScriptEntrySceneFactory const * input_factory)
{
    register SceneResult * result asm("r6") = input_result;
    register ScriptEntrySceneFactory const * factory asm("r5") = input_factory;
    GameSceneEntrySpec spec(42);
    switch (factory->mode)
    {
    case ScriptEntrySceneFactory::LoadSavedScene:
        spec = GameSceneEntrySpec(1);
        break;
    case ScriptEntrySceneFactory::LoadAlternateScene:
        spec = GameSceneEntrySpec(5);
        break;
    case ScriptEntrySceneFactory::LoadPackedLocation:
        register u8 * map_spec asm("r1") = reinterpret_cast<u8 *>(&spec);
        register u8 map asm("r0") = factory->map;
        map_spec[4] = map;
        if (i8(map) != 0)
        {
            u32 packed_position = (u32(factory->packedPosition) << 22) >> 14;
            u32 * location = reinterpret_cast<u32 *>(spec.arguments);
            *location = (*location & 0xFF0000FF) | packed_position;
            u8 * spec_bytes = reinterpret_cast<u8 *>(&spec);
            register u32 high_position asm("r2") = reinterpret_cast<u8 const *>(factory)[7] >> 2;
            register u32 low_arguments asm("r0") = reinterpret_cast<u16 const *>(factory)[4];
            low_arguments &= 0x3FF;
            low_arguments <<= 6;
            *reinterpret_cast<u16 *>(spec_bytes + 8) = low_arguments | high_position;
            *reinterpret_cast<u16 *>(reinterpret_cast<u8 *>(&spec) + 10) = factory->packedArguments >> 10;
        }
        break;
    }
    SmartPtr<AScene> scene(GameScript_InitializeWithSceneSpec(__builtin_new(8), factory->saveData, &spec));
    new (result) SceneResult(static_cast<SceneResult::MoveReference>(scene));
    return result;
}
LINKONCE_END(".text.linkonce.before_npc_wrappers.080DB238")

EC SECTION(".text.linkonce.before_npc_wrappers.080DB1E4") SceneResult* CreateGameStateModeFlagScene(SceneResult * result, OwnedScriptSceneWithContextFactory * factory)
{
    bool specialMode = factory->mode == 2;
    AUnk_0800080C * next = factory->nextSceneFactory.Move();
    SmartPtr<AScene> scene(InitializeGameStateModeFlagScene(__builtin_new(8), factory->context, &next, specialMode));
    new (result) SceneResult(static_cast<SceneResult::MoveReference>(scene));
    return result;
}
LINKONCE_END(".text.linkonce.before_npc_wrappers.080DB1E4")

EC SECTION(".text.linkonce.before_npc_wrappers.080DC244") SceneResult* CreateScriptSceneWithEntrySpec(SceneResult * result, SceneSpecFactory * factory)
{
    SmartPtr<AScene> scene(GameScript_InitializeWithSceneSpec(__builtin_new(8), factory->context, &factory->spec));
    new (result) SceneResult(static_cast<SceneResult::MoveReference>(scene));
    return result;
}
LINKONCE_END(".text.linkonce.before_npc_wrappers.080DC244")

#undef LINKONCE_END

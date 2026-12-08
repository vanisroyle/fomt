#include "prelude.h"
#include "item.hh"
#include "dma_queue.hh"

#include "entity_actor.hh"
#include "farm.hh"
#include "coop.hh"
#include "barn.hh"
#include "held_item.hh"
#include "message_script.hh"
#include "script_engine.hh"
#include "scene.hh"
#include "shipping_bin.hh"
#include "bachelorette.hh"
#include "farmer.hh"
#include "dog.hh"
#include "unknown_types.hh"

#include <stdlib.h>
#include <new>

struct Location;
struct G1NpcRoster;
struct SavedScriptEvents;
struct GameStateAudioList;
struct GameStateLivestockOwnerView;

// A queued script event is an id plus one argument value handed to the
// scene's event queues.
struct GameStateScriptEvent
{
    u32 id;        // +0x00
    u32 argument;  // +0x04

    GameStateScriptEvent(u32 eventId, u32 eventArgument) : id(eventId), argument(eventArgument) {}
};

typedef u32 GameStateUpdateMethod(void * self, u32 a0, u32 a1);

static inline GameStateUpdateMethod ** GameStateUpdateVtable(void * self)
{
    return *reinterpret_cast<GameStateUpdateMethod ***>(self);
}

static inline GameStateUpdateMethod ** GameStateEntityMethodTable(void * entity)
{
    return *reinterpret_cast<GameStateUpdateMethod ***>(reinterpret_cast<char *>(entity) + 0x14);
}

EC void * __builtin_new(u32);
EC u32 func_080A45A8(Location const * location);
EC void ApplyRosterLitteringPenalty(G1NpcRoster * roster, Location const * location, SavedScriptEvents const * state);
EC void SetMessageWindowTextOptions(void * handle, char const * text, u16 speed, void const * substitutions);
EC MapData const * GetMapData(u32 mapId);
EC char const * Farm_GetName(Farm const * farm) asm("GetName__C4Farm");
EC void __builtin_delete(void *);
EC u32 AudioPlayer_IsPlaying(void * player);
EC void AudioPlayer_StartSong(void * player, u32 flags);
extern char const gUnk_080F0654[];
extern char const gUnk_080F0658[];
extern char const gUnk_080F065C[];
extern char const gUnk_080F0660[];
extern char const gUnk_080F067C[];
extern char const gUnk_080F0684[];
extern char const gUnk_080F068C[];
extern char const gUnk_080F069C[];
extern char const gUnk_080F06B4[];
extern char const gUnk_080F06D0[];
void GameStateAppendBounded(char * buffer, char const * text, u8 terminator);
EC void GameStateRefreshMapMusic(void * scene);
EC GameStateAudioList * GameStateGetAudioList(void * scene);
EC void func_080D7F08(void * self);
EC void func_080D7F9C(void * self, u32 a, u32 map, u32 x, u32 y, u32 b);
EC void GameStateQueueScriptEvent(void * scene, GameStateScriptEvent const & event, u32 queue);
EC void GameState_AppendLivestockStateNames(GameStateLivestockOwnerView * self, u32 state, char * buffer);

struct PACKED GameStateHeader
{
    u8 flagA : 1;
    u8 flagB : 1;
    u8 flagC : 1;
    u8 flagD : 1;
    u8 flagE : 1;
    u8 reservedBits : 3;
    u8 reservedBytes[2];
    u8 reservedBit : 1;
    u8 counter : 6;
};

struct GameStateSelection
{
    u32 current;
    u32 previous;
    u8 delay;
};

struct GameStateWordHeader
{
    u32 unused : 13;
    u32 counter : 5;
};

// 0x08010F0C
EC u32 SECTION(".text.game_state_08010F0C") SaveProgress_GetWordCounter(GameStateWordHeader const & header)
{
    return header.counter;
}

// 0x08011588
EC u32 SECTION(".text.game_state_08011588") SaveData_SumBytes(void const * data, u32 length)
{
    u32 sum = 0;
    if (data != nullptr && length != 0)
    {
        u8 const * cursor = static_cast<u8 const *>(data);
        do
        {
            sum += *cursor++;
        } while (--length != 0);
    }
    return sum;
}

extern u16 gSramErrorFlags;
EC bool SramProxy_Write(void * proxy, u32 offset, void const * data, u32 size);

// 0x080115B0
EC u32 SECTION(".text.game_state_080115B0") SaveData_WriteToStorage(void const * saveData, void * storage, u32 offset)
{
    u32 headerOffset = offset;
    u32 const saveSize = 0x34F4;
    if (!SramProxy_Write(storage, offset, &saveSize, sizeof(saveSize)))
        return gSramErrorFlags | 0x10000;
    offset += sizeof(saveSize);
    if (!SramProxy_Write(storage, offset, saveData, saveSize))
        return gSramErrorFlags | 0x20000;
    offset = headerOffset + 0x34F8;
    u32 checksum = SaveData_SumBytes(saveData, saveSize);
    if (!SramProxy_Write(storage, offset, &checksum, sizeof(checksum)))
        return gSramErrorFlags | 0x30000;
    return 0;
}

struct GameStateAffectionSaveView
{
    STRUCT_PAD(0x00, 0x14);
    Farm farm;
    u8 beforeDog[0x1C70 - 0x14 - sizeof(Farm)];
    Dog dog;
};

// 0x08011650
EC u8 * SaveData_LoadFromStorage(u8 * saveData, void * storage, u32 offset, u32 & errors);

// 0x08010E68
EC bool SECTION(".text.game_state_08010E68") SaveData_HaveAllAnimalsHighAffection(GameStateAffectionSaveView const & save)
{
    bool allHighAffection = true;
    if (save.dog.GetAffection() < 200)
        allHighAffection = false;
    Horse const * horse = save.farm.GetHorse();
    if (horse != nullptr && horse->GetAffection() < 200)
        allHighAffection = false;
    for (u32 index = 0; index < save.farm.coop.GetCapacity(); index++)
    {
        Chicken const * chicken = save.farm.coop.GetChicken(index);
        if (chicken != nullptr && chicken->GetAffection() < 200)
            allHighAffection = false;
    }
    for (u32 index = 0; index < save.farm.barn.GetCapacity(); index++)
    {
        Animal const * animal = save.farm.barn.GetCow(index);
        if (animal == nullptr)
            animal = save.farm.barn.GetSheep(index);
        if (animal != nullptr && animal->GetAffection() < 200)
            allHighAffection = false;
    }
    return allHighAffection;
}

// 0x08010348
EC int SECTION(".text.game_state_08010348") Random_NonZero()
{
    int value;
    do
    {
        value = rand();
    } while (value == 0);
    return value;
}

// 0x08010E48
EC u32 SECTION(".text.game_state_08010E48") SaveProgress_GetFlagA(GameStateHeader const & header)
{
    return header.flagA;
}

// 0x08010E50
EC u32 SECTION(".text.game_state_08010E48") SaveProgress_GetFlagB(GameStateHeader const & header)
{
    return header.flagB;
}

// 0x08010E58
EC u32 SECTION(".text.game_state_08010E48") SaveProgress_GetFlagC(GameStateHeader const & header)
{
    return header.flagC;
}

// 0x08010E60
EC u32 SECTION(".text.game_state_08010E48") SaveProgress_GetFlagD(GameStateHeader const & header)
{
    return header.flagD;
}

// 0x08010F04
EC u32 SECTION(".text.game_state_08010F04") SaveProgress_GetFlagE(GameStateHeader const & header)
{
    return header.flagE;
}

// 0x08010F1C
EC u32 SECTION(".text.game_state_08010F1C") SaveProgress_GetByteCounter(GameStateHeader const & header)
{
    return header.counter;
}

// 0x08010F24
EC void SECTION(".text.game_state_08010F1C") SaveProgress_SetFlagA(GameStateHeader & header)
{
    header.flagA = 1;
}

// 0x08010F30
EC void SECTION(".text.game_state_08010F1C") SaveProgress_SetFlagB(GameStateHeader & header)
{
    header.flagB = 1;
}

// 0x08010F3C
EC void SECTION(".text.game_state_08010F1C") SaveProgress_SetFlagC(GameStateHeader & header)
{
    header.flagC = 1;
}

// 0x08010F48
EC void SECTION(".text.game_state_08010F1C") SaveProgress_SetFlagD(GameStateHeader & header)
{
    header.flagD = 1;
}

// 0x08011458
EC void SECTION(".text.game_state_08011458") SaveProgress_SetFlagE(GameStateHeader & header)
{
    header.flagE = 1;
}

// 0x08011510
EC void SECTION(".text.game_state_08011510") Selection_Reset(GameStateSelection & selection)
{
    selection.current = 0x10;
    selection.previous = 0x10;
    selection.delay = 0;
}

// 0x0801151C
EC u32 SECTION(".text.game_state_08011510") Selection_GetCurrent(GameStateSelection const & selection)
{
    return selection.current;
}

// 0x08011520
EC u32 SECTION(".text.game_state_08011510") Selection_GetPrevious(GameStateSelection const & selection)
{
    return selection.previous;
}

// 0x08011540
EC void SECTION(".text.game_state_08011540") Selection_SetCurrent(GameStateSelection & selection, u32 value)
{
    selection.current = value;
}

// 0x08011544
EC void SECTION(".text.game_state_08011540") Selection_Commit(GameStateSelection & selection)
{
    selection.previous = selection.current;
    selection.delay = 2;
}

// 0x08012218
EC void SECTION(".text.game_state_08012218") GameScript_NoOp()
{
}

struct GameStateActorEntity : public AActorEntity
{
    GameStateActorEntity();

    virtual void vfunc_3C(u32 mode);
    virtual u32 vfunc_40();
    virtual u32 vfunc_44();
    virtual bool vfunc_48();
    virtual void vfunc_4C();
    virtual void vfunc_50();
    virtual void vfunc_54();
    virtual void HoldFood(Food const & food);
    virtual void vfunc_5C(u32 value, u32 enabled);
    virtual void vfunc_60();
    virtual bool ChangeStaminaAndFatigue(i32 staminaDelta, i32 fatigueDelta);
    virtual void vfunc_68(u32 value);
    virtual void vfunc_6C();
    virtual void vfunc_70();
    virtual void vfunc_74(u32 value);
    virtual u32 vfunc_78();
    virtual void vfunc_7C();
    virtual void vfunc_80();
    virtual u32 vfunc_84();
    virtual u32 vfunc_88();
    virtual u32 vfunc_8C();
    virtual u32 vfunc_90();
    virtual void vfunc_94();
    virtual void vfunc_98();
    virtual void vfunc_9C(u32 value);
    virtual void vfunc_A0();
    virtual void vfunc_A4();
    virtual void vfunc_A8();
    virtual void vfunc_AC();
};

struct GameStateActiveEntity : public AActorEntity
{
    GameStateActiveEntity();

    virtual void vfunc_3C();
    virtual void vfunc_40();
    virtual void vfunc_44();
    virtual void vfunc_48();
    virtual void vfunc_4C();
    virtual void vfunc_50();
    virtual void vfunc_54();
    virtual void vfunc_58();
    virtual bool vfunc_5C();
    virtual void vfunc_60();
    virtual void vfunc_64();
    virtual void vfunc_68();
    virtual void vfunc_6C();
    virtual void vfunc_70();
    virtual void vfunc_74();
    virtual void vfunc_78();
    virtual void vfunc_7C();
};


struct GameStateMapUpdateEvent;
struct GameStateAudioList;

struct GameStateObject
{
    virtual ~GameStateObject();
    virtual void vfunc_C();
    virtual void vfunc_10();
    virtual u32 GetMapId() const;
    virtual void vfunc_18();
    virtual void vfunc_1C();
    virtual void vfunc_20();
    virtual void vfunc_24(u32 value_1, u32 value_2, u32 value_3);
    virtual bool vfunc_28();
    virtual void vfunc_2C();
    virtual void vfunc_30();
    virtual void vfunc_34();
    virtual void CreateActor(u32 actorId);
    virtual void RemoveActor(u32 actorId);
    virtual GameStateActorEntity * GetActor(u32 actorId);

    virtual void vfunc_44();
    virtual void vfunc_48();
    virtual void vfunc_4C();
    virtual void vfunc_50();
    virtual void vfunc_54();
    virtual void vfunc_58();
    virtual void vfunc_5C();
    virtual void vfunc_60();
    virtual void const * GetVaseSpriteArchive() const;
    virtual void vfunc_68();
    virtual void vfunc_6C();
    virtual void vfunc_70();
    virtual void vfunc_74();
    virtual void vfunc_78();
    virtual void vfunc_7C();
    virtual void vfunc_80();
    virtual void ApplyRow15TilePatchVariant1();
    virtual void ApplyRow15TilePatchVariant2();
    virtual void ApplyRow3TilePatchVariant1();
    virtual void ApplyRow3TilePatchVariant2();
    virtual void ApplyRow2TilePatchVariant1();
    virtual void ApplyRow2TilePatchVariant2();
    virtual void ApplyMapTilePatchAtIndex(u32 index);
    virtual void ApplyMapTilePatchInColumn(u32 index);
    virtual i32 RemoveRecordPlayerAlbum();
    virtual i32 SetRecordPlayerAlbum(u32 albumId);
    virtual void vfunc_AC(u32 index);
    virtual bool KeepClockColonVisible();
    virtual void WarpToLocation(Location const & location, bool preserveEventMusic);
    virtual void vfunc_B8();
    virtual void SetGameTime(GameTime const & time);
    virtual void vfunc_C0();
    virtual void vfunc_C4();
    virtual void vfunc_C8();
    virtual void vfunc_CC();
    virtual void vfunc_D0();
    virtual void vfunc_D4();
    virtual void vfunc_D8();
    virtual void vfunc_DC();
    virtual void vfunc_E0();
    virtual void vfunc_E4();
    virtual void vfunc_E8();
    virtual void vfunc_EC();
    virtual void vfunc_F0();
    virtual void vfunc_F4();
    virtual void vfunc_F8();
    virtual void ApplyMapTilePatchAtRow20();
    virtual void ApplyMapTilePatchAtRow23();
    virtual void QueueMapEvent1D();
    virtual void vfunc_108();
    virtual void SetMapTileVariant(u32 index);
    virtual void ClearMapTileVariant(u32 index);
    virtual void vfunc_114();
    virtual void StartMapInteraction(u32 animation);
    virtual void ClearMapInteraction();
    virtual void vfunc_120();
    virtual void vfunc_124();
    virtual void vfunc_128();
    virtual void vfunc_12C();
    virtual void vfunc_130();
    virtual void vfunc_134();
    virtual void vfunc_138();
    virtual void vfunc_13C();
    virtual void QueueMapScriptEvent(GameStateMapUpdateEvent const & event, u32 queue);
    virtual void vfunc_144();
    virtual u32 GetMusicTrack() const;
    virtual GameStateAudioList * GetAudioPlayers();
    virtual void vfunc_150(u32 value);
    virtual void vfunc_154(u32 value);
    virtual void vfunc_158();
    virtual void vfunc_15C();
    virtual void vfunc_160(u32 value_1, u32 value_2, u32 value_3, u32 value_4, u16 value_5);
    virtual void vfunc_164(u32 value);
};

struct GameStateAudioList
{
    void ** begin;
    void ** end;
    void ** capacity;
    u32 reserved;
};

struct GameStateTextPanel
{
    u32 reserved;
    virtual ~GameStateTextPanel();
};

EC void DestroyMessageWindow(void * dialogue, u32 mode);
EC void DisplayFade_StartIn(void * self, i16 step, u32 blend_mode, u32 mosaic_enabled);
EC void DisplayFade_StartOut(void * self, i16 step, u32 blend_mode, u32 mosaic_enabled);

struct GameStateDialogueOwner
{
    ~GameStateDialogueOwner()
    {
        if (inner != nullptr)
            DestroyMessageWindow(inner, 3);
    }

    void operator=(void * dialogue)
    {
        if (dialogue != inner)
            if (inner != nullptr)
                DestroyMessageWindow(inner, 3);
        inner = dialogue;
    }

    void * Get() const { return inner; }
    void * inner;
};

typedef AUnk_0800080C GameStateSceneFactory;

struct GameScriptSceneSpec
{
    GameScriptSceneSpec() {}
    GameScriptSceneSpec(GameScriptSceneSpec const & other) { *this = other; }

    u32 variant;
    u32 firstArgument;
    u32 secondArgument;
};

struct GameStateSceneFactoryOwner
{
    GameStateSceneFactory * Move()
    {
        GameStateSceneFactory * result = factory;
        factory = nullptr;
        return result;
    }

    explicit GameStateSceneFactoryOwner(GameStateSceneFactory * factory) : factory(factory) {}
    GameStateSceneFactoryOwner(GameStateSceneFactoryOwner & other) : factory(other.Move()) {}
    ~GameStateSceneFactoryOwner() { delete factory; }

    GameStateSceneFactory * factory;
};

extern u8 const vtable_unk_080E5E74[];
extern u8 const vtable_unk_080E5D74[];
extern u8 const vtable_unk_080E5E44[];
extern u8 const vtable_unk_080E5C24[];
extern u8 const vtable_unk_080E5C14[];

struct GameStateLocatedSceneAction
{
    GameStateLocatedSceneAction()
        : vtable(vtable_unk_080E5E44), stateFlag(false), location(MAP_NONE, 0, 0) {}

    void const * vtable;
    bool stateFlag;
    Location location;
};

struct GameStateModeFlagSceneAction : public GameStateLocatedSceneAction
{
    GameStateModeFlagSceneAction(u8 * saveData, u32 modeFlags)
    {
        vtable = vtable_unk_080E5C24;
        this->saveData = saveData;
        this->modeFlags = modeFlags;
    }

    u8 * saveData;
    u32 modeFlags;
};

struct GameStateModeFlagSceneFactory
{
    GameStateModeFlagSceneFactory(u32 modeFlags, u8 * saveData)
        : vtable(vtable_unk_080E5C14), saveData(saveData)
    {
        action = new GameStateModeFlagSceneAction(saveData, modeFlags);
        this->modeFlags = modeFlags;
    }

    void const * vtable;
    u8 * saveData;
    GameStateModeFlagSceneAction * action;
    u32 modeFlags;
};

struct GameScriptSceneFactory
{
    GameScriptSceneFactory(u8 * saveData, GameScriptSceneSpec spec)
        : vtable(vtable_unk_080E5E74), saveData(saveData), spec(spec) {}

    void const * vtable;
    u8 * saveData;
    GameScriptSceneSpec spec;
};

struct GameStateNestedSceneFactory
{
    GameStateNestedSceneFactory(GameStateSceneFactoryOwner factory)
        : vtable(vtable_unk_080E5D74), factory(factory.Move()) {}

    void const * vtable;
    GameStateSceneFactory * factory;
};

struct GameStateSavedSceneFactoryOwner
{
    GameStateSceneFactory * Move()
    {
        GameStateSceneFactory * result = factory;
        factory = nullptr;
        return result;
    }

    explicit GameStateSavedSceneFactoryOwner(GameStateSceneFactory * factory) : factory(factory) {}
    GameStateSavedSceneFactoryOwner(GameStateSavedSceneFactoryOwner & other) : factory(other.Move())
    {
        asm ("" : : "m" (factory));
    }
    ~GameStateSavedSceneFactoryOwner() { delete factory; }

    GameStateSceneFactory * factory;
};

extern u8 const vtable_unk_080E5E34[];
extern u8 const vtable_unk_080E5C64[];
extern u8 const vtable_unk_080E5E14[];
extern u8 const vtable_unk_080E5D04[];
extern u8 const vtable_unk_080E5D14[];
extern u8 const vtable_unk_080E5C54[];
extern u8 const vtable_unk_080E5C74[];
extern u8 const vtable_unk_080E5C84[];
extern u8 const vtable_unk_080E5C94[];
extern u8 const vtable_unk_080E5D44[];
extern u8 const vtable_unk_080E5D54[];
extern u8 const vtable_unk_080E5D94[];
extern u8 const vtable_unk_080E5E24[];
extern u8 const vtable_unk_080E5D24[];
extern u8 const vtable_unk_080E5CA4[];
extern u8 const vtable_unk_080E5CF4[];
extern u8 const vtable_unk_080E5C44[];
extern u8 const vtable_unk_080E5C34[];
extern u8 const vtable_unk_080E5E54[];
extern u8 const vtable_unk_080E5CD4[];
extern u8 const vtable_unk_080E5CC4[];
extern u8 const vtable_unk_080E5CE4[];
extern u8 const vtable_unk_080E5CB4[];
extern u8 const vtable_unk_080E5D84[];
extern u8 const vtable_unk_080E5D64[];
extern u8 const vtable_unk_080E5DA4[];
extern u8 const vtable_unk_080E5DC4[];
extern u8 const vtable_unk_080E5DB4[];
extern u8 const vtable_unk_080E5DD4[];
extern u8 const vtable_unk_080E5E04[];
extern u8 const vtable_unk_080E5DF4[];
extern u8 const vtable_unk_080E5DE4[];

template <u8 const * Methods>
struct GameStateSavedSceneFactory
{
    GameStateSavedSceneFactory(GameStateSavedSceneFactoryOwner factory, u8 * saveData)
        : vtable(Methods), factory(factory.Move()), saveData(saveData) {}

    void const * vtable;
    GameStateSceneFactory * factory;
    u8 * saveData;
};

template <u8 const * Methods, typename Argument>
struct GameStateSavedSceneArgumentFactory
{
    GameStateSavedSceneArgumentFactory(GameStateSavedSceneFactoryOwner factory, u8 * saveData, Argument argument)
        : vtable(Methods), factory(factory.Move()), saveData(saveData), argument(argument) {}

    void const * vtable;
    GameStateSceneFactory * factory;
    u8 * saveData;
    Argument argument;
};

template <>
struct GameStateSavedSceneFactory<vtable_unk_080E5E54>
{
    GameStateSavedSceneFactory(GameStateSavedSceneFactoryOwner factory, u8 * saveData)
        : vtable(vtable_unk_080E5E54), saveData(saveData), factory(factory.Move()) {}

    void const * vtable;
    u8 * saveData;
    GameStateSceneFactory * factory;
};

template <>
struct GameStateSavedSceneFactory<vtable_unk_080E5E14>
{
    GameStateSavedSceneFactory(GameStateSavedSceneFactoryOwner factory, u8 * saveData)
        : vtable(vtable_unk_080E5E14), factory(factory.Move()), saveData(saveData)
    {
        sceneParameters[0] = 0x51;
        sceneParameters[1] = 0x5F;
        sceneParameters[2] = 0;
        sceneParameters[3] = 0;
        stateFlag = false;
    }

    void const * vtable;
    GameStateSceneFactory * factory;
    u8 * saveData;
    u32 sceneParameters[4];
    bool stateFlag;
};

template <u8 const * Methods>
struct GameStateSavedSceneFlaggedArgumentFactory
{
    GameStateSavedSceneFlaggedArgumentFactory(GameStateSavedSceneFactoryOwner factory, u8 * saveData, u32 argument, u32 flags)
        : vtable(Methods), factory(factory.Move()), saveData(saveData), argument(argument), flags(flags) {}

    void const * vtable;
    GameStateSceneFactory * factory;
    u8 * saveData;
    u32 argument;
    u8 flags;
};

struct GameStateScript;

struct GameStateRuntimeDmaQueue
{
    void * begin;
    void * end;
    u32 allocationState;
    void * capacityEnd;
};

struct GameStateRuntime
{
    GameStateRuntimeDmaQueue dmaQueue;
    u16 displayControl;
    u16 displayRegisters[0x2A];
    void * taskDispatcher;
    STRUCT_PAD(0x6C, 0x88);
    GameStateScript * script;
    u8 * saveData;
    GameScriptSceneSpec sceneSpec;
    u32 pendingCommand;
    void * displayFade;
    SmartPtr<GameStateSceneFactory> pendingSceneFactory;
    GameStateObject * scene;
    GameStateDialogueOwner dialogue;
    GameScriptTextVariables * textVariables;
    SmartPtr<GameStateTextPanel> textPanel;
    SmartPtr<GameStateTextPanel> secondaryTextPanel;
    u8 musicPlayer[0x14];
    GameStateAudioList soundPlayers;
    u16 pendingArgument;
    STRUCT_PAD(0xE2, 0xE4);
    GameStateActorEntity * waitActor;
    bool fadeState;
    u8 fadeTarget;
    bool scriptBackgroundEnabled;
    u16 scriptBackgroundColor;
    char * temporaryText;
    virtual ~GameStateRuntime();

    void * GetTextVariables() const { return textVariables; }
    u8 * GetSaveData() const { return saveData; }
};

struct GameStateScript
{
    u32 vtable;
    GameStateRuntime * runtime;
};

// 0x08013D04
EC void SECTION(".text.game_state_08013D04") GameScript_QueueModeFlagScene(GameStateScript & script, u8 modeEnabled)
{
    GameStateRuntime & runtime = *script.runtime;
    runtime.pendingSceneFactory = reinterpret_cast<GameStateSceneFactory *>(
        new GameStateModeFlagSceneFactory(modeEnabled ? 2 : 0, runtime.GetSaveData()));
    runtime.pendingCommand = 0x18;
}

// 0x08014C34
EC void SECTION(".text.game_state_08014C34") GameScript_CreateHorseActor(GameStateScript & script, u32 kind, u32 ageYears, u32 mapId, i32 x, i32 y)
{
    GameStateRuntime & runtime = *script.runtime;
    if (kind == 0)
    {
        Farm & farm = *reinterpret_cast<Farm *>(runtime.GetSaveData() + 0x14);
        farm.SetHorse(Horse(ActorLocation(Location(mapId, x, y), 0), ageYears * 120));
        runtime.scene->CreateActor(0x2C);
        GameStateActorEntity * horseActor = runtime.scene->GetActor(0x2C);
        if (horseActor != nullptr && !horseActor->vfunc_28())
            horseActor->vfunc_20();
    }
}

extern u8 const gTaskNodeVtable[];
extern u8 const gTaskListVtable[];
extern u8 const vtable_unk_080E5BD8[];
extern u8 const vtable_unk_080E5AF0[];
extern u8 const vtable_unk_080E5AE0[];
extern u8 const vtable_unk_080E5AD0[];
EC void TaskNode_Destroy(void * node, u32 flags);
EC void TaskList_Destroy(void * list, u32 flags);
EC void TaskList_Append(void * list, void * node);

struct GameStateMapObstacleRecord
{
    i32 kind;
    u32 flags;
    i16 x;
    i16 y;
    u32 state;
};

struct GameStateMapObstacleResult
{
    bool removed;
    STRUCT_PAD(0x01, 0x04);
    u32 effectId;
    i32 x;
    i32 y;
    bool additionalAction;
};

EC void GetMapForageObstacle(GameStateMapObstacleRecord & record, u8 * mapState, u32 index);
EC void SubtractMapAvailabilityCount(u8 * mapState, u32 index, i32 amount);
EC u32 GetMapAvailabilityCount(u8 const * mapState, u32 index);
EC void ClearMapAvailabilityBit(u8 * mapState, u32 index, u32 bit);

struct LearnedRecipe
{
    u16 foodId;
    u16 staminaBonus;
    i8 fatigueBonus;
    STRUCT_PAD(0x05, 0x14);
};

struct RecipeBook;
EC u32 func_0809AAD4(RecipeBook const & book);
EC LearnedRecipe func_0809AB08(RecipeBook const & book, u32 index);

static inline Food PickRandomRecipeFood(GameStateRuntime & runtime)
{
    RecipeBook const & recipes = *reinterpret_cast<RecipeBook const *>(runtime.saveData + 0x2214);
    u32 choiceCount = func_0809AAD4(recipes) + 2;
    u32 choice = rand() % choiceCount;
    switch (choice)
    {
    case 0:
        return Food(0x3F);
    case 1:
        return Food(0x40);
    default:
    {
        u32 recipeIndex = choice - 2;
        LearnedRecipe recipe = func_0809AB08(*reinterpret_cast<RecipeBook const *>(runtime.saveData + 0x2214), recipeIndex);
        if (recipe.foodId != 0)
        {
            Food cooked(recipe.foodId - 1);
            cooked.AddBonuses(recipe.staminaBonus, recipe.fatigueBonus);
            return cooked;
        }
        return Food(0x40);
    }
    }
}

// 0x08016DB0
EC void SECTION(".text.game_state_08016DB0") GameScript_StartRandomRecipeFoodAction(GameStateScript & script)
{
    GameStateRuntime & runtime = *script.runtime;
    runtime.scene->GetActor(0)->HoldFood(PickRandomRecipeFood(runtime));
    runtime.pendingCommand = 0x19;
}

// 0x080174C8
EC bool SECTION(".text.game_state_080174C8") GameState_TryBreakMapObstacle(Farm & farm, u8 * mapState, u32 index, u32 bit, i32 power, bool stoneTool, GameStateMapObstacleResult & result)
{
    GameStateMapObstacleRecord record;
    GetMapForageObstacle(record, mapState, index);
    GameStateMapObstacleRecord & obstacle = record;
    i32 requiredPower = 0;
    if (stoneTool)
    {
        switch (obstacle.kind)
        {
        case 0x13:
            requiredPower = 2;
            break;
        case 0x14:
            requiredPower = 7;
            break;
        default:
            return false;
        }
    }
    else
    {
        switch (obstacle.kind)
        {
        case 0x12:
            break;
        case 0x15:
            requiredPower = 1;
            break;
        default:
            return false;
        }
    }

    result.additionalAction = false;
    i32 remainingPower = power - requiredPower;
    if (remainingPower > 0)
    {
        if (obstacle.kind != 0x12)
            SubtractMapAvailabilityCount(mapState, index, remainingPower);
        if (obstacle.kind == 0x12 || GetMapAvailabilityCount(mapState, index) == 0)
        {
            ClearMapAvailabilityBit(mapState, index, bit);
            result.removed = true;
            result.x = obstacle.x;
            result.y = obstacle.y;
            switch (obstacle.kind)
            {
            case 0x15:
                farm.method_08009B68(6);
                result.effectId = 7;
                break;
            case 0x12:
                farm.method_08009B68(1);
                result.effectId = 4;
                break;
            case 0x13:
                result.effectId = 6;
                break;
            case 0x14:
                result.effectId = 9;
                break;
            }
            return true;
        }
    }
    return false;
}

struct GameStateFrameTaskNode
{
    GameStateFrameTaskNode()
    {
        vtable = gTaskNodeVtable;
        previous = nullptr;
        next = nullptr;
    }

    GameStateFrameTaskNode ** previous;
    GameStateFrameTaskNode * next;
    void const * vtable;
};

template <u8 const * TaskVtable> struct GameStateFrameTask
{
    explicit GameStateFrameTask(void * taskContext)
    {
        node.vtable = TaskVtable;
        context = taskContext;
    }

    ~GameStateFrameTask() { TaskNode_Destroy(&node, 2); }

    GameStateFrameTaskNode node;
    void * context;
};

struct GameStateFrameTaskListNode : public GameStateFrameTaskNode
{
    GameStateFrameTaskListNode() { vtable = gTaskListVtable; }
};

struct GameStateFrameTaskEndNode : public GameStateFrameTaskNode
{
    GameStateFrameTaskEndNode() { vtable = vtable_unk_080E5BD8; }
};

struct GameStateFrameTaskList
{
    GameStateFrameTaskList() : first(&sentinel)
    {
        sentinel.previous = &first;
        sentinel.next = &sentinel;
    }

    ~GameStateFrameTaskList() { TaskList_Destroy(this, 2); }

    GameStateFrameTaskListNode node;
    GameStateFrameTaskNode * first;
    GameStateFrameTaskEndNode sentinel;
};

struct GameStateFrameTaskDispatch
{
    GameStateFrameTaskNode ** previous;
    GameStateFrameTaskNode * next;

    virtual bool Run();
    virtual ~GameStateFrameTaskDispatch();
    virtual void Append(void * node);
    virtual void Remove(void * node);
};

EC GameStateFrameTaskDispatch & VBlankDispatcher_GetTasks(void * dispatcher);
EC void VBlankDispatcher_Wait(void * dispatcher);

// 0x080159B0
struct GameStateMineCellList
{
    // MineFloorPosition: ALIGN(4) {u8 x; u8 y} - one reserved tile per entry.
    u32 cells[12];
};

#if defined(NONMATCHING) && NONMATCHING != 0

struct MineFloor;
struct ALIGN(4) GameStateMineFloorPosition
{
    u8 x;
    u8 y;
};

EC GameStateMineFloorPosition * GenerateMineFloor(GameStateMineFloorPosition * entry,
    MineFloor & floor, u32 mineType, u32 floorDepth,
    GameStateMineFloorPosition const * reservedWorldTiles, u32 count);
EC u32 GetMineFloorKind(MineFloor & floor);

struct GameStateMineSpawnRecord
{
    u32 next_map : 10;
    u32 x : 14;
    u32 reserved1 : 8;
    u32 y : 14;
    u32 reserved2 : 8;
    u32 z : 10;
    u32 reserved3 : 22;
};

// Appends the occupied tile cells of the first entity of `kind` whose map id
// is `relStart + floorKey` (the floor being generated or descended into).
// `relStart` is the first map id of the mine tier: 0x34 for the Spring Mine
// (0x34-0x133) and 0x134 for the Lake Mine (0x134-0x233).
static void SECTION(".text.game_state_08017C30") GameStateMineCollectCells(GameStateRuntime * runtime, u32 kind, u32 relStart,
    u32 floorKey, GameStateMineCellList & cells, u32 & count)
{
    void * entity = reinterpret_cast<void *>(
        GameStateUpdateVtable(runtime->scene)[0x40 / 4](runtime->scene, kind, 0));
    if (entity == nullptr)
        return;
    u16 mapId = *reinterpret_cast<u16 *>(reinterpret_cast<u8 *>(entity) + 4);
    if (mapId < relStart || mapId > relStart + 0xFF)
        return;
    if (mapId - relStart != floorKey)
        return;
    i16 rect[4];
    GameStateEntityMethodTable(entity)[3](rect, reinterpret_cast<u32>(entity), 0);
    GameStateMineFloorPosition tile;
    tile.x = static_cast<u8>((rect[0] < 0 ? rect[0] + 7 : rect[0]) >> 3);
    tile.y = static_cast<u8>((rect[1] < 0 ? rect[1] + 7 : rect[1]) >> 3);
    if (count <= 0xB)
        cells.cells[count] = *reinterpret_cast<u32 *>(&tile);
    count++;
    tile.x = static_cast<u8>((rect[2] < 0 ? rect[2] + 7 : rect[2]) >> 3);
    tile.y = static_cast<u8>((rect[3] < 0 ? rect[3] + 7 : rect[3]) >> 3);
    if (count <= 0xB)
        cells.cells[count] = *reinterpret_cast<u32 *>(&tile);
    count++;
}

EC void SECTION(".text.game_state_080159B0") GameScript_GenerateMineFloor(GameStateScript & script, u32 mineType, u32 floor)
{
    GameStateRuntime * runtime = script.runtime;
    u32 relStart = mineType == 0 ? 0x34 : 0x134;
    GameStateMineCellList cells;
    u32 count = 0;
    GameStateMineCollectCells(runtime, 0x4A, relStart, floor, cells, count);
    GameStateMineCollectCells(runtime, 0x2B, relStart, floor, cells, count);
    GameStateMineCollectCells(runtime, 0x4B, relStart, floor, cells, count);
    GameStateMineFloorPosition entry;
    GenerateMineFloor(&entry, *reinterpret_cast<MineFloor *>(runtime->saveData + 0x2E58),
        mineType, floor, count != 0 ? reinterpret_cast<GameStateMineFloorPosition *>(cells.cells) : nullptr, count);
}

#else

EC void NAKED SECTION(".text.game_state_080159B0") GameScript_GenerateMineFloor(GameStateScript & script, u32 mineType, u32 floor)
{
    asm_unified("\
        push {r4, r5, r6, r7, lr}\n\
        mov r7, r8\n\
        push {r7}\n\
        sub sp, #0x88\n\
        adds r5, r1, #0\n\
        adds r6, r2, #0\n\
        ldr r7, [r0, #4]\n\
        movs r0, #0\n\
        str r0, [sp, #8]\n\
        adds r0, r7, #0\n\
        adds r0, #0xa8\n\
        ldr r0, [r0]\n\
        ldr r1, [r0]\n\
        ldr r2, [r1, #0x40]\n\
        movs r1, #0x4a\n\
        bl _call_via_r2\n\
        adds r3, r0, #0\n\
        cmp r3, #0\n\
        bne .L080159DA\n\
        b .L08015B1A\n\
        .L080159DA:\n\
        ldrh r1, [r3, #4]\n\
        cmp r5, #0\n\
        bne .L080159FC\n\
        cmp r1, #0x33\n\
        ble .L080159FC\n\
        ldr r0, .L080159F8 @ =0x00000133\n\
        cmp r1, r0\n\
        bgt .L080159FC\n\
        adds r0, r1, #0\n\
        subs r0, #0x34\n\
        cmp r6, r0\n\
        bne .L08015A16\n\
        movs r1, #1\n\
        b .L08015A18\n\
        .align 2, 0\n\
        .L080159F8: .4byte 0x00000133\n\
        .L080159FC:\n\
        cmp r5, #1\n\
        bne .L08015A16\n\
        ldr r0, .L08015B50 @ =0x00000133\n\
        cmp r1, r0\n\
        ble .L08015A16\n\
        ldr r0, .L08015B54 @ =0x00000233\n\
        cmp r1, r0\n\
        bgt .L08015A16\n\
        ldr r2, .L08015B58 @ =0xFFFFFECC\n\
        adds r0, r1, r2\n\
        movs r1, #1\n\
        cmp r6, r0\n\
        beq .L08015A18\n\
        .L08015A16:\n\
        movs r1, #0\n\
        .L08015A18:\n\
        cmp r1, #0\n\
        beq .L08015B1A\n\
        ldr r1, [r3, #0x14]\n\
        add r4, sp, #0x3c\n\
        adds r0, r4, #0\n\
        ldr r2, [r1, #0xc]\n\
        adds r1, r3, #0\n\
        bl _call_via_r2\n\
        movs r1, #0\n\
        ldrsh r0, [r4, r1]\n\
        cmp r0, #0\n\
        bge .L08015A34\n\
        adds r0, #7\n\
        .L08015A34:\n\
        asrs r2, r0, #3\n\
        movs r0, #2\n\
        ldrsh r1, [r4, r0]\n\
        cmp r1, #0\n\
        bge .L08015A40\n\
        adds r1, #7\n\
        .L08015A40:\n\
        asrs r1, r1, #3\n\
        add r0, sp, #0x44\n\
        strb r2, [r0]\n\
        strb r1, [r0, #1]\n\
        ldr r0, [sp, #8]\n\
        cmp r0, #0xb\n\
        bhi .L08015A66\n\
        lsls r0, r0, #2\n\
        adds r0, #4\n\
        mov r1, sp\n\
        adds r1, r1, r0\n\
        adds r1, #8\n\
        cmp r1, #0\n\
        beq .L08015A60\n\
        ldr r0, [sp, #0x44]\n\
        str r0, [r1]\n\
        .L08015A60:\n\
        ldr r0, [sp, #8]\n\
        adds r0, #1\n\
        str r0, [sp, #8]\n\
        .L08015A66:\n\
        movs r1, #4\n\
        ldrsh r0, [r4, r1]\n\
        cmp r0, #0\n\
        bge .L08015A70\n\
        adds r0, #7\n\
        .L08015A70:\n\
        asrs r2, r0, #3\n\
        movs r0, #2\n\
        ldrsh r1, [r4, r0]\n\
        cmp r1, #0\n\
        bge .L08015A7C\n\
        adds r1, #7\n\
        .L08015A7C:\n\
        asrs r1, r1, #3\n\
        add r0, sp, #0x48\n\
        strb r2, [r0]\n\
        strb r1, [r0, #1]\n\
        ldr r0, [sp, #8]\n\
        cmp r0, #0xb\n\
        bhi .L08015AA2\n\
        lsls r0, r0, #2\n\
        adds r0, #4\n\
        mov r1, sp\n\
        adds r1, r1, r0\n\
        adds r1, #8\n\
        cmp r1, #0\n\
        beq .L08015A9C\n\
        ldr r0, [sp, #0x48]\n\
        str r0, [r1]\n\
        .L08015A9C:\n\
        ldr r0, [sp, #8]\n\
        adds r0, #1\n\
        str r0, [sp, #8]\n\
        .L08015AA2:\n\
        movs r1, #0\n\
        ldrsh r0, [r4, r1]\n\
        cmp r0, #0\n\
        bge .L08015AAC\n\
        adds r0, #7\n\
        .L08015AAC:\n\
        asrs r2, r0, #3\n\
        movs r0, #6\n\
        ldrsh r1, [r4, r0]\n\
        cmp r1, #0\n\
        bge .L08015AB8\n\
        adds r1, #7\n\
        .L08015AB8:\n\
        asrs r1, r1, #3\n\
        add r0, sp, #0x4c\n\
        strb r2, [r0]\n\
        strb r1, [r0, #1]\n\
        ldr r0, [sp, #8]\n\
        cmp r0, #0xb\n\
        bhi .L08015ADE\n\
        lsls r0, r0, #2\n\
        adds r0, #4\n\
        mov r1, sp\n\
        adds r1, r1, r0\n\
        adds r1, #8\n\
        cmp r1, #0\n\
        beq .L08015AD8\n\
        ldr r0, [sp, #0x4c]\n\
        str r0, [r1]\n\
        .L08015AD8:\n\
        ldr r0, [sp, #8]\n\
        adds r0, #1\n\
        str r0, [sp, #8]\n\
        .L08015ADE:\n\
        movs r1, #4\n\
        ldrsh r0, [r4, r1]\n\
        cmp r0, #0\n\
        bge .L08015AE8\n\
        adds r0, #7\n\
        .L08015AE8:\n\
        asrs r2, r0, #3\n\
        movs r0, #6\n\
        ldrsh r1, [r4, r0]\n\
        cmp r1, #0\n\
        bge .L08015AF4\n\
        adds r1, #7\n\
        .L08015AF4:\n\
        asrs r1, r1, #3\n\
        add r0, sp, #0x50\n\
        strb r2, [r0]\n\
        strb r1, [r0, #1]\n\
        ldr r0, [sp, #8]\n\
        cmp r0, #0xb\n\
        bhi .L08015B1A\n\
        lsls r0, r0, #2\n\
        adds r0, #4\n\
        mov r1, sp\n\
        adds r1, r1, r0\n\
        adds r1, #8\n\
        cmp r1, #0\n\
        beq .L08015B14\n\
        ldr r0, [sp, #0x50]\n\
        str r0, [r1]\n\
        .L08015B14:\n\
        ldr r0, [sp, #8]\n\
        adds r0, #1\n\
        str r0, [sp, #8]\n\
        .L08015B1A:\n\
        adds r4, r7, #0\n\
        adds r4, #0xa8\n\
        ldr r0, [r4]\n\
        ldr r1, [r0]\n\
        ldr r2, [r1, #0x40]\n\
        movs r1, #0x2b\n\
        bl _call_via_r2\n\
        adds r3, r0, #0\n\
        mov r8, r4\n\
        cmp r3, #0\n\
        bne .L08015B34\n\
        b .L08015C7A\n\
        .L08015B34:\n\
        ldrh r1, [r3, #4]\n\
        cmp r5, #0\n\
        bne .L08015B5C\n\
        cmp r1, #0x33\n\
        ble .L08015B5C\n\
        ldr r0, .L08015B50 @ =0x00000133\n\
        cmp r1, r0\n\
        bgt .L08015B5C\n\
        adds r0, r1, #0\n\
        subs r0, #0x34\n\
        cmp r6, r0\n\
        bne .L08015B76\n\
        movs r1, #1\n\
        b .L08015B78\n\
        .align 2, 0\n\
        .L08015B50: .4byte 0x00000133\n\
        .L08015B54: .4byte 0x00000233\n\
        .L08015B58: .4byte 0xFFFFFECC\n\
        .L08015B5C:\n\
        cmp r5, #1\n\
        bne .L08015B76\n\
        ldr r0, .L08015CAC @ =0x00000133\n\
        cmp r1, r0\n\
        ble .L08015B76\n\
        ldr r0, .L08015CB0 @ =0x00000233\n\
        cmp r1, r0\n\
        bgt .L08015B76\n\
        ldr r2, .L08015CB4 @ =0xFFFFFECC\n\
        adds r0, r1, r2\n\
        movs r1, #1\n\
        cmp r6, r0\n\
        beq .L08015B78\n\
        .L08015B76:\n\
        movs r1, #0\n\
        .L08015B78:\n\
        cmp r1, #0\n\
        beq .L08015C7A\n\
        ldr r1, [r3, #0x14]\n\
        add r4, sp, #0x54\n\
        adds r0, r4, #0\n\
        ldr r2, [r1, #0xc]\n\
        adds r1, r3, #0\n\
        bl _call_via_r2\n\
        movs r1, #0\n\
        ldrsh r0, [r4, r1]\n\
        cmp r0, #0\n\
        bge .L08015B94\n\
        adds r0, #7\n\
        .L08015B94:\n\
        asrs r2, r0, #3\n\
        movs r0, #2\n\
        ldrsh r1, [r4, r0]\n\
        cmp r1, #0\n\
        bge .L08015BA0\n\
        adds r1, #7\n\
        .L08015BA0:\n\
        asrs r1, r1, #3\n\
        add r0, sp, #0x5c\n\
        strb r2, [r0]\n\
        strb r1, [r0, #1]\n\
        ldr r0, [sp, #8]\n\
        cmp r0, #0xb\n\
        bhi .L08015BC6\n\
        lsls r0, r0, #2\n\
        adds r0, #4\n\
        mov r1, sp\n\
        adds r1, r1, r0\n\
        adds r1, #8\n\
        cmp r1, #0\n\
        beq .L08015BC0\n\
        ldr r0, [sp, #0x5c]\n\
        str r0, [r1]\n\
        .L08015BC0:\n\
        ldr r0, [sp, #8]\n\
        adds r0, #1\n\
        str r0, [sp, #8]\n\
        .L08015BC6:\n\
        movs r1, #4\n\
        ldrsh r0, [r4, r1]\n\
        cmp r0, #0\n\
        bge .L08015BD0\n\
        adds r0, #7\n\
        .L08015BD0:\n\
        asrs r2, r0, #3\n\
        movs r0, #2\n\
        ldrsh r1, [r4, r0]\n\
        cmp r1, #0\n\
        bge .L08015BDC\n\
        adds r1, #7\n\
        .L08015BDC:\n\
        asrs r1, r1, #3\n\
        add r0, sp, #0x60\n\
        strb r2, [r0]\n\
        strb r1, [r0, #1]\n\
        ldr r0, [sp, #8]\n\
        cmp r0, #0xb\n\
        bhi .L08015C02\n\
        lsls r0, r0, #2\n\
        adds r0, #4\n\
        mov r1, sp\n\
        adds r1, r1, r0\n\
        adds r1, #8\n\
        cmp r1, #0\n\
        beq .L08015BFC\n\
        ldr r0, [sp, #0x60]\n\
        str r0, [r1]\n\
        .L08015BFC:\n\
        ldr r0, [sp, #8]\n\
        adds r0, #1\n\
        str r0, [sp, #8]\n\
        .L08015C02:\n\
        movs r1, #0\n\
        ldrsh r0, [r4, r1]\n\
        cmp r0, #0\n\
        bge .L08015C0C\n\
        adds r0, #7\n\
        .L08015C0C:\n\
        asrs r2, r0, #3\n\
        movs r0, #6\n\
        ldrsh r1, [r4, r0]\n\
        cmp r1, #0\n\
        bge .L08015C18\n\
        adds r1, #7\n\
        .L08015C18:\n\
        asrs r1, r1, #3\n\
        add r0, sp, #0x64\n\
        strb r2, [r0]\n\
        strb r1, [r0, #1]\n\
        ldr r0, [sp, #8]\n\
        cmp r0, #0xb\n\
        bhi .L08015C3E\n\
        lsls r0, r0, #2\n\
        adds r0, #4\n\
        mov r1, sp\n\
        adds r1, r1, r0\n\
        adds r1, #8\n\
        cmp r1, #0\n\
        beq .L08015C38\n\
        ldr r0, [sp, #0x64]\n\
        str r0, [r1]\n\
        .L08015C38:\n\
        ldr r0, [sp, #8]\n\
        adds r0, #1\n\
        str r0, [sp, #8]\n\
        .L08015C3E:\n\
        movs r1, #4\n\
        ldrsh r0, [r4, r1]\n\
        cmp r0, #0\n\
        bge .L08015C48\n\
        adds r0, #7\n\
        .L08015C48:\n\
        asrs r2, r0, #3\n\
        movs r0, #6\n\
        ldrsh r1, [r4, r0]\n\
        cmp r1, #0\n\
        bge .L08015C54\n\
        adds r1, #7\n\
        .L08015C54:\n\
        asrs r1, r1, #3\n\
        add r0, sp, #0x68\n\
        strb r2, [r0]\n\
        strb r1, [r0, #1]\n\
        ldr r0, [sp, #8]\n\
        cmp r0, #0xb\n\
        bhi .L08015C7A\n\
        lsls r0, r0, #2\n\
        adds r0, #4\n\
        mov r1, sp\n\
        adds r1, r1, r0\n\
        adds r1, #8\n\
        cmp r1, #0\n\
        beq .L08015C74\n\
        ldr r0, [sp, #0x68]\n\
        str r0, [r1]\n\
        .L08015C74:\n\
        ldr r0, [sp, #8]\n\
        adds r0, #1\n\
        str r0, [sp, #8]\n\
        .L08015C7A:\n\
        mov r1, r8\n\
        ldr r0, [r1]\n\
        ldr r1, [r0]\n\
        ldr r2, [r1, #0x40]\n\
        movs r1, #0x4b\n\
        bl _call_via_r2\n\
        adds r3, r0, #0\n\
        cmp r3, #0\n\
        bne .L08015C90\n\
        b .L08015DD6\n\
        .L08015C90:\n\
        ldrh r1, [r3, #4]\n\
        cmp r5, #0\n\
        bne .L08015CB8\n\
        cmp r1, #0x33\n\
        ble .L08015CB8\n\
        ldr r0, .L08015CAC @ =0x00000133\n\
        cmp r1, r0\n\
        bgt .L08015CB8\n\
        adds r0, r1, #0\n\
        subs r0, #0x34\n\
        cmp r6, r0\n\
        bne .L08015CD2\n\
        movs r1, #1\n\
        b .L08015CD4\n\
        .align 2, 0\n\
        .L08015CAC: .4byte 0x00000133\n\
        .L08015CB0: .4byte 0x00000233\n\
        .L08015CB4: .4byte 0xFFFFFECC\n\
        .L08015CB8:\n\
        cmp r5, #1\n\
        bne .L08015CD2\n\
        ldr r0, .L08015E20 @ =0x00000133\n\
        cmp r1, r0\n\
        ble .L08015CD2\n\
        ldr r0, .L08015E24 @ =0x00000233\n\
        cmp r1, r0\n\
        bgt .L08015CD2\n\
        ldr r2, .L08015E28 @ =0xFFFFFECC\n\
        adds r0, r1, r2\n\
        movs r1, #1\n\
        cmp r6, r0\n\
        beq .L08015CD4\n\
        .L08015CD2:\n\
        movs r1, #0\n\
        .L08015CD4:\n\
        cmp r1, #0\n\
        beq .L08015DD6\n\
        ldr r1, [r3, #0x14]\n\
        add r4, sp, #0x6c\n\
        adds r0, r4, #0\n\
        ldr r2, [r1, #0xc]\n\
        adds r1, r3, #0\n\
        bl _call_via_r2\n\
        movs r1, #0\n\
        ldrsh r0, [r4, r1]\n\
        cmp r0, #0\n\
        bge .L08015CF0\n\
        adds r0, #7\n\
        .L08015CF0:\n\
        asrs r2, r0, #3\n\
        movs r0, #2\n\
        ldrsh r1, [r4, r0]\n\
        cmp r1, #0\n\
        bge .L08015CFC\n\
        adds r1, #7\n\
        .L08015CFC:\n\
        asrs r1, r1, #3\n\
        add r0, sp, #0x74\n\
        strb r2, [r0]\n\
        strb r1, [r0, #1]\n\
        ldr r0, [sp, #8]\n\
        cmp r0, #0xb\n\
        bhi .L08015D22\n\
        lsls r0, r0, #2\n\
        adds r0, #4\n\
        mov r1, sp\n\
        adds r1, r1, r0\n\
        adds r1, #8\n\
        cmp r1, #0\n\
        beq .L08015D1C\n\
        ldr r0, [sp, #0x74]\n\
        str r0, [r1]\n\
        .L08015D1C:\n\
        ldr r0, [sp, #8]\n\
        adds r0, #1\n\
        str r0, [sp, #8]\n\
        .L08015D22:\n\
        movs r1, #4\n\
        ldrsh r0, [r4, r1]\n\
        cmp r0, #0\n\
        bge .L08015D2C\n\
        adds r0, #7\n\
        .L08015D2C:\n\
        asrs r2, r0, #3\n\
        movs r0, #2\n\
        ldrsh r1, [r4, r0]\n\
        cmp r1, #0\n\
        bge .L08015D38\n\
        adds r1, #7\n\
        .L08015D38:\n\
        asrs r1, r1, #3\n\
        add r0, sp, #0x78\n\
        strb r2, [r0]\n\
        strb r1, [r0, #1]\n\
        ldr r0, [sp, #8]\n\
        cmp r0, #0xb\n\
        bhi .L08015D5E\n\
        lsls r0, r0, #2\n\
        adds r0, #4\n\
        mov r1, sp\n\
        adds r1, r1, r0\n\
        adds r1, #8\n\
        cmp r1, #0\n\
        beq .L08015D58\n\
        ldr r0, [sp, #0x78]\n\
        str r0, [r1]\n\
        .L08015D58:\n\
        ldr r0, [sp, #8]\n\
        adds r0, #1\n\
        str r0, [sp, #8]\n\
        .L08015D5E:\n\
        movs r1, #0\n\
        ldrsh r0, [r4, r1]\n\
        cmp r0, #0\n\
        bge .L08015D68\n\
        adds r0, #7\n\
        .L08015D68:\n\
        asrs r2, r0, #3\n\
        movs r0, #6\n\
        ldrsh r1, [r4, r0]\n\
        cmp r1, #0\n\
        bge .L08015D74\n\
        adds r1, #7\n\
        .L08015D74:\n\
        asrs r1, r1, #3\n\
        add r0, sp, #0x7c\n\
        strb r2, [r0]\n\
        strb r1, [r0, #1]\n\
        ldr r0, [sp, #8]\n\
        cmp r0, #0xb\n\
        bhi .L08015D9A\n\
        lsls r0, r0, #2\n\
        adds r0, #4\n\
        mov r1, sp\n\
        adds r1, r1, r0\n\
        adds r1, #8\n\
        cmp r1, #0\n\
        beq .L08015D94\n\
        ldr r0, [sp, #0x7c]\n\
        str r0, [r1]\n\
        .L08015D94:\n\
        ldr r0, [sp, #8]\n\
        adds r0, #1\n\
        str r0, [sp, #8]\n\
        .L08015D9A:\n\
        movs r1, #4\n\
        ldrsh r0, [r4, r1]\n\
        cmp r0, #0\n\
        bge .L08015DA4\n\
        adds r0, #7\n\
        .L08015DA4:\n\
        asrs r2, r0, #3\n\
        movs r0, #6\n\
        ldrsh r1, [r4, r0]\n\
        cmp r1, #0\n\
        bge .L08015DB0\n\
        adds r1, #7\n\
        .L08015DB0:\n\
        asrs r1, r1, #3\n\
        add r0, sp, #0x80\n\
        strb r2, [r0]\n\
        strb r1, [r0, #1]\n\
        ldr r0, [sp, #8]\n\
        cmp r0, #0xb\n\
        bhi .L08015DD6\n\
        lsls r0, r0, #2\n\
        adds r0, #4\n\
        mov r1, sp\n\
        adds r1, r1, r0\n\
        adds r1, #8\n\
        cmp r1, #0\n\
        beq .L08015DD0\n\
        ldr r0, [sp, #0x80]\n\
        str r0, [r1]\n\
        .L08015DD0:\n\
        ldr r0, [sp, #8]\n\
        adds r0, #1\n\
        str r0, [sp, #8]\n\
        .L08015DD6:\n\
        ldr r2, [sp, #8]\n\
        movs r3, #0\n\
        add r4, sp, #0xc\n\
        cmp r2, #0\n\
        beq .L08015DE2\n\
        adds r3, r4, #0\n\
        .L08015DE2:\n\
        adds r0, r7, #0\n\
        adds r0, #0x8c\n\
        ldr r1, [r0]\n\
        ldr r0, .L08015E2C @ =0x00002E58\n\
        adds r1, r1, r0\n\
        str r3, [sp]\n\
        str r2, [sp, #4]\n\
        add r0, sp, #0x84\n\
        adds r2, r5, #0\n\
        adds r3, r6, #0\n\
        bl GenerateMineFloor\n\
        ldr r0, [sp, #8]\n\
        lsls r0, r0, #2\n\
        adds r0, #4\n\
        mov r1, sp\n\
        adds r1, r1, r0\n\
        adds r1, #8\n\
        adds r0, r4, #0\n\
        cmp r0, r1\n\
        beq .L08015E12\n\
        .L08015E0C:\n\
        adds r0, #4\n\
        cmp r0, r1\n\
        bne .L08015E0C\n\
        .L08015E12:\n\
        add sp, #0x88\n\
        pop {r3}\n\
        mov r8, r3\n\
        pop {r4, r5, r6, r7}\n\
        pop {r0}\n\
        bx r0\n\
        .align 2, 0\n\
        .L08015E20: .4byte 0x00000133\n\
        .L08015E24: .4byte 0x00000233\n\
        .L08015E28: .4byte 0xFFFFFECC\n\
        .L08015E2C: .4byte 0x00002E58");
}

#endif

// 0x08015E30
#if defined(NONMATCHING) && NONMATCHING != 0

EC void SECTION(".text.game_state_080159B0") GameScript_DescendMineFloor(GameStateScript & script, void * target)
{
    GameStateRuntime * runtime = script.runtime;
    GameStateObject * scene = runtime->scene;
    u32 currentMap = GameStateUpdateVtable(scene)[0x14 / 4](scene, 0, 0);
    u32 cell = 0;
    if (currentMap - 0x34 <= 0xFF)
    {
        GameStateMineCellList cells;
        u32 count = 0;
        GameStateMineCollectCells(runtime, 0x4A, 0x34, currentMap - 0x33, cells, count);
        GameStateMineCollectCells(runtime, 0x2B, 0x34, currentMap - 0x33, cells, count);
        GameStateMineCollectCells(runtime, 0x4B, 0x34, currentMap - 0x33, cells, count);
        GenerateMineFloor(reinterpret_cast<GameStateMineFloorPosition *>(&cell),
            *reinterpret_cast<MineFloor *>(runtime->saveData + 0x2E58), 0, currentMap - 0x33,
            count != 0 ? reinterpret_cast<GameStateMineFloorPosition *>(cells.cells) : nullptr, count);
    }
    if (currentMap - 0x134 <= 0xFF)
    {
        GameStateMineCellList cells;
        u32 count = 0;
        GameStateMineCollectCells(runtime, 0x4A, 0x134, currentMap - 0x133, cells, count);
        GameStateMineCollectCells(runtime, 0x2B, 0x134, currentMap - 0x133, cells, count);
        GameStateMineCollectCells(runtime, 0x4B, 0x134, currentMap - 0x133, cells, count);
        GenerateMineFloor(reinterpret_cast<GameStateMineFloorPosition *>(&cell),
            *reinterpret_cast<MineFloor *>(runtime->saveData + 0x2E58), 1, currentMap - 0x133,
            count != 0 ? reinterpret_cast<GameStateMineFloorPosition *>(cells.cells) : nullptr, count);
    }
    if (GetMineFloorKind(*reinterpret_cast<MineFloor *>(runtime->saveData + 0x2E58)) > 4)
        return;
    u32 x = (cell & 0xFF) * 0x10 + 0x10 + 8;
    u32 y = ((cell >> 8) & 0xFF) * 0x10 + 0x38 + 8;
    GameStateMineSpawnRecord record;
    record.next_map = (currentMap + 1) & 0x3FF;
    record.x = x;
    record.y = y;
    record.z = 0;
    void ** methods = *reinterpret_cast<void ***>(scene);
    (*reinterpret_cast<void (**)(GameStateMineSpawnRecord *, u32)>(&methods[0xB4 / 4]))(&record, 1);
    func_080D7F08(runtime);
    u32 map = GameStateUpdateVtable(scene)[0x14 / 4](scene, 0, 0);
    func_080D7F9C(runtime, 0, map, x, y, 0);
}

#else

EC void NAKED SECTION(".text.game_state_080159B0") GameScript_DescendMineFloor(GameStateScript & script, void * target)
{
    asm_unified("\
        push {r4, r5, r6, r7, lr}\n\
        mov r7, sl\n\
        mov r6, sb\n\
        mov r5, r8\n\
        push {r5, r6, r7}\n\
        sub sp, #0xe8\n\
        ldr r0, [r0, #4]\n\
        str r0, [sp, #0xd8]\n\
        adds r4, r0, #0\n\
        adds r4, #0xa8\n\
        ldr r0, [r4]\n\
        ldr r1, [r0]\n\
        ldr r1, [r1, #0x14]\n\
        bl _call_via_r1\n\
        adds r2, r0, #0\n\
        add r0, sp, #0x3c\n\
        movs r3, #0\n\
        strb r3, [r0]\n\
        strb r3, [r0, #1]\n\
        adds r1, r2, #0\n\
        subs r1, #0x34\n\
        adds r7, r0, #0\n\
        cmp r1, #0xff\n\
        bls .L08015E64\n\
        b .L08016250\n\
        .L08015E64:\n\
        adds r0, r2, #1\n\
        mov r8, r0\n\
        adds r6, r2, #0\n\
        subs r6, #0x33\n\
        str r3, [sp, #8]\n\
        ldr r0, [r4]\n\
        ldr r1, [r0]\n\
        ldr r2, [r1, #0x40]\n\
        movs r1, #0x4a\n\
        bl _call_via_r2\n\
        adds r3, r0, #0\n\
        cmp r3, #0\n\
        bne .L08015E82\n\
        b .L08015F9C\n\
        .L08015E82:\n\
        ldrh r1, [r3, #4]\n\
        movs r2, #0\n\
        cmp r1, #0x33\n\
        ble .L08015E9A\n\
        ldr r0, .L080161A0 @ =0x00000133\n\
        cmp r1, r0\n\
        bgt .L08015E9A\n\
        adds r0, r1, #0\n\
        subs r0, #0x34\n\
        cmp r6, r0\n\
        bne .L08015E9A\n\
        movs r2, #1\n\
        .L08015E9A:\n\
        cmp r2, #0\n\
        beq .L08015F9C\n\
        ldr r1, [r3, #0x14]\n\
        add r4, sp, #0x40\n\
        adds r0, r4, #0\n\
        ldr r2, [r1, #0xc]\n\
        adds r1, r3, #0\n\
        bl _call_via_r2\n\
        movs r1, #0\n\
        ldrsh r0, [r4, r1]\n\
        cmp r0, #0\n\
        bge .L08015EB6\n\
        adds r0, #7\n\
        .L08015EB6:\n\
        asrs r2, r0, #3\n\
        movs r3, #2\n\
        ldrsh r1, [r4, r3]\n\
        cmp r1, #0\n\
        bge .L08015EC2\n\
        adds r1, #7\n\
        .L08015EC2:\n\
        asrs r1, r1, #3\n\
        add r0, sp, #0x48\n\
        strb r2, [r0]\n\
        strb r1, [r0, #1]\n\
        ldr r0, [sp, #8]\n\
        cmp r0, #0xb\n\
        bhi .L08015EE8\n\
        lsls r0, r0, #2\n\
        adds r0, #4\n\
        mov r1, sp\n\
        adds r1, r1, r0\n\
        adds r1, #8\n\
        cmp r1, #0\n\
        beq .L08015EE2\n\
        ldr r0, [sp, #0x48]\n\
        str r0, [r1]\n\
        .L08015EE2:\n\
        ldr r0, [sp, #8]\n\
        adds r0, #1\n\
        str r0, [sp, #8]\n\
        .L08015EE8:\n\
        movs r1, #4\n\
        ldrsh r0, [r4, r1]\n\
        cmp r0, #0\n\
        bge .L08015EF2\n\
        adds r0, #7\n\
        .L08015EF2:\n\
        asrs r2, r0, #3\n\
        movs r3, #2\n\
        ldrsh r1, [r4, r3]\n\
        cmp r1, #0\n\
        bge .L08015EFE\n\
        adds r1, #7\n\
        .L08015EFE:\n\
        asrs r1, r1, #3\n\
        add r0, sp, #0x4c\n\
        strb r2, [r0]\n\
        strb r1, [r0, #1]\n\
        ldr r0, [sp, #8]\n\
        cmp r0, #0xb\n\
        bhi .L08015F24\n\
        lsls r0, r0, #2\n\
        adds r0, #4\n\
        mov r1, sp\n\
        adds r1, r1, r0\n\
        adds r1, #8\n\
        cmp r1, #0\n\
        beq .L08015F1E\n\
        ldr r0, [sp, #0x4c]\n\
        str r0, [r1]\n\
        .L08015F1E:\n\
        ldr r0, [sp, #8]\n\
        adds r0, #1\n\
        str r0, [sp, #8]\n\
        .L08015F24:\n\
        movs r1, #0\n\
        ldrsh r0, [r4, r1]\n\
        cmp r0, #0\n\
        bge .L08015F2E\n\
        adds r0, #7\n\
        .L08015F2E:\n\
        asrs r2, r0, #3\n\
        movs r3, #6\n\
        ldrsh r1, [r4, r3]\n\
        cmp r1, #0\n\
        bge .L08015F3A\n\
        adds r1, #7\n\
        .L08015F3A:\n\
        asrs r1, r1, #3\n\
        add r0, sp, #0x50\n\
        strb r2, [r0]\n\
        strb r1, [r0, #1]\n\
        ldr r0, [sp, #8]\n\
        cmp r0, #0xb\n\
        bhi .L08015F60\n\
        lsls r0, r0, #2\n\
        adds r0, #4\n\
        mov r1, sp\n\
        adds r1, r1, r0\n\
        adds r1, #8\n\
        cmp r1, #0\n\
        beq .L08015F5A\n\
        ldr r0, [sp, #0x50]\n\
        str r0, [r1]\n\
        .L08015F5A:\n\
        ldr r0, [sp, #8]\n\
        adds r0, #1\n\
        str r0, [sp, #8]\n\
        .L08015F60:\n\
        movs r1, #4\n\
        ldrsh r0, [r4, r1]\n\
        cmp r0, #0\n\
        bge .L08015F6A\n\
        adds r0, #7\n\
        .L08015F6A:\n\
        asrs r2, r0, #3\n\
        movs r3, #6\n\
        ldrsh r1, [r4, r3]\n\
        cmp r1, #0\n\
        bge .L08015F76\n\
        adds r1, #7\n\
        .L08015F76:\n\
        asrs r1, r1, #3\n\
        add r0, sp, #0x54\n\
        strb r2, [r0]\n\
        strb r1, [r0, #1]\n\
        ldr r0, [sp, #8]\n\
        cmp r0, #0xb\n\
        bhi .L08015F9C\n\
        lsls r0, r0, #2\n\
        adds r0, #4\n\
        mov r1, sp\n\
        adds r1, r1, r0\n\
        adds r1, #8\n\
        cmp r1, #0\n\
        beq .L08015F96\n\
        ldr r0, [sp, #0x54]\n\
        str r0, [r1]\n\
        .L08015F96:\n\
        ldr r0, [sp, #8]\n\
        adds r0, #1\n\
        str r0, [sp, #8]\n\
        .L08015F9C:\n\
        ldr r4, [sp, #0xd8]\n\
        adds r4, #0xa8\n\
        ldr r0, [r4]\n\
        ldr r1, [r0]\n\
        ldr r2, [r1, #0x40]\n\
        movs r1, #0x2b\n\
        bl _call_via_r2\n\
        adds r3, r0, #0\n\
        str r4, [sp, #0xe0]\n\
        cmp r3, #0\n\
        bne .L08015FB6\n\
        b .L080160D0\n\
        .L08015FB6:\n\
        ldrh r1, [r3, #4]\n\
        movs r2, #0\n\
        cmp r1, #0x33\n\
        ble .L08015FCE\n\
        ldr r0, .L080161A0 @ =0x00000133\n\
        cmp r1, r0\n\
        bgt .L08015FCE\n\
        adds r0, r1, #0\n\
        subs r0, #0x34\n\
        cmp r6, r0\n\
        bne .L08015FCE\n\
        movs r2, #1\n\
        .L08015FCE:\n\
        cmp r2, #0\n\
        beq .L080160D0\n\
        ldr r1, [r3, #0x14]\n\
        add r4, sp, #0x58\n\
        adds r0, r4, #0\n\
        ldr r2, [r1, #0xc]\n\
        adds r1, r3, #0\n\
        bl _call_via_r2\n\
        movs r1, #0\n\
        ldrsh r0, [r4, r1]\n\
        cmp r0, #0\n\
        bge .L08015FEA\n\
        adds r0, #7\n\
        .L08015FEA:\n\
        asrs r2, r0, #3\n\
        movs r3, #2\n\
        ldrsh r1, [r4, r3]\n\
        cmp r1, #0\n\
        bge .L08015FF6\n\
        adds r1, #7\n\
        .L08015FF6:\n\
        asrs r1, r1, #3\n\
        add r0, sp, #0x60\n\
        strb r2, [r0]\n\
        strb r1, [r0, #1]\n\
        ldr r0, [sp, #8]\n\
        cmp r0, #0xb\n\
        bhi .L0801601C\n\
        lsls r0, r0, #2\n\
        adds r0, #4\n\
        mov r1, sp\n\
        adds r1, r1, r0\n\
        adds r1, #8\n\
        cmp r1, #0\n\
        beq .L08016016\n\
        ldr r0, [sp, #0x60]\n\
        str r0, [r1]\n\
        .L08016016:\n\
        ldr r0, [sp, #8]\n\
        adds r0, #1\n\
        str r0, [sp, #8]\n\
        .L0801601C:\n\
        movs r1, #4\n\
        ldrsh r0, [r4, r1]\n\
        cmp r0, #0\n\
        bge .L08016026\n\
        adds r0, #7\n\
        .L08016026:\n\
        asrs r2, r0, #3\n\
        movs r3, #2\n\
        ldrsh r1, [r4, r3]\n\
        cmp r1, #0\n\
        bge .L08016032\n\
        adds r1, #7\n\
        .L08016032:\n\
        asrs r1, r1, #3\n\
        add r0, sp, #0x64\n\
        strb r2, [r0]\n\
        strb r1, [r0, #1]\n\
        ldr r0, [sp, #8]\n\
        cmp r0, #0xb\n\
        bhi .L08016058\n\
        lsls r0, r0, #2\n\
        adds r0, #4\n\
        mov r1, sp\n\
        adds r1, r1, r0\n\
        adds r1, #8\n\
        cmp r1, #0\n\
        beq .L08016052\n\
        ldr r0, [sp, #0x64]\n\
        str r0, [r1]\n\
        .L08016052:\n\
        ldr r0, [sp, #8]\n\
        adds r0, #1\n\
        str r0, [sp, #8]\n\
        .L08016058:\n\
        movs r1, #0\n\
        ldrsh r0, [r4, r1]\n\
        cmp r0, #0\n\
        bge .L08016062\n\
        adds r0, #7\n\
        .L08016062:\n\
        asrs r2, r0, #3\n\
        movs r3, #6\n\
        ldrsh r1, [r4, r3]\n\
        cmp r1, #0\n\
        bge .L0801606E\n\
        adds r1, #7\n\
        .L0801606E:\n\
        asrs r1, r1, #3\n\
        add r0, sp, #0x68\n\
        strb r2, [r0]\n\
        strb r1, [r0, #1]\n\
        ldr r0, [sp, #8]\n\
        cmp r0, #0xb\n\
        bhi .L08016094\n\
        lsls r0, r0, #2\n\
        adds r0, #4\n\
        mov r1, sp\n\
        adds r1, r1, r0\n\
        adds r1, #8\n\
        cmp r1, #0\n\
        beq .L0801608E\n\
        ldr r0, [sp, #0x68]\n\
        str r0, [r1]\n\
        .L0801608E:\n\
        ldr r0, [sp, #8]\n\
        adds r0, #1\n\
        str r0, [sp, #8]\n\
        .L08016094:\n\
        movs r1, #4\n\
        ldrsh r0, [r4, r1]\n\
        cmp r0, #0\n\
        bge .L0801609E\n\
        adds r0, #7\n\
        .L0801609E:\n\
        asrs r2, r0, #3\n\
        movs r3, #6\n\
        ldrsh r1, [r4, r3]\n\
        cmp r1, #0\n\
        bge .L080160AA\n\
        adds r1, #7\n\
        .L080160AA:\n\
        asrs r1, r1, #3\n\
        add r0, sp, #0x6c\n\
        strb r2, [r0]\n\
        strb r1, [r0, #1]\n\
        ldr r0, [sp, #8]\n\
        cmp r0, #0xb\n\
        bhi .L080160D0\n\
        lsls r0, r0, #2\n\
        adds r0, #4\n\
        mov r1, sp\n\
        adds r1, r1, r0\n\
        adds r1, #8\n\
        cmp r1, #0\n\
        beq .L080160CA\n\
        ldr r0, [sp, #0x6c]\n\
        str r0, [r1]\n\
        .L080160CA:\n\
        ldr r0, [sp, #8]\n\
        adds r0, #1\n\
        str r0, [sp, #8]\n\
        .L080160D0:\n\
        ldr r4, [sp, #0xe0]\n\
        ldr r0, [r4]\n\
        ldr r1, [r0]\n\
        ldr r2, [r1, #0x40]\n\
        movs r1, #0x4b\n\
        bl _call_via_r2\n\
        adds r3, r0, #0\n\
        cmp r3, #0\n\
        bne .L080160E6\n\
        b .L0801620A\n\
        .L080160E6:\n\
        ldrh r1, [r3, #4]\n\
        movs r2, #0\n\
        cmp r1, #0x33\n\
        ble .L080160FE\n\
        ldr r0, .L080161A0 @ =0x00000133\n\
        cmp r1, r0\n\
        bgt .L080160FE\n\
        adds r0, r1, #0\n\
        subs r0, #0x34\n\
        cmp r6, r0\n\
        bne .L080160FE\n\
        movs r2, #1\n\
        .L080160FE:\n\
        cmp r2, #0\n\
        bne .L08016104\n\
        b .L0801620A\n\
        .L08016104:\n\
        ldr r1, [r3, #0x14]\n\
        add r4, sp, #0x70\n\
        adds r0, r4, #0\n\
        ldr r2, [r1, #0xc]\n\
        adds r1, r3, #0\n\
        bl _call_via_r2\n\
        movs r1, #0\n\
        ldrsh r0, [r4, r1]\n\
        cmp r0, #0\n\
        bge .L0801611C\n\
        adds r0, #7\n\
        .L0801611C:\n\
        asrs r2, r0, #3\n\
        movs r3, #2\n\
        ldrsh r1, [r4, r3]\n\
        cmp r1, #0\n\
        bge .L08016128\n\
        adds r1, #7\n\
        .L08016128:\n\
        asrs r1, r1, #3\n\
        add r0, sp, #0x78\n\
        strb r2, [r0]\n\
        strb r1, [r0, #1]\n\
        ldr r0, [sp, #8]\n\
        cmp r0, #0xb\n\
        bhi .L0801614E\n\
        lsls r0, r0, #2\n\
        adds r0, #4\n\
        mov r1, sp\n\
        adds r1, r1, r0\n\
        adds r1, #8\n\
        cmp r1, #0\n\
        beq .L08016148\n\
        ldr r0, [sp, #0x78]\n\
        str r0, [r1]\n\
        .L08016148:\n\
        ldr r0, [sp, #8]\n\
        adds r0, #1\n\
        str r0, [sp, #8]\n\
        .L0801614E:\n\
        movs r1, #4\n\
        ldrsh r0, [r4, r1]\n\
        cmp r0, #0\n\
        bge .L08016158\n\
        adds r0, #7\n\
        .L08016158:\n\
        asrs r2, r0, #3\n\
        movs r3, #2\n\
        ldrsh r1, [r4, r3]\n\
        cmp r1, #0\n\
        bge .L08016164\n\
        adds r1, #7\n\
        .L08016164:\n\
        asrs r1, r1, #3\n\
        add r0, sp, #0x7c\n\
        strb r2, [r0]\n\
        strb r1, [r0, #1]\n\
        ldr r0, [sp, #8]\n\
        cmp r0, #0xb\n\
        bhi .L0801618A\n\
        lsls r0, r0, #2\n\
        adds r0, #4\n\
        mov r1, sp\n\
        adds r1, r1, r0\n\
        adds r1, #8\n\
        cmp r1, #0\n\
        beq .L08016184\n\
        ldr r0, [sp, #0x7c]\n\
        str r0, [r1]\n\
        .L08016184:\n\
        ldr r0, [sp, #8]\n\
        adds r0, #1\n\
        str r0, [sp, #8]\n\
        .L0801618A:\n\
        movs r1, #0\n\
        ldrsh r0, [r4, r1]\n\
        cmp r0, #0\n\
        bge .L08016194\n\
        adds r0, #7\n\
        .L08016194:\n\
        asrs r2, r0, #3\n\
        movs r3, #6\n\
        ldrsh r1, [r4, r3]\n\
        cmp r1, #0\n\
        b .L080161A4\n\
        .align 2, 0\n\
        .L080161A0: .4byte 0x00000133\n\
        .L080161A4:\n\
        bge .L080161A8\n\
        adds r1, #7\n\
        .L080161A8:\n\
        asrs r1, r1, #3\n\
        add r0, sp, #0x80\n\
        strb r2, [r0]\n\
        strb r1, [r0, #1]\n\
        ldr r0, [sp, #8]\n\
        cmp r0, #0xb\n\
        bhi .L080161CE\n\
        lsls r0, r0, #2\n\
        adds r0, #4\n\
        mov r1, sp\n\
        adds r1, r1, r0\n\
        adds r1, #8\n\
        cmp r1, #0\n\
        beq .L080161C8\n\
        ldr r0, [sp, #0x80]\n\
        str r0, [r1]\n\
        .L080161C8:\n\
        ldr r0, [sp, #8]\n\
        adds r0, #1\n\
        str r0, [sp, #8]\n\
        .L080161CE:\n\
        movs r1, #4\n\
        ldrsh r0, [r4, r1]\n\
        cmp r0, #0\n\
        bge .L080161D8\n\
        adds r0, #7\n\
        .L080161D8:\n\
        asrs r2, r0, #3\n\
        movs r3, #6\n\
        ldrsh r1, [r4, r3]\n\
        cmp r1, #0\n\
        bge .L080161E4\n\
        adds r1, #7\n\
        .L080161E4:\n\
        asrs r1, r1, #3\n\
        add r0, sp, #0x84\n\
        strb r2, [r0]\n\
        strb r1, [r0, #1]\n\
        ldr r0, [sp, #8]\n\
        cmp r0, #0xb\n\
        bhi .L0801620A\n\
        lsls r0, r0, #2\n\
        adds r0, #4\n\
        mov r1, sp\n\
        adds r1, r1, r0\n\
        adds r1, #8\n\
        cmp r1, #0\n\
        beq .L08016204\n\
        ldr r0, [sp, #0x84]\n\
        str r0, [r1]\n\
        .L08016204:\n\
        ldr r0, [sp, #8]\n\
        adds r0, #1\n\
        str r0, [sp, #8]\n\
        .L0801620A:\n\
        movs r2, #0\n\
        ldr r0, [sp, #8]\n\
        add r5, sp, #0xc\n\
        cmp r0, #0\n\
        beq .L08016216\n\
        adds r2, r5, #0\n\
        .L08016216:\n\
        ldr r4, [sp, #0xd8]\n\
        adds r4, #0x8c\n\
        ldr r1, [r4]\n\
        ldr r3, .L0801624C @ =0x00002E58\n\
        adds r1, r1, r3\n\
        str r2, [sp]\n\
        str r0, [sp, #4]\n\
        add r0, sp, #0x88\n\
        movs r2, #0\n\
        adds r3, r6, #0\n\
        bl GenerateMineFloor\n\
        ldr r0, [sp, #8]\n\
        lsls r0, r0, #2\n\
        adds r0, #4\n\
        mov r2, sp\n\
        adds r2, r2, r0\n\
        adds r2, #8\n\
        adds r1, r5, #0\n\
        add r0, sp, #0x88\n\
        cmp r1, r2\n\
        bne .L08016244\n\
        b .L0801664A\n\
        .L08016244:\n\
        adds r1, #4\n\
        cmp r1, r2\n\
        bne .L08016244\n\
        b .L0801664A\n\
        .align 2, 0\n\
        .L0801624C: .4byte 0x00002E58\n\
        .L08016250:\n\
        ldr r1, .L0801656C @ =0xFFFFFECC\n\
        adds r0, r2, r1\n\
        cmp r0, #0xff\n\
        bls .L0801625A\n\
        b .L08016740\n\
        .L0801625A:\n\
        adds r0, r2, #1\n\
        mov r8, r0\n\
        adds r1, #1\n\
        adds r6, r2, r1\n\
        str r3, [sp, #8]\n\
        ldr r0, [r4]\n\
        ldr r1, [r0]\n\
        ldr r2, [r1, #0x40]\n\
        movs r1, #0x4a\n\
        bl _call_via_r2\n\
        adds r3, r0, #0\n\
        cmp r3, #0\n\
        bne .L08016278\n\
        b .L08016394\n\
        .L08016278:\n\
        ldrh r1, [r3, #4]\n\
        ldr r0, .L08016570 @ =0x00000133\n\
        movs r2, #0\n\
        cmp r1, r0\n\
        ble .L08016292\n\
        ldr r0, .L08016574 @ =0x00000233\n\
        cmp r1, r0\n\
        bgt .L08016292\n\
        ldr r4, .L0801656C @ =0xFFFFFECC\n\
        adds r0, r1, r4\n\
        cmp r6, r0\n\
        bne .L08016292\n\
        movs r2, #1\n\
        .L08016292:\n\
        cmp r2, #0\n\
        beq .L08016394\n\
        ldr r1, [r3, #0x14]\n\
        add r4, sp, #0x8c\n\
        adds r0, r4, #0\n\
        ldr r2, [r1, #0xc]\n\
        adds r1, r3, #0\n\
        bl _call_via_r2\n\
        movs r1, #0\n\
        ldrsh r0, [r4, r1]\n\
        cmp r0, #0\n\
        bge .L080162AE\n\
        adds r0, #7\n\
        .L080162AE:\n\
        asrs r2, r0, #3\n\
        movs r3, #2\n\
        ldrsh r0, [r4, r3]\n\
        cmp r0, #0\n\
        bge .L080162BA\n\
        adds r0, #7\n\
        .L080162BA:\n\
        asrs r0, r0, #3\n\
        add r1, sp, #0x94\n\
        strb r2, [r1]\n\
        strb r0, [r1, #1]\n\
        ldr r0, [sp, #8]\n\
        cmp r0, #0xb\n\
        bhi .L080162E0\n\
        lsls r0, r0, #2\n\
        adds r0, #4\n\
        mov r2, sp\n\
        adds r2, r2, r0\n\
        adds r2, #8\n\
        cmp r2, #0\n\
        beq .L080162DA\n\
        ldr r0, [r1]\n\
        str r0, [r2]\n\
        .L080162DA:\n\
        ldr r0, [sp, #8]\n\
        adds r0, #1\n\
        str r0, [sp, #8]\n\
        .L080162E0:\n\
        movs r1, #4\n\
        ldrsh r0, [r4, r1]\n\
        cmp r0, #0\n\
        bge .L080162EA\n\
        adds r0, #7\n\
        .L080162EA:\n\
        asrs r2, r0, #3\n\
        movs r3, #2\n\
        ldrsh r0, [r4, r3]\n\
        cmp r0, #0\n\
        bge .L080162F6\n\
        adds r0, #7\n\
        .L080162F6:\n\
        asrs r0, r0, #3\n\
        add r1, sp, #0x98\n\
        strb r2, [r1]\n\
        strb r0, [r1, #1]\n\
        ldr r0, [sp, #8]\n\
        cmp r0, #0xb\n\
        bhi .L0801631C\n\
        lsls r0, r0, #2\n\
        adds r0, #4\n\
        mov r2, sp\n\
        adds r2, r2, r0\n\
        adds r2, #8\n\
        cmp r2, #0\n\
        beq .L08016316\n\
        ldr r0, [r1]\n\
        str r0, [r2]\n\
        .L08016316:\n\
        ldr r0, [sp, #8]\n\
        adds r0, #1\n\
        str r0, [sp, #8]\n\
        .L0801631C:\n\
        movs r1, #0\n\
        ldrsh r0, [r4, r1]\n\
        cmp r0, #0\n\
        bge .L08016326\n\
        adds r0, #7\n\
        .L08016326:\n\
        asrs r2, r0, #3\n\
        movs r3, #6\n\
        ldrsh r0, [r4, r3]\n\
        cmp r0, #0\n\
        bge .L08016332\n\
        adds r0, #7\n\
        .L08016332:\n\
        asrs r0, r0, #3\n\
        add r1, sp, #0x9c\n\
        strb r2, [r1]\n\
        strb r0, [r1, #1]\n\
        ldr r0, [sp, #8]\n\
        cmp r0, #0xb\n\
        bhi .L08016358\n\
        lsls r0, r0, #2\n\
        adds r0, #4\n\
        mov r2, sp\n\
        adds r2, r2, r0\n\
        adds r2, #8\n\
        cmp r2, #0\n\
        beq .L08016352\n\
        ldr r0, [r1]\n\
        str r0, [r2]\n\
        .L08016352:\n\
        ldr r0, [sp, #8]\n\
        adds r0, #1\n\
        str r0, [sp, #8]\n\
        .L08016358:\n\
        movs r1, #4\n\
        ldrsh r0, [r4, r1]\n\
        cmp r0, #0\n\
        bge .L08016362\n\
        adds r0, #7\n\
        .L08016362:\n\
        asrs r2, r0, #3\n\
        movs r3, #6\n\
        ldrsh r0, [r4, r3]\n\
        cmp r0, #0\n\
        bge .L0801636E\n\
        adds r0, #7\n\
        .L0801636E:\n\
        asrs r0, r0, #3\n\
        add r1, sp, #0xa0\n\
        strb r2, [r1]\n\
        strb r0, [r1, #1]\n\
        ldr r0, [sp, #8]\n\
        cmp r0, #0xb\n\
        bhi .L08016394\n\
        lsls r0, r0, #2\n\
        adds r0, #4\n\
        mov r2, sp\n\
        adds r2, r2, r0\n\
        adds r2, #8\n\
        cmp r2, #0\n\
        beq .L0801638E\n\
        ldr r0, [r1]\n\
        str r0, [r2]\n\
        .L0801638E:\n\
        ldr r0, [sp, #8]\n\
        adds r0, #1\n\
        str r0, [sp, #8]\n\
        .L08016394:\n\
        ldr r4, [sp, #0xd8]\n\
        adds r4, #0xa8\n\
        ldr r0, [r4]\n\
        ldr r1, [r0]\n\
        ldr r2, [r1, #0x40]\n\
        movs r1, #0x2b\n\
        bl _call_via_r2\n\
        adds r3, r0, #0\n\
        str r4, [sp, #0xe0]\n\
        cmp r3, #0\n\
        bne .L080163AE\n\
        b .L080164CA\n\
        .L080163AE:\n\
        ldrh r1, [r3, #4]\n\
        ldr r0, .L08016570 @ =0x00000133\n\
        movs r2, #0\n\
        cmp r1, r0\n\
        ble .L080163C8\n\
        ldr r0, .L08016574 @ =0x00000233\n\
        cmp r1, r0\n\
        bgt .L080163C8\n\
        ldr r4, .L0801656C @ =0xFFFFFECC\n\
        adds r0, r1, r4\n\
        cmp r6, r0\n\
        bne .L080163C8\n\
        movs r2, #1\n\
        .L080163C8:\n\
        cmp r2, #0\n\
        beq .L080164CA\n\
        ldr r1, [r3, #0x14]\n\
        add r4, sp, #0xa4\n\
        adds r0, r4, #0\n\
        ldr r2, [r1, #0xc]\n\
        adds r1, r3, #0\n\
        bl _call_via_r2\n\
        movs r1, #0\n\
        ldrsh r0, [r4, r1]\n\
        cmp r0, #0\n\
        bge .L080163E4\n\
        adds r0, #7\n\
        .L080163E4:\n\
        asrs r2, r0, #3\n\
        movs r3, #2\n\
        ldrsh r0, [r4, r3]\n\
        cmp r0, #0\n\
        bge .L080163F0\n\
        adds r0, #7\n\
        .L080163F0:\n\
        asrs r0, r0, #3\n\
        add r1, sp, #0xac\n\
        strb r2, [r1]\n\
        strb r0, [r1, #1]\n\
        ldr r0, [sp, #8]\n\
        cmp r0, #0xb\n\
        bhi .L08016416\n\
        lsls r0, r0, #2\n\
        adds r0, #4\n\
        mov r2, sp\n\
        adds r2, r2, r0\n\
        adds r2, #8\n\
        cmp r2, #0\n\
        beq .L08016410\n\
        ldr r0, [r1]\n\
        str r0, [r2]\n\
        .L08016410:\n\
        ldr r0, [sp, #8]\n\
        adds r0, #1\n\
        str r0, [sp, #8]\n\
        .L08016416:\n\
        movs r1, #4\n\
        ldrsh r0, [r4, r1]\n\
        cmp r0, #0\n\
        bge .L08016420\n\
        adds r0, #7\n\
        .L08016420:\n\
        asrs r2, r0, #3\n\
        movs r3, #2\n\
        ldrsh r0, [r4, r3]\n\
        cmp r0, #0\n\
        bge .L0801642C\n\
        adds r0, #7\n\
        .L0801642C:\n\
        asrs r0, r0, #3\n\
        add r1, sp, #0xb0\n\
        strb r2, [r1]\n\
        strb r0, [r1, #1]\n\
        ldr r0, [sp, #8]\n\
        cmp r0, #0xb\n\
        bhi .L08016452\n\
        lsls r0, r0, #2\n\
        adds r0, #4\n\
        mov r2, sp\n\
        adds r2, r2, r0\n\
        adds r2, #8\n\
        cmp r2, #0\n\
        beq .L0801644C\n\
        ldr r0, [r1]\n\
        str r0, [r2]\n\
        .L0801644C:\n\
        ldr r0, [sp, #8]\n\
        adds r0, #1\n\
        str r0, [sp, #8]\n\
        .L08016452:\n\
        movs r1, #0\n\
        ldrsh r0, [r4, r1]\n\
        cmp r0, #0\n\
        bge .L0801645C\n\
        adds r0, #7\n\
        .L0801645C:\n\
        asrs r2, r0, #3\n\
        movs r3, #6\n\
        ldrsh r0, [r4, r3]\n\
        cmp r0, #0\n\
        bge .L08016468\n\
        adds r0, #7\n\
        .L08016468:\n\
        asrs r0, r0, #3\n\
        add r1, sp, #0xb4\n\
        strb r2, [r1]\n\
        strb r0, [r1, #1]\n\
        ldr r0, [sp, #8]\n\
        cmp r0, #0xb\n\
        bhi .L0801648E\n\
        lsls r0, r0, #2\n\
        adds r0, #4\n\
        mov r2, sp\n\
        adds r2, r2, r0\n\
        adds r2, #8\n\
        cmp r2, #0\n\
        beq .L08016488\n\
        ldr r0, [r1]\n\
        str r0, [r2]\n\
        .L08016488:\n\
        ldr r0, [sp, #8]\n\
        adds r0, #1\n\
        str r0, [sp, #8]\n\
        .L0801648E:\n\
        movs r1, #4\n\
        ldrsh r0, [r4, r1]\n\
        cmp r0, #0\n\
        bge .L08016498\n\
        adds r0, #7\n\
        .L08016498:\n\
        asrs r2, r0, #3\n\
        movs r3, #6\n\
        ldrsh r0, [r4, r3]\n\
        cmp r0, #0\n\
        bge .L080164A4\n\
        adds r0, #7\n\
        .L080164A4:\n\
        asrs r0, r0, #3\n\
        add r1, sp, #0xb8\n\
        strb r2, [r1]\n\
        strb r0, [r1, #1]\n\
        ldr r0, [sp, #8]\n\
        cmp r0, #0xb\n\
        bhi .L080164CA\n\
        lsls r0, r0, #2\n\
        adds r0, #4\n\
        mov r2, sp\n\
        adds r2, r2, r0\n\
        adds r2, #8\n\
        cmp r2, #0\n\
        beq .L080164C4\n\
        ldr r0, [r1]\n\
        str r0, [r2]\n\
        .L080164C4:\n\
        ldr r0, [sp, #8]\n\
        adds r0, #1\n\
        str r0, [sp, #8]\n\
        .L080164CA:\n\
        ldr r4, [sp, #0xe0]\n\
        ldr r0, [r4]\n\
        ldr r1, [r0]\n\
        ldr r2, [r1, #0x40]\n\
        movs r1, #0x4b\n\
        bl _call_via_r2\n\
        adds r3, r0, #0\n\
        cmp r3, #0\n\
        bne .L080164E0\n\
        b .L0801660C\n\
        .L080164E0:\n\
        ldrh r1, [r3, #4]\n\
        ldr r0, .L08016570 @ =0x00000133\n\
        movs r2, #0\n\
        cmp r1, r0\n\
        ble .L080164FA\n\
        ldr r0, .L08016574 @ =0x00000233\n\
        cmp r1, r0\n\
        bgt .L080164FA\n\
        ldr r4, .L0801656C @ =0xFFFFFECC\n\
        adds r0, r1, r4\n\
        cmp r6, r0\n\
        bne .L080164FA\n\
        movs r2, #1\n\
        .L080164FA:\n\
        cmp r2, #0\n\
        bne .L08016500\n\
        b .L0801660C\n\
        .L08016500:\n\
        ldr r1, [r3, #0x14]\n\
        add r4, sp, #0xbc\n\
        adds r0, r4, #0\n\
        ldr r2, [r1, #0xc]\n\
        adds r1, r3, #0\n\
        bl _call_via_r2\n\
        movs r1, #0\n\
        ldrsh r0, [r4, r1]\n\
        cmp r0, #0\n\
        bge .L08016518\n\
        adds r0, #7\n\
        .L08016518:\n\
        asrs r2, r0, #3\n\
        movs r3, #2\n\
        ldrsh r0, [r4, r3]\n\
        cmp r0, #0\n\
        bge .L08016524\n\
        adds r0, #7\n\
        .L08016524:\n\
        asrs r0, r0, #3\n\
        add r1, sp, #0xc4\n\
        strb r2, [r1]\n\
        strb r0, [r1, #1]\n\
        ldr r0, [sp, #8]\n\
        cmp r0, #0xb\n\
        bhi .L0801654A\n\
        lsls r0, r0, #2\n\
        adds r0, #4\n\
        mov r2, sp\n\
        adds r2, r2, r0\n\
        adds r2, #8\n\
        cmp r2, #0\n\
        beq .L08016544\n\
        ldr r0, [r1]\n\
        str r0, [r2]\n\
        .L08016544:\n\
        ldr r0, [sp, #8]\n\
        adds r0, #1\n\
        str r0, [sp, #8]\n\
        .L0801654A:\n\
        movs r1, #4\n\
        ldrsh r0, [r4, r1]\n\
        cmp r0, #0\n\
        bge .L08016554\n\
        adds r0, #7\n\
        .L08016554:\n\
        asrs r2, r0, #3\n\
        movs r3, #2\n\
        ldrsh r0, [r4, r3]\n\
        cmp r0, #0\n\
        bge .L08016560\n\
        adds r0, #7\n\
        .L08016560:\n\
        asrs r0, r0, #3\n\
        add r1, sp, #0xc8\n\
        strb r2, [r1]\n\
        strb r0, [r1, #1]\n\
        ldr r0, [sp, #8]\n\
        b .L08016578\n\
        .align 2, 0\n\
        .L0801656C: .4byte 0xFFFFFECC\n\
        .L08016570: .4byte 0x00000133\n\
        .L08016574: .4byte 0x00000233\n\
        .L08016578:\n\
        cmp r0, #0xb\n\
        bhi .L08016594\n\
        lsls r0, r0, #2\n\
        adds r0, #4\n\
        mov r2, sp\n\
        adds r2, r2, r0\n\
        adds r2, #8\n\
        cmp r2, #0\n\
        beq .L0801658E\n\
        ldr r0, [r1]\n\
        str r0, [r2]\n\
        .L0801658E:\n\
        ldr r0, [sp, #8]\n\
        adds r0, #1\n\
        str r0, [sp, #8]\n\
        .L08016594:\n\
        movs r1, #0\n\
        ldrsh r0, [r4, r1]\n\
        cmp r0, #0\n\
        bge .L0801659E\n\
        adds r0, #7\n\
        .L0801659E:\n\
        asrs r2, r0, #3\n\
        movs r3, #6\n\
        ldrsh r0, [r4, r3]\n\
        cmp r0, #0\n\
        bge .L080165AA\n\
        adds r0, #7\n\
        .L080165AA:\n\
        asrs r0, r0, #3\n\
        add r1, sp, #0xcc\n\
        strb r2, [r1]\n\
        strb r0, [r1, #1]\n\
        ldr r0, [sp, #8]\n\
        cmp r0, #0xb\n\
        bhi .L080165D0\n\
        lsls r0, r0, #2\n\
        adds r0, #4\n\
        mov r2, sp\n\
        adds r2, r2, r0\n\
        adds r2, #8\n\
        cmp r2, #0\n\
        beq .L080165CA\n\
        ldr r0, [r1]\n\
        str r0, [r2]\n\
        .L080165CA:\n\
        ldr r0, [sp, #8]\n\
        adds r0, #1\n\
        str r0, [sp, #8]\n\
        .L080165D0:\n\
        movs r1, #4\n\
        ldrsh r0, [r4, r1]\n\
        cmp r0, #0\n\
        bge .L080165DA\n\
        adds r0, #7\n\
        .L080165DA:\n\
        asrs r2, r0, #3\n\
        movs r3, #6\n\
        ldrsh r0, [r4, r3]\n\
        cmp r0, #0\n\
        bge .L080165E6\n\
        adds r0, #7\n\
        .L080165E6:\n\
        asrs r0, r0, #3\n\
        add r1, sp, #0xd0\n\
        strb r2, [r1]\n\
        strb r0, [r1, #1]\n\
        ldr r0, [sp, #8]\n\
        cmp r0, #0xb\n\
        bhi .L0801660C\n\
        lsls r0, r0, #2\n\
        adds r0, #4\n\
        mov r2, sp\n\
        adds r2, r2, r0\n\
        adds r2, #8\n\
        cmp r2, #0\n\
        beq .L08016606\n\
        ldr r0, [r1]\n\
        str r0, [r2]\n\
        .L08016606:\n\
        ldr r0, [sp, #8]\n\
        adds r0, #1\n\
        str r0, [sp, #8]\n\
        .L0801660C:\n\
        movs r2, #0\n\
        ldr r0, [sp, #8]\n\
        add r5, sp, #0xc\n\
        cmp r0, #0\n\
        beq .L08016618\n\
        adds r2, r5, #0\n\
        .L08016618:\n\
        ldr r4, [sp, #0xd8]\n\
        adds r4, #0x8c\n\
        ldr r1, [r4]\n\
        ldr r3, .L08016668 @ =0x00002E58\n\
        adds r1, r1, r3\n\
        str r2, [sp]\n\
        str r0, [sp, #4]\n\
        add r0, sp, #0xd4\n\
        movs r2, #1\n\
        adds r3, r6, #0\n\
        bl GenerateMineFloor\n\
        ldr r0, [sp, #8]\n\
        lsls r0, r0, #2\n\
        adds r0, #4\n\
        mov r2, sp\n\
        adds r2, r2, r0\n\
        adds r2, #8\n\
        adds r1, r5, #0\n\
        add r0, sp, #0xd4\n\
        cmp r1, r2\n\
        beq .L0801664A\n\
        .L08016644:\n\
        adds r1, #4\n\
        cmp r1, r2\n\
        bne .L08016644\n\
        .L0801664A:\n\
        ldr r0, [r0]\n\
        str r0, [sp, #0x3c]\n\
        ldr r0, [r4]\n\
        ldr r4, .L08016668 @ =0x00002E58\n\
        adds r0, r0, r4\n\
        bl GetMineFloorKind\n\
        cmp r0, #4\n\
        bhi .L08016740\n\
        lsls r0, r0, #2\n\
        ldr r1, .L0801666C @ =.L08016670\n\
        adds r0, r0, r1\n\
        ldr r0, [r0]\n\
        mov pc, r0\n\
        .align 2, 0\n\
        .L08016668: .4byte 0x00002E58\n\
        .L0801666C: .4byte .L08016670\n\
        .L08016670: @ jump table\n\
        .4byte .L08016684 @ case 0\n\
        .4byte .L08016684 @ case 1\n\
        .4byte .L08016684 @ case 2\n\
        .4byte .L08016684 @ case 3\n\
        .4byte .L08016684 @ case 4\n\
        .L08016684:\n\
        ldrb r0, [r7]\n\
        lsls r0, r0, #4\n\
        adds r0, #0x10\n\
        mov sl, r0\n\
        add r0, sp, #0x3c\n\
        ldrb r0, [r0, #1]\n\
        lsls r0, r0, #4\n\
        adds r7, r0, #0\n\
        adds r7, #0x38\n\
        movs r0, #8\n\
        add sl, r0\n\
        adds r7, #8\n\
        ldr r1, [sp, #0xe0]\n\
        ldr r0, [r1]\n\
        ldr r2, [r0]\n\
        adds r2, #0xb4\n\
        str r2, [sp, #0xdc]\n\
        add r6, sp, #8\n\
        ldr r3, .L08016750 @ =0x000003FF\n\
        mov sb, r3\n\
        mov r4, r8\n\
        mov r1, sb\n\
        ands r4, r1\n\
        ldrh r2, [r6]\n\
        ldr r5, .L08016754 @ =0xFFFFFC00\n\
        adds r1, r5, #0\n\
        ands r1, r2\n\
        orrs r1, r4\n\
        strh r1, [r6]\n\
        mov r2, sl\n\
        lsls r4, r2, #0x10\n\
        lsrs r2, r4, #0x10\n\
        movs r3, #0x3f\n\
        mov ip, r3\n\
        ands r2, r3\n\
        lsls r2, r2, #2\n\
        str r2, [sp, #0xe4]\n\
        ldrb r1, [r6, #1]\n\
        mov r8, r1\n\
        movs r3, #3\n\
        adds r1, r3, #0\n\
        mov r2, r8\n\
        ands r1, r2\n\
        ldr r2, [sp, #0xe4]\n\
        orrs r1, r2\n\
        strb r1, [r6, #1]\n\
        lsrs r4, r4, #0x16\n\
        mov r1, sb\n\
        ands r4, r1\n\
        ldrh r2, [r6, #2]\n\
        adds r1, r5, #0\n\
        ands r1, r2\n\
        orrs r1, r4\n\
        strh r1, [r6, #2]\n\
        lsls r2, r7, #0x10\n\
        lsrs r1, r2, #0x10\n\
        mov r4, ip\n\
        ands r1, r4\n\
        lsls r1, r1, #2\n\
        ldrb r4, [r6, #3]\n\
        ands r3, r4\n\
        orrs r3, r1\n\
        strb r3, [r6, #3]\n\
        lsrs r2, r2, #0x16\n\
        mov r1, sb\n\
        ands r2, r1\n\
        ldrh r1, [r6, #4]\n\
        ands r5, r1\n\
        orrs r5, r2\n\
        strh r5, [r6, #4]\n\
        ldr r2, [sp, #0xdc]\n\
        ldr r3, [r2]\n\
        adds r1, r6, #0\n\
        movs r2, #1\n\
        bl _call_via_r3\n\
        ldr r0, [sp, #0xd8]\n\
        bl func_080D7F08\n\
        movs r4, #0\n\
        ldr r3, [sp, #0xe0]\n\
        ldr r0, [r3]\n\
        ldr r1, [r0]\n\
        ldr r1, [r1, #0x14]\n\
        bl _call_via_r1\n\
        adds r2, r0, #0\n\
        str r7, [sp]\n\
        str r4, [sp, #4]\n\
        ldr r0, [sp, #0xd8]\n\
        movs r1, #0\n\
        mov r3, sl\n\
        bl func_080D7F9C\n\
        .L08016740:\n\
        add sp, #0xe8\n\
        pop {r3, r4, r5}\n\
        mov r8, r3\n\
        mov sb, r4\n\
        mov sl, r5\n\
        pop {r4, r5, r6, r7}\n\
        pop {r0}\n\
        bx r0\n\
        .align 2, 0\n\
        .L08016750: .4byte 0x000003FF\n\
        .L08016754: .4byte 0xFFFFFC00");
}

#endif

// 0x08011650
#if defined(NONMATCHING) && NONMATCHING != 0

extern u8 gUnk_080F058C[];
extern u16 gSramErrorFlags;

EC void __4FarmPCc(void * farm, u8 const * name);
EC void func_0809AB8C(void * seasons);
EC void __6FarmerPCcRC8GameDate(void * farmer, u8 const * name, void * date);
EC void __3DogPCc(void * dog, u8 const * name);
EC void ItemCollection_Initialize(void * collection);
EC void func_0809EEE8(void * roster);
EC void InitializeSavedScriptEvents(void * events);
EC void SaveProgress_ResetPrimaryFlags(GameStateHeader & header);
EC void func_0809A8AC(void * arg);
EC void Selection_Reset(GameStateSelection & selection);
EC void ResetFishingRecords(void * records);
EC void InitializeMineFloor(void * mine);
EC void InitCursedToolProgress(void * progress);
EC void NpcScheduleNoOp(void * schedule);
EC void ResetMapPatchVariants(void * variants);
EC void func_0809BFE8(void * area);
EC u32 SramProxy_Read(void * storage, void * destination, u32 offset, u32 size);
EC u32 SaveData_SumBytes(void const * save, u32 size);

EC SECTION(".text.game_state_08011650") u8 * SaveData_LoadFromStorage(u8 * saveData, void * storage, u32 offset, u32 & errors)
{
    u8 * save = saveData;
    u8 * header = save + 8;
    *reinterpret_cast<u32 *>(header) = 0;
    *reinterpret_cast<u32 *>(header + 4) = 0;
    header[8] = 0;
    header[9] &= 0x82;
    header[0xA] &= ~0x20;
    *reinterpret_cast<u16 *>(header + 0xA) &= 0xF81F;
    __4FarmPCc(save + 0x14, gUnk_080F058C);
    func_0809AB8C(save + 0x1AA8);
    u8 date[8] = {0};
    __6FarmerPCcRC8GameDate(save + 0x1BD8, gUnk_080F058C, date);
    __3DogPCc(save + 0x1C70, gUnk_080F058C);
    ItemCollection_Initialize(save + 0x1CA0);
    u8 * location = save + 0x1CCC;
    *reinterpret_cast<u16 *>(location) = (*reinterpret_cast<u16 *>(location) & 0xFC00) | 0x234;
    location[1] &= 3;
    *reinterpret_cast<u16 *>(location + 2) &= 0xFC00;
    location[3] &= 3;
    *reinterpret_cast<u16 *>(location + 4) &= 0xFC00;
    func_0809EEE8(save + 0x1CD4);
    InitializeSavedScriptEvents(save + 0x214C);
    u32 * shared = reinterpret_cast<u32 *>(save + 0x21CC);
    shared[0] = 1;
    shared[1] = 0;
    save[0x21E0] = 0;
    save[0x21F0] = 0;
    save[0x2200] = 0;
    memset(save + 0x21D4, 0, 8);
    memset(save + 0x21DC, 0, 4);
    SaveProgress_ResetPrimaryFlags(*reinterpret_cast<GameStateHeader *>(save + 0x2210));
    func_0809A8AC(save + 0x2214);
    save[0x2C48] |= 3;
    *reinterpret_cast<u32 *>(save + 0x2C48) &= 0xFFF80003;
    save[0x2C4A] &= 0x06;
    for (u32 i = 0; i < 10; ++i)
    {
        save[0x2C4C + i * 4] = 0;
        *reinterpret_cast<u16 *>(save + 0x2C4C + i * 4 + 2) = 0;
    }
    Selection_Reset(*reinterpret_cast<GameStateSelection *>(save + 0x2C74));
    ResetFishingRecords(save + 0x2C80);
    InitializeMineFloor(save + 0x2E58);
    InitCursedToolProgress(save + 0x3480);
    for (u32 i = 0; i < 3; ++i)
        save[0x3494 + i * 0x10] &= ~0x10;
    NpcScheduleNoOp(save + 0x34C8);
    ResetMapPatchVariants(save + 0x34D8);
    func_0809BFE8(save + 0x34DC);
    errors = 0;
    u32 length = 0;
    if (SramProxy_Read(storage, &length, offset, 4) && length == 0x34F4)
    {
        if (!SramProxy_Read(storage, save, offset + 4, length))
        {
            errors |= gSramErrorFlags | 0x20000;
        }
        else
        {
            u32 stored_sum = 0;
            if (!SramProxy_Read(storage, &stored_sum, offset + 0x34F8, 4))
            {
                errors |= gSramErrorFlags | 0x30000;
            }
            else if (SaveData_SumBytes(save, length) != stored_sum)
            {
                errors |= gSramErrorFlags | 0x10000;
            }
        }
    }
    else
    {
        errors |= gSramErrorFlags | 0x10000;
    }
    return save;
}

#else

EC void NAKED SECTION(".text.game_state_08011650") SaveData_LoadFromStorage_naked(u8 * saveData, void * storage, u32 offset, u32 * errors) asm("SaveData_LoadFromStorage");
EC void NAKED SECTION(".text.game_state_08011650") SaveData_LoadFromStorage_naked(u8 * saveData, void * storage, u32 offset, u32 * errors)
{
    asm_unified("\
        push {r4, r5, r6, r7, lr}\n\
        mov r7, sl\n\
        mov r6, sb\n\
        mov r5, r8\n\
        push {r5, r6, r7}\n\
        sub sp, #0x18\n\
        adds r7, r0, #0\n\
        str r1, [sp, #0x14]\n\
        mov sl, r2\n\
        adds r6, r3, #0\n\
        adds r1, r7, #0\n\
        adds r1, #8\n\
        movs r0, #0\n\
        mov sb, r0\n\
        str r0, [r7, #8]\n\
        str r0, [r1, #4]\n\
        mov r2, sb\n\
        strb r2, [r1, #8]\n\
        ldrb r2, [r1, #9]\n\
        movs r4, #4\n\
        rsbs r4, r4, #0\n\
        adds r0, r4, #0\n\
        ands r0, r2\n\
        movs r3, #0x7d\n\
        rsbs r3, r3, #0\n\
        mov r8, r3\n\
        ands r0, r3\n\
        strb r0, [r1, #9]\n\
        ldrb r2, [r1, #0xa]\n\
        movs r0, #0x20\n\
        rsbs r0, r0, #0\n\
        ands r0, r2\n\
        strb r0, [r1, #0xa]\n\
        ldrh r2, [r1, #0xa]\n\
        ldr r0, .L08011870 @ =0xFFFFF81F\n\
        ands r0, r2\n\
        strh r0, [r1, #0xa]\n\
        adds r0, r7, #0\n\
        adds r0, #0x14\n\
        ldr r5, .L08011874 @ =gUnk_080F058C\n\
        adds r1, r5, #0\n\
        bl __4FarmPCc\n\
        ldr r1, .L08011878 @ =0x00001AA8\n\
        adds r0, r7, r1\n\
        bl func_0809AB8C\n\
        ldr r2, .L0801187C @ =0x00001BD8\n\
        adds r0, r7, r2\n\
        mov r1, sp\n\
        ldrb r1, [r1]\n\
        ands r4, r1\n\
        mov r1, sp\n\
        strb r4, [r1]\n\
        mov r3, r8\n\
        ands r4, r3\n\
        strb r4, [r1]\n\
        adds r1, r5, #0\n\
        mov r2, sp\n\
        bl __6FarmerPCcRC8GameDate\n\
        ldr r1, .L08011880 @ =0x00001C70\n\
        adds r0, r7, r1\n\
        adds r1, r5, #0\n\
        bl __3DogPCc\n\
        movs r2, #0xe5\n\
        lsls r2, r2, #5\n\
        adds r0, r7, r2\n\
        bl ItemCollection_Initialize\n\
        ldr r3, .L08011884 @ =0x00001CCC\n\
        adds r1, r7, r3\n\
        movs r4, #0x8d\n\
        lsls r4, r4, #2\n\
        ldrh r2, [r1]\n\
        ldr r3, .L08011888 @ =0xFFFFFC00\n\
        adds r0, r3, #0\n\
        ands r0, r2\n\
        orrs r0, r4\n\
        strh r0, [r1]\n\
        movs r5, #0\n\
        ldrb r4, [r1, #1]\n\
        movs r2, #3\n\
        adds r0, r2, #0\n\
        ands r0, r4\n\
        strb r0, [r1, #1]\n\
        ldrh r4, [r1, #2]\n\
        adds r0, r3, #0\n\
        ands r0, r4\n\
        strh r0, [r1, #2]\n\
        ldrb r0, [r1, #3]\n\
        ands r2, r0\n\
        strb r2, [r1, #3]\n\
        ldrh r0, [r1, #4]\n\
        ands r3, r0\n\
        strh r3, [r1, #4]\n\
        ldr r1, .L0801188C @ =0x00001CD4\n\
        adds r0, r7, r1\n\
        bl func_0809EEE8\n\
        ldr r2, .L08011890 @ =0x0000214C\n\
        adds r0, r7, r2\n\
        bl InitializeSavedScriptEvents\n\
        ldr r3, .L08011894 @ =0x000021CC\n\
        adds r2, r7, r3\n\
        movs r0, #1\n\
        str r0, [r2]\n\
        mov r0, sb\n\
        str r0, [r2, #4]\n\
        ldr r1, .L08011898 @ =0x000021E0\n\
        adds r0, r7, r1\n\
        strb r5, [r0]\n\
        adds r3, #0x24\n\
        adds r0, r7, r3\n\
        strb r5, [r0]\n\
        adds r1, #0x20\n\
        adds r0, r7, r1\n\
        strb r5, [r0]\n\
        mov r3, sb\n\
        str r3, [sp, #4]\n\
        subs r1, #0x2c\n\
        adds r0, r7, r1\n\
        movs r1, #8\n\
        add r5, sp, #8\n\
        add r3, sp, #0xc\n\
        mov sb, r3\n\
        movs r3, #0\n\
        .L08011752:\n\
        strb r3, [r0]\n\
        subs r1, #1\n\
        adds r0, #1\n\
        cmp r1, #0\n\
        bgt .L08011752\n\
        movs r0, #0\n\
        str r0, [sp, #8]\n\
        adds r0, r2, #0\n\
        adds r0, #0x10\n\
        movs r1, #4\n\
        ldr r2, .L0801189C @ =0x00002C48\n\
        adds r4, r7, r2\n\
        ldr r3, .L080118A0 @ =0x00002C4A\n\
        adds r3, r3, r7\n\
        mov r8, r3\n\
        ldr r2, [r5]\n\
        .L08011772:\n\
        strb r2, [r0]\n\
        subs r1, #1\n\
        adds r0, #1\n\
        cmp r1, #0\n\
        bgt .L08011772\n\
        ldr r1, .L080118A4 @ =0x00002210\n\
        adds r0, r7, r1\n\
        bl SaveProgress_ResetPrimaryFlags\n\
        ldr r2, .L080118A8 @ =0x00002214\n\
        adds r0, r7, r2\n\
        bl func_0809A8AC\n\
        ldr r3, .L080118AC @ =0x00002C1C\n\
        adds r2, r7, r3\n\
        ldrb r0, [r4]\n\
        movs r1, #3\n\
        orrs r0, r1\n\
        strb r0, [r4]\n\
        ldr r0, [r2, #0x2c]\n\
        ldr r1, .L080118B0 @ =0xFFF80003\n\
        ands r0, r1\n\
        str r0, [r2, #0x2c]\n\
        mov r0, r8\n\
        ldrb r1, [r0]\n\
        movs r0, #9\n\
        rsbs r0, r0, #0\n\
        ands r0, r1\n\
        movs r1, #0x11\n\
        rsbs r1, r1, #0\n\
        ands r0, r1\n\
        subs r1, #0x10\n\
        ands r0, r1\n\
        subs r1, #0x20\n\
        ands r0, r1\n\
        movs r1, #0x7f\n\
        ands r0, r1\n\
        mov r1, r8\n\
        strb r0, [r1]\n\
        ldr r2, .L080118B4 @ =0x00002C4C\n\
        adds r0, r7, r2\n\
        movs r1, #9\n\
        movs r2, #0\n\
        movs r3, #1\n\
        rsbs r3, r3, #0\n\
        .L080117CC:\n\
        strb r2, [r0]\n\
        strh r2, [r0, #2]\n\
        adds r0, #4\n\
        subs r1, #1\n\
        cmp r1, r3\n\
        bne .L080117CC\n\
        ldr r3, .L080118B8 @ =0x00002C74\n\
        adds r0, r7, r3\n\
        bl Selection_Reset\n\
        movs r1, #0xb2\n\
        lsls r1, r1, #6\n\
        adds r0, r7, r1\n\
        bl ResetFishingRecords\n\
        ldr r2, .L080118BC @ =0x00002E58\n\
        adds r0, r7, r2\n\
        bl InitializeMineFloor\n\
        movs r3, #0xd2\n\
        lsls r3, r3, #6\n\
        adds r0, r7, r3\n\
        bl InitCursedToolProgress\n\
        ldr r0, .L080118C0 @ =0x00003494\n\
        adds r2, r7, r0\n\
        movs r3, #2\n\
        movs r5, #0x10\n\
        rsbs r5, r5, #0\n\
        movs r4, #1\n\
        rsbs r4, r4, #0\n\
        .L0801180A:\n\
        ldrb r1, [r2]\n\
        adds r0, r5, #0\n\
        ands r0, r1\n\
        strb r0, [r2]\n\
        adds r2, #0x10\n\
        subs r3, #1\n\
        cmp r3, r4\n\
        bne .L0801180A\n\
        ldr r1, .L080118C4 @ =0x000034C8\n\
        adds r0, r7, r1\n\
        bl NpcScheduleNoOp\n\
        ldr r2, .L080118C8 @ =0x000034D8\n\
        adds r0, r7, r2\n\
        bl ResetMapPatchVariants\n\
        ldr r3, .L080118CC @ =0x000034DC\n\
        adds r0, r7, r3\n\
        bl func_0809BFE8\n\
        movs r5, #0\n\
        str r5, [r6]\n\
        str r5, [sp, #0xc]\n\
        ldr r0, [sp, #0x14]\n\
        mov r1, sb\n\
        mov r2, sl\n\
        movs r3, #4\n\
        bl SramProxy_Read\n\
        lsls r0, r0, #0x18\n\
        cmp r0, #0\n\
        beq .L0801190E\n\
        ldr r4, [sp, #0xc]\n\
        ldr r0, .L080118D0 @ =0x000034F4\n\
        cmp r4, r0\n\
        bne .L0801190E\n\
        mov r2, sl\n\
        adds r2, #4\n\
        ldr r0, [sp, #0x14]\n\
        adds r1, r7, #0\n\
        adds r3, r4, #0\n\
        bl SramProxy_Read\n\
        lsls r0, r0, #0x18\n\
        cmp r0, #0\n\
        bne .L080118D8\n\
        ldr r2, .L080118D4 @ =gSramErrorFlags\n\
        ldr r0, [r6]\n\
        movs r1, #0x80\n\
        lsls r1, r1, #0xa\n\
        b .L08011916\n\
        .align 2, 0\n\
        .L08011870: .4byte 0xFFFFF81F\n\
        .L08011874: .4byte gUnk_080F058C\n\
        .L08011878: .4byte 0x00001AA8\n\
        .L0801187C: .4byte 0x00001BD8\n\
        .L08011880: .4byte 0x00001C70\n\
        .L08011884: .4byte 0x00001CCC\n\
        .L08011888: .4byte 0xFFFFFC00\n\
        .L0801188C: .4byte 0x00001CD4\n\
        .L08011890: .4byte 0x0000214C\n\
        .L08011894: .4byte 0x000021CC\n\
        .L08011898: .4byte 0x000021E0\n\
        .L0801189C: .4byte 0x00002C48\n\
        .L080118A0: .4byte 0x00002C4A\n\
        .L080118A4: .4byte 0x00002210\n\
        .L080118A8: .4byte 0x00002214\n\
        .L080118AC: .4byte 0x00002C1C\n\
        .L080118B0: .4byte 0xFFF80003\n\
        .L080118B4: .4byte 0x00002C4C\n\
        .L080118B8: .4byte 0x00002C74\n\
        .L080118BC: .4byte 0x00002E58\n\
        .L080118C0: .4byte 0x00003494\n\
        .L080118C4: .4byte 0x000034C8\n\
        .L080118C8: .4byte 0x000034D8\n\
        .L080118CC: .4byte 0x000034DC\n\
        .L080118D0: .4byte 0x000034F4\n\
        .L080118D4: .4byte gSramErrorFlags\n\
        .L080118D8:\n\
        ldr r2, .L080118F8 @ =0x000034F8\n\
        add r2, sl\n\
        str r5, [sp, #0x10]\n\
        add r1, sp, #0x10\n\
        ldr r0, [sp, #0x14]\n\
        movs r3, #4\n\
        bl SramProxy_Read\n\
        lsls r0, r0, #0x18\n\
        cmp r0, #0\n\
        bne .L08011900\n\
        ldr r2, .L080118FC @ =gSramErrorFlags\n\
        ldr r0, [r6]\n\
        movs r1, #0xc0\n\
        lsls r1, r1, #0xa\n\
        b .L08011916\n\
        .align 2, 0\n\
        .L080118F8: .4byte 0x000034F8\n\
        .L080118FC: .4byte gSramErrorFlags\n\
        .L08011900:\n\
        adds r0, r7, #0\n\
        adds r1, r4, #0\n\
        bl SaveData_SumBytes\n\
        ldr r1, [sp, #0x10]\n\
        cmp r0, r1\n\
        beq .L0801191E\n\
        .L0801190E:\n\
        ldr r2, .L08011930 @ =gSramErrorFlags\n\
        ldr r0, [r6]\n\
        movs r1, #0x80\n\
        lsls r1, r1, #9\n\
        .L08011916:\n\
        orrs r0, r1\n\
        ldrh r1, [r2]\n\
        orrs r0, r1\n\
        str r0, [r6]\n\
        .L0801191E:\n\
        adds r0, r7, #0\n\
        add sp, #0x18\n\
        pop {r3, r4, r5}\n\
        mov r8, r3\n\
        mov sb, r4\n\
        mov sl, r5\n\
        pop {r4, r5, r6, r7}\n\
        pop {r1}\n\
        bx r1\n\
        .align 2, 0\n\
        .L08011930: .4byte gSramErrorFlags");
}

#endif



// 0x08010358
#if defined(NONMATCHING) && NONMATCHING != 0

EC int Random_NonZero();
EC void AddAffection__6Animali(void * animal, u32 amount);
EC u32 method_0800A78C__C9FieldPlot(u32 * plot);
EC void method_0800A134__9FieldPlotii(u32 * plot, u32 crop, u32 flags);

// Try to place a 2x2 patch at a random position inside the 0x2B-wide field grid,
// requiring every covered cell to be free (method_0800A78C) and uncropped (bits 8-11 == 0).
static bool SECTION(".text.game_state_08017C30") GameStateFieldPlacePatch(u32 * plots, u32 crops[4], u32 cell_count)
{
    for (u32 tries = 0; tries <= 0x63; ++tries)
    {
        u32 x = rand() % 0x2A;
        u32 y = rand() % 0x18;
        u32 * cells[4] = {
            plots + y * 0x2B + x,
            plots + y * 0x2B + x + 1,
            plots + (y + 1) * 0x2B + x,
            plots + (y + 1) * 0x2B + x + 1,
        };
        bool free_cells = true;
        for (u32 i = 0; i < 4; ++i)
        {
            if (method_0800A78C__C9FieldPlot(cells[i]) || ((*cells[i] >> 8) & 0xF) != 0)
                free_cells = false;
        }
        if (!free_cells)
            continue;
        for (u32 i = 0; i < cell_count; ++i)
            method_0800A134__9FieldPlotii(cells[i], crops[i], 8);
        return true;
    }
    return false;
}

EC SECTION(".text.game_state_08010358") u8 * SaveData_InitializeNewGame(
    u8 * save, u32 unused, u8 const * name, u32 start_day, u8 const * dog_name)
{
    save[0] &= ~0x1F;
    *reinterpret_cast<u32 *>(save) &= 0xFFFC1FFF;
    *reinterpret_cast<u16 *>(save + 2) &= 0xFE03;
    save[3] &= 0;
    save[4] &= ~2;
    u8 date[8] = {0};
    date[0] = start_day;
    u8 start_record[4] = {1, 4, 6, 0};
    u8 * header = save + 8;
    *reinterpret_cast<u32 *>(header) = 0;
    *reinterpret_cast<u32 *>(header + 4) = 0;
    *reinterpret_cast<u32 *>(header + 8) = *reinterpret_cast<u32 *>(start_record);
    __4FarmPCc(save + 0x14, name);
    func_0809AB8C(save + 0x1AA8);
    __6FarmerPCcRC8GameDate(save + 0x1BD8, name, date);
    __3DogPCc(save + 0x1C70, dog_name);
    ItemCollection_Initialize(save + 0x1CA0);
    u8 * location = save + 0x1CCC;
    *reinterpret_cast<u16 *>(location) = (*reinterpret_cast<u16 *>(location) & 0xFC00) | 0x234;
    location[1] &= 3;
    *reinterpret_cast<u16 *>(location + 2) &= 0xFC00;
    location[3] &= 3;
    *reinterpret_cast<u16 *>(location + 4) &= 0xFC00;
    func_0809EEE8(save + 0x1CD4);
    InitializeSavedScriptEvents(save + 0x214C);
    u32 * shared = reinterpret_cast<u32 *>(save + 0x21CC);
    shared[0] = Random_NonZero();
    shared[1] = 0;
    save[0x21E0] = 0;
    save[0x21F0] = 0;
    save[0x2200] = 0;
    memset(save + 0x21D4, 0, 8);
    memset(save + 0x21DC, 0, 4);
    SaveProgress_ResetPrimaryFlags(*reinterpret_cast<GameStateHeader *>(save + 0x2210));
    func_0809A8AC(save + 0x2214);
    save[0x2C48] |= 3;
    *reinterpret_cast<u32 *>(save + 0x2C48) &= 0xFFF80003;
    save[0x2C4A] &= 0x06;
    for (u32 i = 0; i < 10; ++i)
    {
        save[0x2C4C + i * 4] = 0;
        *reinterpret_cast<u16 *>(save + 0x2C4C + i * 4 + 2) = 0;
    }
    Selection_Reset(*reinterpret_cast<GameStateSelection *>(save + 0x2C74));
    ResetFishingRecords(save + 0x2C80);
    InitializeMineFloor(save + 0x2E58);
    InitCursedToolProgress(save + 0x3480);
    for (u32 i = 0; i < 3; ++i)
        save[0x3494 + i * 0x10] &= ~0x10;
    save[0x34C4] = 0;
    save[0x34C5] = 0;
    NpcScheduleNoOp(save + 0x34C8);
    ResetMapPatchVariants(save + 0x34D8);
    func_0809BFE8(save + 0x34DC);
    AddAffection__6Animali(save + 0x1C70, 0x32);
    u32 * plots = reinterpret_cast<u32 *>(save + 0x9DC);
    static u32 const patch_crops[6][4] = {
        {0x1F, 0x20, 0x21, 0x22},
        {0x23, 0x24, 0x25, 0x26},
        {0x1B, 0x1C, 0x1D, 0x1E},
        {0x15, 0, 0, 0},
        {0x16, 0, 0, 0},
        {0x17, 0, 0, 0},
    };
    static u32 const patch_cells[6] = {4, 4, 4, 1, 1, 1};
    for (u32 patch = 0; patch < 6; ++patch)
    {
        u32 crops[4];
        memcpy(crops, patch_crops[patch], sizeof(crops));
        for (u32 placed = 0; placed <= 9; ++placed)
            GameStateFieldPlacePatch(plots, crops, patch_cells[patch]);
    }
    return save;
}

#else

EC void NAKED SECTION(".text.game_state_08010358") SaveData_InitializeNewGame(
    u8 * save, u32 unused, u8 const * name, u32 start_day, u8 const * dog_name)
{
    asm_unified("\
        push {r4, r5, r6, r7, lr}\n\
        mov r7, sl\n\
        mov r6, sb\n\
        mov r5, r8\n\
        push {r5, r6, r7}\n\
        sub sp, #0xa8\n\
        str r0, [sp, #0x48]\n\
        mov sl, r2\n\
        add r0, sp, #0xc\n\
        mov sb, r0\n\
        strb r3, [r0]\n\
        ldr r7, [sp, #0xc8]\n\
        ldr r3, [sp, #0x48]\n\
        ldrb r2, [r3]\n\
        movs r3, #2\n\
        rsbs r3, r3, #0\n\
        adds r0, r3, #0\n\
        ands r0, r2\n\
        movs r2, #3\n\
        rsbs r2, r2, #0\n\
        ands r0, r2\n\
        subs r2, #2\n\
        ands r0, r2\n\
        subs r2, #4\n\
        ands r0, r2\n\
        subs r2, #8\n\
        ands r0, r2\n\
        ldr r2, [sp, #0x48]\n\
        strb r0, [r2]\n\
        ldr r0, [r2]\n\
        ldr r2, .L080105F0 @ =0xFFFC1FFF\n\
        ands r0, r2\n\
        ldr r2, [sp, #0x48]\n\
        str r0, [r2]\n\
        ldrh r2, [r2, #2]\n\
        ldr r0, .L080105F4 @ =0xFFFFFE03\n\
        ands r0, r2\n\
        ldr r2, [sp, #0x48]\n\
        strh r0, [r2, #2]\n\
        ldrb r2, [r2, #3]\n\
        movs r0, #0x7f\n\
        rsbs r0, r0, #0\n\
        ands r0, r2\n\
        movs r2, #0x7f\n\
        ands r0, r2\n\
        ldr r2, [sp, #0x48]\n\
        strb r0, [r2, #3]\n\
        ldrb r0, [r2, #4]\n\
        ands r3, r0\n\
        strb r3, [r2, #4]\n\
        movs r0, #0x1d\n\
        str r0, [sp]\n\
        movs r5, #0\n\
        str r5, [sp, #4]\n\
        movs r3, #1\n\
        mov r8, r3\n\
        subs r3, #5\n\
        ands r3, r4\n\
        movs r2, #4\n\
        subs r0, #0x9a\n\
        ands r3, r0\n\
        orrs r3, r2\n\
        add r4, sp, #8\n\
        adds r0, #0x5d\n\
        ands r0, r6\n\
        movs r2, #6\n\
        orrs r0, r2\n\
        lsls r0, r0, #0x18\n\
        lsrs r0, r0, #0x18\n\
        ldr r2, .L080105F8 @ =0xFFFFFF00\n\
        ands r2, r6\n\
        orrs r2, r0\n\
        movs r6, #0\n\
        ldr r0, .L080105FC @ =0xFFFFF81F\n\
        ands r2, r0\n\
        mov r0, r8\n\
        strb r0, [r4]\n\
        strb r3, [r4, #1]\n\
        strh r2, [r4, #2]\n\
        ldr r2, [sp, #0x48]\n\
        adds r2, #8\n\
        ldr r3, [sp, #0x48]\n\
        str r5, [r3, #8]\n\
        str r5, [r2, #4]\n\
        ldr r0, [sp, #8]\n\
        str r0, [r2, #8]\n\
        adds r0, r3, #0\n\
        adds r0, #0x14\n\
        bl __4FarmPCc\n\
        ldr r1, [sp, #0x48]\n\
        ldr r2, .L08010600 @ =0x00001AA8\n\
        adds r0, r1, r2\n\
        bl func_0809AB8C\n\
        ldr r3, [sp, #0x48]\n\
        ldr r1, .L08010604 @ =0x00001BD8\n\
        adds r0, r3, r1\n\
        mov r1, sl\n\
        mov r2, sb\n\
        bl __6FarmerPCcRC8GameDate\n\
        ldr r2, [sp, #0x48]\n\
        ldr r3, .L08010608 @ =0x00001C70\n\
        adds r0, r2, r3\n\
        adds r1, r7, #0\n\
        bl __3DogPCc\n\
        ldr r7, [sp, #0x48]\n\
        movs r1, #0xe5\n\
        lsls r1, r1, #5\n\
        adds r0, r7, r1\n\
        bl ItemCollection_Initialize\n\
        ldr r2, .L0801060C @ =0x00001CCC\n\
        adds r1, r7, r2\n\
        movs r4, #0x8d\n\
        lsls r4, r4, #2\n\
        ldrh r2, [r1]\n\
        ldr r3, .L08010610 @ =0xFFFFFC00\n\
        adds r0, r3, #0\n\
        ands r0, r2\n\
        orrs r0, r4\n\
        strh r0, [r1]\n\
        ldrb r4, [r1, #1]\n\
        movs r2, #3\n\
        adds r0, r2, #0\n\
        ands r0, r4\n\
        strb r0, [r1, #1]\n\
        ldrh r4, [r1, #2]\n\
        adds r0, r3, #0\n\
        ands r0, r4\n\
        strh r0, [r1, #2]\n\
        ldrb r0, [r1, #3]\n\
        ands r2, r0\n\
        strb r2, [r1, #3]\n\
        ldrh r0, [r1, #4]\n\
        ands r3, r0\n\
        strh r3, [r1, #4]\n\
        ldr r3, .L08010614 @ =0x00001CD4\n\
        adds r0, r7, r3\n\
        bl func_0809EEE8\n\
        ldr r1, .L08010618 @ =0x0000214C\n\
        adds r0, r7, r1\n\
        bl InitializeSavedScriptEvents\n\
        bl Random_NonZero\n\
        ldr r3, .L0801061C @ =0x000021CC\n\
        adds r2, r7, r3\n\
        str r0, [r2]\n\
        str r5, [r2, #4]\n\
        ldr r1, .L08010620 @ =0x000021E0\n\
        adds r0, r7, r1\n\
        strb r6, [r0]\n\
        adds r3, #0x24\n\
        adds r0, r7, r3\n\
        strb r6, [r0]\n\
        adds r1, #0x20\n\
        adds r0, r7, r1\n\
        strb r6, [r0]\n\
        str r5, [sp, #0x10]\n\
        subs r3, #0x1c\n\
        adds r0, r7, r3\n\
        movs r1, #8\n\
        add r4, sp, #0x14\n\
        ldr r6, .L08010624 @ =0x00002C48\n\
        adds r5, r7, r6\n\
        ldr r3, .L08010628 @ =0x00002C4A\n\
        adds r6, r7, r3\n\
        add r7, sp, #0x18\n\
        mov r3, sp\n\
        adds r3, #0x20\n\
        str r3, [sp, #0x8c]\n\
        adds r3, #8\n\
        str r3, [sp, #0x90]\n\
        adds r3, #8\n\
        str r3, [sp, #0x94]\n\
        adds r3, #8\n\
        str r3, [sp, #0x98]\n\
        adds r3, #8\n\
        str r3, [sp, #0x9c]\n\
        movs r3, #0\n\
        .L080104C8:\n\
        strb r3, [r0]\n\
        subs r1, #1\n\
        adds r0, #1\n\
        cmp r1, #0\n\
        bgt .L080104C8\n\
        movs r0, #0\n\
        str r0, [sp, #0x14]\n\
        adds r0, r2, #0\n\
        adds r0, #0x10\n\
        movs r1, #4\n\
        ldr r2, [r4]\n\
        .L080104DE:\n\
        strb r2, [r0]\n\
        subs r1, #1\n\
        adds r0, #1\n\
        cmp r1, #0\n\
        bgt .L080104DE\n\
        ldr r1, [sp, #0x48]\n\
        ldr r2, .L0801062C @ =0x00002210\n\
        adds r0, r1, r2\n\
        bl SaveProgress_ResetPrimaryFlags\n\
        ldr r3, [sp, #0x48]\n\
        ldr r1, .L08010630 @ =0x00002214\n\
        adds r0, r3, r1\n\
        bl func_0809A8AC\n\
        ldr r3, [sp, #0x48]\n\
        ldr r0, .L08010634 @ =0x00002C1C\n\
        adds r2, r3, r0\n\
        ldrb r0, [r5]\n\
        movs r1, #3\n\
        orrs r0, r1\n\
        strb r0, [r5]\n\
        ldr r0, [r2, #0x2c]\n\
        ldr r1, .L08010638 @ =0xFFF80003\n\
        ands r0, r1\n\
        str r0, [r2, #0x2c]\n\
        ldrb r1, [r6]\n\
        movs r0, #9\n\
        rsbs r0, r0, #0\n\
        ands r0, r1\n\
        movs r1, #0x11\n\
        rsbs r1, r1, #0\n\
        ands r0, r1\n\
        subs r1, #0x10\n\
        ands r0, r1\n\
        subs r1, #0x20\n\
        ands r0, r1\n\
        movs r1, #0x7f\n\
        ands r0, r1\n\
        strb r0, [r6]\n\
        ldr r1, .L0801063C @ =0x00002C4C\n\
        adds r0, r3, r1\n\
        movs r1, #9\n\
        movs r2, #0\n\
        movs r3, #1\n\
        rsbs r3, r3, #0\n\
        .L0801053A:\n\
        strb r2, [r0]\n\
        strh r2, [r0, #2]\n\
        adds r0, #4\n\
        subs r1, #1\n\
        cmp r1, r3\n\
        bne .L0801053A\n\
        ldr r2, [sp, #0x48]\n\
        ldr r3, .L08010640 @ =0x00002C74\n\
        adds r0, r2, r3\n\
        bl Selection_Reset\n\
        ldr r6, [sp, #0x48]\n\
        movs r1, #0xb2\n\
        lsls r1, r1, #6\n\
        adds r0, r6, r1\n\
        bl ResetFishingRecords\n\
        ldr r2, .L08010644 @ =0x00002E58\n\
        adds r0, r6, r2\n\
        bl InitializeMineFloor\n\
        movs r3, #0xd2\n\
        lsls r3, r3, #6\n\
        adds r0, r6, r3\n\
        bl InitCursedToolProgress\n\
        ldr r0, .L08010648 @ =0x00003494\n\
        adds r2, r6, r0\n\
        movs r3, #2\n\
        movs r5, #0x10\n\
        rsbs r5, r5, #0\n\
        movs r4, #1\n\
        rsbs r4, r4, #0\n\
        .L0801057C:\n\
        ldrb r1, [r2]\n\
        adds r0, r5, #0\n\
        ands r0, r1\n\
        strb r0, [r2]\n\
        adds r2, #0x10\n\
        subs r3, #1\n\
        cmp r3, r4\n\
        bne .L0801057C\n\
        ldr r1, [sp, #0x48]\n\
        ldr r2, .L0801064C @ =0x000034C4\n\
        adds r0, r1, r2\n\
        movs r1, #0\n\
        strb r1, [r0]\n\
        ldr r3, [sp, #0x48]\n\
        ldr r6, .L08010650 @ =0x000034C5\n\
        adds r0, r3, r6\n\
        strb r1, [r0]\n\
        ldr r1, .L08010654 @ =0x000034C8\n\
        adds r0, r3, r1\n\
        bl NpcScheduleNoOp\n\
        ldr r2, [sp, #0x48]\n\
        ldr r3, .L08010658 @ =0x000034D8\n\
        adds r0, r2, r3\n\
        bl ResetMapPatchVariants\n\
        ldr r6, [sp, #0x48]\n\
        ldr r1, .L0801065C @ =0x000034DC\n\
        adds r0, r6, r1\n\
        bl func_0809BFE8\n\
        ldr r2, .L08010608 @ =0x00001C70\n\
        adds r0, r6, r2\n\
        movs r1, #0x32\n\
        bl AddAffection__6Animali\n\
        movs r0, #0\n\
        ldr r3, .L08010660 @ =0x000009DC\n\
        adds r6, r6, r3\n\
        mov r8, r6\n\
        str r7, [sp, #0x4c]\n\
        .L080105CE:\n\
        movs r6, #0\n\
        str r6, [sp, #0x50]\n\
        adds r0, #1\n\
        str r0, [sp, #0x80]\n\
        .L080105D6:\n\
        movs r7, #1\n\
        cmp r7, #0\n\
        beq .L08010664\n\
        bl rand\n\
        movs r1, #0x2a\n\
        bl __umodsi3\n\
        adds r6, r0, #0\n\
        bl rand\n\
        movs r1, #0x18\n\
        b .L08010676\n\
        .align 2, 0\n\
        .L080105F0: .4byte 0xFFFC1FFF\n\
        .L080105F4: .4byte 0xFFFFFE03\n\
        .L080105F8: .4byte 0xFFFFFF00\n\
        .L080105FC: .4byte 0xFFFFF81F\n\
        .L08010600: .4byte 0x00001AA8\n\
        .L08010604: .4byte 0x00001BD8\n\
        .L08010608: .4byte 0x00001C70\n\
        .L0801060C: .4byte 0x00001CCC\n\
        .L08010610: .4byte 0xFFFFFC00\n\
        .L08010614: .4byte 0x00001CD4\n\
        .L08010618: .4byte 0x0000214C\n\
        .L0801061C: .4byte 0x000021CC\n\
        .L08010620: .4byte 0x000021E0\n\
        .L08010624: .4byte 0x00002C48\n\
        .L08010628: .4byte 0x00002C4A\n\
        .L0801062C: .4byte 0x00002210\n\
        .L08010630: .4byte 0x00002214\n\
        .L08010634: .4byte 0x00002C1C\n\
        .L08010638: .4byte 0xFFF80003\n\
        .L0801063C: .4byte 0x00002C4C\n\
        .L08010640: .4byte 0x00002C74\n\
        .L08010644: .4byte 0x00002E58\n\
        .L08010648: .4byte 0x00003494\n\
        .L0801064C: .4byte 0x000034C4\n\
        .L08010650: .4byte 0x000034C5\n\
        .L08010654: .4byte 0x000034C8\n\
        .L08010658: .4byte 0x000034D8\n\
        .L0801065C: .4byte 0x000034DC\n\
        .L08010660: .4byte 0x000009DC\n\
        .L08010664:\n\
        bl rand\n\
        movs r1, #0x2b\n\
        bl __umodsi3\n\
        adds r6, r0, #0\n\
        bl rand\n\
        movs r1, #0x19\n\
        .L08010676:\n\
        bl __umodsi3\n\
        adds r7, r0, #0\n\
        movs r1, #0x2b\n\
        adds r0, r7, #0\n\
        muls r0, r1, r0\n\
        mov sb, r0\n\
        adds r0, r6, r0\n\
        lsls r0, r0, #2\n\
        add r0, r8\n\
        mov sl, r0\n\
        bl method_0800A78C__C9FieldPlot\n\
        lsls r0, r0, #0x18\n\
        cmp r0, #0\n\
        bne .L08010730\n\
        movs r2, #1\n\
        cmp r2, #0\n\
        beq .L080106D8\n\
        adds r5, r6, #1\n\
        mov r3, sb\n\
        adds r0, r5, r3\n\
        lsls r0, r0, #2\n\
        add r0, r8\n\
        bl method_0800A78C__C9FieldPlot\n\
        lsls r0, r0, #0x18\n\
        cmp r0, #0\n\
        bne .L08010730\n\
        adds r0, r7, #1\n\
        movs r1, #0x2b\n\
        adds r4, r0, #0\n\
        muls r4, r1, r4\n\
        adds r0, r6, r4\n\
        lsls r0, r0, #2\n\
        add r0, r8\n\
        bl method_0800A78C__C9FieldPlot\n\
        lsls r0, r0, #0x18\n\
        cmp r0, #0\n\
        bne .L08010730\n\
        adds r0, r5, r4\n\
        lsls r0, r0, #2\n\
        add r0, r8\n\
        bl method_0800A78C__C9FieldPlot\n\
        lsls r0, r0, #0x18\n\
        cmp r0, #0\n\
        bne .L08010730\n\
        .L080106D8:\n\
        mov r2, sl\n\
        ldr r0, [r2]\n\
        lsls r0, r0, #0x14\n\
        lsrs r0, r0, #0x1c\n\
        cmp r0, #0\n\
        bne .L08010730\n\
        movs r3, #1\n\
        cmp r3, #0\n\
        beq .L08010726\n\
        adds r2, r6, #1\n\
        mov r1, sb\n\
        adds r0, r2, r1\n\
        lsls r0, r0, #2\n\
        add r0, r8\n\
        ldr r0, [r0]\n\
        lsls r0, r0, #0x14\n\
        lsrs r0, r0, #0x1c\n\
        cmp r0, #0\n\
        bne .L08010730\n\
        adds r0, r7, #1\n\
        movs r3, #0x2b\n\
        adds r1, r0, #0\n\
        muls r1, r3, r1\n\
        adds r0, r6, r1\n\
        lsls r0, r0, #2\n\
        add r0, r8\n\
        ldr r0, [r0]\n\
        lsls r0, r0, #0x14\n\
        lsrs r0, r0, #0x1c\n\
        cmp r0, #0\n\
        bne .L08010730\n\
        adds r0, r2, r1\n\
        lsls r0, r0, #2\n\
        add r0, r8\n\
        ldr r0, [r0]\n\
        lsls r0, r0, #0x14\n\
        lsrs r0, r0, #0x1c\n\
        cmp r0, #0\n\
        bne .L08010730\n\
        .L08010726:\n\
        ldr r0, [sp, #0x4c]\n\
        str r6, [r0]\n\
        str r7, [r0, #4]\n\
        movs r0, #1\n\
        b .L0801073E\n\
        .L08010730:\n\
        ldr r1, [sp, #0x50]\n\
        adds r1, #1\n\
        str r1, [sp, #0x50]\n\
        cmp r1, #0x63\n\
        bhi .L0801073C\n\
        b .L080105D6\n\
        .L0801073C:\n\
        movs r0, #0\n\
        .L0801073E:\n\
        cmp r0, #0\n\
        beq .L080107A2\n\
        ldr r0, [sp, #0x18]\n\
        ldr r2, [sp, #0x4c]\n\
        ldr r1, [r2, #4]\n\
        movs r3, #0x2b\n\
        muls r1, r3, r1\n\
        adds r0, r0, r1\n\
        lsls r0, r0, #2\n\
        add r0, r8\n\
        movs r1, #0x1f\n\
        movs r2, #8\n\
        bl method_0800A134__9FieldPlotii\n\
        ldr r0, [sp, #0x18]\n\
        adds r0, #1\n\
        ldr r6, [sp, #0x4c]\n\
        ldr r1, [r6, #4]\n\
        movs r7, #0x2b\n\
        muls r1, r7, r1\n\
        adds r0, r0, r1\n\
        lsls r0, r0, #2\n\
        add r0, r8\n\
        movs r1, #0x20\n\
        movs r2, #8\n\
        bl method_0800A134__9FieldPlotii\n\
        ldr r0, [sp, #0x18]\n\
        ldr r1, [r6, #4]\n\
        adds r1, #1\n\
        muls r1, r7, r1\n\
        adds r0, r0, r1\n\
        lsls r0, r0, #2\n\
        add r0, r8\n\
        movs r1, #0x21\n\
        movs r2, #8\n\
        bl method_0800A134__9FieldPlotii\n\
        ldr r0, [sp, #0x18]\n\
        adds r0, #1\n\
        ldr r1, [r6, #4]\n\
        adds r1, #1\n\
        muls r1, r7, r1\n\
        adds r0, r0, r1\n\
        lsls r0, r0, #2\n\
        add r0, r8\n\
        movs r1, #0x22\n\
        movs r2, #8\n\
        bl method_0800A134__9FieldPlotii\n\
        .L080107A2:\n\
        ldr r0, [sp, #0x80]\n\
        cmp r0, #9\n\
        bhi .L080107AA\n\
        b .L080105CE\n\
        .L080107AA:\n\
        movs r0, #0\n\
        ldr r1, [sp, #0x48]\n\
        ldr r2, .L080107DC @ =0x000009DC\n\
        adds r1, r1, r2\n\
        mov r8, r1\n\
        ldr r3, [sp, #0x8c]\n\
        str r3, [sp, #0x54]\n\
        .L080107B8:\n\
        movs r6, #0\n\
        str r6, [sp, #0x58]\n\
        adds r0, #1\n\
        str r0, [sp, #0x88]\n\
        .L080107C0:\n\
        movs r7, #1\n\
        cmp r7, #0\n\
        beq .L080107E0\n\
        bl rand\n\
        movs r1, #0x2a\n\
        bl __umodsi3\n\
        adds r6, r0, #0\n\
        bl rand\n\
        movs r1, #0x18\n\
        b .L080107F2\n\
        .align 2, 0\n\
        .L080107DC: .4byte 0x000009DC\n\
        .L080107E0:\n\
        bl rand\n\
        movs r1, #0x2b\n\
        bl __umodsi3\n\
        adds r6, r0, #0\n\
        bl rand\n\
        movs r1, #0x19\n\
        .L080107F2:\n\
        bl __umodsi3\n\
        adds r7, r0, #0\n\
        movs r1, #0x2b\n\
        adds r0, r7, #0\n\
        muls r0, r1, r0\n\
        mov sb, r0\n\
        adds r0, r6, r0\n\
        lsls r0, r0, #2\n\
        add r0, r8\n\
        mov sl, r0\n\
        bl method_0800A78C__C9FieldPlot\n\
        lsls r0, r0, #0x18\n\
        cmp r0, #0\n\
        bne .L080108AC\n\
        movs r2, #1\n\
        cmp r2, #0\n\
        beq .L08010854\n\
        adds r5, r6, #1\n\
        mov r3, sb\n\
        adds r0, r5, r3\n\
        lsls r0, r0, #2\n\
        add r0, r8\n\
        bl method_0800A78C__C9FieldPlot\n\
        lsls r0, r0, #0x18\n\
        cmp r0, #0\n\
        bne .L080108AC\n\
        adds r0, r7, #1\n\
        movs r1, #0x2b\n\
        adds r4, r0, #0\n\
        muls r4, r1, r4\n\
        adds r0, r6, r4\n\
        lsls r0, r0, #2\n\
        add r0, r8\n\
        bl method_0800A78C__C9FieldPlot\n\
        lsls r0, r0, #0x18\n\
        cmp r0, #0\n\
        bne .L080108AC\n\
        adds r0, r5, r4\n\
        lsls r0, r0, #2\n\
        add r0, r8\n\
        bl method_0800A78C__C9FieldPlot\n\
        lsls r0, r0, #0x18\n\
        cmp r0, #0\n\
        bne .L080108AC\n\
        .L08010854:\n\
        mov r2, sl\n\
        ldr r0, [r2]\n\
        lsls r0, r0, #0x14\n\
        lsrs r0, r0, #0x1c\n\
        cmp r0, #0\n\
        bne .L080108AC\n\
        movs r3, #1\n\
        cmp r3, #0\n\
        beq .L080108A2\n\
        adds r2, r6, #1\n\
        mov r1, sb\n\
        adds r0, r2, r1\n\
        lsls r0, r0, #2\n\
        add r0, r8\n\
        ldr r0, [r0]\n\
        lsls r0, r0, #0x14\n\
        lsrs r0, r0, #0x1c\n\
        cmp r0, #0\n\
        bne .L080108AC\n\
        adds r0, r7, #1\n\
        movs r3, #0x2b\n\
        adds r1, r0, #0\n\
        muls r1, r3, r1\n\
        adds r0, r6, r1\n\
        lsls r0, r0, #2\n\
        add r0, r8\n\
        ldr r0, [r0]\n\
        lsls r0, r0, #0x14\n\
        lsrs r0, r0, #0x1c\n\
        cmp r0, #0\n\
        bne .L080108AC\n\
        adds r0, r2, r1\n\
        lsls r0, r0, #2\n\
        add r0, r8\n\
        ldr r0, [r0]\n\
        lsls r0, r0, #0x14\n\
        lsrs r0, r0, #0x1c\n\
        cmp r0, #0\n\
        bne .L080108AC\n\
        .L080108A2:\n\
        ldr r0, [sp, #0x54]\n\
        str r6, [r0]\n\
        str r7, [r0, #4]\n\
        movs r0, #1\n\
        b .L080108B8\n\
        .L080108AC:\n\
        ldr r1, [sp, #0x58]\n\
        adds r1, #1\n\
        str r1, [sp, #0x58]\n\
        cmp r1, #0x63\n\
        bls .L080107C0\n\
        movs r0, #0\n\
        .L080108B8:\n\
        cmp r0, #0\n\
        beq .L0801091C\n\
        ldr r0, [sp, #0x20]\n\
        ldr r2, [sp, #0x54]\n\
        ldr r1, [r2, #4]\n\
        movs r3, #0x2b\n\
        muls r1, r3, r1\n\
        adds r0, r0, r1\n\
        lsls r0, r0, #2\n\
        add r0, r8\n\
        movs r1, #0x23\n\
        movs r2, #8\n\
        bl method_0800A134__9FieldPlotii\n\
        ldr r0, [sp, #0x20]\n\
        adds r0, #1\n\
        ldr r6, [sp, #0x54]\n\
        ldr r1, [r6, #4]\n\
        movs r7, #0x2b\n\
        muls r1, r7, r1\n\
        adds r0, r0, r1\n\
        lsls r0, r0, #2\n\
        add r0, r8\n\
        movs r1, #0x24\n\
        movs r2, #8\n\
        bl method_0800A134__9FieldPlotii\n\
        ldr r0, [sp, #0x20]\n\
        ldr r1, [r6, #4]\n\
        adds r1, #1\n\
        muls r1, r7, r1\n\
        adds r0, r0, r1\n\
        lsls r0, r0, #2\n\
        add r0, r8\n\
        movs r1, #0x25\n\
        movs r2, #8\n\
        bl method_0800A134__9FieldPlotii\n\
        ldr r0, [sp, #0x20]\n\
        adds r0, #1\n\
        ldr r1, [r6, #4]\n\
        adds r1, #1\n\
        muls r1, r7, r1\n\
        adds r0, r0, r1\n\
        lsls r0, r0, #2\n\
        add r0, r8\n\
        movs r1, #0x26\n\
        movs r2, #8\n\
        bl method_0800A134__9FieldPlotii\n\
        .L0801091C:\n\
        ldr r0, [sp, #0x88]\n\
        cmp r0, #4\n\
        bhi .L08010924\n\
        b .L080107B8\n\
        .L08010924:\n\
        movs r0, #0\n\
        ldr r1, [sp, #0x48]\n\
        ldr r2, .L08010954 @ =0x000009DC\n\
        adds r1, r1, r2\n\
        mov r8, r1\n\
        ldr r3, [sp, #0x90]\n\
        str r3, [sp, #0x5c]\n\
        .L08010932:\n\
        movs r6, #0\n\
        str r6, [sp, #0x60]\n\
        adds r0, #1\n\
        str r0, [sp, #0xa4]\n\
        .L0801093A:\n\
        movs r7, #1\n\
        cmp r7, #0\n\
        beq .L08010958\n\
        bl rand\n\
        movs r1, #0x2a\n\
        bl __umodsi3\n\
        adds r6, r0, #0\n\
        bl rand\n\
        movs r1, #0x18\n\
        b .L0801096A\n\
        .align 2, 0\n\
        .L08010954: .4byte 0x000009DC\n\
        .L08010958:\n\
        bl rand\n\
        movs r1, #0x2b\n\
        bl __umodsi3\n\
        adds r6, r0, #0\n\
        bl rand\n\
        movs r1, #0x19\n\
        .L0801096A:\n\
        bl __umodsi3\n\
        adds r7, r0, #0\n\
        movs r1, #0x2b\n\
        adds r0, r7, #0\n\
        muls r0, r1, r0\n\
        mov sb, r0\n\
        adds r0, r6, r0\n\
        lsls r0, r0, #2\n\
        add r0, r8\n\
        mov sl, r0\n\
        bl method_0800A78C__C9FieldPlot\n\
        lsls r0, r0, #0x18\n\
        cmp r0, #0\n\
        bne .L08010A24\n\
        movs r2, #1\n\
        cmp r2, #0\n\
        beq .L080109CC\n\
        adds r5, r6, #1\n\
        mov r3, sb\n\
        adds r0, r5, r3\n\
        lsls r0, r0, #2\n\
        add r0, r8\n\
        bl method_0800A78C__C9FieldPlot\n\
        lsls r0, r0, #0x18\n\
        cmp r0, #0\n\
        bne .L08010A24\n\
        adds r0, r7, #1\n\
        movs r1, #0x2b\n\
        adds r4, r0, #0\n\
        muls r4, r1, r4\n\
        adds r0, r6, r4\n\
        lsls r0, r0, #2\n\
        add r0, r8\n\
        bl method_0800A78C__C9FieldPlot\n\
        lsls r0, r0, #0x18\n\
        cmp r0, #0\n\
        bne .L08010A24\n\
        adds r0, r5, r4\n\
        lsls r0, r0, #2\n\
        add r0, r8\n\
        bl method_0800A78C__C9FieldPlot\n\
        lsls r0, r0, #0x18\n\
        cmp r0, #0\n\
        bne .L08010A24\n\
        .L080109CC:\n\
        mov r2, sl\n\
        ldr r0, [r2]\n\
        lsls r0, r0, #0x14\n\
        lsrs r0, r0, #0x1c\n\
        cmp r0, #0\n\
        bne .L08010A24\n\
        movs r3, #1\n\
        cmp r3, #0\n\
        beq .L08010A1A\n\
        adds r2, r6, #1\n\
        mov r1, sb\n\
        adds r0, r2, r1\n\
        lsls r0, r0, #2\n\
        add r0, r8\n\
        ldr r0, [r0]\n\
        lsls r0, r0, #0x14\n\
        lsrs r0, r0, #0x1c\n\
        cmp r0, #0\n\
        bne .L08010A24\n\
        adds r0, r7, #1\n\
        movs r3, #0x2b\n\
        adds r1, r0, #0\n\
        muls r1, r3, r1\n\
        adds r0, r6, r1\n\
        lsls r0, r0, #2\n\
        add r0, r8\n\
        ldr r0, [r0]\n\
        lsls r0, r0, #0x14\n\
        lsrs r0, r0, #0x1c\n\
        cmp r0, #0\n\
        bne .L08010A24\n\
        adds r0, r2, r1\n\
        lsls r0, r0, #2\n\
        add r0, r8\n\
        ldr r0, [r0]\n\
        lsls r0, r0, #0x14\n\
        lsrs r0, r0, #0x1c\n\
        cmp r0, #0\n\
        bne .L08010A24\n\
        .L08010A1A:\n\
        ldr r0, [sp, #0x5c]\n\
        str r6, [r0]\n\
        str r7, [r0, #4]\n\
        movs r0, #1\n\
        b .L08010A30\n\
        .L08010A24:\n\
        ldr r1, [sp, #0x60]\n\
        adds r1, #1\n\
        str r1, [sp, #0x60]\n\
        cmp r1, #0x63\n\
        bls .L0801093A\n\
        movs r0, #0\n\
        .L08010A30:\n\
        cmp r0, #0\n\
        beq .L08010A94\n\
        ldr r0, [sp, #0x28]\n\
        ldr r2, [sp, #0x5c]\n\
        ldr r1, [r2, #4]\n\
        movs r3, #0x2b\n\
        muls r1, r3, r1\n\
        adds r0, r0, r1\n\
        lsls r0, r0, #2\n\
        add r0, r8\n\
        movs r1, #0x1b\n\
        movs r2, #8\n\
        bl method_0800A134__9FieldPlotii\n\
        ldr r0, [sp, #0x28]\n\
        adds r0, #1\n\
        ldr r6, [sp, #0x5c]\n\
        ldr r1, [r6, #4]\n\
        movs r7, #0x2b\n\
        muls r1, r7, r1\n\
        adds r0, r0, r1\n\
        lsls r0, r0, #2\n\
        add r0, r8\n\
        movs r1, #0x1c\n\
        movs r2, #8\n\
        bl method_0800A134__9FieldPlotii\n\
        ldr r0, [sp, #0x28]\n\
        ldr r1, [r6, #4]\n\
        adds r1, #1\n\
        muls r1, r7, r1\n\
        adds r0, r0, r1\n\
        lsls r0, r0, #2\n\
        add r0, r8\n\
        movs r1, #0x1d\n\
        movs r2, #8\n\
        bl method_0800A134__9FieldPlotii\n\
        ldr r0, [sp, #0x28]\n\
        adds r0, #1\n\
        ldr r1, [r6, #4]\n\
        adds r1, #1\n\
        muls r1, r7, r1\n\
        adds r0, r0, r1\n\
        lsls r0, r0, #2\n\
        add r0, r8\n\
        movs r1, #0x1e\n\
        movs r2, #8\n\
        bl method_0800A134__9FieldPlotii\n\
        .L08010A94:\n\
        ldr r0, [sp, #0xa4]\n\
        cmp r0, #9\n\
        bhi .L08010A9C\n\
        b .L08010932\n\
        .L08010A9C:\n\
        movs r1, #0\n\
        ldr r0, [sp, #0x48]\n\
        ldr r2, .L08010ACC @ =0x000009DC\n\
        adds r0, r0, r2\n\
        mov r8, r0\n\
        ldr r3, [sp, #0x94]\n\
        str r3, [sp, #0x64]\n\
        .L08010AAA:\n\
        movs r6, #0\n\
        str r6, [sp, #0x68]\n\
        adds r1, #1\n\
        str r1, [sp, #0x7c]\n\
        .L08010AB2:\n\
        movs r7, #0\n\
        cmp r7, #0\n\
        beq .L08010AD0\n\
        bl rand\n\
        movs r1, #0x2a\n\
        bl __umodsi3\n\
        adds r6, r0, #0\n\
        bl rand\n\
        movs r1, #0x18\n\
        b .L08010AE2\n\
        .align 2, 0\n\
        .L08010ACC: .4byte 0x000009DC\n\
        .L08010AD0:\n\
        bl rand\n\
        movs r1, #0x2b\n\
        bl __umodsi3\n\
        adds r6, r0, #0\n\
        bl rand\n\
        movs r1, #0x19\n\
        .L08010AE2:\n\
        bl __umodsi3\n\
        adds r7, r0, #0\n\
        movs r1, #0x2b\n\
        adds r0, r7, #0\n\
        muls r0, r1, r0\n\
        mov sb, r0\n\
        adds r0, r6, r0\n\
        lsls r0, r0, #2\n\
        add r0, r8\n\
        mov sl, r0\n\
        bl method_0800A78C__C9FieldPlot\n\
        lsls r0, r0, #0x18\n\
        cmp r0, #0\n\
        bne .L08010B9C\n\
        movs r2, #0\n\
        cmp r2, #0\n\
        beq .L08010B44\n\
        adds r5, r6, #1\n\
        mov r3, sb\n\
        adds r0, r5, r3\n\
        lsls r0, r0, #2\n\
        add r0, r8\n\
        bl method_0800A78C__C9FieldPlot\n\
        lsls r0, r0, #0x18\n\
        cmp r0, #0\n\
        bne .L08010B9C\n\
        adds r0, r7, #1\n\
        movs r1, #0x2b\n\
        adds r4, r0, #0\n\
        muls r4, r1, r4\n\
        adds r0, r6, r4\n\
        lsls r0, r0, #2\n\
        add r0, r8\n\
        bl method_0800A78C__C9FieldPlot\n\
        lsls r0, r0, #0x18\n\
        cmp r0, #0\n\
        bne .L08010B9C\n\
        adds r0, r5, r4\n\
        lsls r0, r0, #2\n\
        add r0, r8\n\
        bl method_0800A78C__C9FieldPlot\n\
        lsls r0, r0, #0x18\n\
        cmp r0, #0\n\
        bne .L08010B9C\n\
        .L08010B44:\n\
        mov r2, sl\n\
        ldr r0, [r2]\n\
        lsls r0, r0, #0x14\n\
        lsrs r0, r0, #0x1c\n\
        cmp r0, #0\n\
        bne .L08010B9C\n\
        movs r3, #0\n\
        cmp r3, #0\n\
        beq .L08010B92\n\
        adds r2, r6, #1\n\
        mov r1, sb\n\
        adds r0, r2, r1\n\
        lsls r0, r0, #2\n\
        add r0, r8\n\
        ldr r0, [r0]\n\
        lsls r0, r0, #0x14\n\
        lsrs r0, r0, #0x1c\n\
        cmp r0, #0\n\
        bne .L08010B9C\n\
        adds r0, r7, #1\n\
        movs r3, #0x2b\n\
        adds r1, r0, #0\n\
        muls r1, r3, r1\n\
        adds r0, r6, r1\n\
        lsls r0, r0, #2\n\
        add r0, r8\n\
        ldr r0, [r0]\n\
        lsls r0, r0, #0x14\n\
        lsrs r0, r0, #0x1c\n\
        cmp r0, #0\n\
        bne .L08010B9C\n\
        adds r0, r2, r1\n\
        lsls r0, r0, #2\n\
        add r0, r8\n\
        ldr r0, [r0]\n\
        lsls r0, r0, #0x14\n\
        lsrs r0, r0, #0x1c\n\
        cmp r0, #0\n\
        bne .L08010B9C\n\
        .L08010B92:\n\
        ldr r0, [sp, #0x64]\n\
        str r6, [r0]\n\
        str r7, [r0, #4]\n\
        movs r0, #1\n\
        b .L08010BA8\n\
        .L08010B9C:\n\
        ldr r1, [sp, #0x68]\n\
        adds r1, #1\n\
        str r1, [sp, #0x68]\n\
        cmp r1, #0x63\n\
        bls .L08010AB2\n\
        movs r0, #0\n\
        .L08010BA8:\n\
        cmp r0, #0\n\
        beq .L08010BC4\n\
        ldr r0, [sp, #0x30]\n\
        ldr r3, [sp, #0x94]\n\
        ldr r2, [r3, #4]\n\
        movs r1, #0x2b\n\
        muls r1, r2, r1\n\
        adds r0, r0, r1\n\
        lsls r0, r0, #2\n\
        add r0, r8\n\
        movs r1, #0x15\n\
        movs r2, #8\n\
        bl method_0800A134__9FieldPlotii\n\
        .L08010BC4:\n\
        ldr r1, [sp, #0x7c]\n\
        ldr r0, .L08010C00 @ =0x0000012B\n\
        cmp r1, r0\n\
        bhi .L08010BCE\n\
        b .L08010AAA\n\
        .L08010BCE:\n\
        movs r0, #0\n\
        ldr r6, [sp, #0x48]\n\
        ldr r7, .L08010C04 @ =0x000009DC\n\
        adds r6, r6, r7\n\
        mov r8, r6\n\
        ldr r1, [sp, #0x98]\n\
        str r1, [sp, #0x6c]\n\
        .L08010BDC:\n\
        movs r2, #0\n\
        str r2, [sp, #0x70]\n\
        adds r0, #1\n\
        str r0, [sp, #0x84]\n\
        .L08010BE4:\n\
        movs r3, #0\n\
        cmp r3, #0\n\
        beq .L08010C08\n\
        bl rand\n\
        movs r1, #0x2a\n\
        bl __umodsi3\n\
        adds r6, r0, #0\n\
        bl rand\n\
        movs r1, #0x18\n\
        b .L08010C1A\n\
        .align 2, 0\n\
        .L08010C00: .4byte 0x0000012B\n\
        .L08010C04: .4byte 0x000009DC\n\
        .L08010C08:\n\
        bl rand\n\
        movs r1, #0x2b\n\
        bl __umodsi3\n\
        adds r6, r0, #0\n\
        bl rand\n\
        movs r1, #0x19\n\
        .L08010C1A:\n\
        bl __umodsi3\n\
        adds r7, r0, #0\n\
        movs r1, #0x2b\n\
        adds r0, r7, #0\n\
        muls r0, r1, r0\n\
        mov sb, r0\n\
        adds r0, r6, r0\n\
        lsls r0, r0, #2\n\
        add r0, r8\n\
        mov sl, r0\n\
        bl method_0800A78C__C9FieldPlot\n\
        lsls r0, r0, #0x18\n\
        cmp r0, #0\n\
        bne .L08010CD4\n\
        movs r2, #0\n\
        cmp r2, #0\n\
        beq .L08010C7C\n\
        adds r5, r6, #1\n\
        mov r3, sb\n\
        adds r0, r5, r3\n\
        lsls r0, r0, #2\n\
        add r0, r8\n\
        bl method_0800A78C__C9FieldPlot\n\
        lsls r0, r0, #0x18\n\
        cmp r0, #0\n\
        bne .L08010CD4\n\
        adds r0, r7, #1\n\
        movs r1, #0x2b\n\
        adds r4, r0, #0\n\
        muls r4, r1, r4\n\
        adds r0, r6, r4\n\
        lsls r0, r0, #2\n\
        add r0, r8\n\
        bl method_0800A78C__C9FieldPlot\n\
        lsls r0, r0, #0x18\n\
        cmp r0, #0\n\
        bne .L08010CD4\n\
        adds r0, r5, r4\n\
        lsls r0, r0, #2\n\
        add r0, r8\n\
        bl method_0800A78C__C9FieldPlot\n\
        lsls r0, r0, #0x18\n\
        cmp r0, #0\n\
        bne .L08010CD4\n\
        .L08010C7C:\n\
        mov r2, sl\n\
        ldr r0, [r2]\n\
        lsls r0, r0, #0x14\n\
        lsrs r0, r0, #0x1c\n\
        cmp r0, #0\n\
        bne .L08010CD4\n\
        movs r3, #0\n\
        cmp r3, #0\n\
        beq .L08010CCA\n\
        adds r2, r6, #1\n\
        mov r1, sb\n\
        adds r0, r2, r1\n\
        lsls r0, r0, #2\n\
        add r0, r8\n\
        ldr r0, [r0]\n\
        lsls r0, r0, #0x14\n\
        lsrs r0, r0, #0x1c\n\
        cmp r0, #0\n\
        bne .L08010CD4\n\
        adds r0, r7, #1\n\
        movs r3, #0x2b\n\
        adds r1, r0, #0\n\
        muls r1, r3, r1\n\
        adds r0, r6, r1\n\
        lsls r0, r0, #2\n\
        add r0, r8\n\
        ldr r0, [r0]\n\
        lsls r0, r0, #0x14\n\
        lsrs r0, r0, #0x1c\n\
        cmp r0, #0\n\
        bne .L08010CD4\n\
        adds r0, r2, r1\n\
        lsls r0, r0, #2\n\
        add r0, r8\n\
        ldr r0, [r0]\n\
        lsls r0, r0, #0x14\n\
        lsrs r0, r0, #0x1c\n\
        cmp r0, #0\n\
        bne .L08010CD4\n\
        .L08010CCA:\n\
        ldr r0, [sp, #0x6c]\n\
        str r6, [r0]\n\
        str r7, [r0, #4]\n\
        movs r0, #1\n\
        b .L08010CE0\n\
        .L08010CD4:\n\
        ldr r1, [sp, #0x70]\n\
        adds r1, #1\n\
        str r1, [sp, #0x70]\n\
        cmp r1, #0x63\n\
        bls .L08010BE4\n\
        movs r0, #0\n\
        .L08010CE0:\n\
        cmp r0, #0\n\
        beq .L08010CFC\n\
        ldr r0, [sp, #0x38]\n\
        ldr r3, [sp, #0x98]\n\
        ldr r2, [r3, #4]\n\
        movs r1, #0x2b\n\
        muls r1, r2, r1\n\
        adds r0, r0, r1\n\
        lsls r0, r0, #2\n\
        add r0, r8\n\
        movs r1, #0x16\n\
        movs r2, #8\n\
        bl method_0800A134__9FieldPlotii\n\
        .L08010CFC:\n\
        ldr r0, [sp, #0x84]\n\
        cmp r0, #0x31\n\
        bhi .L08010D04\n\
        b .L08010BDC\n\
        .L08010D04:\n\
        movs r0, #0\n\
        ldr r6, [sp, #0x48]\n\
        ldr r7, .L08010D34 @ =0x000009DC\n\
        adds r6, r6, r7\n\
        mov r8, r6\n\
        ldr r1, [sp, #0x9c]\n\
        str r1, [sp, #0x74]\n\
        .L08010D12:\n\
        movs r2, #0\n\
        str r2, [sp, #0x78]\n\
        adds r0, #1\n\
        str r0, [sp, #0xa0]\n\
        .L08010D1A:\n\
        movs r3, #0\n\
        cmp r3, #0\n\
        beq .L08010D38\n\
        bl rand\n\
        movs r1, #0x2a\n\
        bl __umodsi3\n\
        adds r6, r0, #0\n\
        bl rand\n\
        movs r1, #0x18\n\
        b .L08010D4A\n\
        .align 2, 0\n\
        .L08010D34: .4byte 0x000009DC\n\
        .L08010D38:\n\
        bl rand\n\
        movs r1, #0x2b\n\
        bl __umodsi3\n\
        adds r6, r0, #0\n\
        bl rand\n\
        movs r1, #0x19\n\
        .L08010D4A:\n\
        bl __umodsi3\n\
        adds r7, r0, #0\n\
        movs r1, #0x2b\n\
        adds r0, r7, #0\n\
        muls r0, r1, r0\n\
        mov sb, r0\n\
        adds r0, r6, r0\n\
        lsls r0, r0, #2\n\
        add r0, r8\n\
        mov sl, r0\n\
        bl method_0800A78C__C9FieldPlot\n\
        lsls r0, r0, #0x18\n\
        cmp r0, #0\n\
        bne .L08010E04\n\
        movs r2, #0\n\
        cmp r2, #0\n\
        beq .L08010DAC\n\
        adds r5, r6, #1\n\
        mov r3, sb\n\
        adds r0, r5, r3\n\
        lsls r0, r0, #2\n\
        add r0, r8\n\
        bl method_0800A78C__C9FieldPlot\n\
        lsls r0, r0, #0x18\n\
        cmp r0, #0\n\
        bne .L08010E04\n\
        adds r0, r7, #1\n\
        movs r1, #0x2b\n\
        adds r4, r0, #0\n\
        muls r4, r1, r4\n\
        adds r0, r6, r4\n\
        lsls r0, r0, #2\n\
        add r0, r8\n\
        bl method_0800A78C__C9FieldPlot\n\
        lsls r0, r0, #0x18\n\
        cmp r0, #0\n\
        bne .L08010E04\n\
        adds r0, r5, r4\n\
        lsls r0, r0, #2\n\
        add r0, r8\n\
        bl method_0800A78C__C9FieldPlot\n\
        lsls r0, r0, #0x18\n\
        cmp r0, #0\n\
        bne .L08010E04\n\
        .L08010DAC:\n\
        mov r2, sl\n\
        ldr r0, [r2]\n\
        lsls r0, r0, #0x14\n\
        lsrs r0, r0, #0x1c\n\
        cmp r0, #0\n\
        bne .L08010E04\n\
        movs r3, #0\n\
        cmp r3, #0\n\
        beq .L08010DFA\n\
        adds r2, r6, #1\n\
        mov r1, sb\n\
        adds r0, r2, r1\n\
        lsls r0, r0, #2\n\
        add r0, r8\n\
        ldr r0, [r0]\n\
        lsls r0, r0, #0x14\n\
        lsrs r0, r0, #0x1c\n\
        cmp r0, #0\n\
        bne .L08010E04\n\
        adds r0, r7, #1\n\
        movs r3, #0x2b\n\
        adds r1, r0, #0\n\
        muls r1, r3, r1\n\
        adds r0, r6, r1\n\
        lsls r0, r0, #2\n\
        add r0, r8\n\
        ldr r0, [r0]\n\
        lsls r0, r0, #0x14\n\
        lsrs r0, r0, #0x1c\n\
        cmp r0, #0\n\
        bne .L08010E04\n\
        adds r0, r2, r1\n\
        lsls r0, r0, #2\n\
        add r0, r8\n\
        ldr r0, [r0]\n\
        lsls r0, r0, #0x14\n\
        lsrs r0, r0, #0x1c\n\
        cmp r0, #0\n\
        bne .L08010E04\n\
        .L08010DFA:\n\
        ldr r0, [sp, #0x74]\n\
        str r6, [r0]\n\
        str r7, [r0, #4]\n\
        movs r0, #1\n\
        b .L08010E10\n\
        .L08010E04:\n\
        ldr r1, [sp, #0x78]\n\
        adds r1, #1\n\
        str r1, [sp, #0x78]\n\
        cmp r1, #0x63\n\
        bls .L08010D1A\n\
        movs r0, #0\n\
        .L08010E10:\n\
        cmp r0, #0\n\
        beq .L08010E2C\n\
        ldr r0, [sp, #0x40]\n\
        ldr r3, [sp, #0x9c]\n\
        ldr r2, [r3, #4]\n\
        movs r1, #0x2b\n\
        muls r1, r2, r1\n\
        adds r0, r0, r1\n\
        lsls r0, r0, #2\n\
        add r0, r8\n\
        movs r1, #0x17\n\
        movs r2, #8\n\
        bl method_0800A134__9FieldPlotii\n\
        .L08010E2C:\n\
        ldr r0, [sp, #0xa0]\n\
        cmp r0, #0x31\n\
        bhi .L08010E34\n\
        b .L08010D12\n\
        .L08010E34:\n\
        ldr r0, [sp, #0x48]\n\
        add sp, #0xa8\n\
        pop {r3, r4, r5}\n\
        mov r8, r3\n\
        mov sb, r4\n\
        mov sl, r5\n\
        pop {r4, r5, r6, r7}\n\
        pop {r1}\n\
        bx r1\n\
        .align 2, 0");
}

#endif

// 0x08010F54
#if defined(NONMATCHING) && NONMATCHING != 0

struct SaveDataDayWeatherEntry
{
    u32 season : 2;
    u32 unused : 1;
    u32 day : 5;
};

extern SaveDataDayWeatherEntry gUnk_080F0566[];

EC void DayUpdate__4FarmiRC8GameDate(void * farm, u32 previousWeather, void * date);
EC u32 GetRosterProposalCandidate(void * roster);
EC void * GetNpcScheduleContext(void * roster);
EC u32 GetRivalEventCount__C12Bachelorette(void * bachelorette);
EC u32 GetDaysSinceRivalEvent__C12Bachelorette(void * bachelorette);
EC void method_0800AB08__9FieldPlot6Season(void * plot, u32 season);
EC void DayUpdate__3Dog(void * dog);
EC void Selection_TickDelay(GameStateSelection & selection);
EC void func_080A0B18(void * roster, u32 * weather, void * events, void * farmer);
EC void ResetAllNpcDailySchedules(void * roster, void * save);
EC u32 IsConstructionComplete(void * construction);
EC u32 GetConstructionJob(void * construction);
EC void ClearNpcTimedEvent(void * construction);
EC void UpdateNpcConstructionLocation(void * construction);
EC u32 IsNpcMilestoneEventReady(void * milestone);
EC u32 GetNpcMilestoneEventId(void * milestone);
EC u32 GetUpgradeLevel__C9FarmHouse(void * farmhouse);
EC void UpgradeHouseLevel__9FarmHouse(void * farmhouse);
EC void AddBathroom__9FarmHouse(void * farmhouse);
EC void Upgrade__4Coop(void * coop);
EC void Upgrade__4Barn(void * barn);
EC void SaveProgress_SetFlagB(GameStateHeader & header);
EC void SetWindowStyle__9FarmHouseUi(void * farmhouse, u32 style);
EC void SetMailboxStyle__9FarmHouseUi(void * farmhouse, u32 style);
EC void SetDoghouseStyle__9FarmHouseUi(void * farmhouse, u32 style);
EC u32 method_0800C5C4__C4Coop(void * coop);
EC void method_0800C888__4Coop(void * coop);
EC u32 method_0800CF00__C4Barn(void * barn);
EC void method_0800D3A0__4Barn(void * barn);
EC u32 method_0800CF08__C4Barn(void * barn);
EC void method_0800D3B8__4Barn(void * barn);
EC void func_0809AE6C(void * seasons);
EC void func_0809ADA8(void * seasons);
EC void InitializeMapAvailability(void * availability);
EC void func_0809C0D4(void * area);

EC void SECTION(".text.game_state_08010F54") SaveData_RunDayUpdate(u8 * save)
{
    save[0] &= ~0x11;
    reinterpret_cast<u32 *>(save)[2] = reinterpret_cast<u32 *>(save)[3];
    u8 & date = save[0x11];
    u32 season = date & 3;
    u32 day = (date >> 3) & 0x1F;
    u32 nextSeason = season;
    u32 nextDay = day + 1;
    if (day + 1 == 0x1F)
    {
        nextSeason = (season + 1) & 3;
        nextDay = 1;
    }
    bool forcedStorm = false;
    for (u32 i = 0; i <= 0x18; ++i)
    {
        if (gUnk_080F0566[i].season == nextSeason && gUnk_080F0566[i].day == nextDay)
            forcedStorm = true;
    }
    void * roster = save + 0x1CD4;
    if (GetRosterProposalCandidate(roster) == 0)
    {
        u8 * context = reinterpret_cast<u8 *>(GetNpcScheduleContext(roster));
        u32 thisWeek = ((save[0x10] >> 3) * 7) + (save[0x10] & 7);
        u32 otherWeek = ((context[0] >> 3) * 7) + (context[0] & 7);
        if (thisWeek == otherWeek && (context[1] & 3) == nextSeason &&
            ((context[1] >> 3) & 0x1F) + 1 == nextDay)
            forcedStorm = true;
    }
    static u32 const bachelorette_offsets[5] = {0x1D6C, 0x1E28, 0x1EB8, 0x1EE4, 0x1F38};
    for (u32 i = 0; i < 5; ++i)
    {
        void * bachelorette = save + bachelorette_offsets[i];
        if (GetRivalEventCount__C12Bachelorette(bachelorette) == 4 &&
            GetDaysSinceRivalEvent__C12Bachelorette(bachelorette) == 5)
            forcedStorm = true;
    }
    if (forcedStorm)
    {
        reinterpret_cast<u32 *>(save)[3] = 0;
    }
    else
    {
        u32 roll = (rand() >> 2) & 0xFF;
        u32 weather = 0;
        switch (season)
        {
            case 0: weather = roll > 0xB3; break;
            case 1: if (roll > 0xE5) weather = roll - 0xE6 <= 0xC ? 1 : 3; break;
            case 2: weather = roll > 0xCD; break;
            case 3: if (roll > 0x7F) weather = roll - 0x80 <= 0x65 ? 2 : 4; break;
        }
        reinterpret_cast<u32 *>(save)[3] = weather;
    }
    DayUpdate__4FarmiRC8GameDate(save + 0x14, reinterpret_cast<u32 *>(save)[2], save + 0x11);
    if (day == 0)
    {
        for (u8 * plot = save + 0x9DC; plot < save + 0x1AA8; plot += 4)
            method_0800AB08__9FieldPlot6Season(plot, nextSeason);
    }
    void * farmer = save + 0x1BD8;
    func_0800EE60(*reinterpret_cast<Farmer *>(farmer));
    DayUpdate__3Dog(save + 0x1C70);
    Selection_TickDelay(*reinterpret_cast<GameStateSelection *>(save + 0x2C74));
    func_080A0B18(roster, reinterpret_cast<u32 *>(save) + 2, save + 0x214C, farmer);
    ResetAllNpcDailySchedules(roster, save);
    void * construction = save + 0x1F64;
    if (IsConstructionComplete(construction))
    {
        void * farmhouse = save + 0x1F4;
        switch (GetConstructionJob(construction))
        {
            case 0: break;
            case 1:
                if (GetUpgradeLevel__C9FarmHouse(farmhouse) <= 1)
                    UpgradeHouseLevel__9FarmHouse(farmhouse);
                else
                    AddBathroom__9FarmHouse(farmhouse);
                break;
            case 2: Upgrade__4Coop(save + 0x410); break;
            case 3: Upgrade__4Barn(save + 0x5F0); break;
            case 4: SaveProgress_SetFlagB(*reinterpret_cast<GameStateHeader *>(save)); break;
            case 5: SetWindowStyle__9FarmHouseUi(farmhouse, 0); break;
            case 6: SetWindowStyle__9FarmHouseUi(farmhouse, 1); break;
            case 7: SetWindowStyle__9FarmHouseUi(farmhouse, 2); break;
            case 8: SetMailboxStyle__9FarmHouseUi(farmhouse, 0); break;
            case 9: SetMailboxStyle__9FarmHouseUi(farmhouse, 1); break;
            case 10: SetMailboxStyle__9FarmHouseUi(farmhouse, 2); break;
            case 11: SetDoghouseStyle__9FarmHouseUi(farmhouse, 0); break;
            case 12: SetDoghouseStyle__9FarmHouseUi(farmhouse, 1); break;
            case 13: SetDoghouseStyle__9FarmHouseUi(farmhouse, 2); break;
        }
        ClearNpcTimedEvent(construction);
    }
    else
    {
        UpdateNpcConstructionLocation(construction);
    }
    void * milestone = save + 0x1DAC;
    if (IsNpcMilestoneEventReady(milestone))
    {
        void * coop = save + 0x410;
        void * barn = save + 0x5F0;
        switch (GetNpcMilestoneEventId(milestone))
        {
            case 0x23: if (!method_0800C5C4__C4Coop(coop)) method_0800C888__4Coop(coop); break;
            case 0x24: if (!method_0800CF00__C4Barn(barn)) method_0800D3A0__4Barn(barn); break;
            case 0x25: if (!method_0800CF08__C4Barn(barn)) method_0800D3B8__4Barn(barn); break;
        }
    }
    if (day == 0)
        func_0809AE6C(save + 0x1AA8);
    else
        func_0809ADA8(save + 0x1AA8);
    InitializeMapAvailability(save + 0x34C8);
    func_0809C0D4(save + 0x34DC);
    save[3] &= 0x7F;
    save[4] &= ~2;
}

#else

EC void NAKED SECTION(".text.game_state_08010F54") SaveData_RunDayUpdate(u8 * save)
{
    asm_unified("\
        push {r4, r5, r6, r7, lr}\n\
        mov r7, sl\n\
        mov r6, sb\n\
        mov r5, r8\n\
        push {r5, r6, r7}\n\
        sub sp, #0x1c\n\
        adds r6, r0, #0\n\
        ldrb r1, [r6]\n\
        movs r0, #0x11\n\
        rsbs r0, r0, #0\n\
        ands r0, r1\n\
        strb r0, [r6]\n\
        ldr r0, [r6, #0xc]\n\
        str r0, [r6, #8]\n\
        ldrb r0, [r6, #0x11]\n\
        lsls r1, r0, #0x1e\n\
        movs r3, #3\n\
        lsrs r1, r1, #0x1e\n\
        movs r4, #4\n\
        rsbs r4, r4, #0\n\
        adds r2, r4, #0\n\
        mov r5, sb\n\
        ands r2, r5\n\
        orrs r2, r1\n\
        mov sb, r2\n\
        lsls r0, r0, #0x19\n\
        lsrs r0, r0, #0x1b\n\
        adds r0, #1\n\
        adds r5, r0, #1\n\
        cmp r0, #0x1e\n\
        bne .L08010FA2\n\
        lsls r0, r2, #0x1e\n\
        lsrs r0, r0, #0x1e\n\
        adds r0, #1\n\
        ands r0, r3\n\
        ands r2, r4\n\
        orrs r2, r0\n\
        mov sb, r2\n\
        movs r5, #1\n\
        .L08010FA2:\n\
        movs r0, #0\n\
        mov r8, r0\n\
        movs r2, #0\n\
        movs r1, #0x14\n\
        adds r1, r1, r6\n\
        mov sl, r1\n\
        adds r0, r6, #0\n\
        adds r0, #0x11\n\
        str r0, [sp, #0x18]\n\
        adds r1, r6, #0\n\
        adds r1, #8\n\
        str r1, [sp, #0x14]\n\
        mov r1, sb\n\
        lsls r0, r1, #0x1e\n\
        lsrs r3, r0, #0x1e\n\
        ldr r4, .L080110EC @ =gUnk_080F0566\n\
        .L08010FC2:\n\
        adds r0, r2, r4\n\
        ldrb r1, [r0]\n\
        lsls r0, r1, #0x1e\n\
        lsrs r0, r0, #0x1e\n\
        cmp r3, r0\n\
        bne .L08010FDA\n\
        lsls r0, r1, #0x19\n\
        lsrs r0, r0, #0x1b\n\
        cmp r5, r0\n\
        bne .L08010FDA\n\
        movs r0, #1\n\
        mov r8, r0\n\
        .L08010FDA:\n\
        adds r2, #1\n\
        cmp r2, #0x18\n\
        ble .L08010FC2\n\
        ldr r1, .L080110F0 @ =0x00001CD4\n\
        adds r4, r6, r1\n\
        adds r0, r4, #0\n\
        bl GetRosterProposalCandidate\n\
        cmp r0, #0\n\
        bne .L08011056\n\
        adds r0, r4, #0\n\
        bl GetNpcScheduleContext\n\
        adds r4, r0, #0\n\
        mov ip, r4\n\
        movs r3, #0xc8\n\
        str r3, [sp, #4]\n\
        ldrb r0, [r6, #0x10]\n\
        lsrs r2, r0, #3\n\
        lsls r1, r2, #3\n\
        subs r1, r1, r2\n\
        lsls r0, r0, #0x1d\n\
        lsrs r0, r0, #0x1d\n\
        adds r1, r1, r0\n\
        str r1, [sp, #8]\n\
        add r0, sp, #8\n\
        add r2, sp, #4\n\
        cmp r3, r1\n\
        bls .L08011016\n\
        adds r2, r0, #0\n\
        .L08011016:\n\
        ldr r7, [r2]\n\
        str r3, [sp, #0xc]\n\
        ldrb r0, [r4]\n\
        lsrs r2, r0, #3\n\
        lsls r1, r2, #3\n\
        subs r1, r1, r2\n\
        lsls r0, r0, #0x1d\n\
        lsrs r0, r0, #0x1d\n\
        adds r1, r1, r0\n\
        str r1, [sp, #0x10]\n\
        add r2, sp, #0x10\n\
        add r0, sp, #0xc\n\
        cmp r3, r1\n\
        bls .L08011034\n\
        adds r0, r2, #0\n\
        .L08011034:\n\
        ldr r0, [r0]\n\
        cmp r7, r0\n\
        bne .L08011056\n\
        mov r0, sb\n\
        lsls r1, r0, #0x1e\n\
        mov r0, ip\n\
        ldrb r2, [r0, #1]\n\
        lsls r0, r2, #0x1e\n\
        cmp r1, r0\n\
        bne .L08011056\n\
        lsls r0, r2, #0x19\n\
        lsrs r0, r0, #0x1b\n\
        adds r0, #1\n\
        cmp r5, r0\n\
        bne .L08011056\n\
        movs r1, #1\n\
        mov r8, r1\n\
        .L08011056:\n\
        ldr r5, .L080110F4 @ =0x00001D6C\n\
        adds r4, r6, r5\n\
        adds r0, r4, #0\n\
        bl GetRivalEventCount__C12Bachelorette\n\
        cmp r0, #4\n\
        bne .L08011072\n\
        adds r0, r4, #0\n\
        bl GetDaysSinceRivalEvent__C12Bachelorette\n\
        cmp r0, #5\n\
        bne .L08011072\n\
        movs r0, #1\n\
        mov r8, r0\n\
        .L08011072:\n\
        ldr r1, .L080110F8 @ =0x00001E28\n\
        adds r4, r6, r1\n\
        adds r0, r4, #0\n\
        bl GetRivalEventCount__C12Bachelorette\n\
        cmp r0, #4\n\
        bne .L0801108E\n\
        adds r0, r4, #0\n\
        bl GetDaysSinceRivalEvent__C12Bachelorette\n\
        cmp r0, #5\n\
        bne .L0801108E\n\
        movs r5, #1\n\
        mov r8, r5\n\
        .L0801108E:\n\
        ldr r0, .L080110FC @ =0x00001EB8\n\
        adds r4, r6, r0\n\
        adds r0, r4, #0\n\
        bl GetRivalEventCount__C12Bachelorette\n\
        cmp r0, #4\n\
        bne .L080110AA\n\
        adds r0, r4, #0\n\
        bl GetDaysSinceRivalEvent__C12Bachelorette\n\
        cmp r0, #5\n\
        bne .L080110AA\n\
        movs r1, #1\n\
        mov r8, r1\n\
        .L080110AA:\n\
        ldr r5, .L08011100 @ =0x00001EE4\n\
        adds r4, r6, r5\n\
        adds r0, r4, #0\n\
        bl GetRivalEventCount__C12Bachelorette\n\
        cmp r0, #4\n\
        bne .L080110C6\n\
        adds r0, r4, #0\n\
        bl GetDaysSinceRivalEvent__C12Bachelorette\n\
        cmp r0, #5\n\
        bne .L080110C6\n\
        movs r0, #1\n\
        mov r8, r0\n\
        .L080110C6:\n\
        ldr r1, .L08011104 @ =0x00001F38\n\
        adds r4, r6, r1\n\
        adds r0, r4, #0\n\
        bl GetRivalEventCount__C12Bachelorette\n\
        cmp r0, #4\n\
        bne .L080110E2\n\
        adds r0, r4, #0\n\
        bl GetDaysSinceRivalEvent__C12Bachelorette\n\
        cmp r0, #5\n\
        bne .L080110E2\n\
        movs r5, #1\n\
        mov r8, r5\n\
        .L080110E2:\n\
        mov r0, r8\n\
        cmp r0, #1\n\
        bne .L08011108\n\
        movs r0, #0\n\
        b .L0801116A\n\
        .align 2, 0\n\
        .L080110EC: .4byte gUnk_080F0566\n\
        .L080110F0: .4byte 0x00001CD4\n\
        .L080110F4: .4byte 0x00001D6C\n\
        .L080110F8: .4byte 0x00001E28\n\
        .L080110FC: .4byte 0x00001EB8\n\
        .L08011100: .4byte 0x00001EE4\n\
        .L08011104: .4byte 0x00001F38\n\
        .L08011108:\n\
        bl rand\n\
        asrs r2, r0, #2\n\
        movs r0, #0xff\n\
        ands r2, r0\n\
        mov r1, sb\n\
        lsls r0, r1, #0x1e\n\
        lsrs r0, r0, #0x1e\n\
        cmp r0, #1\n\
        beq .L08011138\n\
        cmp r0, #1\n\
        bgt .L08011126\n\
        cmp r0, #0\n\
        beq .L08011130\n\
        b .L0801116C\n\
        .L08011126:\n\
        cmp r0, #2\n\
        beq .L0801114A\n\
        cmp r0, #3\n\
        beq .L08011156\n\
        b .L0801116C\n\
        .L08011130:\n\
        cmp r2, #0xb3\n\
        bls .L0801116A\n\
        movs r0, #1\n\
        b .L0801116A\n\
        .L08011138:\n\
        cmp r2, #0xe5\n\
        bhi .L08011140\n\
        movs r0, #0\n\
        b .L0801116A\n\
        .L08011140:\n\
        subs r2, #0xe6\n\
        cmp r2, #0xc\n\
        bls .L0801116A\n\
        movs r0, #3\n\
        b .L0801116A\n\
        .L0801114A:\n\
        cmp r2, #0xcd\n\
        bhi .L08011152\n\
        movs r0, #0\n\
        b .L0801116A\n\
        .L08011152:\n\
        movs r0, #1\n\
        b .L0801116A\n\
        .L08011156:\n\
        cmp r2, #0x7f\n\
        bhi .L0801115E\n\
        movs r0, #0\n\
        b .L0801116A\n\
        .L0801115E:\n\
        subs r2, #0x80\n\
        cmp r2, #0x65\n\
        bhi .L08011168\n\
        movs r0, #2\n\
        b .L0801116A\n\
        .L08011168:\n\
        movs r0, #4\n\
        .L0801116A:\n\
        str r0, [r6, #0xc]\n\
        .L0801116C:\n\
        ldr r1, [r6, #8]\n\
        mov r0, sl\n\
        ldr r2, [sp, #0x18]\n\
        bl DayUpdate__4FarmiRC8GameDate\n\
        ldrb r1, [r6, #0x11]\n\
        lsls r0, r1, #0x19\n\
        lsrs r0, r0, #0x1b\n\
        cmp r0, #0\n\
        bne .L080111A0\n\
        lsls r0, r1, #0x1e\n\
        lsrs r7, r0, #0x1e\n\
        ldr r5, .L08011200 @ =0x000009DC\n\
        adds r4, r6, r5\n\
        ldr r1, .L08011204 @ =0x00001AA8\n\
        adds r0, r6, r1\n\
        cmp r4, r0\n\
        bhs .L080111A0\n\
        adds r5, r0, #0\n\
        .L08011192:\n\
        adds r0, r4, #0\n\
        adds r1, r7, #0\n\
        bl method_0800AB08__9FieldPlot6Season\n\
        adds r4, #4\n\
        cmp r4, r5\n\
        blo .L08011192\n\
        .L080111A0:\n\
        ldr r0, .L08011208 @ =0x00001BD8\n\
        adds r5, r6, r0\n\
        adds r0, r5, #0\n\
        bl func_0800EE60\n\
        ldr r1, .L0801120C @ =0x00001C70\n\
        adds r0, r6, r1\n\
        bl DayUpdate__3Dog\n\
        ldr r1, .L08011210 @ =0x00002C74\n\
        adds r0, r6, r1\n\
        bl Selection_TickDelay\n\
        ldr r0, .L08011214 @ =0x00001CD4\n\
        adds r4, r6, r0\n\
        ldr r1, .L08011218 @ =0x0000214C\n\
        adds r2, r6, r1\n\
        mov r0, sl\n\
        str r0, [sp]\n\
        adds r0, r4, #0\n\
        ldr r1, [sp, #0x14]\n\
        adds r3, r5, #0\n\
        bl func_080A0B18\n\
        adds r0, r4, #0\n\
        adds r1, r6, #0\n\
        bl ResetAllNpcDailySchedules\n\
        ldr r1, .L0801121C @ =0x00001F64\n\
        adds r4, r6, r1\n\
        adds r0, r4, #0\n\
        bl IsConstructionComplete\n\
        lsls r0, r0, #0x18\n\
        cmp r0, #0\n\
        bne .L080111EA\n\
        b .L08011328\n\
        .L080111EA:\n\
        adds r0, r4, #0\n\
        bl GetConstructionJob\n\
        cmp r0, #0xd\n\
        bls .L080111F6\n\
        b .L08011318\n\
        .L080111F6:\n\
        lsls r0, r0, #2\n\
        ldr r1, .L08011220 @ =.L08011224\n\
        adds r0, r0, r1\n\
        ldr r0, [r0]\n\
        mov pc, r0\n\
        .align 2, 0\n\
        .L08011200: .4byte 0x000009DC\n\
        .L08011204: .4byte 0x00001AA8\n\
        .L08011208: .4byte 0x00001BD8\n\
        .L0801120C: .4byte 0x00001C70\n\
        .L08011210: .4byte 0x00002C74\n\
        .L08011214: .4byte 0x00001CD4\n\
        .L08011218: .4byte 0x0000214C\n\
        .L0801121C: .4byte 0x00001F64\n\
        .L08011220: .4byte .L08011224\n\
        .L08011224: @ jump table\n\
        .4byte .L08011318 @ case 0\n\
        .4byte .L0801125C @ case 1\n\
        .4byte .L0801127C @ case 2\n\
        .4byte .L08011288 @ case 3\n\
        .4byte .L08011294 @ case 4\n\
        .4byte .L0801129C @ case 5\n\
        .4byte .L080112AA @ case 6\n\
        .4byte .L080112B8 @ case 7\n\
        .4byte .L080112C6 @ case 8\n\
        .4byte .L080112D4 @ case 9\n\
        .4byte .L080112E2 @ case 10\n\
        .4byte .L080112F0 @ case 11\n\
        .4byte .L080112FE @ case 12\n\
        .4byte .L0801130C @ case 13\n\
        .L0801125C:\n\
        movs r5, #0xfa\n\
        lsls r5, r5, #1\n\
        adds r4, r6, r5\n\
        adds r0, r4, #0\n\
        bl GetUpgradeLevel__C9FarmHouse\n\
        cmp r0, #1\n\
        bhi .L08011274\n\
        adds r0, r4, #0\n\
        bl UpgradeHouseLevel__9FarmHouse\n\
        b .L08011318\n\
        .L08011274:\n\
        adds r0, r4, #0\n\
        bl AddBathroom__9FarmHouse\n\
        b .L08011318\n\
        .L0801127C:\n\
        movs r1, #0x82\n\
        lsls r1, r1, #3\n\
        adds r0, r6, r1\n\
        bl Upgrade__4Coop\n\
        b .L08011318\n\
        .L08011288:\n\
        movs r5, #0xbe\n\
        lsls r5, r5, #3\n\
        adds r0, r6, r5\n\
        bl Upgrade__4Barn\n\
        b .L08011318\n\
        .L08011294:\n\
        adds r0, r6, #0\n\
        bl SaveProgress_SetFlagB\n\
        b .L08011318\n\
        .L0801129C:\n\
        movs r1, #0xfa\n\
        lsls r1, r1, #1\n\
        adds r0, r6, r1\n\
        movs r1, #0\n\
        bl SetWindowStyle__9FarmHouseUi\n\
        b .L08011318\n\
        .L080112AA:\n\
        movs r5, #0xfa\n\
        lsls r5, r5, #1\n\
        adds r0, r6, r5\n\
        movs r1, #1\n\
        bl SetWindowStyle__9FarmHouseUi\n\
        b .L08011318\n\
        .L080112B8:\n\
        movs r1, #0xfa\n\
        lsls r1, r1, #1\n\
        adds r0, r6, r1\n\
        movs r1, #2\n\
        bl SetWindowStyle__9FarmHouseUi\n\
        b .L08011318\n\
        .L080112C6:\n\
        movs r5, #0xfa\n\
        lsls r5, r5, #1\n\
        adds r0, r6, r5\n\
        movs r1, #0\n\
        bl SetMailboxStyle__9FarmHouseUi\n\
        b .L08011318\n\
        .L080112D4:\n\
        movs r1, #0xfa\n\
        lsls r1, r1, #1\n\
        adds r0, r6, r1\n\
        movs r1, #1\n\
        bl SetMailboxStyle__9FarmHouseUi\n\
        b .L08011318\n\
        .L080112E2:\n\
        movs r5, #0xfa\n\
        lsls r5, r5, #1\n\
        adds r0, r6, r5\n\
        movs r1, #2\n\
        bl SetMailboxStyle__9FarmHouseUi\n\
        b .L08011318\n\
        .L080112F0:\n\
        movs r1, #0xfa\n\
        lsls r1, r1, #1\n\
        adds r0, r6, r1\n\
        movs r1, #0\n\
        bl SetDoghouseStyle__9FarmHouseUi\n\
        b .L08011318\n\
        .L080112FE:\n\
        movs r5, #0xfa\n\
        lsls r5, r5, #1\n\
        adds r0, r6, r5\n\
        movs r1, #1\n\
        bl SetDoghouseStyle__9FarmHouseUi\n\
        b .L08011318\n\
        .L0801130C:\n\
        movs r1, #0xfa\n\
        lsls r1, r1, #1\n\
        adds r0, r6, r1\n\
        movs r1, #2\n\
        bl SetDoghouseStyle__9FarmHouseUi\n\
        .L08011318:\n\
        ldr r5, .L08011324 @ =0x00001F64\n\
        adds r0, r6, r5\n\
        bl ClearNpcTimedEvent\n\
        b .L0801132E\n\
        .align 2, 0\n\
        .L08011324: .4byte 0x00001F64\n\
        .L08011328:\n\
        adds r0, r4, #0\n\
        bl UpdateNpcConstructionLocation\n\
        .L0801132E:\n\
        ldr r0, .L08011354 @ =0x00001DAC\n\
        adds r4, r6, r0\n\
        adds r0, r4, #0\n\
        bl IsNpcMilestoneEventReady\n\
        lsls r0, r0, #0x18\n\
        cmp r0, #0\n\
        beq .L080113AA\n\
        adds r0, r4, #0\n\
        bl GetNpcMilestoneEventId\n\
        cmp r0, #0x24\n\
        beq .L08011378\n\
        cmp r0, #0x24\n\
        bgt .L08011358\n\
        cmp r0, #0x23\n\
        beq .L0801135E\n\
        b .L080113AA\n\
        .align 2, 0\n\
        .L08011354: .4byte 0x00001DAC\n\
        .L08011358:\n\
        cmp r0, #0x25\n\
        beq .L08011392\n\
        b .L080113AA\n\
        .L0801135E:\n\
        movs r1, #0x82\n\
        lsls r1, r1, #3\n\
        adds r4, r6, r1\n\
        adds r0, r4, #0\n\
        bl method_0800C5C4__C4Coop\n\
        lsls r0, r0, #0x18\n\
        cmp r0, #0\n\
        bne .L080113AA\n\
        adds r0, r4, #0\n\
        bl method_0800C888__4Coop\n\
        b .L080113AA\n\
        .L08011378:\n\
        movs r5, #0xbe\n\
        lsls r5, r5, #3\n\
        adds r4, r6, r5\n\
        adds r0, r4, #0\n\
        bl method_0800CF00__C4Barn\n\
        lsls r0, r0, #0x18\n\
        cmp r0, #0\n\
        bne .L080113AA\n\
        adds r0, r4, #0\n\
        bl method_0800D3A0__4Barn\n\
        b .L080113AA\n\
        .L08011392:\n\
        movs r0, #0xbe\n\
        lsls r0, r0, #3\n\
        adds r4, r6, r0\n\
        adds r0, r4, #0\n\
        bl method_0800CF08__C4Barn\n\
        lsls r0, r0, #0x18\n\
        cmp r0, #0\n\
        bne .L080113AA\n\
        adds r0, r4, #0\n\
        bl method_0800D3B8__4Barn\n\
        .L080113AA:\n\
        ldrb r0, [r6, #0x11]\n\
        lsls r0, r0, #0x19\n\
        lsrs r0, r0, #0x1b\n\
        cmp r0, #0\n\
        bne .L080113C4\n\
        ldr r1, .L080113C0 @ =0x00001AA8\n\
        adds r0, r6, r1\n\
        bl func_0809AE6C\n\
        b .L080113CC\n\
        .align 2, 0\n\
        .L080113C0: .4byte 0x00001AA8\n\
        .L080113C4:\n\
        ldr r5, .L08011400 @ =0x00001AA8\n\
        adds r0, r6, r5\n\
        bl func_0809ADA8\n\
        .L080113CC:\n\
        ldr r1, .L08011404 @ =0x000034C8\n\
        adds r0, r6, r1\n\
        bl InitializeMapAvailability\n\
        ldr r5, .L08011408 @ =0x000034DC\n\
        adds r0, r6, r5\n\
        bl func_0809C0D4\n\
        ldrb r1, [r6, #3]\n\
        movs r0, #0x7f\n\
        ands r0, r1\n\
        strb r0, [r6, #3]\n\
        ldrb r1, [r6, #4]\n\
        movs r0, #2\n\
        rsbs r0, r0, #0\n\
        ands r0, r1\n\
        strb r0, [r6, #4]\n\
        add sp, #0x1c\n\
        pop {r3, r4, r5}\n\
        mov r8, r3\n\
        mov sb, r4\n\
        mov sl, r5\n\
        pop {r4, r5, r6, r7}\n\
        pop {r0}\n\
        bx r0\n\
        .align 2, 0\n\
        .L08011400: .4byte 0x00001AA8\n\
        .L08011404: .4byte 0x000034C8\n\
        .L08011408: .4byte 0x000034DC");
}

#endif

// 0x08017C30
struct GameStateClockWord
{
    u32 dayOfWeek : 3;
    u32 year : 5;
    u32 season : 2;
    u32 day : 5;
    u32 : 1;
    u32 hour : 5;
    u32 minute : 6;
    u32 : 5;
};

struct GameStateMapUpdateView
{
    u32 id;
    void * map;
    STRUCT_PAD(0x8, 0x90);
    void * inner;
};

struct GameStateMapFieldSlot
{
    u8 timer;
    u8 mode;
    STRUCT_PAD(0x2, 0x8);
    void * interaction;
};

struct GameStateMapMarkerSlot
{
    void * object;
    u32 position;
    u8 flag;
    STRUCT_PAD(0x9, 0xC);
};

struct GameStateMapSceneUpdateView
{
    void const * vtable;
    GameStateMapUpdateView * mapView;
    void * entities[100];
    STRUCT_PAD(0x198, 0x1024);
    void * mapEffect;
    void * tileEffects;
    GameStateMapMarkerSlot litteringMarker;
    u8 * saveData;
    u8 entitiesEnabled;
    u8 reserved0x103D;
    GameStateClockWord * clock;
    u8 clockTicks;
    STRUCT_PAD(0x1045, 0x1054);
    GameStateScript * script;
    STRUCT_PAD(0x1058, 0x106C);
    void * pairedScenery[2];
    void * seasonalScenery[2];
    void * mapOverlay;
    GameStateMapFieldSlot fieldObjects[4];
    STRUCT_PAD(0x10B0, 0x10C8);
    bool dayUpdateRequested;
    bool skipDayUpdateEvents;
};

typedef char GameStateMapSceneUpdateLayout[
    offsetof(GameStateMapSceneUpdateView, mapView) == 4 &&
    offsetof(GameStateMapSceneUpdateView, litteringMarker) == 0x102C &&
    offsetof(GameStateMapSceneUpdateView, saveData) == 0x1038 &&
    offsetof(GameStateMapSceneUpdateView, clock) == 0x1040 &&
    offsetof(GameStateMapSceneUpdateView, clockTicks) == 0x1044 &&
    offsetof(GameStateMapSceneUpdateView, script) == 0x1054 &&
    offsetof(GameStateMapSceneUpdateView, pairedScenery) == 0x106C &&
    offsetof(GameStateMapSceneUpdateView, mapOverlay) == 0x107C &&
    offsetof(GameStateMapSceneUpdateView, fieldObjects) == 0x1080 &&
    offsetof(GameStateMapSceneUpdateView, skipDayUpdateEvents) == 0x10C9 ? 1 : -1];


#if defined(NONMATCHING) && NONMATCHING != 0




EC u32 func_0805E8F0(void * spriteAnimation);
EC void func_0805E860(void * spriteAnimation, u32 animation);
EC void UpdateGameStateMapOverlay(void * overlay);
EC void UpdateMapTileEffectQueue(void * queue);
EC void SetMapCameraPosition(GameStateMapUpdateView * view, i32 x, i32 y);
EC void GameStateRefreshMapDaylightPalettes(GameStateMapSceneUpdateView * scene, u32 hour, u32 minute, u32 forceRebuild);
EC void * InitializeAnimatedMapSpriteSinglePalette(void * object, void * base, u32 animation, GameStateMapSceneUpdateView * scene, u32 a, u32 b, u8 c);
EC bool HasPendingScriptEvents(void const * events);
EC void GameScript_PlaySound(GameStateScript & script, i32 mode, u32 songId);
EC u32 GameScript_IsMusicActive(GameStateScript & script);

struct GameStateUpdateFrame
{
    u32 param;
    u8 clockAdvanced;
};

static void SECTION(".text.game_state_08017C30") GameStateAdvanceClock(GameStateClockWord & clock)
{
    clock.minute = (clock.minute + 1) & 0x3F;
    if (clock.minute > 0x3B)
    {
        clock.minute = 0;
        clock.hour = (clock.hour + 1) & 0x1F;
        if (clock.hour > 0x17)
        {
            clock.hour = 0;
            u32 day = clock.day + 1;
            if (day == 0x1E)
            {
                clock.season = (clock.season + 1) & 3;
                day = 0;
            }
            clock.day = day;
            if ((reinterpret_cast<u8 *>(&clock)[1] & 0x7F) == 0)
            {
                u32 dayOfWeek = clock.dayOfWeek + 1;
                if (dayOfWeek > 6)
                {
                    u32 year = clock.year;
                    if (year <= 0x1C)
                        clock.year = year + 1;
                }
                clock.dayOfWeek = dayOfWeek & 7;
            }
        }
    }
}

static bool SECTION(".text.game_state_08017C30") GameStateSceneryIdle(void * scenery)
{
    if (reinterpret_cast<u8 *>(scenery)[0x3F] != 0)
    {
        reinterpret_cast<u8 *>(scenery)[0x3F] = 0;
        return false;
    }
    if (static_cast<i32>(func_0805E8F0(reinterpret_cast<u8 *>(scenery) + 0x28) << 0x1E) < 0)
    {
        reinterpret_cast<u8 *>(scenery)[0x3C] = 1;
        return true;
    }
    return false;
}

EC void SECTION(".text.game_state_08017C30") GameStateMapScene_Update(GameStateMapSceneUpdateView * scene, u32 * frameParam)
{
    void * farmer = scene->saveData + 0x1BD8;
    u32 previousField = func_0800E4FC(*reinterpret_cast<Farmer const *>(farmer));
    if (scene->dayUpdateRequested)
    {
        scene->dayUpdateRequested = false;
        GameStateUpdateVtable(scene)[0x3C / 4](scene, 0x4B, 0);
        func_0800ED2C(*reinterpret_cast<Farmer *>(farmer));
        Location * location = reinterpret_cast<Location *>(scene->saveData + 0x1CCC);
        if (!scene->skipDayUpdateEvents)
        {
            GameStateAudioList * audioList = GameStateGetAudioList(scene);
            void ** end = audioList->end;
            void * player;
            void ** cursor = audioList->begin;
            if (cursor == end)
            {
                player = end[-1];
            }
            else
            {
                player = nullptr;
                while (cursor != end)
                {
                    if (!(u8) AudioPlayer_IsPlaying(*cursor))
                    {
                        player = *cursor;
                        break;
                    }
                    cursor++;
                }
                if (player == nullptr)
                    player = end[-1];
            }
            AudioPlayer_StartSong(player, 0x6D);
            if (func_080A45A8(location) != 2)
            {
                ApplyRosterLitteringPenalty(reinterpret_cast<G1NpcRoster *>(scene->saveData + 0x1CD4),
                    location, reinterpret_cast<SavedScriptEvents const *>(scene->saveData + 0x214C));
                u8 * packed = reinterpret_cast<u8 *>(location);
                u16 position[2];
                position[0] = (packed[1] >> 2) | ((reinterpret_cast<u16 *>(packed + 2)[0] & 0x3FF) << 6);
                position[1] = (packed[3] >> 2) | ((reinterpret_cast<u16 *>(packed + 4)[0] & 0x3FF) << 6);
                void * base = reinterpret_cast<void *>(GameStateUpdateVtable(scene)[0x64 / 4](scene, 0, 0));
                if (scene->litteringMarker.object != nullptr)
                {
                    void (** markerMethods)(void *, u32) = *reinterpret_cast<void (***)(void *, u32)>(
                        reinterpret_cast<u8 *>(scene->litteringMarker.object) + 0x24);
                    markerMethods[2](scene->litteringMarker.object, 3);
                }
                scene->litteringMarker.object = nullptr;
                scene->litteringMarker.position = *reinterpret_cast<u32 *>(position);
                scene->litteringMarker.flag = 0;
                void * marker = InitializeAnimatedMapSpriteSinglePalette(
                    __builtin_new(0x40), base, 0x1A9, scene, 2, 3, 0);
                if (scene->litteringMarker.object != nullptr)
                {
                    void (** markerMethods)(void *, u32) = *reinterpret_cast<void (***)(void *, u32)>(
                        reinterpret_cast<u8 *>(scene->litteringMarker.object) + 0x24);
                    markerMethods[2](scene->litteringMarker.object, 3);
                }
                scene->litteringMarker.object = marker;
            }
            else
            {
                GameStateScriptEvent event(0x23B, 0);
                GameStateQueueScriptEvent(scene, event, 0);
            }
        }
    }
    void * weatherTarget = reinterpret_cast<void *>(GameStateUpdateVtable(scene)[0x40 / 4](scene, 0, 0));
    // The scene's runtime holds a view object at +0x90; its vtable slot 3 is
    // dispatched on the runtime itself, and its data pointer at +4 is the map
    // view carrying the current map id and MapData handle.
    GameStateObject * runtime = *reinterpret_cast<GameStateObject **>(reinterpret_cast<u8 *>(scene) + 4);
    void * viewObject = *reinterpret_cast<void **>(reinterpret_cast<u8 *>(runtime) + 0x90);
    GameStateUpdateVtable(viewObject)[3](runtime, 0, 0);
    GameStateMapUpdateView * view = *reinterpret_cast<GameStateMapUpdateView **>(
        reinterpret_cast<u8 *>(viewObject) + 4);
    bool interior = reinterpret_cast<MapData const *>(GetMapData(reinterpret_cast<u32>(view->map)))->is_interior;
    u32 mapId = view->id;
    GameStateUpdateFrame frame;
    frame.param = *frameParam;
    frame.clockAdvanced = 0;
    if (!scene->entitiesEnabled && !scene->saveData[0x34C4] && !interior &&
        !(u8) GameStateEntityMethodTable(weatherTarget)[0x98 / 4](weatherTarget, 0, 0))
    {
        if (++scene->clockTicks >= 0x19)
        {
            scene->clockTicks = interior;
            GameStateAdvanceClock(*scene->clock);
            u32 hour = scene->clock->hour;
            u32 minute = scene->clock->minute;
            if (hour == 6 && minute == 0)
            {
                if (!(u8) GameStateEntityMethodTable(weatherTarget)[0x64 / 4](weatherTarget, 0, 10))
                {
                    GameStateScriptEvent event(0x3D5, minute);
                    GameStateUpdateVtable(scene)[0x140 / 4](scene, reinterpret_cast<u32>(&event), 2);
                }
            }
            else
            {
                GameStateRefreshMapDaylightPalettes(scene, hour, minute, 0);
                if (hour == 0x14 && minute == 0)
                {
                    GameScript_PlaySound(*scene->script, 0, 0x9E);
                    GameStateRefreshMapMusic(scene);
                }
                else if (hour == 0 && minute == 0)
                {
                    GameStateEntityMethodTable(weatherTarget)[0x64 / 4](weatherTarget, 0, 3);
                }
                else if (hour == 2 && minute == 0)
                {
                    GameStateEntityMethodTable(weatherTarget)[0x64 / 4](weatherTarget, 0, 4);
                }
                else if (hour == 4 && minute == 0)
                {
                    GameStateEntityMethodTable(weatherTarget)[0x64 / 4](weatherTarget, 0, 5);
                }
            }
            frame.clockAdvanced = 1;
        }
    }
    void ** end = scene->entities + 100;
    for (void ** cursor = scene->entities; cursor != end; ++cursor)
    {
        void * entity = *cursor;
        if (entity == nullptr)
            continue;
        if ((u8) GameStateEntityMethodTable(entity)[0x28 / 4](entity, 0, 0))
        {
            GameStateEntityMethodTable(entity)[0x2C / 4](entity, reinterpret_cast<u32>(&frame), 0);
        }
        else if (!interior || mapId == reinterpret_cast<u16 *>(entity)[2])
        {
            GameStateEntityMethodTable(entity)[0x18 / 4](entity, reinterpret_cast<u32>(&frame), 0);
        }
    }
    if (scene->mapOverlay != nullptr)
        UpdateGameStateMapOverlay(scene->mapOverlay);
    if (scene->tileEffects != nullptr)
        UpdateMapTileEffectQueue(scene->tileEffects);
    for (u32 i = 0; i < 2; ++i)
    {
        void * scenery = scene->pairedScenery[i];
        if (scenery != nullptr)
            GameStateSceneryIdle(scenery);
    }
    for (u32 i = 0; i < 2; ++i)
    {
        void * scenery = scene->seasonalScenery[i];
        if (scenery != nullptr)
            GameStateSceneryIdle(scenery);
    }
    for (u32 i = 0; i < 4; ++i)
    {
        GameStateMapFieldSlot & slot = scene->fieldObjects[i];
        if ((slot.mode & 3) != 1)
            continue;
        void * interaction = slot.interaction;
        u8 * bytes = reinterpret_cast<u8 *>(interaction);
        switch ((slot.mode >> 2) & 3)
        {
        case 0:
        {
            bool active;
            if (bytes[0x3F] != 0)
            {
                bytes[0x3F] = 0;
                active = false;
            }
            else
            {
                u32 result = func_0805E8F0(bytes + 40);
                if (static_cast<i32>(result << 0x1E) < 0)
                    bytes[0x3C] = 1;
                active = result;
            }
            if (static_cast<i32>(active << 0x1D) >= 0)
                break;
            slot.mode = (slot.mode & ~0xC) | 4;
            func_0805E860(bytes + 40, 0x86B);
            bytes[0x3C] = 1;
            bytes[0x3E] = 0;
            bytes[0x3F] = 1;
            slot.timer = 0x78;
            break;
        }
        case 1:
        {
            if (--slot.timer != 0)
                break;
            slot.mode = (slot.mode & ~0xC) | 8;
            func_0805E860(bytes + 40, 0x873);
            bytes[0x3C] = 1;
            bytes[0x3E] = 0;
            bytes[0x3F] = 1;
            break;
        }
        case 2:
        {
            bool active;
            if (bytes[0x3F] != 0)
            {
                bytes[0x3F] = 0;
                active = false;
            }
            else
            {
                u32 result = func_0805E8F0(bytes + 40);
                if (static_cast<i32>(result << 0x1E) < 0)
                    bytes[0x3C] = 1;
                active = result;
            }
            if (static_cast<i32>(active << 0x1D) >= 0)
                break;
            slot.mode &= ~3;
            if (slot.interaction != nullptr)
            {
                void (** interactionMethods)(void *, u32) = *reinterpret_cast<void (***)(void *, u32)>(bytes + 0x24);
                interactionMethods[2](slot.interaction, 3);
            }
            slot.interaction = nullptr;
            break;
        }
        }
    }
    if (!scene->entitiesEnabled)
    {
        u8 * cameraTarget = reinterpret_cast<u8 *>(scene->entities[0]);
        SetMapCameraPosition(view,
            *reinterpret_cast<i16 *>(cameraTarget + 0xA), *reinterpret_cast<i16 *>(cameraTarget + 0xE));
    }
    if (func_0800E4FC(*reinterpret_cast<Farmer const *>(farmer)) != previousField &&
        (u8) GameScript_IsMusicActive(*scene->script) &&
        !(u8) HasPendingScriptEvents(scene->saveData + 0x214C))
    {
        GameStateRefreshMapMusic(scene);
    }
}

#else

EC void NAKED SECTION(".text.game_state_08017C30") GameStateMapScene_Update(GameStateMapSceneUpdateView * scene, u32 * frameParam)
{
    asm_unified("\
        push {r4, r5, r6, r7, lr}\n\
        mov r7, sl\n\
        mov r6, sb\n\
        mov r5, r8\n\
        push {r5, r6, r7}\n\
        sub sp, #0x3c\n\
        mov r8, r0\n\
        str r1, [sp, #0x28]\n\
        ldr r4, .L08017D74 @ =0x00001038\n\
        add r4, r8\n\
        ldr r0, [r4]\n\
        ldr r1, .L08017D78 @ =0x00001BD8\n\
        adds r0, r0, r1\n\
        bl func_0800E4FC\n\
        str r0, [sp, #0x2c]\n\
        ldr r1, .L08017D7C @ =0x000010C8\n\
        add r1, r8\n\
        ldrb r0, [r1]\n\
        add r2, sp, #0x20\n\
        mov sb, r2\n\
        cmp r0, #0\n\
        bne .L08017C60\n\
        b .L08017DBE\n\
        .L08017C60:\n\
        movs r0, #0\n\
        strb r0, [r1]\n\
        mov r3, r8\n\
        ldr r0, [r3]\n\
        ldr r2, [r0, #0x3c]\n\
        mov r0, r8\n\
        movs r1, #0x4b\n\
        bl _call_via_r2\n\
        ldr r0, [r4]\n\
        ldr r1, .L08017D78 @ =0x00001BD8\n\
        adds r0, r0, r1\n\
        bl func_0800ED2C\n\
        ldr r0, [r4]\n\
        ldr r2, .L08017D80 @ =0x00001CCC\n\
        adds r6, r0, r2\n\
        ldr r0, .L08017D84 @ =0x000010C9\n\
        add r0, r8\n\
        ldrb r0, [r0]\n\
        cmp r0, #0\n\
        beq .L08017C8E\n\
        b .L08017DBE\n\
        .L08017C8E:\n\
        mov r3, r8\n\
        ldr r0, [r3]\n\
        movs r1, #0xa6\n\
        lsls r1, r1, #1\n\
        adds r0, r0, r1\n\
        ldr r1, [r0]\n\
        mov r0, r8\n\
        bl _call_via_r1\n\
        ldr r4, [r0]\n\
        ldr r5, [r0, #4]\n\
        cmp r4, r5\n\
        beq .L08017CBA\n\
        .L08017CA8:\n\
        ldr r0, [r4]\n\
        bl AudioPlayer_IsPlaying\n\
        lsls r0, r0, #0x18\n\
        cmp r0, #0\n\
        beq .L08017D9C\n\
        adds r4, #4\n\
        cmp r4, r5\n\
        bne .L08017CA8\n\
        .L08017CBA:\n\
        subs r0, r5, #4\n\
        ldr r0, [r0]\n\
        .L08017CBE:\n\
        movs r1, #0x6d\n\
        bl AudioPlayer_StartSong\n\
        adds r0, r6, #0\n\
        bl func_080A45A8\n\
        cmp r0, #2\n\
        beq .L08017DA0\n\
        ldr r0, .L08017D74 @ =0x00001038\n\
        add r0, r8\n\
        ldr r2, [r0]\n\
        ldr r3, .L08017D88 @ =0x00001CD4\n\
        adds r0, r2, r3\n\
        ldr r1, .L08017D8C @ =0x0000214C\n\
        adds r2, r2, r1\n\
        adds r1, r6, #0\n\
        bl ApplyRosterLitteringPenalty\n\
        ldrb r0, [r6, #1]\n\
        lsrs r0, r0, #2\n\
        ldrh r2, [r6, #2]\n\
        ldr r3, .L08017D90 @ =0x000003FF\n\
        ands r2, r3\n\
        lsls r2, r2, #6\n\
        orrs r2, r0\n\
        ldrb r1, [r6, #3]\n\
        lsrs r1, r1, #2\n\
        ldrh r0, [r6, #4]\n\
        ands r0, r3\n\
        lsls r0, r0, #6\n\
        orrs r0, r1\n\
        lsls r0, r0, #0x10\n\
        asrs r0, r0, #0x10\n\
        add r3, sp, #0xc\n\
        adds r1, r3, #0\n\
        strh r2, [r1]\n\
        strh r0, [r3, #2]\n\
        mov r2, r8\n\
        ldr r0, [r2]\n\
        ldr r1, [r0, #0x64]\n\
        mov r0, r8\n\
        bl _call_via_r1\n\
        ldr r5, .L08017D94 @ =0x0000102C\n\
        add r5, r8\n\
        adds r6, r0, #0\n\
        ldr r0, [sp, #0xc]\n\
        str r0, [r5, #4]\n\
        movs r4, #0\n\
        ldr r1, [r5]\n\
        cmp r4, r1\n\
        beq .L08017D36\n\
        cmp r1, #0\n\
        beq .L08017D36\n\
        ldr r0, [r1, #0x24]\n\
        ldr r2, [r0, #8]\n\
        adds r0, r1, #0\n\
        movs r1, #3\n\
        bl _call_via_r2\n\
        .L08017D36:\n\
        str r4, [r5]\n\
        movs r4, #0\n\
        strb r4, [r5, #8]\n\
        movs r0, #0x40\n\
        bl __builtin_new\n\
        movs r1, #2\n\
        str r1, [sp]\n\
        movs r1, #3\n\
        str r1, [sp, #4]\n\
        add r1, sp, #8\n\
        strb r4, [r1]\n\
        adds r1, r6, #0\n\
        ldr r2, .L08017D98 @ =0x000001A9\n\
        mov r3, r8\n\
        bl InitializeAnimatedMapSpriteSinglePalette\n\
        adds r4, r0, #0\n\
        ldr r1, [r5]\n\
        cmp r4, r1\n\
        beq .L08017D70\n\
        cmp r1, #0\n\
        beq .L08017D70\n\
        ldr r0, [r1, #0x24]\n\
        ldr r2, [r0, #8]\n\
        adds r0, r1, #0\n\
        movs r1, #3\n\
        bl _call_via_r2\n\
        .L08017D70:\n\
        str r4, [r5]\n\
        b .L08017DBE\n\
        .align 2, 0\n\
        .L08017D74: .4byte 0x00001038\n\
        .L08017D78: .4byte 0x00001BD8\n\
        .L08017D7C: .4byte 0x000010C8\n\
        .L08017D80: .4byte 0x00001CCC\n\
        .L08017D84: .4byte 0x000010C9\n\
        .L08017D88: .4byte 0x00001CD4\n\
        .L08017D8C: .4byte 0x0000214C\n\
        .L08017D90: .4byte 0x000003FF\n\
        .L08017D94: .4byte 0x0000102C\n\
        .L08017D98: .4byte 0x000001A9\n\
        .L08017D9C:\n\
        ldr r0, [r4]\n\
        b .L08017CBE\n\
        .L08017DA0:\n\
        mov r3, r8\n\
        ldr r0, [r3]\n\
        movs r1, #0xa0\n\
        lsls r1, r1, #1\n\
        adds r0, r0, r1\n\
        add r1, sp, #0x10\n\
        ldr r2, .L08017E48 @ =0x0000023B\n\
        movs r3, #0\n\
        str r2, [sp, #0x10]\n\
        str r3, [r1, #4]\n\
        ldr r3, [r0]\n\
        mov r0, r8\n\
        movs r2, #0\n\
        bl _call_via_r3\n\
        .L08017DBE:\n\
        mov r2, r8\n\
        ldr r0, [r2]\n\
        ldr r2, [r0, #0x40]\n\
        mov r0, r8\n\
        movs r1, #0\n\
        bl _call_via_r2\n\
        adds r6, r0, #0\n\
        mov r3, r8\n\
        ldr r0, [r3, #4]\n\
        adds r1, r0, #0\n\
        adds r1, #0x90\n\
        ldr r1, [r1]\n\
        ldr r1, [r1, #0xc]\n\
        bl _call_via_r1\n\
        mov r1, r8\n\
        ldr r0, [r1, #4]\n\
        ldr r0, [r0, #4]\n\
        bl GetMapData\n\
        adds r0, #0x24\n\
        ldrb r0, [r0]\n\
        mov sl, r0\n\
        mov r2, r8\n\
        ldr r0, [r2, #4]\n\
        ldr r0, [r0]\n\
        str r0, [sp, #0x30]\n\
        movs r3, #0\n\
        str r3, [sp, #0x34]\n\
        ldr r0, .L08017E4C @ =0x0000103C\n\
        add r0, r8\n\
        ldrb r0, [r0]\n\
        cmp r0, #0\n\
        beq .L08017E06\n\
        b .L08018002\n\
        .L08017E06:\n\
        ldr r0, .L08017E50 @ =0x00001038\n\
        add r0, r8\n\
        ldr r0, [r0]\n\
        ldr r1, .L08017E54 @ =0x000034C4\n\
        adds r0, r0, r1\n\
        ldrb r0, [r0]\n\
        cmp r0, #0\n\
        beq .L08017E18\n\
        b .L08018002\n\
        .L08017E18:\n\
        mov r2, sl\n\
        cmp r2, #0\n\
        beq .L08017E20\n\
        b .L08018002\n\
        .L08017E20:\n\
        ldr r0, [r6, #0x14]\n\
        adds r0, #0x98\n\
        ldr r1, [r0]\n\
        adds r0, r6, #0\n\
        bl _call_via_r1\n\
        lsls r0, r0, #0x18\n\
        cmp r0, #0\n\
        beq .L08017E34\n\
        b .L08018002\n\
        .L08017E34:\n\
        movs r5, #0x82\n\
        lsls r5, r5, #5\n\
        add r5, r8\n\
        ldrb r0, [r5, #4]\n\
        adds r0, #1\n\
        cmp r0, #0x19\n\
        bhs .L08017E58\n\
        strb r0, [r5, #4]\n\
        movs r0, #0\n\
        b .L08017F2E\n\
        .align 2, 0\n\
        .L08017E48: .4byte 0x0000023B\n\
        .L08017E4C: .4byte 0x0000103C\n\
        .L08017E50: .4byte 0x00001038\n\
        .L08017E54: .4byte 0x000034C4\n\
        .L08017E58:\n\
        mov r3, sl\n\
        strb r3, [r5, #4]\n\
        ldr r4, [r5]\n\
        ldr r1, [r4]\n\
        lsls r1, r1, #5\n\
        lsrs r1, r1, #0x1a\n\
        adds r1, #1\n\
        movs r2, #0x3f\n\
        ands r2, r1\n\
        lsls r2, r2, #5\n\
        ldrh r3, [r4, #2]\n\
        ldr r7, .L08017F80 @ =0xFFFFF81F\n\
        adds r0, r7, #0\n\
        ands r0, r3\n\
        orrs r0, r2\n\
        strh r0, [r4, #2]\n\
        movs r0, #0x3f\n\
        ands r1, r0\n\
        cmp r1, #0x3b\n\
        bls .L08017F2C\n\
        ldr r2, [r5]\n\
        ldrh r1, [r2, #2]\n\
        adds r0, r7, #0\n\
        ands r0, r1\n\
        strh r0, [r2, #2]\n\
        ldr r2, [r5]\n\
        ldr r1, [r2]\n\
        lsls r1, r1, #0xb\n\
        lsrs r1, r1, #0x1b\n\
        adds r1, #1\n\
        movs r7, #0x1f\n\
        ands r1, r7\n\
        ldrb r3, [r2, #2]\n\
        movs r4, #0x20\n\
        rsbs r4, r4, #0\n\
        adds r0, r4, #0\n\
        ands r0, r3\n\
        orrs r0, r1\n\
        strb r0, [r2, #2]\n\
        cmp r1, #0x17\n\
        bls .L08017F2C\n\
        ldr r2, [r5]\n\
        ldrb r1, [r2, #2]\n\
        adds r0, r4, #0\n\
        ands r0, r1\n\
        strb r0, [r2, #2]\n\
        ldr r4, [r5]\n\
        ldrb r3, [r4, #1]\n\
        lsls r0, r3, #0x19\n\
        lsrs r0, r0, #0x1b\n\
        adds r0, #1\n\
        cmp r0, #0x1e\n\
        bne .L08017ED8\n\
        lsls r0, r3, #0x1e\n\
        lsrs r0, r0, #0x1e\n\
        movs r1, #4\n\
        rsbs r1, r1, #0\n\
        adds r0, #1\n\
        movs r2, #3\n\
        ands r0, r2\n\
        ands r1, r3\n\
        orrs r1, r0\n\
        strb r1, [r4, #1]\n\
        movs r0, #0\n\
        .L08017ED8:\n\
        ands r0, r7\n\
        lsls r2, r0, #2\n\
        ldrb r1, [r4, #1]\n\
        movs r0, #0x7d\n\
        rsbs r0, r0, #0\n\
        ands r0, r1\n\
        orrs r0, r2\n\
        strb r0, [r4, #1]\n\
        ldr r2, [r5]\n\
        movs r3, #0\n\
        ldrb r1, [r2, #1]\n\
        movs r0, #0x7f\n\
        ands r0, r1\n\
        cmp r0, #0\n\
        bne .L08017EF8\n\
        movs r3, #1\n\
        .L08017EF8:\n\
        cmp r3, #0\n\
        beq .L08017F2C\n\
        ldrb r5, [r2]\n\
        lsls r0, r5, #0x1d\n\
        lsrs r0, r0, #0x1d\n\
        adds r3, r0, #1\n\
        cmp r3, #6\n\
        bls .L08017F1C\n\
        movs r3, #0\n\
        lsrs r1, r5, #3\n\
        cmp r1, #0x1c\n\
        bhi .L08017F1C\n\
        adds r1, #1\n\
        lsls r1, r1, #3\n\
        movs r0, #7\n\
        ands r0, r5\n\
        orrs r0, r1\n\
        strb r0, [r2]\n\
        .L08017F1C:\n\
        movs r0, #7\n\
        ands r3, r0\n\
        ldrb r1, [r2]\n\
        movs r0, #8\n\
        rsbs r0, r0, #0\n\
        ands r0, r1\n\
        orrs r0, r3\n\
        strb r0, [r2]\n\
        .L08017F2C:\n\
        movs r0, #1\n\
        .L08017F2E:\n\
        cmp r0, #0\n\
        beq .L08018002\n\
        movs r0, #0x82\n\
        lsls r0, r0, #5\n\
        add r0, r8\n\
        ldr r0, [r0]\n\
        ldr r0, [r0]\n\
        lsls r1, r0, #0xb\n\
        lsrs r5, r1, #0x1b\n\
        lsls r0, r0, #5\n\
        lsrs r4, r0, #0x1a\n\
        cmp r5, #6\n\
        bne .L08017F88\n\
        cmp r4, #0\n\
        bne .L08017F88\n\
        ldr r0, [r6, #0x14]\n\
        ldr r3, [r0, #0x64]\n\
        adds r0, r6, #0\n\
        movs r1, #0\n\
        movs r2, #0xa\n\
        bl _call_via_r3\n\
        lsls r0, r0, #0x18\n\
        cmp r0, #0\n\
        bne .L08017FFE\n\
        mov r0, r8\n\
        ldr r2, [r0]\n\
        movs r1, #0xa0\n\
        lsls r1, r1, #1\n\
        adds r2, r2, r1\n\
        add r1, sp, #0x18\n\
        ldr r0, .L08017F84 @ =0x000003D5\n\
        str r0, [sp, #0x18]\n\
        str r4, [r1, #4]\n\
        ldr r3, [r2]\n\
        mov r0, r8\n\
        movs r2, #2\n\
        bl _call_via_r3\n\
        b .L08017FFE\n\
        .align 2, 0\n\
        .L08017F80: .4byte 0xFFFFF81F\n\
        .L08017F84: .4byte 0x000003D5\n\
        .L08017F88:\n\
        mov r0, r8\n\
        adds r1, r5, #0\n\
        adds r2, r4, #0\n\
        movs r3, #0\n\
        bl GameStateRefreshMapDaylightPalettes\n\
        cmp r5, #0x14\n\
        bne .L08017FB8\n\
        cmp r4, #0\n\
        bne .L08017FB8\n\
        ldr r0, .L08017FB4 @ =0x00001054\n\
        add r0, r8\n\
        ldr r0, [r0]\n\
        movs r1, #0\n\
        movs r2, #0x9e\n\
        bl GameScript_PlaySound\n\
        mov r0, r8\n\
        bl GameStateRefreshMapMusic\n\
        b .L08017FFE\n\
        .align 2, 0\n\
        .L08017FB4: .4byte 0x00001054\n\
        .L08017FB8:\n\
        cmp r5, #0\n\
        bne .L08017FD0\n\
        cmp r4, #0\n\
        bne .L08017FD0\n\
        ldr r0, [r6, #0x14]\n\
        ldr r3, [r0, #0x64]\n\
        adds r0, r6, #0\n\
        movs r1, #0\n\
        movs r2, #3\n\
        bl _call_via_r3\n\
        b .L08017FFE\n\
        .L08017FD0:\n\
        cmp r5, #2\n\
        bne .L08017FE8\n\
        cmp r4, #0\n\
        bne .L08017FE8\n\
        ldr r0, [r6, #0x14]\n\
        ldr r3, [r0, #0x64]\n\
        adds r0, r6, #0\n\
        movs r1, #0\n\
        movs r2, #4\n\
        bl _call_via_r3\n\
        b .L08017FFE\n\
        .L08017FE8:\n\
        cmp r5, #4\n\
        bne .L08017FFE\n\
        cmp r4, #0\n\
        bne .L08017FFE\n\
        ldr r0, [r6, #0x14]\n\
        ldr r3, [r0, #0x64]\n\
        adds r0, r6, #0\n\
        movs r1, #0\n\
        movs r2, #5\n\
        bl _call_via_r3\n\
        .L08017FFE:\n\
        movs r2, #1\n\
        str r2, [sp, #0x34]\n\
        .L08018002:\n\
        mov r5, r8\n\
        adds r5, #8\n\
        movs r7, #0xcc\n\
        lsls r7, r7, #1\n\
        add r7, r8\n\
        ldr r3, [sp, #0x28]\n\
        ldr r0, [r3]\n\
        str r0, [sp, #0x20]\n\
        add r0, sp, #0x34\n\
        ldrb r1, [r0]\n\
        mov r0, sb\n\
        strb r1, [r0, #4]\n\
        cmp r5, r7\n\
        beq .L08018064\n\
        .L0801801E:\n\
        ldr r4, [r5]\n\
        adds r6, r4, #0\n\
        cmp r4, #0\n\
        beq .L0801805E\n\
        ldr r0, [r4, #0x14]\n\
        ldr r1, [r0, #0x28]\n\
        adds r0, r4, #0\n\
        bl _call_via_r1\n\
        lsls r0, r0, #0x18\n\
        cmp r0, #0\n\
        beq .L08018044\n\
        ldr r0, [r4, #0x14]\n\
        ldr r2, [r0, #0x2c]\n\
        adds r0, r4, #0\n\
        mov r1, sb\n\
        bl _call_via_r2\n\
        b .L0801805E\n\
        .L08018044:\n\
        mov r1, sl\n\
        cmp r1, #0\n\
        beq .L08018052\n\
        ldr r2, [sp, #0x30]\n\
        ldrh r4, [r4, #4]\n\
        cmp r2, r4\n\
        bne .L0801805E\n\
        .L08018052:\n\
        ldr r0, [r6, #0x14]\n\
        ldr r2, [r0, #0x18]\n\
        adds r0, r6, #0\n\
        mov r1, sb\n\
        bl _call_via_r2\n\
        .L0801805E:\n\
        adds r5, #4\n\
        cmp r5, r7\n\
        bne .L0801801E\n\
        .L08018064:\n\
        ldr r0, .L080180AC @ =0x0000107C\n\
        add r0, r8\n\
        ldr r0, [r0]\n\
        cmp r0, #0\n\
        beq .L08018072\n\
        bl UpdateGameStateMapOverlay\n\
        .L08018072:\n\
        ldr r0, .L080180B0 @ =0x00001028\n\
        add r0, r8\n\
        ldr r0, [r0]\n\
        cmp r0, #0\n\
        beq .L08018080\n\
        bl UpdateMapTileEffectQueue\n\
        .L08018080:\n\
        movs r6, #0\n\
        ldr r5, .L080180B4 @ =0x0000106C\n\
        add r5, r8\n\
        .L08018086:\n\
        ldr r4, [r5]\n\
        cmp r4, #0\n\
        beq .L080180BC\n\
        adds r1, r4, #0\n\
        adds r1, #0x3f\n\
        ldrb r0, [r1]\n\
        cmp r0, #0\n\
        bne .L080180B8\n\
        adds r0, r4, #0\n\
        adds r0, #0x28\n\
        bl func_0805E8F0\n\
        lsls r0, r0, #0x1e\n\
        cmp r0, #0\n\
        bge .L080180BC\n\
        adds r1, r4, #0\n\
        adds r1, #0x3c\n\
        movs r0, #1\n\
        b .L080180BA\n\
        .align 2, 0\n\
        .L080180AC: .4byte 0x0000107C\n\
        .L080180B0: .4byte 0x00001028\n\
        .L080180B4: .4byte 0x0000106C\n\
        .L080180B8:\n\
        movs r0, #0\n\
        .L080180BA:\n\
        strb r0, [r1]\n\
        .L080180BC:\n\
        adds r5, #4\n\
        adds r6, #1\n\
        cmp r6, #1\n\
        bls .L08018086\n\
        movs r6, #0\n\
        ldr r5, .L080180F0 @ =0x00001074\n\
        add r5, r8\n\
        .L080180CA:\n\
        ldr r4, [r5]\n\
        cmp r4, #0\n\
        beq .L080180F8\n\
        adds r1, r4, #0\n\
        adds r1, #0x3f\n\
        ldrb r0, [r1]\n\
        cmp r0, #0\n\
        bne .L080180F4\n\
        adds r0, r4, #0\n\
        adds r0, #0x28\n\
        bl func_0805E8F0\n\
        lsls r0, r0, #0x1e\n\
        cmp r0, #0\n\
        bge .L080180F8\n\
        adds r1, r4, #0\n\
        adds r1, #0x3c\n\
        movs r0, #1\n\
        b .L080180F6\n\
        .align 2, 0\n\
        .L080180F0: .4byte 0x00001074\n\
        .L080180F4:\n\
        movs r0, #0\n\
        .L080180F6:\n\
        strb r0, [r1]\n\
        .L080180F8:\n\
        adds r5, #4\n\
        adds r6, #1\n\
        cmp r6, #1\n\
        bls .L080180CA\n\
        movs r3, #0\n\
        mov sl, r3\n\
        ldr r0, .L08018130 @ =0x00001088\n\
        add r0, r8\n\
        mov sb, r0\n\
        movs r6, #0x84\n\
        lsls r6, r6, #5\n\
        add r6, r8\n\
        .L08018110:\n\
        ldrb r1, [r6, #1]\n\
        lsls r0, r1, #0x1e\n\
        lsrs r7, r0, #0x1e\n\
        cmp r7, #1\n\
        beq .L0801811C\n\
        b .L0801823A\n\
        .L0801811C:\n\
        lsls r0, r1, #0x1c\n\
        lsrs r5, r0, #0x1e\n\
        cmp r5, #1\n\
        beq .L080181A4\n\
        cmp r5, #1\n\
        bgt .L08018134\n\
        cmp r5, #0\n\
        beq .L0801813A\n\
        b .L0801823A\n\
        .align 2, 0\n\
        .L08018130: .4byte 0x00001088\n\
        .L08018134:\n\
        cmp r5, #2\n\
        beq .L080181E0\n\
        b .L0801823A\n\
        .L0801813A:\n\
        ldr r4, [r6, #8]\n\
        adds r1, r4, #0\n\
        adds r1, #0x3f\n\
        ldrb r0, [r1]\n\
        cmp r0, #0\n\
        bne .L08018160\n\
        adds r0, r4, #0\n\
        adds r0, #0x28\n\
        bl func_0805E8F0\n\
        adds r1, r0, #0\n\
        lsls r0, r1, #0x1e\n\
        cmp r0, #0\n\
        bge .L0801815C\n\
        adds r0, r4, #0\n\
        adds r0, #0x3c\n\
        strb r7, [r0]\n\
        .L0801815C:\n\
        adds r0, r1, #0\n\
        b .L08018164\n\
        .L08018160:\n\
        strb r5, [r1]\n\
        movs r0, #2\n\
        .L08018164:\n\
        lsls r0, r0, #0x1d\n\
        cmp r0, #0\n\
        bge .L0801823A\n\
        ldrb r1, [r6, #1]\n\
        movs r2, #0xd\n\
        rsbs r2, r2, #0\n\
        adds r0, r2, #0\n\
        ands r1, r0\n\
        movs r0, #4\n\
        orrs r1, r0\n\
        strb r1, [r6, #1]\n\
        ldr r4, [r6, #8]\n\
        adds r0, r4, #0\n\
        adds r0, #0x28\n\
        ldr r1, .L080181A0 @ =0x0000086B\n\
        bl func_0805E860\n\
        adds r0, r4, #0\n\
        adds r0, #0x3c\n\
        movs r2, #0\n\
        movs r1, #1\n\
        strb r1, [r0]\n\
        adds r0, #2\n\
        strb r2, [r0]\n\
        adds r0, #1\n\
        strb r1, [r0]\n\
        movs r0, #0x78\n\
        strb r0, [r6]\n\
        b .L0801823A\n\
        .align 2, 0\n\
        .L080181A0: .4byte 0x0000086B\n\
        .L080181A4:\n\
        ldrb r0, [r6]\n\
        subs r0, #1\n\
        strb r0, [r6]\n\
        lsls r0, r0, #0x18\n\
        lsrs r7, r0, #0x18\n\
        cmp r7, #0\n\
        bne .L0801823A\n\
        movs r3, #0xd\n\
        rsbs r3, r3, #0\n\
        adds r0, r3, #0\n\
        ands r0, r1\n\
        movs r1, #8\n\
        orrs r0, r1\n\
        strb r0, [r6, #1]\n\
        ldr r4, [r6, #8]\n\
        adds r0, r4, #0\n\
        adds r0, #0x28\n\
        ldr r1, .L080181DC @ =0x00000873\n\
        bl func_0805E860\n\
        adds r0, r4, #0\n\
        adds r0, #0x3c\n\
        strb r5, [r0]\n\
        adds r0, #2\n\
        strb r7, [r0]\n\
        adds r0, #1\n\
        strb r5, [r0]\n\
        b .L0801823A\n\
        .align 2, 0\n\
        .L080181DC: .4byte 0x00000873\n\
        .L080181E0:\n\
        ldr r4, [r6, #8]\n\
        adds r1, r4, #0\n\
        adds r1, #0x3f\n\
        ldrb r0, [r1]\n\
        cmp r0, #0\n\
        bne .L08018206\n\
        adds r0, r4, #0\n\
        adds r0, #0x28\n\
        bl func_0805E8F0\n\
        adds r1, r0, #0\n\
        lsls r0, r1, #0x1e\n\
        cmp r0, #0\n\
        bge .L08018202\n\
        adds r0, r4, #0\n\
        adds r0, #0x3c\n\
        strb r7, [r0]\n\
        .L08018202:\n\
        adds r0, r1, #0\n\
        b .L0801820C\n\
        .L08018206:\n\
        movs r0, #0\n\
        strb r0, [r1]\n\
        movs r0, #2\n\
        .L0801820C:\n\
        lsls r0, r0, #0x1d\n\
        cmp r0, #0\n\
        bge .L0801823A\n\
        ldrb r0, [r6, #1]\n\
        movs r2, #4\n\
        rsbs r2, r2, #0\n\
        adds r1, r2, #0\n\
        ands r0, r1\n\
        strb r0, [r6, #1]\n\
        mov r4, sb\n\
        movs r5, #0\n\
        ldr r1, [r6, #8]\n\
        cmp r5, r1\n\
        beq .L08018238\n\
        cmp r1, #0\n\
        beq .L08018238\n\
        ldr r0, [r1, #0x24]\n\
        ldr r2, [r0, #8]\n\
        adds r0, r1, #0\n\
        movs r1, #3\n\
        bl _call_via_r2\n\
        .L08018238:\n\
        str r5, [r4]\n\
        .L0801823A:\n\
        movs r3, #0xc\n\
        add sb, r3\n\
        adds r6, #0xc\n\
        movs r0, #1\n\
        add sl, r0\n\
        mov r1, sl\n\
        cmp r1, #3\n\
        bhi .L0801824C\n\
        b .L08018110\n\
        .L0801824C:\n\
        ldr r0, .L080182B4 @ =0x0000103C\n\
        add r0, r8\n\
        ldrb r0, [r0]\n\
        cmp r0, #0\n\
        bne .L08018268\n\
        mov r3, r8\n\
        ldr r2, [r3, #8]\n\
        ldr r0, [r3, #4]\n\
        movs r3, #0xa\n\
        ldrsh r1, [r2, r3]\n\
        movs r3, #0xe\n\
        ldrsh r2, [r2, r3]\n\
        bl SetMapCameraPosition\n\
        .L08018268:\n\
        ldr r4, .L080182B8 @ =0x00001038\n\
        add r4, r8\n\
        ldr r0, [r4]\n\
        ldr r1, .L080182BC @ =0x00001BD8\n\
        adds r0, r0, r1\n\
        bl func_0800E4FC\n\
        ldr r2, [sp, #0x2c]\n\
        cmp r0, r2\n\
        beq .L080182A2\n\
        ldr r0, .L080182C0 @ =0x00001054\n\
        add r0, r8\n\
        ldr r0, [r0]\n\
        bl GameScript_IsMusicActive\n\
        lsls r0, r0, #0x18\n\
        cmp r0, #0\n\
        beq .L080182A2\n\
        ldr r0, [r4]\n\
        ldr r3, .L080182C4 @ =0x0000214C\n\
        adds r0, r0, r3\n\
        bl HasPendingScriptEvents\n\
        lsls r0, r0, #0x18\n\
        cmp r0, #0\n\
        bne .L080182A2\n\
        mov r0, r8\n\
        bl GameStateRefreshMapMusic\n\
        .L080182A2:\n\
        add sp, #0x3c\n\
        pop {r3, r4, r5}\n\
        mov r8, r3\n\
        mov sb, r4\n\
        mov sl, r5\n\
        pop {r4, r5, r6, r7}\n\
        pop {r0}\n\
        bx r0\n\
        .align 2, 0\n\
        .L080182B4: .4byte 0x0000103C\n\
        .L080182B8: .4byte 0x00001038\n\
        .L080182BC: .4byte 0x00001BD8\n\
        .L080182C0: .4byte 0x00001054\n\
        .L080182C4: .4byte 0x0000214C");
}

#endif

// 0x080182C8
struct DmaTransferQueue;
struct FixedSpriteOverlay;
struct GameStateMapOverlay;
EC void QueueFixedSpriteOverlayGraphics(FixedSpriteOverlay &, DmaTransferQueue &);
EC void QueueGameStateMapOverlayGraphics(GameStateMapOverlay &, DmaTransferQueue &);

// Draw parameter block handed to the map scene's Draw: word 0 is the
// DmaTransferQueue the overlay graphics are queued into, word 2's low byte is
// the tilemap scroll origin, and words 0..3 also feed the view's frame call.
struct GameStateMapDrawParam
{
    DmaTransferQueue * dmaQueue;
    u32 viewportBase;
    u8 scrollOrigin;
    u8 pad_9[3];
    u32 clipFlags;
};

// One drawable overlay layer on the map scene: a sprite-animated object with
// flag bytes at +0x3C (pending draw), +0x3D (suppress), +0x3F (state), its
// animation state at +0x28 and its frame table at +0x2C indexed by +0x34.
struct GameStateMapDrawLayer
{
    void * methodTable;        // +0x00
    u32 flags;                 // +0x04
    u32 pad_8[8];
    void * animation;          // +0x28, passed to func_0805E8F0 / func_0805E860
    u16 * frames;              // +0x2C
    u32 pad_30;
    u16 frameIndex;            // +0x34
    u16 pad_36;
    u32 pad_38;
    u8 pendingDraw;            // +0x3C
    u8 suppressDraw;           // +0x3D
    u8 activateFlag;           // +0x3E
    u8 stateFlag;              // +0x3F
};

struct OamBuffer;

// The map scene's Draw-facing surface: vfunc[0x14] returns the current map
// id (region/weather kind), vfunc[0x18]/vfunc[0x1C] the camera x/y, and a
// view object at runtime+0x90 receives the frame arguments each frame.
struct GameStateMapDrawView
{
    void ** vtable;                       // +0x00
    GameStateRuntime * runtime;           // +0x04
    void * primaryObject;                 // +0x08 (methods at +0x14)
    STRUCT_PAD(0x0C, 0x19C);
    u8 drawFlags[0x20];                   // +0x19C, cleared every frame
    u8 objectMarkers[0xA54];              // +0x1BC, 0x84-byte blocks
    u8 markerIndex;                       // +0xC14
    u8 markerLimit;                       // +0xC15
    u8 pad_C16[0x107];
    u8 markerIds[0x78];                   // +0xD1D, 12-byte entries
    u8 pad_D95[0x1B];
    u8 prevFieldObjectCount;              // +0xDB0
    u8 fieldObjectCount;                  // +0xDB1
    u8 pad_DB2[0x372];
    FixedSpriteOverlay * fixedOverlay;    // +0x1024
    void * hudObject;                     // +0x1028
    u32 pad_102C[0xC];
    void * overlayContext;                // +0x1058
    GameStateMapDrawLayer * mainLayer;    // +0x105C
    u8 pendingLayerReset;                 // +0x1060
    u8 pad_1061[0x1B];
    GameStateMapOverlay * mapOverlay;     // +0x107C
};

EC void * func_080A480C(void * object, void * context);
EC void func_080AB410(void * object, void * out, void * arg);
EC u32 func_030004DC(void * object, i32 x, i32 y, u32 mask, u32 clip, u32 * out);
EC void DrawMapOverlayParticles(GameStateMapOverlay & overlay, OamBuffer & sprites);

#if defined(NONMATCHING) && NONMATCHING != 0

// Resolves the layer's current frame image through its animation method
// table, then draws it camera-relative when it is on-screen and enabled.
static u32 SECTION(".text.game_state_08017C30") GameStateDrawMapLayer(GameStateMapDrawLayer * layer, i32 relX, i32 relY,
    GameStateMapDrawParam const * frameParam, void * sceneContext)
{
    void ** animMethods = *static_cast<void ***>(layer->animation);
    (*reinterpret_cast<void (**)(void *, u32)>(&animMethods[0x10 / 4]))(
        layer->animation, layer->frames[layer->frameIndex * 2]);
    if (layer->flags != 0)
        return 0;
    u32 out[5];
    out[0] = 0x01FFFFFF;
    out[4] = layer->frames[6];
    if (!func_030004DC(layer, relX, relY, 0xFF, out[0], &out[1]))
        return 0;
    if (layer->pendingDraw == 0 || layer->suppressDraw != 0)
        return 0;
    func_080A480C(layer, sceneContext);
    return 1;
}

EC void SECTION(".text.game_state_08017C30") GameStateMapScene_Draw(GameStateMapDrawView * scene, GameStateMapDrawParam * frameParam)
{
    memset(scene->drawFlags, 0, sizeof(scene->drawFlags));

    if (scene->fixedOverlay != nullptr)
    {
        u8 * dirty = reinterpret_cast<u8 *>(scene->fixedOverlay) + 0x9C;
        if (*dirty != 0)
        {
            QueueFixedSpriteOverlayGraphics(*scene->fixedOverlay, *frameParam->dmaQueue);
            *dirty = 0;
        }
    }
    if (scene->mapOverlay != nullptr)
    {
        u8 * dirty = reinterpret_cast<u8 *>(scene->mapOverlay) + 0xE5;
        if (*dirty != 0)
        {
            QueueGameStateMapOverlayGraphics(*scene->mapOverlay, *frameParam->dmaQueue);
            *dirty = 0;
        }
    }

    // Forward the frame arguments to the view object hung off the runtime.
    void * view = reinterpret_cast<u8 *>(scene->runtime) + 0x90;
    void ** viewTable = *static_cast<void ***>(view);
    (*reinterpret_cast<void (**)(void *, u32, u32, u32)>(&viewTable[0x10 / 4]))(
        view, reinterpret_cast<u32>(frameParam->dmaQueue), frameParam->viewportBase,
        frameParam->clipFlags);

    scene->fieldObjectCount = scene->prevFieldObjectCount;
    for (u32 i = 0; i < scene->markerLimit; i++)
    {
        i8 marker = static_cast<i8>(scene->markerIds[i * 0xC]);
        if (marker >= 0)
            scene->objectMarkers[marker * 0x84 + 0x80] = 0xFF;
    }
    scene->markerIndex = 0;

    // Sprite output slots (three 0x204-byte OAM entries) plus the draw
    // context handed to each object method.
    u8 spriteSlots[0xC14]; // matches the real frame: slots live from sp+0x14 to sp+0xC28
    memset(spriteSlots, 0, sizeof(spriteSlots));
    struct
    {
        DmaTransferQueue * dmaQueue;
        u32 viewportBase;
        u8 * slots;
        i16 cameraX;
        i16 cameraY;
    } drawContext = {
        frameParam->dmaQueue, frameParam->viewportBase, spriteSlots, 0, 0
    };

    // The frame dispatches method 0x1C on the DmaTransferQueue carried by the
    // frame parameters, with the shared draw context as its argument.
    if (frameParam->dmaQueue != nullptr)
    {
        void * methodTable = *reinterpret_cast<void **>(
            reinterpret_cast<u8 *>(frameParam->dmaQueue) + 0x14);
        void ** methodSlots = static_cast<void **>(methodTable);
        (*reinterpret_cast<void (**)(void *, void *)>(
            &methodSlots[0x1C / 4]))(frameParam->dmaQueue, &drawContext);
    }
    if (scene->mapOverlay != nullptr)
        DrawMapOverlayParticles(*scene->mapOverlay,
            *reinterpret_cast<OamBuffer *>(spriteSlots));
    if (scene->hudObject != nullptr)
        func_080AB410(frameParam->dmaQueue, spriteSlots, frameParam->dmaQueue);

    GameStateMapDrawLayer * layer = scene->mainLayer;
    if (layer == nullptr)
        return;

    u32 animState;
    if (layer->stateFlag != 0)
    {
        layer->stateFlag = 0;
        animState = 2;
    }
    else
    {
        animState = func_0805E8F0(layer->animation);
        if (static_cast<i32>(animState << 0x1E) < 0)
            layer->pendingDraw = 1;
    }
    if (static_cast<i32>(animState << 0x1D) < 0 && scene->pendingLayerReset != 0)
    {
        scene->pendingLayerReset = 0;
        func_0805E860(layer->animation, 1);
        layer->pendingDraw = 1;
        layer->suppressDraw = 0;
        layer->activateFlag = 1;
    }

    // Pick the overlay draw origin from the map kind reported by the scene:
    // vfunc[0x14] minus 0xA selects one of five camera-relative bases.
    i32 mapKind = (*reinterpret_cast<i32 (**)(GameStateMapDrawView *)>(
        &scene->vtable[0x14 / 4]))(scene);
    i32 base;
    switch (mapKind - 0xA)
    {
    case 0:  base = 0x18; break;
    case 8:  base = 0x68; break;
    case 17: base = 0x38; break;
    case 19: base = 0x30; break;
    case 29: base = 0x18; break;
    default: return;
    }
    i32 cameraX = (*reinterpret_cast<i32 (**)(GameStateMapDrawView *)>(
        &scene->vtable[0x18 / 4]))(scene);
    i32 cameraY = (*reinterpret_cast<i32 (**)(GameStateMapDrawView *)>(
        &scene->vtable[0x1C / 4]))(scene);
    GameStateDrawMapLayer(layer, base - cameraX, 0x30 - cameraY,
        frameParam, scene->primaryObject);
}

#else

EC void NAKED SECTION(".text.game_state_08017C30") GameStateMapScene_Draw(GameStateMapDrawView * scene, GameStateMapDrawParam * frameParam)
{
    asm_unified("\
        GameStateMapScene_Draw: @ 0x080182C8\n\
        push {r4, r5, r6, r7, lr}\n\
        mov r7, sl\n\
        mov r6, sb\n\
        mov r5, r8\n\
        push {r5, r6, r7}\n\
        ldr r4, .L080184E4 @ =0xFFFFF320\n\
        add sp, r4\n\
        mov sb, r0\n\
        ldr r0, .L080184E8 @ =0x00000C6C\n\
        add r0, sp\n\
        str r1, [r0]\n\
        movs r0, #0\n\
        ldr r1, .L080184EC @ =0x00000C58\n\
        add r1, sp\n\
        str r0, [r1]\n\
        movs r1, #0xce\n\
        lsls r1, r1, #1\n\
        add r1, sb\n\
        movs r2, #0x20\n\
        ldr r0, .L080184EC @ =0x00000C58\n\
        add r0, sp\n\
        ldr r0, [r0]\n\
        .L080182F4:\n\
        strb r0, [r1]\n\
        subs r2, #1\n\
        adds r1, #1\n\
        cmp r2, #0\n\
        bgt .L080182F4\n\
        ldr r0, .L080184F0 @ =0x00001024\n\
        add r0, sb\n\
        ldr r2, [r0]\n\
        ldr r3, .L080184E8 @ =0x00000C6C\n\
        add r3, sp\n\
        ldr r3, [r3]\n\
        ldr r1, [r3]\n\
        adds r4, r2, #0\n\
        adds r4, #0x9c\n\
        ldrb r0, [r4]\n\
        cmp r0, #0\n\
        beq .L08018320\n\
        adds r0, r2, #0\n\
        bl QueueFixedSpriteOverlayGraphics\n\
        movs r0, #0\n\
        strb r0, [r4]\n\
        .L08018320:\n\
        ldr r0, .L080184F4 @ =0x0000107C\n\
        add r0, sb\n\
        ldr r2, [r0]\n\
        cmp r2, #0\n\
        beq .L08018346\n\
        ldr r4, .L080184E8 @ =0x00000C6C\n\
        add r4, sp\n\
        ldr r4, [r4]\n\
        ldr r1, [r4]\n\
        adds r4, r2, #0\n\
        adds r4, #0xe5\n\
        ldrb r0, [r4]\n\
        cmp r0, #0\n\
        beq .L08018346\n\
        adds r0, r2, #0\n\
        bl QueueGameStateMapOverlayGraphics\n\
        movs r0, #0\n\
        strb r0, [r4]\n\
        .L08018346:\n\
        mov r5, sb\n\
        ldr r0, [r5, #4]\n\
        adds r1, r0, #0\n\
        adds r1, #0x90\n\
        ldr r4, [r1]\n\
        ldr r6, .L080184E8 @ =0x00000C6C\n\
        add r6, sp\n\
        ldr r6, [r6]\n\
        ldr r1, [r6]\n\
        ldr r2, [r6, #4]\n\
        ldr r3, [r6, #0xc]\n\
        ldr r4, [r4, #0x10]\n\
        bl _call_via_r4\n\
        movs r4, #0xce\n\
        lsls r4, r4, #1\n\
        add r4, sb\n\
        movs r2, #0xdb\n\
        lsls r2, r2, #4\n\
        add r2, sb\n\
        ldrb r0, [r2]\n\
        ldr r1, .L080184F8 @ =0x00000DB1\n\
        add r1, sb\n\
        strb r0, [r1]\n\
        movs r3, #0\n\
        ldr r6, .L080184FC @ =0x00000CBC\n\
        add r6, sp\n\
        str r2, [r6]\n\
        movs r0, #0xcc\n\
        lsls r0, r0, #4\n\
        add r0, sp\n\
        str r1, [r0]\n\
        ldrb r1, [r1]\n\
        cmp r3, r1\n\
        bhs .L080183BE\n\
        movs r5, #0xde\n\
        lsls r5, r5, #1\n\
        add r5, sb\n\
        ldr r2, .L08018500 @ =0x00000D1D\n\
        add r2, sb\n\
        .L08018396:\n\
        ldrb r0, [r2]\n\
        lsrs r0, r0, #7\n\
        cmp r0, #0\n\
        bne .L080183B0\n\
        movs r0, #0\n\
        ldrsb r0, [r2, r0]\n\
        lsls r1, r0, #5\n\
        adds r1, r1, r0\n\
        lsls r1, r1, #2\n\
        adds r1, r5, r1\n\
        adds r1, #0x80\n\
        movs r0, #0xff\n\
        strb r0, [r1]\n\
        .L080183B0:\n\
        adds r2, #0xc\n\
        adds r3, #1\n\
        ldr r6, .L08018504 @ =0x00000C15\n\
        adds r0, r4, r6\n\
        ldrb r0, [r0]\n\
        cmp r3, r0\n\
        blo .L08018396\n\
        .L080183BE:\n\
        ldr r1, .L08018508 @ =0x00000C14\n\
        adds r0, r4, r1\n\
        movs r2, #0\n\
        strb r2, [r0]\n\
        ldr r3, .L080184E8 @ =0x00000C6C\n\
        add r3, sp\n\
        ldr r3, [r3]\n\
        ldr r0, [r3, #8]\n\
        ldrb r1, [r0]\n\
        movs r0, #0x7c\n\
        subs r0, r0, r1\n\
        movs r4, #0xc7\n\
        lsls r4, r4, #4\n\
        add r4, sp\n\
        str r0, [r4]\n\
        cmp r0, #0x80\n\
        bls .L080183E4\n\
        bl .L08019870\n\
        .L080183E4:\n\
        add r0, sp, #0x14\n\
        strb r2, [r0]\n\
        add r0, sp, #0x18\n\
        movs r1, #3\n\
        mov r5, sb\n\
        ldr r4, [r5]\n\
        mov r6, sb\n\
        adds r6, #8\n\
        ldr r2, .L0801850C @ =0x00000C5C\n\
        add r2, sp\n\
        movs r3, #0xcb\n\
        lsls r3, r3, #4\n\
        add r3, sp\n\
        str r2, [r3]\n\
        movs r5, #0xcc\n\
        lsls r5, r5, #1\n\
        add r5, sb\n\
        ldr r2, .L08018510 @ =0x00000CC4\n\
        add r2, sp\n\
        str r5, [r2]\n\
        ldr r3, .L08018514 @ =0x00000828\n\
        add r3, sp\n\
        ldr r5, .L08018518 @ =0x00000CC8\n\
        add r5, sp\n\
        str r3, [r5]\n\
        movs r3, #0\n\
        movs r2, #1\n\
        rsbs r2, r2, #0\n\
        .L0801841C:\n\
        str r3, [r0]\n\
        movs r5, #0x81\n\
        lsls r5, r5, #2\n\
        adds r0, r0, r5\n\
        subs r1, #1\n\
        cmp r1, r2\n\
        bne .L0801841C\n\
        ldr r1, [r4, #0x18]\n\
        mov r0, sb\n\
        bl _call_via_r1\n\
        adds r4, r0, #0\n\
        mov r1, sb\n\
        ldr r0, [r1]\n\
        ldr r1, [r0, #0x1c]\n\
        mov r0, sb\n\
        bl _call_via_r1\n\
        ldr r5, .L0801851C @ =0x00000C28\n\
        add r5, sp\n\
        ldr r2, .L080184E8 @ =0x00000C6C\n\
        add r2, sp\n\
        ldr r2, [r2]\n\
        ldr r1, [r2]\n\
        ldr r2, [r2, #4]\n\
        str r1, [r5]\n\
        str r2, [r5, #4]\n\
        add r1, sp, #0x14\n\
        str r1, [r5, #8]\n\
        strh r4, [r5, #0xc]\n\
        strh r0, [r5, #0xe]\n\
        ldr r2, .L08018520 @ =0x00000C98\n\
        add r2, sp\n\
        str r6, [r2]\n\
        ldr r3, .L08018524 @ =0x00000C74\n\
        add r3, sp\n\
        str r6, [r3]\n\
        ldr r4, [r2]\n\
        ldr r1, [r4]\n\
        cmp r1, #0\n\
        beq .L0801847A\n\
        ldr r0, [r1, #0x14]\n\
        ldr r2, [r0, #0x1c]\n\
        adds r0, r1, #0\n\
        adds r1, r5, #0\n\
        bl _call_via_r2\n\
        .L0801847A:\n\
        ldr r0, .L080184F4 @ =0x0000107C\n\
        add r0, sb\n\
        ldr r0, [r0]\n\
        cmp r0, #0\n\
        beq .L0801848A\n\
        add r1, sp, #0x14\n\
        bl DrawMapOverlayParticles\n\
        .L0801848A:\n\
        ldr r0, .L08018528 @ =0x00001028\n\
        add r0, sb\n\
        ldr r0, [r0]\n\
        cmp r0, #0\n\
        beq .L0801849C\n\
        ldr r2, [r5]\n\
        add r1, sp, #0x14\n\
        bl func_080AB410\n\
        .L0801849C:\n\
        ldr r1, [r5]\n\
        ldr r2, [r5, #8]\n\
        ldr r0, .L0801850C @ =0x00000C5C\n\
        add r0, sp\n\
        str r1, [r0]\n\
        movs r5, #0xcb\n\
        lsls r5, r5, #4\n\
        add r5, sp\n\
        ldr r5, [r5]\n\
        str r2, [r5, #4]\n\
        ldr r0, .L0801852C @ =0x0000105C\n\
        add r0, sb\n\
        ldr r4, [r0]\n\
        cmp r4, #0\n\
        bne .L080184BC\n\
        b .L0801887E\n\
        .L080184BC:\n\
        movs r5, #0\n\
        adds r1, r4, #0\n\
        adds r1, #0x3f\n\
        ldrb r0, [r1]\n\
        cmp r0, #0\n\
        bne .L08018530\n\
        adds r0, r4, #0\n\
        adds r0, #0x28\n\
        bl func_0805E8F0\n\
        adds r2, r0, #0\n\
        lsls r0, r2, #0x1e\n\
        cmp r0, #0\n\
        bge .L080184E0\n\
        adds r1, r4, #0\n\
        adds r1, #0x3c\n\
        movs r0, #1\n\
        strb r0, [r1]\n\
        .L080184E0:\n\
        adds r0, r2, #0\n\
        b .L08018536\n\
        .align 2, 0\n\
        .L080184E4: .4byte 0xFFFFF320\n\
        .L080184E8: .4byte 0x00000C6C\n\
        .L080184EC: .4byte 0x00000C58\n\
        .L080184F0: .4byte 0x00001024\n\
        .L080184F4: .4byte 0x0000107C\n\
        .L080184F8: .4byte 0x00000DB1\n\
        .L080184FC: .4byte 0x00000CBC\n\
        .L08018500: .4byte 0x00000D1D\n\
        .L08018504: .4byte 0x00000C15\n\
        .L08018508: .4byte 0x00000C14\n\
        .L0801850C: .4byte 0x00000C5C\n\
        .L08018510: .4byte 0x00000CC4\n\
        .L08018514: .4byte 0x00000828\n\
        .L08018518: .4byte 0x00000CC8\n\
        .L0801851C: .4byte 0x00000C28\n\
        .L08018520: .4byte 0x00000C98\n\
        .L08018524: .4byte 0x00000C74\n\
        .L08018528: .4byte 0x00001028\n\
        .L0801852C: .4byte 0x0000105C\n\
        .L08018530:\n\
        movs r0, #0\n\
        strb r0, [r1]\n\
        movs r0, #2\n\
        .L08018536:\n\
        lsls r0, r0, #0x1d\n\
        cmp r0, #0\n\
        bge .L0801854A\n\
        movs r0, #0x83\n\
        lsls r0, r0, #5\n\
        add r0, sb\n\
        ldrb r0, [r0]\n\
        cmp r0, #0\n\
        beq .L0801854A\n\
        movs r5, #1\n\
        .L0801854A:\n\
        cmp r5, #0\n\
        beq .L08018578\n\
        movs r0, #0x83\n\
        lsls r0, r0, #5\n\
        add r0, sb\n\
        movs r4, #0\n\
        strb r4, [r0]\n\
        ldr r0, .L08018598 @ =0x0000105C\n\
        add r0, sb\n\
        ldr r5, [r0]\n\
        adds r0, r5, #0\n\
        adds r0, #0x28\n\
        movs r1, #1\n\
        bl func_0805E860\n\
        adds r0, r5, #0\n\
        adds r0, #0x3c\n\
        movs r1, #1\n\
        strb r1, [r0]\n\
        adds r0, #2\n\
        strb r4, [r0]\n\
        adds r0, #1\n\
        strb r1, [r0]\n\
        .L08018578:\n\
        mov r6, sb\n\
        ldr r0, [r6]\n\
        ldr r1, [r0, #0x14]\n\
        mov r0, sb\n\
        bl _call_via_r1\n\
        subs r0, #0xa\n\
        cmp r0, #0x1d\n\
        bls .L0801858C\n\
        b .L0801887E\n\
        .L0801858C:\n\
        lsls r0, r0, #2\n\
        ldr r1, .L0801859C @ =.L080185A0\n\
        adds r0, r0, r1\n\
        ldr r0, [r0]\n\
        mov pc, r0\n\
        .align 2, 0\n\
        .L08018598: .4byte 0x0000105C\n\
        .L0801859C: .4byte .L080185A0\n\
        .L080185A0: @ jump table\n\
        .4byte .L08018770 @ case 0\n\
        .4byte .L0801887E @ case 1\n\
        .4byte .L0801887E @ case 2\n\
        .4byte .L0801887E @ case 3\n\
        .4byte .L0801887E @ case 4\n\
        .4byte .L0801887E @ case 5\n\
        .4byte .L0801887E @ case 6\n\
        .4byte .L0801887E @ case 7\n\
        .4byte .L080186E2 @ case 8\n\
        .4byte .L0801887E @ case 9\n\
        .4byte .L0801887E @ case 10\n\
        .4byte .L0801887E @ case 11\n\
        .4byte .L0801887E @ case 12\n\
        .4byte .L0801887E @ case 13\n\
        .4byte .L0801887E @ case 14\n\
        .4byte .L0801887E @ case 15\n\
        .4byte .L0801887E @ case 16\n\
        .4byte .L0801878C @ case 17\n\
        .4byte .L0801887E @ case 18\n\
        .4byte .L08018618 @ case 19\n\
        .4byte .L0801887E @ case 20\n\
        .4byte .L0801887E @ case 21\n\
        .4byte .L0801887E @ case 22\n\
        .4byte .L0801887E @ case 23\n\
        .4byte .L0801887E @ case 24\n\
        .4byte .L0801887E @ case 25\n\
        .4byte .L0801887E @ case 26\n\
        .4byte .L0801887E @ case 27\n\
        .4byte .L0801887E @ case 28\n\
        .4byte .L08018754 @ case 29\n\
        .L08018618:\n\
        ldr r0, .L080186A0 @ =0x0000105C\n\
        add r0, sb\n\
        ldr r5, [r0]\n\
        mov r1, sb\n\
        ldr r0, [r1]\n\
        ldr r1, [r0, #0x18]\n\
        mov r0, sb\n\
        bl _call_via_r1\n\
        movs r4, #0x30\n\
        subs r0, r4, r0\n\
        mov r8, r0\n\
        mov r2, sb\n\
        ldr r0, [r2]\n\
        ldr r1, [r0, #0x1c]\n\
        mov r0, sb\n\
        bl _call_via_r1\n\
        subs r7, r4, r0\n\
        movs r3, #0xcb\n\
        lsls r3, r3, #4\n\
        add r3, sp\n\
        ldr r3, [r3]\n\
        mov sl, r3\n\
        ldr r4, .L080186A4 @ =0x00000C38\n\
        add r4, sp\n\
        ldr r1, [r5, #0x28]\n\
        ldr r3, [r1]\n\
        ldrh r2, [r5, #0x34]\n\
        lsls r2, r2, #2\n\
        ldr r0, [r5, #0x2c]\n\
        adds r0, r0, r2\n\
        ldrh r2, [r0]\n\
        adds r0, r4, #0\n\
        ldr r3, [r3, #0x10]\n\
        bl _call_via_r3\n\
        adds r6, r4, #0\n\
        movs r0, #0xcb\n\
        lsls r0, r0, #4\n\
        add r0, sp\n\
        ldr r0, [r0]\n\
        ldr r4, [r0, #4]\n\
        adds r0, r5, #0\n\
        ldm r0!, {r3}\n\
        ldr r1, [r0, #4]\n\
        rsbs r0, r1, #0\n\
        orrs r0, r1\n\
        cmp r0, #0\n\
        bge .L080186B0\n\
        .L0801867C:\n\
        ldrh r1, [r5, #0xc]\n\
        adds r2, r5, #0\n\
        adds r2, #0x10\n\
        ldr r0, .L080186A8 @ =0x01FFFFFF\n\
        str r0, [sp]\n\
        str r6, [sp, #4]\n\
        str r3, [sp, #8]\n\
        str r1, [sp, #0xc]\n\
        str r2, [sp, #0x10]\n\
        adds r0, r4, #0\n\
        mov r1, r8\n\
        adds r2, r7, #0\n\
        movs r3, #0xff\n\
        ldr r4, .L080186AC @ =func_030004DC\n\
        bl _call_via_r4\n\
        b .L080186B2\n\
        .align 2, 0\n\
        .L080186A0: .4byte 0x0000105C\n\
        .L080186A4: .4byte 0x00000C38\n\
        .L080186A8: .4byte 0x01FFFFFF\n\
        .L080186AC: .4byte func_030004DC\n\
        .L080186B0:\n\
        movs r0, #0\n\
        .L080186B2:\n\
        cmp r0, #0\n\
        bne .L080186B8\n\
        b .L0801887E\n\
        .L080186B8:\n\
        adds r0, r5, #0\n\
        adds r0, #0x3c\n\
        ldrb r1, [r0]\n\
        adds r7, r0, #0\n\
        cmp r1, #0\n\
        bne .L080186C6\n\
        b .L0801887E\n\
        .L080186C6:\n\
        mov r2, sl\n\
        ldr r1, [r2]\n\
        adds r2, r6, #0\n\
        adds r2, #8\n\
        adds r0, r5, #0\n\
        bl func_080A480C\n\
        adds r0, r5, #0\n\
        adds r0, #0x3d\n\
        ldrb r0, [r0]\n\
        cmp r0, #0\n\
        beq .L080186E0\n\
        b .L08018852\n\
        .L080186E0:\n\
        b .L08018860\n\
        .L080186E2:\n\
        ldr r0, .L0801874C @ =0x0000105C\n\
        add r0, sb\n\
        ldr r4, [r0]\n\
        mov r3, sb\n\
        ldr r0, [r3]\n\
        ldr r1, [r0, #0x18]\n\
        mov r0, sb\n\
        bl _call_via_r1\n\
        movs r1, #0x68\n\
        .L080186F6:\n\
        subs r1, r1, r0\n\
        mov r8, r1\n\
        mov r5, sb\n\
        ldr r0, [r5]\n\
        ldr r1, [r0, #0x1c]\n\
        mov r0, sb\n\
        bl _call_via_r1\n\
        movs r1, #0x30\n\
        subs r7, r1, r0\n\
        adds r5, r4, #0\n\
        movs r6, #0xcb\n\
        lsls r6, r6, #4\n\
        add r6, sp\n\
        ldr r6, [r6]\n\
        mov sl, r6\n\
        ldr r4, .L08018750 @ =0x00000C38\n\
        add r4, sp\n\
        ldr r1, [r5, #0x28]\n\
        ldr r3, [r1]\n\
        ldrh r2, [r5, #0x34]\n\
        lsls r2, r2, #2\n\
        ldr r0, [r5, #0x2c]\n\
        adds r0, r0, r2\n\
        ldrh r2, [r0]\n\
        adds r0, r4, #0\n\
        ldr r3, [r3, #0x10]\n\
        bl _call_via_r3\n\
        adds r6, r4, #0\n\
        movs r0, #0xcb\n\
        lsls r0, r0, #4\n\
        add r0, sp\n\
        ldr r0, [r0]\n\
        ldr r4, [r0, #4]\n\
        adds r0, r5, #0\n\
        ldm r0!, {r3}\n\
        ldr r1, [r0, #4]\n\
        rsbs r0, r1, #0\n\
        orrs r0, r1\n\
        cmp r0, #0\n\
        blt .L0801867C\n\
        b .L080186B0\n\
        .align 2, 0\n\
        .L0801874C: .4byte 0x0000105C\n\
        .L08018750: .4byte 0x00000C38\n\
        .L08018754:\n\
        ldr r0, .L0801876C @ =0x0000105C\n\
        add r0, sb\n\
        ldr r4, [r0]\n\
        mov r3, sb\n\
        ldr r0, [r3]\n\
        ldr r1, [r0, #0x18]\n\
        mov r0, sb\n\
        bl _call_via_r1\n\
        movs r1, #0x18\n\
        b .L080186F6\n\
        .align 2, 0\n\
        .L0801876C: .4byte 0x0000105C\n\
        .L08018770:\n\
        ldr r0, .L08018788 @ =0x0000105C\n\
        add r0, sb\n\
        ldr r4, [r0]\n\
        mov r3, sb\n\
        ldr r0, [r3]\n\
        ldr r1, [r0, #0x18]\n\
        mov r0, sb\n\
        bl _call_via_r1\n\
        movs r1, #0x38\n\
        b .L080186F6\n\
        .align 2, 0\n\
        .L08018788: .4byte 0x0000105C\n\
        .L0801878C:\n\
        ldr r0, .L08018818 @ =0x0000105C\n\
        add r0, sb\n\
        ldr r4, [r0]\n\
        mov r3, sb\n\
        ldr r0, [r3]\n\
        ldr r1, [r0, #0x18]\n\
        mov r0, sb\n\
        bl _call_via_r1\n\
        movs r1, #0x68\n\
        subs r1, r1, r0\n\
        mov r8, r1\n\
        mov r5, sb\n\
        ldr r0, [r5]\n\
        ldr r1, [r0, #0x1c]\n\
        mov r0, sb\n\
        bl _call_via_r1\n\
        movs r1, #0x30\n\
        subs r7, r1, r0\n\
        adds r5, r4, #0\n\
        movs r6, #0xcb\n\
        lsls r6, r6, #4\n\
        add r6, sp\n\
        ldr r6, [r6]\n\
        mov sl, r6\n\
        ldr r4, .L0801881C @ =0x00000C38\n\
        add r4, sp\n\
        ldr r1, [r5, #0x28]\n\
        ldr r3, [r1]\n\
        ldrh r2, [r5, #0x34]\n\
        lsls r2, r2, #2\n\
        ldr r0, [r5, #0x2c]\n\
        adds r0, r0, r2\n\
        ldrh r2, [r0]\n\
        adds r0, r4, #0\n\
        ldr r3, [r3, #0x10]\n\
        bl _call_via_r3\n\
        adds r6, r4, #0\n\
        movs r0, #0xcb\n\
        lsls r0, r0, #4\n\
        add r0, sp\n\
        ldr r0, [r0]\n\
        ldr r4, [r0, #4]\n\
        adds r0, r5, #0\n\
        ldm r0!, {r3}\n\
        ldr r1, [r0, #4]\n\
        rsbs r0, r1, #0\n\
        orrs r0, r1\n\
        cmp r0, #0\n\
        bge .L08018828\n\
        ldrh r1, [r5, #0xc]\n\
        adds r2, r5, #0\n\
        adds r2, #0x10\n\
        ldr r0, .L08018820 @ =0x01FFFFFF\n\
        str r0, [sp]\n\
        str r6, [sp, #4]\n\
        str r3, [sp, #8]\n\
        str r1, [sp, #0xc]\n\
        str r2, [sp, #0x10]\n\
        adds r0, r4, #0\n\
        mov r1, r8\n\
        adds r2, r7, #0\n\
        movs r3, #0xff\n\
        ldr r4, .L08018824 @ =func_030004DC\n\
        bl _call_via_r4\n\
        b .L0801882A\n\
        .align 2, 0\n\
        .L08018818: .4byte 0x0000105C\n\
        .L0801881C: .4byte 0x00000C38\n\
        .L08018820: .4byte 0x01FFFFFF\n\
        .L08018824: .4byte func_030004DC\n\
        .L08018828:\n\
        movs r0, #0\n\
        .L0801882A:\n\
        cmp r0, #0\n\
        beq .L0801887E\n\
        adds r0, r5, #0\n\
        adds r0, #0x3c\n\
        ldrb r1, [r0]\n\
        adds r7, r0, #0\n\
        cmp r1, #0\n\
        beq .L0801887E\n\
        mov r2, sl\n\
        ldr r1, [r2]\n\
        adds r2, r6, #0\n\
        adds r2, #8\n\
        adds r0, r5, #0\n\
        bl func_080A480C\n\
        adds r0, r5, #0\n\
        adds r0, #0x3d\n\
        ldrb r0, [r0]\n\
        cmp r0, #0\n\
        beq .L08018860\n\
        .L08018852:\n\
        adds r1, r6, #0\n\
        adds r1, #0x10\n\
        adds r0, r5, #0\n\
        movs r2, #1\n\
        bl LoadMapSpriteResourcePalettes\n\
        b .L0801887A\n\
        .L08018860:\n\
        adds r4, r5, #0\n\
        adds r4, #0x3e\n\
        ldrb r0, [r4]\n\
        cmp r0, #0\n\
        bne .L0801887A\n\
        adds r1, r6, #0\n\
        adds r1, #0x10\n\
        adds r0, r5, #0\n\
        movs r2, #1\n\
        bl LoadMapSpriteResourcePalettes\n\
        movs r0, #1\n\
        strb r0, [r4]\n\
        .L0801887A:\n\
        movs r0, #0\n\
        strb r0, [r7]\n\
        .L0801887E:\n\
        ldr r0, .L080188AC @ =0x00001064\n\
        add r0, sb\n\
        ldr r4, [r0]\n\
        cmp r4, #0\n\
        bne .L0801888A\n\
        b .L080189A6\n\
        .L0801888A:\n\
        adds r1, r4, #0\n\
        adds r1, #0x3f\n\
        ldrb r0, [r1]\n\
        cmp r0, #0\n\
        bne .L080188B0\n\
        adds r0, r4, #0\n\
        adds r0, #0x28\n\
        bl func_0805E8F0\n\
        lsls r0, r0, #0x1e\n\
        cmp r0, #0\n\
        bge .L080188B4\n\
        adds r1, r4, #0\n\
        adds r1, #0x3c\n\
        movs r0, #1\n\
        b .L080188B2\n\
        .align 2, 0\n\
        .L080188AC: .4byte 0x00001064\n\
        .L080188B0:\n\
        movs r0, #0\n\
        .L080188B2:\n\
        strb r0, [r1]\n\
        .L080188B4:\n\
        ldr r0, .L08018940 @ =0x00001064\n\
        add r0, sb\n\
        ldr r4, [r0]\n\
        mov r3, sb\n\
        ldr r0, [r3]\n\
        ldr r1, [r0, #0x18]\n\
        mov r0, sb\n\
        bl _call_via_r1\n\
        movs r1, #0x58\n\
        subs r1, r1, r0\n\
        mov r8, r1\n\
        mov r5, sb\n\
        ldr r0, [r5]\n\
        ldr r1, [r0, #0x1c]\n\
        mov r0, sb\n\
        bl _call_via_r1\n\
        movs r1, #0x10\n\
        subs r7, r1, r0\n\
        adds r5, r4, #0\n\
        movs r6, #0xcb\n\
        lsls r6, r6, #4\n\
        add r6, sp\n\
        ldr r6, [r6]\n\
        mov sl, r6\n\
        ldr r4, .L08018944 @ =0x00000C38\n\
        add r4, sp\n\
        ldr r1, [r5, #0x28]\n\
        ldr r3, [r1]\n\
        ldrh r2, [r5, #0x34]\n\
        lsls r2, r2, #2\n\
        ldr r0, [r5, #0x2c]\n\
        adds r0, r0, r2\n\
        ldrh r2, [r0]\n\
        adds r0, r4, #0\n\
        ldr r3, [r3, #0x10]\n\
        bl _call_via_r3\n\
        adds r6, r4, #0\n\
        movs r0, #0xcb\n\
        lsls r0, r0, #4\n\
        add r0, sp\n\
        ldr r0, [r0]\n\
        ldr r4, [r0, #4]\n\
        adds r0, r5, #0\n\
        ldm r0!, {r3}\n\
        ldr r1, [r0, #4]\n\
        rsbs r0, r1, #0\n\
        orrs r0, r1\n\
        cmp r0, #0\n\
        bge .L08018950\n\
        ldrh r1, [r5, #0xc]\n\
        adds r2, r5, #0\n\
        adds r2, #0x10\n\
        ldr r0, .L08018948 @ =0x01FFFFFF\n\
        str r0, [sp]\n\
        str r6, [sp, #4]\n\
        str r3, [sp, #8]\n\
        str r1, [sp, #0xc]\n\
        str r2, [sp, #0x10]\n\
        adds r0, r4, #0\n\
        mov r1, r8\n\
        adds r2, r7, #0\n\
        movs r3, #0xaa\n\
        ldr r4, .L0801894C @ =func_030004DC\n\
        bl _call_via_r4\n\
        b .L08018952\n\
        .align 2, 0\n\
        .L08018940: .4byte 0x00001064\n\
        .L08018944: .4byte 0x00000C38\n\
        .L08018948: .4byte 0x01FFFFFF\n\
        .L0801894C: .4byte func_030004DC\n\
        .L08018950:\n\
        movs r0, #0\n\
        .L08018952:\n\
        cmp r0, #0\n\
        beq .L080189A6\n\
        adds r0, r5, #0\n\
        adds r0, #0x3c\n\
        ldrb r1, [r0]\n\
        adds r7, r0, #0\n\
        cmp r1, #0\n\
        beq .L080189A6\n\
        mov r2, sl\n\
        ldr r1, [r2]\n\
        adds r2, r6, #0\n\
        adds r2, #8\n\
        adds r0, r5, #0\n\
        bl func_080A480C\n\
        adds r0, r5, #0\n\
        adds r0, #0x3d\n\
        ldrb r0, [r0]\n\
        cmp r0, #0\n\
        beq .L08018988\n");
    asm_unified("\
        adds r1, r6, #0\n\
        adds r1, #0x10\n\
        adds r0, r5, #0\n\
        movs r2, #1\n\
        bl LoadMapSpriteResourcePalettes\n\
        b .L080189A2\n\
        .L08018988:\n\
        adds r4, r5, #0\n\
        adds r4, #0x3e\n\
        ldrb r0, [r4]\n\
        cmp r0, #0\n\
        bne .L080189A2\n\
        adds r1, r6, #0\n\
        adds r1, #0x10\n\
        adds r0, r5, #0\n\
        movs r2, #1\n\
        bl LoadMapSpriteResourcePalettes\n\
        movs r0, #1\n\
        strb r0, [r4]\n\
        .L080189A2:\n\
        movs r0, #0\n\
        strb r0, [r7]\n\
        .L080189A6:\n\
        movs r3, #0\n\
        ldr r4, .L08018A5C @ =0x00000C78\n\
        add r4, sp\n\
        str r3, [r4]\n\
        movs r5, #0xde\n\
        lsls r5, r5, #2\n\
        movs r6, #0xcd\n\
        lsls r6, r6, #4\n\
        add r6, sp\n\
        str r5, [r6]\n\
        ldr r0, .L08018A60 @ =0x0000106C\n\
        add r0, sb\n\
        ldr r1, .L08018A64 @ =0x00000CD4\n\
        add r1, sp\n\
        str r0, [r1]\n\
        .L080189C4:\n\
        ldr r2, .L08018A64 @ =0x00000CD4\n\
        add r2, sp\n\
        ldr r2, [r2]\n\
        ldr r4, [r2]\n\
        cmp r4, #0\n\
        beq .L08018ACA\n\
        mov r3, sb\n\
        ldr r0, [r3]\n\
        ldr r1, [r0, #0x18]\n\
        mov r0, sb\n\
        bl _call_via_r1\n\
        movs r5, #0xcd\n\
        lsls r5, r5, #4\n\
        add r5, sp\n\
        ldr r5, [r5]\n\
        subs r0, r5, r0\n\
        mov r8, r0\n\
        mov r6, sb\n\
        ldr r0, [r6]\n\
        ldr r1, [r0, #0x1c]\n\
        mov r0, sb\n\
        bl _call_via_r1\n\
        movs r1, #0xf0\n\
        lsls r1, r1, #1\n\
        subs r7, r1, r0\n\
        adds r5, r4, #0\n\
        movs r0, #0xcb\n\
        lsls r0, r0, #4\n\
        add r0, sp\n\
        ldr r0, [r0]\n\
        mov sl, r0\n\
        ldr r4, .L08018A68 @ =0x00000C38\n\
        add r4, sp\n\
        ldr r1, [r5, #0x28]\n\
        ldr r3, [r1]\n\
        ldrh r2, [r5, #0x34]\n\
        lsls r2, r2, #2\n\
        ldr r0, [r5, #0x2c]\n\
        adds r0, r0, r2\n\
        ldrh r2, [r0]\n\
        adds r0, r4, #0\n\
        ldr r3, [r3, #0x10]\n\
        bl _call_via_r3\n\
        adds r6, r4, #0\n\
        movs r1, #0xcb\n\
        lsls r1, r1, #4\n\
        add r1, sp\n\
        ldr r1, [r1]\n\
        ldr r3, [r1, #4]\n\
        adds r0, r5, #0\n\
        ldm r0!, {r2}\n\
        ldr r1, [r0, #4]\n\
        rsbs r0, r1, #0\n\
        orrs r0, r1\n\
        cmp r0, #0\n\
        bge .L08018A74\n\
        ldrh r0, [r5, #0xc]\n\
        adds r1, r5, #0\n\
        adds r1, #0x10\n\
        ldr r4, .L08018A6C @ =0x01FFFFFF\n\
        str r4, [sp]\n\
        str r6, [sp, #4]\n\
        str r2, [sp, #8]\n\
        str r0, [sp, #0xc]\n\
        str r1, [sp, #0x10]\n\
        adds r0, r3, #0\n\
        mov r1, r8\n\
        adds r2, r7, #0\n\
        movs r3, #0x55\n\
        ldr r4, .L08018A70 @ =func_030004DC\n\
        bl _call_via_r4\n\
        b .L08018A76\n\
        .align 2, 0\n\
        .L08018A5C: .4byte 0x00000C78\n\
        .L08018A60: .4byte 0x0000106C\n\
        .L08018A64: .4byte 0x00000CD4\n\
        .L08018A68: .4byte 0x00000C38\n\
        .L08018A6C: .4byte 0x01FFFFFF\n\
        .L08018A70: .4byte func_030004DC\n\
        .L08018A74:\n\
        movs r0, #0\n\
        .L08018A76:\n\
        cmp r0, #0\n\
        beq .L08018ACA\n\
        adds r0, r5, #0\n\
        adds r0, #0x3c\n\
        ldrb r1, [r0]\n\
        adds r7, r0, #0\n\
        cmp r1, #0\n\
        beq .L08018ACA\n\
        mov r0, sl\n\
        ldr r1, [r0]\n\
        adds r2, r6, #0\n\
        adds r2, #8\n\
        adds r0, r5, #0\n\
        bl func_080A480C\n\
        adds r0, r5, #0\n\
        adds r0, #0x3d\n\
        ldrb r0, [r0]\n\
        cmp r0, #0\n\
        beq .L08018AAC\n\
        adds r1, r6, #0\n\
        adds r1, #0x10\n\
        adds r0, r5, #0\n\
        movs r2, #1\n\
        bl LoadMapSpriteResourcePalettes\n\
        b .L08018AC6\n\
        .L08018AAC:\n\
        adds r4, r5, #0\n\
        adds r4, #0x3e\n\
        ldrb r0, [r4]\n\
        cmp r0, #0\n\
        bne .L08018AC6\n\
        adds r1, r6, #0\n\
        adds r1, #0x10\n\
        adds r0, r5, #0\n\
        movs r2, #1\n\
        bl LoadMapSpriteResourcePalettes\n\
        movs r0, #1\n\
        strb r0, [r4]\n\
        .L08018AC6:\n\
        movs r0, #0\n\
        strb r0, [r7]\n\
        .L08018ACA:\n\
        movs r2, #0xcd\n\
        lsls r2, r2, #4\n\
        add r2, sp\n\
        ldr r1, [r2]\n\
        adds r1, #0x28\n\
        str r1, [r2]\n\
        ldr r4, .L08018B1C @ =0x00000CD4\n\
        add r4, sp\n\
        ldr r3, [r4]\n\
        adds r3, #4\n\
        str r3, [r4]\n\
        ldr r6, .L08018B20 @ =0x00000C78\n\
        add r6, sp\n\
        ldr r5, [r6]\n\
        adds r5, #1\n\
        str r5, [r6]\n\
        cmp r5, #1\n\
        bhi .L08018AF0\n\
        b .L080189C4\n\
        .L08018AF0:\n\
        ldr r4, .L08018B24 @ =0x00001074\n\
        add r4, sb\n\
        ldr r0, [r4]\n\
        cmp r0, #0\n\
        bne .L08018AFC\n\
        b .L08018D76\n\
        .L08018AFC:\n\
        mov r1, sb\n\
        ldr r0, [r1]\n\
        ldr r1, [r0, #0x14]\n\
        mov r0, sb\n\
        bl _call_via_r1\n\
        cmp r0, #2\n\
        bne .L08018B0E\n\
        b .L08018C8E\n\
        .L08018B0E:\n\
        cmp r0, #2\n\
        bgt .L08018B28\n\
        cmp r0, #0\n\
        bne .L08018B18\n\
        b .L08018C68\n\
        .L08018B18:\n\
        b .L08018D76\n\
        .align 2, 0\n\
        .L08018B1C: .4byte 0x00000CD4\n\
        .L08018B20: .4byte 0x00000C78\n\
        .L08018B24: .4byte 0x00001074\n\
        .L08018B28:\n\
        cmp r0, #3\n\
        beq .L08018BFA\n\
        cmp r0, #7\n\
        beq .L08018B32\n\
        b .L08018D76\n\
        .L08018B32:\n\
        ldr r4, [r4]\n\
        mov r2, sb\n\
        ldr r0, [r2]\n\
        ldr r1, [r0, #0x18]\n\
        mov r0, sb\n\
        bl _call_via_r1\n\
        movs r1, #0x8b\n\
        lsls r1, r1, #2\n\
        subs r1, r1, r0\n\
        mov r8, r1\n\
        mov r3, sb\n\
        ldr r0, [r3]\n\
        ldr r1, [r0, #0x1c]\n\
        mov r0, sb\n\
        bl _call_via_r1\n\
        movs r1, #0x86\n\
        subs r7, r1, r0\n\
        adds r5, r4, #0\n\
        movs r4, #0xcb\n\
        lsls r4, r4, #4\n\
        add r4, sp\n\
        ldr r4, [r4]\n\
        mov sl, r4\n\
        ldr r4, .L08018BBC @ =0x00000C38\n\
        add r4, sp\n\
        ldr r1, [r5, #0x28]\n\
        ldr r3, [r1]\n\
        ldrh r2, [r5, #0x34]\n\
        lsls r2, r2, #2\n\
        ldr r0, [r5, #0x2c]\n\
        adds r0, r0, r2\n\
        ldrh r2, [r0]\n\
        adds r0, r4, #0\n\
        ldr r3, [r3, #0x10]\n\
        bl _call_via_r3\n\
        adds r6, r4, #0\n\
        movs r0, #0xcb\n\
        lsls r0, r0, #4\n\
        add r0, sp\n\
        ldr r0, [r0]\n\
        ldr r4, [r0, #4]\n\
        adds r0, r5, #0\n\
        ldm r0!, {r3}\n\
        ldr r1, [r0, #4]\n\
        rsbs r0, r1, #0\n\
        orrs r0, r1\n\
        cmp r0, #0\n\
        bge .L08018BC8\n\
        .L08018B98:\n\
        ldrh r1, [r5, #0xc]\n\
        adds r2, r5, #0\n\
        adds r2, #0x10\n\
        ldr r0, .L08018BC0 @ =0x01FFFFFF\n\
        str r0, [sp]\n\
        str r6, [sp, #4]\n\
        str r3, [sp, #8]\n\
        str r1, [sp, #0xc]\n\
        str r2, [sp, #0x10]\n\
        adds r0, r4, #0\n\
        mov r1, r8\n\
        adds r2, r7, #0\n\
        movs r3, #0x55\n\
        ldr r4, .L08018BC4 @ =func_030004DC\n\
        bl _call_via_r4\n\
        b .L08018BCA\n\
        .align 2, 0\n\
        .L08018BBC: .4byte 0x00000C38\n\
        .L08018BC0: .4byte 0x01FFFFFF\n\
        .L08018BC4: .4byte func_030004DC\n\
        .L08018BC8:\n\
        movs r0, #0\n\
        .L08018BCA:\n\
        cmp r0, #0\n\
        bne .L08018BD0\n\
        b .L08018D76\n\
        .L08018BD0:\n\
        adds r0, r5, #0\n\
        adds r0, #0x3c\n\
        ldrb r1, [r0]\n\
        adds r7, r0, #0\n\
        cmp r1, #0\n\
        bne .L08018BDE\n\
        b .L08018D76\n\
        .L08018BDE:\n\
        mov r2, sl\n\
        ldr r1, [r2]\n\
        adds r2, r6, #0\n\
        adds r2, #8\n\
        adds r0, r5, #0\n\
        bl func_080A480C\n\
        adds r0, r5, #0\n\
        adds r0, #0x3d\n\
        ldrb r0, [r0]\n\
        cmp r0, #0\n\
        beq .L08018BF8\n\
        b .L08018D4A\n\
        .L08018BF8:\n\
        b .L08018D58\n\
        .L08018BFA:\n\
        ldr r4, [r4]\n\
        mov r3, sb\n\
        ldr r0, [r3]\n\
        ldr r1, [r0, #0x18]\n\
        mov r0, sb\n\
        bl _call_via_r1\n\
        movs r1, #0x9b\n\
        lsls r1, r1, #2\n\
        subs r1, r1, r0\n\
        mov r8, r1\n\
        mov r5, sb\n\
        ldr r0, [r5]\n\
        ldr r1, [r0, #0x1c]\n\
        mov r0, sb\n\
        bl _call_via_r1\n\
        movs r1, #0x76\n\
        .L08018C1E:\n\
        subs r7, r1, r0\n\
        adds r5, r4, #0\n\
        movs r6, #0xcb\n\
        lsls r6, r6, #4\n\
        add r6, sp\n\
        ldr r6, [r6]\n\
        mov sl, r6\n\
        ldr r4, .L08018C64 @ =0x00000C38\n\
        add r4, sp\n\
        ldr r1, [r5, #0x28]\n\
        ldr r3, [r1]\n\
        ldrh r2, [r5, #0x34]\n\
        lsls r2, r2, #2\n\
        ldr r0, [r5, #0x2c]\n\
        adds r0, r0, r2\n\
        ldrh r2, [r0]\n\
        adds r0, r4, #0\n\
        ldr r3, [r3, #0x10]\n\
        bl _call_via_r3\n\
        adds r6, r4, #0\n\
        movs r0, #0xcb\n\
        lsls r0, r0, #4\n\
        add r0, sp\n\
        ldr r0, [r0]\n\
        ldr r4, [r0, #4]\n\
        adds r0, r5, #0\n\
        ldm r0!, {r3}\n\
        ldr r1, [r0, #4]\n\
        rsbs r0, r1, #0\n\
        orrs r0, r1\n\
        cmp r0, #0\n\
        blt .L08018B98\n\
        b .L08018BC8\n\
        .align 2, 0\n\
        .L08018C64: .4byte 0x00000C38\n\
        .L08018C68:\n\
        ldr r4, [r4]\n\
        mov r3, sb\n\
        ldr r0, [r3]\n\
        ldr r1, [r0, #0x18]\n\
        mov r0, sb\n\
        bl _call_via_r1\n\
        movs r1, #0xb0\n\
        lsls r1, r1, #1\n\
        subs r1, r1, r0\n\
        mov r8, r1\n\
        mov r5, sb\n\
        ldr r0, [r5]\n\
        ldr r1, [r0, #0x1c]\n\
        mov r0, sb\n\
        bl _call_via_r1\n\
        movs r1, #0x23\n\
        b .L08018C1E\n\
        .L08018C8E:\n\
        ldr r4, [r4]\n\
        mov r3, sb\n\
        ldr r0, [r3]\n\
        ldr r1, [r0, #0x18]\n\
        mov r0, sb\n\
        bl _call_via_r1\n\
        movs r1, #0x88\n\
        subs r1, r1, r0\n\
        mov r8, r1\n\
        mov r5, sb\n\
        ldr r0, [r5]\n\
        ldr r1, [r0, #0x1c]\n\
        mov r0, sb\n\
        bl _call_via_r1\n\
        movs r1, #0x23\n\
        subs r7, r1, r0\n\
        adds r5, r4, #0\n\
        movs r6, #0xcb\n\
        lsls r6, r6, #4\n\
        add r6, sp\n\
        ldr r6, [r6]\n\
        mov sl, r6\n\
        ldr r4, .L08018D14 @ =0x00000C38\n\
        add r4, sp\n\
        ldr r1, [r5, #0x28]\n\
        ldr r3, [r1]\n\
        ldrh r2, [r5, #0x34]\n\
        lsls r2, r2, #2\n\
        ldr r0, [r5, #0x2c]\n\
        adds r0, r0, r2\n\
        ldrh r2, [r0]\n\
        adds r0, r4, #0\n\
        ldr r3, [r3, #0x10]\n\
        bl _call_via_r3\n\
        adds r6, r4, #0\n\
        movs r0, #0xcb\n\
        lsls r0, r0, #4\n\
        add r0, sp\n\
        ldr r0, [r0]\n\
        ldr r4, [r0, #4]\n\
        adds r0, r5, #0\n\
        ldm r0!, {r3}\n\
        ldr r1, [r0, #4]\n\
        rsbs r0, r1, #0\n\
        orrs r0, r1\n\
        cmp r0, #0\n\
        bge .L08018D20\n\
        ldrh r1, [r5, #0xc]\n\
        adds r2, r5, #0\n\
        adds r2, #0x10\n\
        ldr r0, .L08018D18 @ =0x01FFFFFF\n\
        str r0, [sp]\n\
        str r6, [sp, #4]\n\
        str r3, [sp, #8]\n\
        str r1, [sp, #0xc]\n\
        str r2, [sp, #0x10]\n\
        adds r0, r4, #0\n\
        mov r1, r8\n\
        adds r2, r7, #0\n\
        movs r3, #0x55\n\
        ldr r4, .L08018D1C @ =func_030004DC\n\
        bl _call_via_r4\n\
        b .L08018D22\n\
        .align 2, 0\n\
        .L08018D14: .4byte 0x00000C38\n\
        .L08018D18: .4byte 0x01FFFFFF\n\
        .L08018D1C: .4byte func_030004DC\n\
        .L08018D20:\n\
        movs r0, #0\n\
        .L08018D22:\n\
        cmp r0, #0\n\
        beq .L08018D76\n\
        adds r0, r5, #0\n\
        adds r0, #0x3c\n\
        ldrb r1, [r0]\n\
        adds r7, r0, #0\n\
        cmp r1, #0\n\
        beq .L08018D76\n\
        mov r2, sl\n\
        ldr r1, [r2]\n\
        adds r2, r6, #0\n\
        adds r2, #8\n\
        adds r0, r5, #0\n\
        bl func_080A480C\n\
        adds r0, r5, #0\n\
        adds r0, #0x3d\n\
        ldrb r0, [r0]\n\
        cmp r0, #0\n\
        beq .L08018D58\n\
        .L08018D4A:\n\
        adds r1, r6, #0\n\
        adds r1, #0x10\n\
        adds r0, r5, #0\n\
        movs r2, #1\n\
        bl LoadMapSpriteResourcePalettes\n\
        b .L08018D72\n\
        .L08018D58:\n\
        adds r4, r5, #0\n\
        adds r4, #0x3e\n\
        ldrb r0, [r4]\n\
        cmp r0, #0\n\
        bne .L08018D72\n\
        adds r1, r6, #0\n\
        adds r1, #0x10\n\
        adds r0, r5, #0\n\
        movs r2, #1\n\
        bl LoadMapSpriteResourcePalettes\n\
        movs r0, #1\n\
        strb r0, [r4]\n\
        .L08018D72:\n\
        movs r0, #0\n\
        strb r0, [r7]\n\
        .L08018D76:\n\
        ldr r0, .L08018E04 @ =0x00001078\n\
        add r0, sb\n\
        ldr r4, [r0]\n\
        cmp r4, #0\n\
        beq .L08018E6E\n\
        mov r3, sb\n\
        ldr r0, [r3]\n\
        ldr r1, [r0, #0x18]\n\
        mov r0, sb\n\
        bl _call_via_r1\n\
        ldr r1, .L08018E08 @ =0x00000235\n\
        subs r1, r1, r0\n\
        mov r8, r1\n\
        mov r5, sb\n\
        ldr r0, [r5]\n\
        ldr r1, [r0, #0x1c]\n\
        mov r0, sb\n\
        bl _call_via_r1\n\
        movs r1, #0x13\n\
        subs r7, r1, r0\n\
        adds r5, r4, #0\n\
        movs r6, #0xcb\n\
        lsls r6, r6, #4\n\
        add r6, sp\n\
        ldr r6, [r6]\n\
        mov sl, r6\n\
        ldr r4, .L08018E0C @ =0x00000C38\n\
        add r4, sp\n\
        ldr r1, [r5, #0x28]\n\
        ldr r3, [r1]\n\
        ldrh r2, [r5, #0x34]\n\
        lsls r2, r2, #2\n\
        ldr r0, [r5, #0x2c]\n\
        adds r0, r0, r2\n\
        ldrh r2, [r0]\n\
        adds r0, r4, #0\n\
        ldr r3, [r3, #0x10]\n\
        bl _call_via_r3\n\
        adds r6, r4, #0\n\
        movs r0, #0xcb\n\
        lsls r0, r0, #4\n\
        add r0, sp\n\
        ldr r0, [r0]\n\
        ldr r4, [r0, #4]\n\
        adds r0, r5, #0\n\
        ldm r0!, {r3}\n\
        ldr r1, [r0, #4]\n\
        rsbs r0, r1, #0\n\
        orrs r0, r1\n\
        cmp r0, #0\n\
        bge .L08018E18\n\
        ldrh r1, [r5, #0xc]\n\
        adds r2, r5, #0\n\
        adds r2, #0x10\n\
        ldr r0, .L08018E10 @ =0x01FFFFFF\n\
        str r0, [sp]\n\
        str r6, [sp, #4]\n\
        str r3, [sp, #8]\n\
        str r1, [sp, #0xc]\n\
        str r2, [sp, #0x10]\n\
        adds r0, r4, #0\n\
        mov r1, r8\n\
        adds r2, r7, #0\n\
        movs r3, #0x55\n\
        ldr r4, .L08018E14 @ =func_030004DC\n\
        bl _call_via_r4\n\
        b .L08018E1A\n\
        .align 2, 0\n\
        .L08018E04: .4byte 0x00001078\n\
        .L08018E08: .4byte 0x00000235\n\
        .L08018E0C: .4byte 0x00000C38\n\
        .L08018E10: .4byte 0x01FFFFFF\n\
        .L08018E14: .4byte func_030004DC\n\
        .L08018E18:\n\
        movs r0, #0\n\
        .L08018E1A:\n\
        cmp r0, #0\n\
        beq .L08018E6E\n\
        adds r0, r5, #0\n\
        adds r0, #0x3c\n\
        ldrb r1, [r0]\n\
        adds r7, r0, #0\n\
        cmp r1, #0\n\
        beq .L08018E6E\n\
        mov r2, sl\n\
        ldr r1, [r2]\n\
        adds r2, r6, #0\n\
        adds r2, #8\n\
        adds r0, r5, #0\n\
        bl func_080A480C\n\
        adds r0, r5, #0\n\
        adds r0, #0x3d\n\
        ldrb r0, [r0]\n\
        cmp r0, #0\n\
        beq .L08018E50\n\
        adds r1, r6, #0\n\
        adds r1, #0x10\n\
        adds r0, r5, #0\n\
        movs r2, #1\n\
        bl LoadMapSpriteResourcePalettes\n\
        b .L08018E6A\n\
        .L08018E50:\n\
        adds r4, r5, #0\n\
        adds r4, #0x3e\n\
        ldrb r0, [r4]\n\
        cmp r0, #0\n\
        bne .L08018E6A\n\
        adds r1, r6, #0\n\
        adds r1, #0x10\n\
        adds r0, r5, #0\n\
        movs r2, #1\n\
        bl LoadMapSpriteResourcePalettes\n\
        movs r0, #1\n\
        strb r0, [r4]\n\
        .L08018E6A:\n\
        movs r0, #0\n\
        strb r0, [r7]\n\
        .L08018E6E:\n\
        ldr r0, .L08018E9C @ =0x00001058\n\
        add r0, sb\n\
        ldr r4, [r0]\n\
        cmp r4, #0\n\
        bne .L08018E7A\n\
        b .L080190C2\n\
        .L08018E7A:\n\
        adds r1, r4, #0\n\
        adds r1, #0x3f\n\
        ldrb r0, [r1]\n\
        cmp r0, #0\n\
        bne .L08018EA0\n\
        adds r0, r4, #0\n\
        adds r0, #0x28\n\
        bl func_0805E8F0\n\
        lsls r0, r0, #0x1e\n\
        cmp r0, #0\n\
        bge .L08018EA4\n\
        adds r1, r4, #0\n\
        adds r1, #0x3c\n\
        movs r0, #1\n\
        b .L08018EA2\n\
        .align 2, 0\n\
        .L08018E9C: .4byte 0x00001058\n\
        .L08018EA0:\n\
        movs r0, #0\n\
        .L08018EA2:\n\
        strb r0, [r1]\n\
        .L08018EA4:\n\
        ldr r0, .L08018ED0 @ =0x00001038\n\
        add r0, sb\n\
        ldr r0, [r0]\n\
        movs r3, #0xfa\n\
        lsls r3, r3, #1\n\
        adds r0, r0, r3\n\
        bl GetUpgradeLevel__C9FarmHouse\n\
        adds r5, r0, #0\n\
        mov r4, sb\n\
        ldr r0, [r4]\n\
        ldr r1, [r0, #0x14]\n\
        mov r0, sb\n\
        bl _call_via_r1\n\
        cmp r0, #0x1d\n\
        beq .L08018ED4\n\
        cmp r0, #0x27\n\
        bne .L08018ECC\n\
        b .L08018FCA\n\
        .L08018ECC:\n\
        b .L080190C2\n\
        .align 2, 0\n\
        .L08018ED0: .4byte 0x00001038\n\
        .L08018ED4:\n\
        ldr r0, .L08018F6C @ =0x00001058\n\
        add r0, sb\n\
        ldr r6, [r0]\n\
        mov r1, sb\n\
        ldr r0, [r1]\n\
        ldr r1, [r0, #0x18]\n\
        mov r0, sb\n\
        bl _call_via_r1\n\
        ldr r4, .L08018F70 @ =gUnk_080F06FD\n\
        lsls r5, r5, #1\n\
        adds r1, r5, r4\n\
        ldrb r1, [r1]\n\
        lsls r1, r1, #3\n\
        subs r1, r1, r0\n\
        mov r8, r1\n\
        mov r2, sb\n\
        ldr r0, [r2]\n\
        ldr r1, [r0, #0x1c]\n\
        mov r0, sb\n\
        bl _call_via_r1\n\
        adds r4, #1\n\
        adds r5, r5, r4\n\
        ldrb r1, [r5]\n\
        lsls r1, r1, #3\n\
        subs r7, r1, r0\n\
        movs r3, #0xcb\n\
        lsls r3, r3, #4\n\
        add r3, sp\n\
        ldr r3, [r3]\n\
        mov sl, r3\n\
        ldr r4, .L08018F74 @ =0x00000C38\n\
        add r4, sp\n\
        ldr r1, [r6, #0x28]\n\
        ldr r3, [r1]\n\
        ldrh r2, [r6, #0x34]\n\
        lsls r2, r2, #2\n\
        ldr r0, [r6, #0x2c]\n\
        adds r0, r0, r2\n\
        ldrh r2, [r0]\n\
        adds r0, r4, #0\n\
        ldr r3, [r3, #0x10]\n\
        bl _call_via_r3\n\
        adds r5, r4, #0\n\
        movs r0, #0xcb\n\
        lsls r0, r0, #4\n\
        add r0, sp\n\
        ldr r0, [r0]\n\
        ldr r4, [r0, #4]\n\
        adds r0, r6, #0\n\
        ldm r0!, {r3}\n\
        ldr r1, [r0, #4]\n\
        rsbs r0, r1, #0\n\
        orrs r0, r1\n\
        cmp r0, #0\n\
        bge .L08018F80\n\
        ldrh r1, [r6, #0xc]\n\
        adds r2, r6, #0\n\
        adds r2, #0x10\n\
        ldr r0, .L08018F78 @ =0x01FFFFFF\n\
        str r0, [sp]\n\
        str r5, [sp, #4]\n\
        str r3, [sp, #8]\n\
        str r1, [sp, #0xc]\n\
        str r2, [sp, #0x10]\n\
        adds r0, r4, #0\n\
        mov r1, r8\n\
        adds r2, r7, #0\n\
        movs r3, #0xaa\n\
        ldr r4, .L08018F7C @ =func_030004DC\n\
        bl _call_via_r4\n\
        b .L08018F82\n\
        .align 2, 0\n\
        .L08018F6C: .4byte 0x00001058\n\
        .L08018F70: .4byte gUnk_080F06FD\n\
        .L08018F74: .4byte 0x00000C38\n\
        .L08018F78: .4byte 0x01FFFFFF\n\
        .L08018F7C: .4byte func_030004DC\n\
        .L08018F80:\n\
        movs r0, #0\n\
        .L08018F82:\n\
        cmp r0, #0\n\
        bne .L08018F88\n\
        b .L080190C2\n\
        .L08018F88:\n\
        adds r0, r6, #0\n\
        adds r0, #0x3c\n\
        ldrb r1, [r0]\n\
        adds r7, r0, #0\n\
        cmp r1, #0\n\
        bne .L08018F96\n\
        b .L080190C2\n\
        .L08018F96:\n\
        mov r2, sl\n\
        ldr r1, [r2]\n\
        adds r2, r5, #0\n\
        adds r2, #8\n\
        adds r0, r6, #0\n\
        bl func_080A480C\n\
        adds r0, r6, #0\n\
        adds r0, #0x3d\n\
        ldrb r0, [r0]\n\
        cmp r0, #0\n\
        beq .L08018FB6\n\
        adds r1, r5, #0\n\
        adds r1, #0x10\n\
        adds r0, r6, #0\n\
        b .L0801909C\n\
        .L08018FB6:\n\
        adds r4, r6, #0\n\
        adds r4, #0x3e\n\
        ldrb r0, [r4]\n\
        cmp r0, #0\n\
        beq .L08018FC2\n\
        b .L080190BE\n\
        .L08018FC2:\n\
        adds r1, r5, #0\n\
        adds r1, #0x10\n\
        adds r0, r6, #0\n\
        b .L080190B4\n\
        .L08018FCA:\n\
        ldr r0, .L08019058 @ =0x00001058\n\
        add r0, sb\n\
        ldr r5, [r0]\n\
        mov r3, sb\n\
        ldr r0, [r3]\n\
        ldr r1, [r0, #0x18]\n\
        mov r0, sb\n\
        bl _call_via_r1\n\
        ldr r4, .L0801905C @ =gUnk_080F06FD\n\
        ldrb r1, [r4]\n");
    asm_unified("\
        lsls r1, r1, #3\n\
        subs r1, r1, r0\n\
        mov r8, r1\n\
        mov r6, sb\n\
        ldr r0, [r6]\n\
        ldr r1, [r0, #0x1c]\n\
        mov r0, sb\n\
        bl _call_via_r1\n\
        ldrb r1, [r4, #1]\n\
        lsls r1, r1, #3\n\
        subs r7, r1, r0\n\
        movs r0, #0xcb\n\
        lsls r0, r0, #4\n\
        add r0, sp\n\
        ldr r0, [r0]\n\
        mov sl, r0\n\
        ldr r4, .L08019060 @ =0x00000C38\n\
        add r4, sp\n\
        ldr r1, [r5, #0x28]\n\
        ldr r3, [r1]\n\
        ldrh r2, [r5, #0x34]\n\
        lsls r2, r2, #2\n\
        ldr r0, [r5, #0x2c]\n\
        adds r0, r0, r2\n\
        ldrh r2, [r0]\n\
        adds r0, r4, #0\n\
        ldr r3, [r3, #0x10]\n\
        bl _call_via_r3\n\
        adds r6, r4, #0\n\
        movs r1, #0xcb\n\
        lsls r1, r1, #4\n\
        add r1, sp\n\
        ldr r1, [r1]\n\
        ldr r4, [r1, #4]\n\
        adds r0, r5, #0\n\
        ldm r0!, {r3}\n\
        ldr r1, [r0, #4]\n\
        rsbs r0, r1, #0\n\
        orrs r0, r1\n\
        cmp r0, #0\n\
        bge .L0801906C\n\
        ldrh r1, [r5, #0xc]\n\
        adds r2, r5, #0\n\
        adds r2, #0x10\n\
        ldr r0, .L08019064 @ =0x01FFFFFF\n\
        str r0, [sp]\n\
        str r6, [sp, #4]\n\
        str r3, [sp, #8]\n\
        str r1, [sp, #0xc]\n\
        str r2, [sp, #0x10]\n\
        adds r0, r4, #0\n\
        mov r1, r8\n\
        adds r2, r7, #0\n\
        movs r3, #0xaa\n\
        ldr r4, .L08019068 @ =func_030004DC\n\
        bl _call_via_r4\n\
        b .L0801906E\n\
        .align 2, 0\n\
        .L08019058: .4byte 0x00001058\n\
        .L0801905C: .4byte gUnk_080F06FD\n\
        .L08019060: .4byte 0x00000C38\n\
        .L08019064: .4byte 0x01FFFFFF\n\
        .L08019068: .4byte func_030004DC\n\
        .L0801906C:\n\
        movs r0, #0\n\
        .L0801906E:\n\
        cmp r0, #0\n\
        beq .L080190C2\n\
        adds r0, r5, #0\n\
        adds r0, #0x3c\n\
        ldrb r1, [r0]\n\
        adds r7, r0, #0\n\
        cmp r1, #0\n\
        beq .L080190C2\n\
        mov r2, sl\n\
        ldr r1, [r2]\n\
        adds r2, r6, #0\n\
        adds r2, #8\n\
        adds r0, r5, #0\n\
        bl func_080A480C\n\
        adds r0, r5, #0\n\
        adds r0, #0x3d\n\
        ldrb r0, [r0]\n\
        cmp r0, #0\n\
        beq .L080190A4\n\
        adds r1, r6, #0\n\
        adds r1, #0x10\n\
        adds r0, r5, #0\n\
        .L0801909C:\n\
        movs r2, #1\n\
        bl LoadMapSpriteResourcePalettes\n\
        b .L080190BE\n\
        .L080190A4:\n\
        adds r4, r5, #0\n\
        adds r4, #0x3e\n\
        ldrb r0, [r4]\n\
        cmp r0, #0\n\
        bne .L080190BE\n\
        adds r1, r6, #0\n\
        adds r1, #0x10\n\
        adds r0, r5, #0\n\
        .L080190B4:\n\
        movs r2, #1\n\
        bl LoadMapSpriteResourcePalettes\n\
        movs r0, #1\n\
        strb r0, [r4]\n\
        .L080190BE:\n\
        movs r0, #0\n\
        strb r0, [r7]\n\
        .L080190C2:\n\
        ldr r4, .L08019100 @ =0x00001068\n\
        add r4, sb\n\
        ldr r0, [r4]\n\
        cmp r0, #0\n\
        bne .L080190CE\n\
        b .L08019232\n\
        .L080190CE:\n\
        mov r3, sb\n\
        ldr r0, [r3]\n\
        ldr r1, [r0, #0x14]\n\
        mov r0, sb\n\
        bl _call_via_r1\n\
        cmp r0, #0x1d\n\
        beq .L080190E0\n\
        b .L08019232\n\
        .L080190E0:\n\
        ldr r0, .L08019104 @ =0x00001038\n\
        add r0, sb\n\
        ldr r0, [r0]\n\
        movs r5, #0xfa\n\
        lsls r5, r5, #1\n\
        adds r0, r0, r5\n\
        bl GetUpgradeLevel__C9FarmHouse\n\
        cmp r0, #1\n\
        beq .L0801914C\n\
        cmp r0, #1\n\
        blo .L08019108\n\
        cmp r0, #2\n\
        beq .L0801918C\n\
        b .L08019232\n\
        .align 2, 0\n\
        .L08019100: .4byte 0x00001068\n\
        .L08019104: .4byte 0x00001038\n\
        .L08019108:\n\
        ldr r4, [r4]\n\
        mov r6, sb\n\
        ldr r0, [r6]\n\
        ldr r1, [r0, #0x18]\n\
        mov r0, sb\n\
        bl _call_via_r1\n\
        movs r1, #0xa0\n\
        subs r1, r1, r0\n\
        mov r8, r1\n\
        ldr r0, [r6]\n\
        ldr r1, [r0, #0x1c]\n\
        mov r0, sb\n\
        bl _call_via_r1\n\
        movs r1, #0x30\n\
        subs r7, r1, r0\n\
        adds r5, r4, #0\n\
        movs r0, #0xcb\n\
        lsls r0, r0, #4\n\
        add r0, sp\n\
        ldr r0, [r0]\n\
        mov sl, r0\n\
        adds r6, r5, #0\n\
        adds r6, #0x28\n\
        .L0801913A:\n\
        ldr r4, [r0, #4]\n\
        adds r0, r5, #0\n\
        ldm r0!, {r3}\n\
        ldr r1, [r0, #4]\n\
        rsbs r0, r1, #0\n\
        orrs r0, r1\n\
        cmp r0, #0\n\
        blt .L080191DA\n\
        b .L08019204\n\
        .L0801914C:\n\
        ldr r4, [r4]\n\
        mov r3, sb\n\
        ldr r0, [r3]\n\
        ldr r1, [r0, #0x18]\n\
        mov r0, sb\n\
        bl _call_via_r1\n\
        movs r1, #0x8c\n\
        lsls r1, r1, #1\n\
        subs r1, r1, r0\n\
        mov r8, r1\n\
        mov r5, sb\n\
        ldr r0, [r5]\n\
        ldr r1, [r0, #0x1c]\n\
        mov r0, sb\n\
        bl _call_via_r1\n\
        movs r1, #0x30\n\
        subs r7, r1, r0\n\
        adds r5, r4, #0\n\
        movs r6, #0xcb\n\
        lsls r6, r6, #4\n\
        add r6, sp\n\
        ldr r6, [r6]\n\
        mov sl, r6\n\
        adds r6, r5, #0\n\
        adds r6, #0x28\n\
        movs r0, #0xcb\n\
        lsls r0, r0, #4\n\
        add r0, sp\n\
        ldr r0, [r0]\n\
        b .L0801913A\n\
        .L0801918C:\n\
        ldr r4, [r4]\n\
        mov r3, sb\n\
        ldr r0, [r3]\n\
        ldr r1, [r0, #0x18]\n\
        mov r0, sb\n\
        bl _call_via_r1\n\
        movs r1, #0xac\n\
        lsls r1, r1, #1\n\
        subs r1, r1, r0\n\
        mov r8, r1\n\
        mov r5, sb\n\
        ldr r0, [r5]\n\
        ldr r1, [r0, #0x1c]\n\
        mov r0, sb\n\
        bl _call_via_r1\n\
        movs r1, #0x30\n\
        subs r7, r1, r0\n\
        adds r5, r4, #0\n\
        movs r6, #0xcb\n\
        lsls r6, r6, #4\n\
        add r6, sp\n\
        ldr r6, [r6]\n\
        mov sl, r6\n\
        adds r6, r5, #0\n\
        adds r6, #0x28\n\
        movs r0, #0xcb\n\
        lsls r0, r0, #4\n\
        add r0, sp\n\
        ldr r0, [r0]\n\
        ldr r4, [r0, #4]\n\
        adds r0, r5, #0\n\
        ldm r0!, {r3}\n\
        ldr r1, [r0, #4]\n\
        rsbs r0, r1, #0\n\
        orrs r0, r1\n\
        cmp r0, #0\n\
        bge .L08019204\n\
        .L080191DA:\n\
        ldrh r1, [r5, #0xc]\n\
        adds r2, r5, #0\n\
        adds r2, #0x10\n\
        ldr r0, .L080191FC @ =0x01FFFFFF\n\
        str r0, [sp]\n\
        str r6, [sp, #4]\n\
        str r3, [sp, #8]\n\
        str r1, [sp, #0xc]\n\
        str r2, [sp, #0x10]\n\
        adds r0, r4, #0\n\
        mov r1, r8\n\
        adds r2, r7, #0\n\
        movs r3, #0xaa\n\
        ldr r4, .L08019200 @ =func_030004DC\n\
        bl _call_via_r4\n\
        b .L08019206\n\
        .align 2, 0\n\
        .L080191FC: .4byte 0x01FFFFFF\n\
        .L08019200: .4byte func_030004DC\n\
        .L08019204:\n\
        movs r0, #0\n\
        .L08019206:\n\
        cmp r0, #0\n\
        beq .L08019232\n\
        adds r4, r5, #0\n\
        adds r4, #0x48\n\
        ldrb r0, [r4]\n\
        cmp r0, #0\n\
        beq .L08019232\n\
        mov r2, sl\n\
        ldr r1, [r2]\n\
        adds r2, r6, #0\n\
        adds r2, #8\n\
        adds r0, r5, #0\n\
        bl func_080A480C\n\
        adds r1, r6, #0\n\
        adds r1, #0x10\n\
        adds r0, r5, #0\n\
        movs r2, #1\n\
        bl LoadMapSpriteResourcePalettes\n\
        movs r0, #0\n\
        strb r0, [r4]\n\
        .L08019232:\n\
        ldr r1, .L08019274 @ =0x0000102C\n\
        add r1, sb\n\
        ldr r4, [r1]\n\
        rsbs r0, r4, #0\n\
        orrs r0, r4\n\
        cmp r0, #0\n\
        blt .L08019242\n\
        b .L08019502\n\
        .L08019242:\n\
        adds r5, r1, #0\n\
        ldrb r2, [r5, #8]\n\
        cmp r2, #0\n\
        beq .L080192AA\n\
        ldrb r0, [r5, #9]\n\
        subs r0, #1\n\
        movs r2, #0\n\
        strb r0, [r5, #9]\n\
        lsls r0, r0, #0x18\n\
        cmp r0, #0\n\
        bne .L08019278\n\
        ldr r1, [r5]\n\
        cmp r2, r1\n\
        beq .L0801926E\n\
        cmp r1, #0\n\
        beq .L0801926E\n\
        ldr r0, [r1, #0x24]\n\
        ldr r2, [r0, #8]\n\
        adds r0, r1, #0\n\
        movs r1, #3\n\
        bl _call_via_r2\n\
        .L0801926E:\n\
        movs r0, #0\n\
        str r0, [r5]\n\
        b .L0801929E\n\
        .align 2, 0\n\
        .L08019274: .4byte 0x0000102C\n\
        .L08019278:\n\
        ldr r4, [r5]\n\
        adds r1, r4, #0\n\
        adds r1, #0x3f\n\
        ldrb r0, [r1]\n\
        cmp r0, #0\n\
        bne .L0801929C\n\
        adds r0, r4, #0\n\
        adds r0, #0x28\n\
        bl func_0805E8F0\n\
        lsls r0, r0, #0x1e\n\
        cmp r0, #0\n\
        bge .L0801929E\n\
        adds r1, r4, #0\n\
        adds r1, #0x3c\n\
        movs r0, #1\n\
        strb r0, [r1]\n\
        b .L0801929E\n\
        .L0801929C:\n\
        strb r2, [r1]\n\
        .L0801929E:\n\
        ldrb r0, [r5, #0xa]\n\
        adds r0, #1\n\
        movs r1, #7\n\
        ands r0, r1\n\
        strb r0, [r5, #0xa]\n\
        b .L080192F4\n\
        .L080192AA:\n\
        adds r1, r4, #0\n\
        adds r1, #0x3f\n\
        ldrb r0, [r1]\n\
        cmp r0, #0\n\
        bne .L080192D0\n\
        adds r0, r4, #0\n\
        adds r0, #0x28\n\
        bl func_0805E8F0\n\
        adds r2, r0, #0\n\
        lsls r0, r2, #0x1e\n\
        cmp r0, #0\n\
        bge .L080192CC\n\
        adds r1, r4, #0\n\
        adds r1, #0x3c\n\
        movs r0, #1\n\
        strb r0, [r1]\n\
        .L080192CC:\n\
        adds r0, r2, #0\n\
        b .L080192D4\n\
        .L080192D0:\n\
        strb r2, [r1]\n\
        movs r0, #2\n\
        .L080192D4:\n\
        lsls r0, r0, #0x1d\n\
        cmp r0, #0\n\
        bge .L080192F4\n\
        movs r4, #0\n\
        ldr r1, [r5]\n\
        cmp r4, r1\n\
        beq .L080192F2\n\
        cmp r1, #0\n\
        beq .L080192F2\n\
        ldr r0, [r1, #0x24]\n\
        ldr r2, [r0, #8]\n\
        adds r0, r1, #0\n\
        movs r1, #3\n\
        bl _call_via_r2\n\
        .L080192F2:\n\
        str r4, [r5]\n\
        .L080192F4:\n\
        mov r3, sb\n\
        ldr r0, [r3]\n\
        ldr r1, [r0, #0x18]\n\
        mov r0, sb\n\
        bl _call_via_r1\n\
        adds r4, r0, #0\n\
        mov r5, sb\n\
        ldr r0, [r5]\n\
        ldr r1, [r0, #0x1c]\n\
        mov r0, sb\n\
        bl _call_via_r1\n\
        adds r2, r0, #0\n\
        ldr r1, .L080193BC @ =0x0000102C\n\
        add r1, sb\n\
        movs r6, #0xcb\n\
        lsls r6, r6, #4\n\
        add r6, sp\n\
        ldr r6, [r6]\n\
        ldr r0, .L080193C0 @ =0x00000C7C\n\
        add r0, sp\n\
        str r6, [r0]\n\
        ldr r5, [r1]\n\
        rsbs r0, r5, #0\n\
        orrs r0, r5\n\
        cmp r0, #0\n\
        blt .L0801932E\n\
        b .L08019502\n\
        .L0801932E:\n\
        ldrb r0, [r1, #8]\n\
        cmp r0, #0\n\
        bne .L08019336\n\
        b .L08019430\n\
        .L08019336:\n\
        ldrb r0, [r1, #0xa]\n\
        cmp r0, #2\n\
        bhi .L0801933E\n\
        b .L08019502\n\
        .L0801933E:\n\
        movs r3, #4\n\
        ldrsh r0, [r1, r3]\n\
        subs r0, r0, r4\n\
        movs r6, #0xc8\n\
        lsls r6, r6, #4\n\
        add r6, sp\n\
        str r0, [r6]\n\
        movs r0, #6\n\
        ldrsh r1, [r1, r0]\n\
        subs r2, r1, r2\n\
        mov sl, r2\n\
        movs r0, #0x80\n\
        lsls r0, r0, #8\n\
        subs r0, r0, r1\n\
        mov r8, r0\n\
        adds r6, r5, #0\n\
        ldr r4, .L080193C4 @ =0x00000C38\n\
        add r4, sp\n\
        ldr r1, [r5, #0x28]\n\
        ldr r3, [r1]\n\
        ldrh r2, [r5, #0x34]\n\
        lsls r2, r2, #2\n\
        ldr r0, [r5, #0x2c]\n\
        adds r0, r0, r2\n\
        ldrh r2, [r0]\n\
        adds r0, r4, #0\n\
        ldr r3, [r3, #0x10]\n\
        bl _call_via_r3\n\
        adds r7, r4, #0\n\
        movs r1, #0xcb\n\
        lsls r1, r1, #4\n\
        add r1, sp\n\
        ldr r1, [r1]\n\
        ldr r3, [r1, #4]\n\
        adds r0, r5, #0\n\
        ldm r0!, {r2}\n\
        ldr r1, [r0, #4]\n\
        rsbs r0, r1, #0\n\
        orrs r0, r1\n\
        cmp r0, #0\n\
        bge .L080193CC\n\
        ldrh r0, [r5, #0xc]\n\
        adds r1, r5, #0\n\
        adds r1, #0x10\n\
        mov r4, r8\n\
        str r4, [sp]\n\
        str r7, [sp, #4]\n\
        str r2, [sp, #8]\n\
        str r0, [sp, #0xc]\n\
        str r1, [sp, #0x10]\n\
        adds r0, r3, #0\n\
        movs r5, #0xc8\n\
        lsls r5, r5, #4\n\
        add r5, sp\n\
        ldr r1, [r5]\n\
        mov r2, sl\n\
        movs r3, #0xaa\n\
        ldr r4, .L080193C8 @ =func_030004DC\n\
        bl _call_via_r4\n\
        b .L080193CE\n\
        .align 2, 0\n\
        .L080193BC: .4byte 0x0000102C\n\
        .L080193C0: .4byte 0x00000C7C\n\
        .L080193C4: .4byte 0x00000C38\n\
        .L080193C8: .4byte func_030004DC\n\
        .L080193CC:\n\
        movs r0, #0\n\
        .L080193CE:\n\
        cmp r0, #0\n\
        bne .L080193D4\n\
        b .L08019502\n\
        .L080193D4:\n\
        adds r0, r6, #0\n\
        adds r0, #0x3c\n\
        ldrb r1, [r0]\n\
        adds r5, r0, #0\n\
        cmp r1, #0\n\
        bne .L080193E2\n\
        b .L08019502\n\
        .L080193E2:\n\
        ldr r0, .L0801940C @ =0x00000C7C\n\
        add r0, sp\n\
        ldr r0, [r0]\n\
        ldr r1, [r0]\n\
        adds r2, r7, #0\n\
        adds r2, #8\n\
        adds r0, r6, #0\n\
        bl func_080A480C\n\
        adds r0, r6, #0\n\
        adds r0, #0x3d\n\
        ldrb r0, [r0]\n\
        cmp r0, #0\n\
        beq .L08019410\n\
        adds r1, r7, #0\n\
        adds r1, #0x10\n\
        adds r0, r6, #0\n\
        movs r2, #1\n\
        bl LoadMapSpriteResourcePalettes\n\
        b .L0801942A\n\
        .align 2, 0\n\
        .L0801940C: .4byte 0x00000C7C\n\
        .L08019410:\n\
        adds r4, r6, #0\n\
        adds r4, #0x3e\n\
        ldrb r0, [r4]\n\
        cmp r0, #0\n\
        bne .L0801942A\n\
        adds r1, r7, #0\n\
        adds r1, #0x10\n\
        adds r0, r6, #0\n\
        movs r2, #1\n\
        bl LoadMapSpriteResourcePalettes\n\
        movs r0, #1\n\
        strb r0, [r4]\n\
        .L0801942A:\n\
        movs r0, #0\n\
        strb r0, [r5]\n\
        b .L08019502\n\
        .L08019430:\n\
        movs r3, #4\n\
        ldrsh r0, [r1, r3]\n\
        subs r0, r0, r4\n\
        mov sl, r0\n\
        movs r4, #6\n\
        ldrsh r1, [r1, r4]\n\
        subs r2, r1, r2\n\
        mov r8, r2\n\
        movs r0, #0x80\n\
        lsls r0, r0, #8\n\
        subs r7, r0, r1\n\
        ldr r4, .L0801949C @ =0x00000C38\n\
        add r4, sp\n\
        ldr r1, [r5, #0x28]\n\
        ldr r3, [r1]\n\
        ldrh r2, [r5, #0x34]\n\
        lsls r2, r2, #2\n\
        ldr r0, [r5, #0x2c]\n\
        adds r0, r0, r2\n\
        ldrh r2, [r0]\n\
        adds r0, r4, #0\n\
        ldr r3, [r3, #0x10]\n\
        bl _call_via_r3\n\
        adds r6, r4, #0\n\
        movs r0, #0xcb\n\
        lsls r0, r0, #4\n\
        add r0, sp\n\
        ldr r0, [r0]\n\
        ldr r3, [r0, #4]\n\
        adds r0, r5, #0\n\
        ldm r0!, {r2}\n\
        ldr r1, [r0, #4]\n\
        rsbs r0, r1, #0\n\
        orrs r0, r1\n\
        cmp r0, #0\n\
        bge .L080194A4\n\
        ldrh r0, [r5, #0xc]\n\
        adds r1, r5, #0\n\
        adds r1, #0x10\n\
        str r7, [sp]\n\
        str r6, [sp, #4]\n\
        str r2, [sp, #8]\n\
        str r0, [sp, #0xc]\n\
        str r1, [sp, #0x10]\n\
        adds r0, r3, #0\n\
        mov r1, sl\n\
        mov r2, r8\n\
        movs r3, #0xaa\n\
        ldr r4, .L080194A0 @ =func_030004DC\n\
        bl _call_via_r4\n\
        b .L080194A6\n\
        .align 2, 0\n\
        .L0801949C: .4byte 0x00000C38\n\
        .L080194A0: .4byte func_030004DC\n\
        .L080194A4:\n\
        movs r0, #0\n\
        .L080194A6:\n\
        cmp r0, #0\n\
        beq .L08019502\n\
        adds r0, r5, #0\n\
        adds r0, #0x3c\n\
        ldrb r1, [r0]\n\
        adds r7, r0, #0\n\
        cmp r1, #0\n\
        beq .L08019502\n\
        ldr r2, .L080194E0 @ =0x00000C7C\n\
        add r2, sp\n\
        ldr r2, [r2]\n\
        ldr r1, [r2]\n\
        adds r2, r6, #0\n\
        adds r2, #8\n\
        adds r0, r5, #0\n\
        bl func_080A480C\n\
        adds r0, r5, #0\n\
        adds r0, #0x3d\n\
        ldrb r0, [r0]\n\
        cmp r0, #0\n\
        beq .L080194E4\n\
        adds r1, r6, #0\n\
        adds r1, #0x10\n\
        adds r0, r5, #0\n\
        movs r2, #1\n\
        bl LoadMapSpriteResourcePalettes\n\
        b .L080194FE\n\
        .align 2, 0\n\
        .L080194E0: .4byte 0x00000C7C\n\
        .L080194E4:\n\
        adds r4, r5, #0\n\
        adds r4, #0x3e\n\
        ldrb r0, [r4]\n\
        cmp r0, #0\n\
        bne .L080194FE\n\
        adds r1, r6, #0\n\
        adds r1, #0x10\n\
        adds r0, r5, #0\n\
        movs r2, #1\n\
        bl LoadMapSpriteResourcePalettes\n\
        movs r0, #1\n\
        strb r0, [r4]\n\
        .L080194FE:\n\
        movs r0, #0\n\
        strb r0, [r7]\n\
        .L08019502:\n\
        movs r3, #0\n\
        ldr r4, .L080195CC @ =0x00000C84\n\
        add r4, sp\n\
        str r3, [r4]\n\
        ldr r7, .L080195D0 @ =0x00001084\n\
        add r7, sb\n\
        ldr r5, .L080195D4 @ =0x00001081\n\
        add r5, sb\n\
        ldr r6, .L080195D8 @ =0x00000CCC\n\
        add r6, sp\n\
        str r5, [r6]\n\
        .L08019518:\n\
        ldr r1, .L080195D8 @ =0x00000CCC\n\
        add r1, sp\n\
        ldr r1, [r1]\n\
        ldrb r0, [r1]\n\
        lsls r0, r0, #0x1e\n\
        lsrs r0, r0, #0x1e\n\
        cmp r0, #1\n\
        beq .L0801952A\n\
        b .L0801964C\n\
        .L0801952A:\n\
        ldrh r4, [r7]\n\
        lsls r4, r4, #3\n\
        adds r4, #8\n\
        ldrh r5, [r7, #2]\n\
        lsls r5, r5, #3\n\
        adds r5, #8\n\
        ldr r6, [r7, #4]\n\
        mov r2, sb\n\
        ldr r0, [r2]\n\
        ldr r1, [r0, #0x18]\n\
        mov r0, sb\n\
        bl _call_via_r1\n\
        subs r4, r4, r0\n\
        ldr r3, .L080195DC @ =0x00000C88\n\
        add r3, sp\n\
        str r4, [r3]\n\
        mov r4, sb\n\
        ldr r0, [r4]\n\
        ldr r1, [r0, #0x1c]\n\
        mov r0, sb\n\
        bl _call_via_r1\n\
        subs r0, r5, r0\n\
        mov sl, r0\n\
        movs r0, #0x80\n\
        lsls r0, r0, #8\n\
        subs r0, r0, r5\n\
        mov r8, r0\n\
        movs r5, #0xcb\n\
        lsls r5, r5, #4\n\
        add r5, sp\n\
        ldr r5, [r5]\n\
        ldr r0, .L080195E0 @ =0x00000C8C\n\
        add r0, sp\n\
        str r5, [r0]\n\
        ldr r4, .L080195E4 @ =0x00000C38\n\
        add r4, sp\n\
        ldr r1, [r6, #0x28]\n\
        ldr r3, [r1]\n\
        ldrh r2, [r6, #0x34]\n\
        lsls r2, r2, #2\n\
        ldr r0, [r6, #0x2c]\n\
        adds r0, r0, r2\n\
        ldrh r2, [r0]\n\
        adds r0, r4, #0\n\
        ldr r3, [r3, #0x10]\n\
        bl _call_via_r3\n\
        adds r5, r4, #0\n\
        movs r0, #0xcb\n\
        lsls r0, r0, #4\n\
        add r0, sp\n\
        ldr r0, [r0]\n\
        ldr r3, [r0, #4]\n\
        adds r0, r6, #0\n\
        ldm r0!, {r2}\n\
        ldr r1, [r0, #4]\n\
        rsbs r0, r1, #0\n\
        orrs r0, r1\n\
        cmp r0, #0\n\
        bge .L080195EC\n\
        ldrh r0, [r6, #0xc]\n\
        adds r1, r6, #0\n\
        adds r1, #0x10\n\
        mov r4, r8\n\
        str r4, [sp]\n\
        str r5, [sp, #4]\n\
        str r2, [sp, #8]\n\
        str r0, [sp, #0xc]\n\
        str r1, [sp, #0x10]\n\
        adds r0, r3, #0\n\
        ldr r2, .L080195DC @ =0x00000C88\n\
        add r2, sp\n\
        ldr r1, [r2]\n\
        mov r2, sl\n\
        movs r3, #0xaa\n\
        ldr r4, .L080195E8 @ =func_030004DC\n\
        bl _call_via_r4\n\
        b .L080195EE\n\
        .align 2, 0\n\
        .L080195CC: .4byte 0x00000C84\n\
        .L080195D0: .4byte 0x00001084\n\
        .L080195D4: .4byte 0x00001081\n\
        .L080195D8: .4byte 0x00000CCC\n\
        .L080195DC: .4byte 0x00000C88\n\
        .L080195E0: .4byte 0x00000C8C\n\
        .L080195E4: .4byte 0x00000C38\n\
        .L080195E8: .4byte func_030004DC\n\
        .L080195EC:\n\
        movs r0, #0\n\
        .L080195EE:\n\
        cmp r0, #0\n\
        beq .L0801964C\n\
        adds r0, r6, #0\n\
        adds r0, #0x3c\n\
        ldrb r1, [r0]\n\
        mov r8, r0\n\
        cmp r1, #0\n\
        beq .L0801964C\n\
        ldr r3, .L08019628 @ =0x00000C8C\n\
        add r3, sp\n\
        ldr r3, [r3]\n\
        ldr r1, [r3]\n\
        adds r2, r5, #0\n\
        adds r2, #8\n\
        adds r0, r6, #0\n\
        bl func_080A480C\n\
        adds r0, r6, #0\n\
        adds r0, #0x3d\n\
        ldrb r0, [r0]\n\
        cmp r0, #0\n\
        beq .L0801962C\n\
        adds r1, r5, #0\n\
        adds r1, #0x10\n\
        adds r0, r6, #0\n\
        movs r2, #1\n\
        bl LoadMapSpriteResourcePalettes\n\
        b .L08019646\n\
        .align 2, 0\n\
        .L08019628: .4byte 0x00000C8C\n\
        .L0801962C:\n\
        adds r4, r6, #0\n\
        adds r4, #0x3e\n\
        ldrb r0, [r4]\n\
        cmp r0, #0\n\
        bne .L08019646\n");
    asm_unified("\
        adds r1, r5, #0\n\
        adds r1, #0x10\n\
        adds r0, r6, #0\n\
        movs r2, #1\n\
        bl LoadMapSpriteResourcePalettes\n\
        movs r0, #1\n\
        strb r0, [r4]\n\
        .L08019646:\n\
        movs r0, #0\n\
        mov r4, r8\n\
        strb r0, [r4]\n\
        .L0801964C:\n\
        adds r7, #0xc\n\
        ldr r6, .L08019758 @ =0x00000CCC\n\
        add r6, sp\n\
        ldr r5, [r6]\n\
        adds r5, #0xc\n\
        str r5, [r6]\n\
        ldr r1, .L0801975C @ =0x00000C84\n\
        add r1, sp\n\
        ldr r0, [r1]\n\
        adds r0, #1\n\
        str r0, [r1]\n\
        cmp r0, #3\n\
        bhi .L08019668\n\
        b .L08019518\n\
        .L08019668:\n\
        ldr r0, .L08019760 @ =gActiveGameScene\n\
        ldr r0, [r0]\n\
        movs r2, #0\n\
        movs r3, #0xc9\n\
        lsls r3, r3, #4\n\
        add r3, sp\n\
        str r2, [r3]\n\
        ldr r4, .L08019764 @ =0x000004DC\n\
        adds r7, r0, r4\n\
        .L0801967A:\n\
        ldrb r0, [r7]\n\
        lsls r0, r0, #0x1e\n\
        lsrs r0, r0, #0x1e\n\
        cmp r0, #1\n\
        beq .L08019686\n\
        b .L080197AA\n\
        .L08019686:\n\
        ldrh r4, [r7, #2]\n\
        lsls r4, r4, #0x16\n\
        lsrs r4, r4, #0x16\n\
        mov r5, sb\n\
        ldr r0, [r5]\n\
        ldr r1, [r0, #0x14]\n\
        mov r0, sb\n\
        bl _call_via_r1\n\
        cmp r4, r0\n\
        beq .L0801969E\n\
        b .L080197AA\n\
        .L0801969E:\n\
        ldrb r1, [r7, #3]\n\
        lsrs r1, r1, #2\n\
        ldrh r4, [r7, #4]\n\
        ldr r0, .L08019768 @ =0x000003FF\n\
        ands r4, r0\n\
        lsls r4, r4, #6\n\
        orrs r4, r1\n\
        lsls r4, r4, #0x10\n\
        asrs r4, r4, #0x10\n\
        ldr r6, [r7, #4]\n\
        lsls r6, r6, #6\n\
        asrs r6, r6, #0x10\n\
        ldrb r5, [r7]\n\
        lsls r5, r5, #0x1c\n\
        lsrs r5, r5, #0x1e\n\
        ldr r0, .L0801976C @ =0x000010B0\n\
        add r0, sb\n\
        movs r2, #0xc9\n\
        lsls r2, r2, #4\n\
        add r2, sp\n\
        ldr r2, [r2]\n\
        lsls r1, r2, #2\n\
        adds r0, r0, r1\n\
        ldr r0, [r0]\n\
        mov r8, r0\n\
        mov r3, sb\n\
        ldr r0, [r3]\n\
        ldr r1, [r0, #0x18]\n\
        mov r0, sb\n\
        bl _call_via_r1\n\
        subs r4, r4, r0\n\
        ldr r1, .L08019770 @ =0x00000C94\n\
        add r1, sp\n\
        str r4, [r1]\n\
        mov r2, sb\n\
        ldr r0, [r2]\n\
        ldr r1, [r0, #0x1c]\n\
        mov r0, sb\n\
        bl _call_via_r1\n\
        subs r0, r6, r0\n\
        mov ip, r0\n\
        movs r0, #0x80\n\
        lsls r0, r0, #8\n\
        subs r0, r0, r6\n\
        mov sl, r0\n\
        mov r6, r8\n\
        movs r3, #0xcb\n\
        lsls r3, r3, #4\n\
        add r3, sp\n\
        ldr r3, [r3]\n\
        mov r8, r3\n\
        lsls r3, r5, #2\n\
        orrs r3, r5\n\
        lsls r0, r5, #4\n\
        orrs r3, r0\n\
        lsls r5, r5, #6\n\
        orrs r3, r5\n\
        adds r5, r6, #0\n\
        adds r5, #0x28\n\
        mov r4, r8\n\
        ldr r4, [r4, #4]\n\
        ldr r0, .L08019774 @ =0x00000CD8\n\
        add r0, sp\n\
        str r4, [r0]\n\
        adds r0, r6, #0\n\
        ldm r0!, {r2}\n\
        ldr r1, [r0, #4]\n\
        rsbs r0, r1, #0\n\
        orrs r0, r1\n\
        cmp r0, #0\n\
        bge .L0801977C\n\
        ldrh r0, [r6, #0xc]\n\
        adds r1, r6, #0\n\
        adds r1, #0x10\n\
        mov r4, sl\n\
        str r4, [sp]\n\
        str r5, [sp, #4]\n\
        str r2, [sp, #8]\n\
        str r0, [sp, #0xc]\n\
        str r1, [sp, #0x10]\n\
        ldr r1, .L08019774 @ =0x00000CD8\n\
        add r1, sp\n\
        ldr r0, [r1]\n\
        ldr r2, .L08019770 @ =0x00000C94\n\
        add r2, sp\n\
        ldr r1, [r2]\n\
        mov r2, ip\n\
        ldr r4, .L08019778 @ =func_030004DC\n\
        bl _call_via_r4\n\
        b .L0801977E\n\
        .align 2, 0\n\
        .L08019758: .4byte 0x00000CCC\n\
        .L0801975C: .4byte 0x00000C84\n\
        .L08019760: .4byte gActiveGameScene\n\
        .L08019764: .4byte 0x000004DC\n\
        .L08019768: .4byte 0x000003FF\n\
        .L0801976C: .4byte 0x000010B0\n\
        .L08019770: .4byte 0x00000C94\n\
        .L08019774: .4byte 0x00000CD8\n\
        .L08019778: .4byte func_030004DC\n\
        .L0801977C:\n\
        movs r0, #0\n\
        .L0801977E:\n\
        cmp r0, #0\n\
        beq .L080197AA\n\
        adds r4, r6, #0\n\
        adds r4, #0x48\n\
        ldrb r0, [r4]\n\
        cmp r0, #0\n\
        beq .L080197AA\n\
        mov r3, r8\n\
        ldr r1, [r3]\n\
        adds r2, r5, #0\n\
        adds r2, #8\n\
        adds r0, r6, #0\n\
        bl func_080A480C\n\
        adds r1, r5, #0\n\
        adds r1, #0x10\n\
        adds r0, r6, #0\n\
        movs r2, #1\n\
        bl LoadMapSpriteResourcePalettes\n\
        movs r0, #0\n\
        strb r0, [r4]\n\
        .L080197AA:\n\
        adds r7, #0xc\n\
        movs r5, #0xc9\n\
        lsls r5, r5, #4\n\
        add r5, sp\n\
        ldr r4, [r5]\n\
        adds r4, #1\n\
        str r4, [r5]\n\
        cmp r4, #6\n\
        bhs .L080197BE\n\
        b .L0801967A\n\
        .L080197BE:\n\
        movs r0, #0xcc\n\
        lsls r0, r0, #1\n\
        add r0, sb\n\
        ldr r5, [r0]\n\
        cmp r5, #0x64\n\
        blo .L080197CC\n\
        movs r5, #0\n\
        .L080197CC:\n\
        lsls r0, r5, #2\n\
        ldr r1, .L080197F4 @ =0x00000C98\n\
        add r1, sp\n\
        ldr r1, [r1]\n\
        adds r6, r1, r0\n\
        ldr r2, .L080197F8 @ =0x00000CC4\n\
        add r2, sp\n\
        ldr r7, [r2]\n\
        adds r4, r6, #0\n\
        add r0, sp, #0x14\n\
        ldrb r0, [r0]\n\
        movs r3, #0xc7\n\
        lsls r3, r3, #4\n\
        add r3, sp\n\
        ldr r3, [r3]\n\
        cmp r0, r3\n\
        blo .L080197FC\n\
        subs r0, r4, r1\n\
        b .L08019842\n\
        .align 2, 0\n\
        .L080197F4: .4byte 0x00000C98\n\
        .L080197F8: .4byte 0x00000CC4\n\
        .L080197FC:\n\
        ldr r0, .L08019970 @ =0x00000C74\n\
        add r0, sp\n\
        ldr r0, [r0]\n\
        cmp r4, r0\n\
        beq .L0801981A\n\
        ldr r3, [r4]\n\
        cmp r3, #0\n\
        beq .L0801981A\n\
        ldr r0, [r3, #0x14]\n\
        ldr r1, .L08019974 @ =0x00000C28\n\
        add r1, sp\n\
        ldr r2, [r0, #0x1c]\n\
        adds r0, r3, #0\n\
        bl _call_via_r2\n\
        .L0801981A:\n\
        adds r4, #4\n\
        cmp r4, r7\n\
        bne .L08019826\n\
        ldr r1, .L08019978 @ =0x00000C98\n\
        add r1, sp\n\
        ldr r4, [r1]\n\
        .L08019826:\n\
        cmp r4, r6\n\
        beq .L08019844\n\
        add r0, sp, #0x14\n\
        ldrb r0, [r0]\n\
        movs r2, #0xc7\n\
        lsls r2, r2, #4\n\
        add r2, sp\n\
        ldr r2, [r2]\n\
        cmp r0, r2\n\
        blo .L080197FC\n\
        ldr r3, .L08019978 @ =0x00000C98\n\
        add r3, sp\n\
        ldr r3, [r3]\n\
        subs r0, r4, r3\n\
        .L08019842:\n\
        asrs r5, r0, #2\n\
        .L08019844:\n\
        movs r0, #0xcc\n\
        lsls r0, r0, #1\n\
        add r0, sb\n\
        str r5, [r0]\n\
        ldr r4, .L0801997C @ =0x00000C6C\n\
        add r4, sp\n\
        ldr r4, [r4]\n\
        ldr r1, [r4, #8]\n\
        add r0, sp, #0x14\n\
        bl func_08094A3C\n\
        ldr r5, .L08019980 @ =0x00000CC8\n\
        add r5, sp\n\
        ldr r0, [r5]\n\
        add r6, sp, #0x18\n\
        cmp r6, r0\n\
        beq .L08019870\n\
        adds r1, r6, #0\n\
        .L08019868:\n\
        ldr r2, .L08019984 @ =0xFFFFFDFC\n\
        adds r0, r0, r2\n\
        cmp r1, r0\n\
        bne .L08019868\n\
        .L08019870:\n\
        mov r3, sb\n\
        ldr r0, [r3, #4]\n\
        ldr r0, [r0, #4]\n\
        bl GetMapData\n\
        adds r0, #0x24\n\
        ldrb r1, [r0]\n\
        movs r0, #1\n\
        movs r4, #0xce\n\
        lsls r4, r4, #1\n\
        add r4, sb\n\
        ldr r5, .L08019988 @ =0x00000C9C\n\
        add r5, sp\n\
        str r4, [r5]\n\
        ldr r6, .L0801997C @ =0x00000C6C\n\
        add r6, sp\n\
        ldr r6, [r6]\n\
        ldr r7, [r6]\n\
        adds r2, r1, #0\n\
        eors r2, r0\n\
        movs r3, #0xca\n\
        lsls r3, r3, #4\n\
        add r3, sp\n\
        str r2, [r3]\n\
        movs r4, #0\n\
        ldr r5, .L0801998C @ =0x00000CA4\n\
        add r5, sp\n\
        str r4, [r5]\n\
        ldr r6, .L08019990 @ =0x00000CBC\n\
        add r6, sp\n\
        ldr r6, [r6]\n\
        ldrb r6, [r6]\n\
        ldr r0, .L08019994 @ =0x00000CA8\n\
        add r0, sp\n\
        str r6, [r0]\n\
        cmp r4, r6\n\
        blo .L080198BC\n\
        b .L08019B10\n\
        .L080198BC:\n\
        ldr r1, .L08019988 @ =0x00000C9C\n\
        add r1, sp\n\
        ldr r1, [r1]\n\
        ldr r2, .L08019998 @ =0x00000B78\n\
        adds r0, r1, r2\n\
        ldr r2, .L0801998C @ =0x00000CA4\n\
        add r2, sp\n\
        ldr r2, [r2]\n\
        lsls r1, r2, #1\n\
        adds r1, r1, r2\n\
        lsls r1, r1, #2\n\
        adds r0, r0, r1\n\
        mov sl, r0\n\
        ldrb r0, [r0, #9]\n\
        lsrs r0, r0, #7\n\
        adds r2, #1\n\
        ldr r4, .L0801999C @ =0x00000CB4\n\
        add r4, sp\n\
        str r2, [r4]\n\
        cmp r0, #0\n\
        beq .L080198E8\n\
        b .L08019AF8\n\
        .L080198E8:\n\
        mov r5, sl\n\
        movs r1, #9\n\
        ldrsb r1, [r5, r1]\n\
        ldr r6, .L08019988 @ =0x00000C9C\n\
        add r6, sp\n\
        ldr r2, [r6]\n\
        adds r2, #0x20\n\
        lsls r0, r1, #5\n\
        adds r0, r0, r1\n\
        lsls r0, r0, #2\n\
        adds r2, r2, r0\n\
        mov r8, r2\n\
        mov r4, r8\n\
        adds r4, #0x82\n\
        ldrb r0, [r4]\n\
        cmp r0, #0\n\
        bne .L08019912\n\
        ldrb r0, [r5, #0xa]\n\
        cmp r0, #0\n\
        beq .L08019912\n\
        b .L08019AF8\n\
        .L08019912:\n\
        mov r1, r8\n\
        adds r1, #0x60\n\
        movs r0, #0xca\n\
        lsls r0, r0, #4\n\
        add r0, sp\n\
        ldr r0, [r0]\n\
        cmp r0, #0\n\
        bne .L08019924\n\
        mov r1, r8\n\
        .L08019924:\n\
        mov r3, sl\n\
        ldrb r2, [r3, #8]\n\
        lsls r2, r2, #5\n\
        ldr r5, .L080199A0 @ =0x05000200\n\
        adds r2, r2, r5\n\
        add r0, sp, #0x14\n\
        movs r3, #0x20\n\
        bl DmaCommand_InitializeCopy\n\
        mov r6, sp\n\
        adds r6, #0x14\n\
        ldr r0, .L080199A4 @ =0x00000CAC\n\
        add r0, sp\n\
        str r6, [r0]\n\
        ldr r1, [r7, #4]\n\
        ldr r0, [r7, #0xc]\n\
        cmp r1, r0\n\
        beq .L080199A8\n\
        cmp r1, #0\n\
        beq .L08019958\n\
        adds r0, r1, #0\n\
        add r1, sp, #0x14\n\
        ldm r1!, {r2, r3, r5}\n\
        stm r0!, {r2, r3, r5}\n\
        ldr r1, [r1]\n\
        str r1, [r0]\n\
        .L08019958:\n\
        ldr r0, [r7, #4]\n\
        adds r0, #0x10\n\
        str r0, [r7, #4]\n\
        mov r8, r4\n\
        ldr r0, .L0801998C @ =0x00000CA4\n\
        add r0, sp\n\
        ldr r6, [r0]\n\
        adds r6, #1\n\
        ldr r0, .L0801999C @ =0x00000CB4\n\
        add r0, sp\n\
        str r6, [r0]\n\
        b .L08019ADE\n\
        .align 2, 0\n\
        .L08019970: .4byte 0x00000C74\n\
        .L08019974: .4byte 0x00000C28\n\
        .L08019978: .4byte 0x00000C98\n\
        .L0801997C: .4byte 0x00000C6C\n\
        .L08019980: .4byte 0x00000CC8\n\
        .L08019984: .4byte 0xFFFFFDFC\n\
        .L08019988: .4byte 0x00000C9C\n\
        .L0801998C: .4byte 0x00000CA4\n\
        .L08019990: .4byte 0x00000CBC\n\
        .L08019994: .4byte 0x00000CA8\n\
        .L08019998: .4byte 0x00000B78\n\
        .L0801999C: .4byte 0x00000CB4\n\
        .L080199A0: .4byte 0x05000200\n\
        .L080199A4: .4byte 0x00000CAC\n\
        .L080199A8:\n\
        ldr r2, .L080199EC @ =0x00000CDC\n\
        add r2, sp\n\
        str r1, [r2]\n\
        movs r0, #1\n\
        ldr r2, .L080199F0 @ =0x00000C68\n\
        add r2, sp\n\
        str r0, [r2]\n\
        ldr r0, [r7]\n\
        subs r0, r1, r0\n\
        asrs r4, r0, #4\n\
        ldr r0, .L080199F4 @ =0x00000C64\n\
        add r0, sp\n\
        str r4, [r0]\n\
        ldr r1, [r2]\n\
        cmp r4, r1\n\
        bhs .L080199CA\n\
        adds r0, r2, #0\n\
        .L080199CA:\n\
        ldr r0, [r0]\n\
        adds r0, r4, r0\n\
        cmp r0, #0\n\
        beq .L080199FC\n\
        lsls r4, r0, #4\n\
        adds r0, r4, #0\n\
        bl malloc\n\
        ldr r5, .L080199F8 @ =0x00000CB8\n\
        add r5, sp\n\
        str r4, [r5]\n\
        cmp r0, #0\n\
        bne .L08019A04\n\
        adds r0, r4, #0\n\
        bl func_080D3BC0\n\
        b .L08019A04\n\
        .align 2, 0\n\
        .L080199EC: .4byte 0x00000CDC\n\
        .L080199F0: .4byte 0x00000C68\n\
        .L080199F4: .4byte 0x00000C64\n\
        .L080199F8: .4byte 0x00000CB8\n\
        .L080199FC:\n\
        movs r0, #0\n\
        ldr r6, .L08019A70 @ =0x00000CB8\n\
        add r6, sp\n\
        str r0, [r6]\n\
        .L08019A04:\n\
        adds r5, r0, #0\n\
        ldr r0, .L08019A74 @ =0x00000CD8\n\
        add r0, sp\n\
        str r5, [r0]\n\
        ldr r2, [r7]\n\
        adds r3, r5, #0\n\
        movs r1, #0x82\n\
        add r8, r1\n\
        ldr r5, .L08019A78 @ =0x00000CA4\n\
        add r5, sp\n\
        ldr r4, [r5]\n\
        adds r4, #1\n\
        ldr r5, .L08019A7C @ =0x00000CB4\n\
        add r5, sp\n\
        str r4, [r5]\n\
        ldr r6, .L08019A80 @ =0x00000CDC\n\
        add r6, sp\n\
        ldr r6, [r6]\n\
        cmp r2, r6\n\
        beq .L08019A4A\n\
        .L08019A2C:\n\
        cmp r3, #0\n\
        beq .L08019A3C\n\
        adds r0, r3, #0\n\
        adds r1, r2, #0\n\
        ldm r1!, {r4, r5, r6}\n\
        stm r0!, {r4, r5, r6}\n\
        ldr r1, [r1]\n\
        str r1, [r0]\n\
        .L08019A3C:\n\
        adds r2, #0x10\n\
        adds r3, #0x10\n\
        ldr r0, .L08019A80 @ =0x00000CDC\n\
        add r0, sp\n\
        ldr r0, [r0]\n\
        cmp r2, r0\n\
        bne .L08019A2C\n\
        .L08019A4A:\n\
        adds r5, r3, #0\n\
        ldr r0, .L08019A84 @ =0x00000C68\n\
        add r0, sp\n\
        ldr r0, [r0]\n\
        cmp r0, #1\n\
        bne .L08019A8C\n\
        cmp r5, #0\n\
        beq .L08019A6A\n\
        adds r0, r5, #0\n\
        ldr r2, .L08019A88 @ =0x00000CAC\n\
        add r2, sp\n\
        ldr r1, [r2]\n\
        ldm r1!, {r3, r4, r6}\n\
        stm r0!, {r3, r4, r6}\n\
        ldr r1, [r1]\n\
        str r1, [r0]\n\
        .L08019A6A:\n\
        adds r5, #0x10\n\
        b .L08019AB2\n\
        .align 2, 0\n\
        .L08019A70: .4byte 0x00000CB8\n\
        .L08019A74: .4byte 0x00000CD8\n\
        .L08019A78: .4byte 0x00000CA4\n\
        .L08019A7C: .4byte 0x00000CB4\n\
        .L08019A80: .4byte 0x00000CDC\n\
        .L08019A84: .4byte 0x00000C68\n\
        .L08019A88: .4byte 0x00000CAC\n\
        .L08019A8C:\n\
        adds r3, r0, #0\n\
        adds r2, r5, #0\n\
        cmp r3, #0\n\
        beq .L08019AB0\n\
        .L08019A94:\n\
        cmp r2, #0\n\
        beq .L08019AA8\n\
        adds r0, r2, #0\n\
        ldr r4, .L08019B6C @ =0x00000CAC\n\
        add r4, sp\n\
        ldr r1, [r4]\n\
        ldm r1!, {r4, r5, r6}\n\
        stm r0!, {r4, r5, r6}\n\
        ldr r1, [r1]\n\
        str r1, [r0]\n\
        .L08019AA8:\n\
        subs r3, #1\n\
        adds r2, #0x10\n\
        cmp r3, #0\n\
        bne .L08019A94\n\
        .L08019AB0:\n\
        adds r5, r2, #0\n\
        .L08019AB2:\n\
        ldr r2, [r7, #4]\n\
        ldr r0, [r7]\n\
        adds r1, r0, #0\n\
        cmp r0, r2\n\
        beq .L08019AC2\n\
        .L08019ABC:\n\
        adds r1, #0x10\n\
        cmp r1, r2\n\
        bne .L08019ABC\n\
        .L08019AC2:\n\
        cmp r0, #0\n\
        beq .L08019ACA\n\
        bl free\n\
        .L08019ACA:\n\
        ldr r6, .L08019B70 @ =0x00000CB8\n\
        add r6, sp\n\
        ldr r6, [r6]\n\
        ldr r1, .L08019B74 @ =0x00000CD8\n\
        add r1, sp\n\
        ldr r1, [r1]\n\
        adds r0, r6, r1\n\
        str r1, [r7]\n\
        str r5, [r7, #4]\n\
        str r0, [r7, #0xc]\n\
        .L08019ADE:\n\
        movs r0, #0\n\
        mov r3, r8\n\
        strb r0, [r3]\n\
        mov r4, sl\n\
        ldrb r0, [r4, #0xa]\n\
        cmp r0, #0\n\
        bne .L08019AF8\n\
        ldrb r0, [r4, #9]\n\
        lsrs r0, r0, #7\n\
        cmp r0, #0\n\
        bne .L08019AF8\n\
        movs r0, #1\n\
        strb r0, [r4, #0xa]\n\
        .L08019AF8:\n\
        ldr r5, .L08019B78 @ =0x00000CB4\n\
        add r5, sp\n\
        ldr r5, [r5]\n\
        ldr r6, .L08019B7C @ =0x00000CA4\n\
        add r6, sp\n\
        str r5, [r6]\n\
        ldr r0, .L08019B80 @ =0x00000CA8\n\
        add r0, sp\n\
        ldr r6, [r0]\n\
        cmp r5, r6\n\
        bhs .L08019B10\n\
        b .L080198BC\n\
        .L08019B10:\n\
        movs r1, #0xce\n\
        lsls r1, r1, #1\n\
        add r1, sb\n\
        ldr r3, .L08019B84 @ =0x00000CBC\n\
        add r3, sp\n\
        ldr r3, [r3]\n\
        ldrb r2, [r3]\n\
        movs r4, #0xcc\n\
        lsls r4, r4, #4\n\
        add r4, sp\n\
        ldr r4, [r4]\n\
        ldrb r4, [r4]\n\
        cmp r2, r4\n\
        bhs .L08019B56\n\
        movs r5, #0xff\n\
        lsls r0, r2, #1\n\
        adds r0, r0, r2\n\
        lsls r0, r0, #2\n\
        ldr r6, .L08019B88 @ =0x00000B81\n\
        adds r0, r0, r6\n\
        adds r3, r0, r1\n\
        ldr r1, .L08019B8C @ =0x00000DB1\n\
        add r1, sb\n\
        .L08019B3E:\n\
        ldrb r4, [r3]\n\
        lsrs r0, r4, #7\n\
        cmp r0, #0\n\
        bne .L08019B4C\n\
        adds r0, r4, #0\n\
        orrs r0, r5\n\
        strb r0, [r3]\n\
        .L08019B4C:\n\
        adds r3, #0xc\n\
        adds r2, #1\n\
        ldrb r0, [r1]\n\
        cmp r2, r0\n\
        blo .L08019B3E\n\
        .L08019B56:\n\
        movs r3, #0xce\n\
        lsls r3, r3, #4\n\
        add sp, r3\n\
        pop {r3, r4, r5}\n\
        mov r8, r3\n\
        mov sb, r4\n\
        mov sl, r5\n\
        pop {r4, r5, r6, r7}\n\
        pop {r0}\n\
        bx r0\n\
        .align 2, 0\n\
        .L08019B6C: .4byte 0x00000CAC\n\
        .L08019B70: .4byte 0x00000CB8\n\
        .L08019B74: .4byte 0x00000CD8\n\
        .L08019B78: .4byte 0x00000CB4\n\
        .L08019B7C: .4byte 0x00000CA4\n\
        .L08019B80: .4byte 0x00000CA8\n\
        .L08019B84: .4byte 0x00000CBC\n\
        .L08019B88: .4byte 0x00000B81\n\
        .L08019B8C: .4byte 0x00000DB1\n");
}

#endif

// 0x080146FC
#if defined(NONMATCHING) && NONMATCHING != 0

struct GameStateRuntimeBackgroundView
{
    STRUCT_PAD(0x0, 0xEE);
    u8 scriptBackgroundBlend;
    u8 scriptBackgroundFlags;
};

EC void * RetryDmaAllocation(u32 byte_count) asm("func_080D3BC0");
EC DmaCommand * DmaCommand_InitializeFill(DmaCommand * self, u32 fill_value, void * destination, u32 byte_count);

static void SECTION(".text.game_state_08017C30") GameStateQueueDmaCommand(GameStateRuntimeDmaQueue & queue, DmaCommand const & command)
{
    DmaCommand * end = static_cast<DmaCommand *>(queue.end);
    if (end != static_cast<DmaCommand *>(queue.capacityEnd))
    {
        if (end != nullptr)
            *end = command;
        queue.end = end + 1;
        return;
    }
    DmaCommand * begin = static_cast<DmaCommand *>(queue.begin);
    u32 count = end - begin;
    u32 growth = count >= 1 ? count : 1;
    u32 newCapacity = count + growth;
    DmaCommand * buffer = nullptr;
    if (newCapacity != 0)
    {
        buffer = static_cast<DmaCommand *>(malloc(newCapacity * sizeof(DmaCommand)));
        if (buffer == nullptr)
            buffer = static_cast<DmaCommand *>(RetryDmaAllocation(newCapacity * sizeof(DmaCommand)));
    }
    DmaCommand * to = buffer;
    for (DmaCommand const * from = begin; from != end; ++from, ++to)
        if (to != nullptr)
            *to = *from;
    if (to != nullptr)
        *to = command;
    ++to;
    if (begin != nullptr)
        free(begin);
    queue.begin = buffer;
    queue.end = to;
    queue.capacityEnd = buffer + newCapacity;
}

EC void SECTION(".text.game_state_080146FC") GameScript_SetSolidColorBackground(GameStateScript & script, u16 color)
{
    GameStateRuntime * runtime = script.runtime;
    runtime->scriptBackgroundEnabled = true;
    runtime->scriptBackgroundColor = color;
    runtime->displayControl |= 0x100;
    runtime->displayRegisters[3] = 0x1F0C;
    runtime->displayRegisters[7] = 0;
    runtime->displayRegisters[8] = 0;

    DmaCommand command;
    DmaCommand_InitializeFill(&command, color, reinterpret_cast<void *>(0x05000002), 2);
    GameStateQueueDmaCommand(runtime->dmaQueue, command);
    DmaCommand_InitializeFill(&command, 0x11111111, reinterpret_cast<void *>(0x0600FD00), 0x20);
    GameStateQueueDmaCommand(runtime->dmaQueue, command);
    DmaCommand_InitializeFill(&command, 0x1E801E8, reinterpret_cast<void *>(0x0600F800), 0x500);
    GameStateQueueDmaCommand(runtime->dmaQueue, command);

    runtime->displayRegisters[0x27] = 0x3E41;
    GameStateRuntimeBackgroundView & background = *reinterpret_cast<GameStateRuntimeBackgroundView *>(runtime);
    background.scriptBackgroundBlend = 0x10;
    runtime->displayRegisters[0x28] = 0x1010;
    background.scriptBackgroundFlags = 0;
    runtime->pendingCommand = 0x1A;
}

#else

EC void NAKED SECTION(".text.game_state_080146FC") GameScript_SetSolidColorBackground(GameStateScript & script, u16 color)
{
    asm_unified("\
        push {r4, r5, r6, r7, lr}\n\
        mov r7, sl\n\
        mov r6, sb\n\
        mov r5, r8\n\
        push {r5, r6, r7}\n\
        sub sp, #0x54\n\
        ldr r5, [r0, #4]\n\
        adds r0, r5, #0\n\
        adds r0, #0xea\n\
        movs r4, #1\n\
        strb r4, [r0]\n\
        adds r3, r5, #0\n\
        adds r3, #0xec\n\
        strh r1, [r3]\n\
        adds r2, r5, #0\n\
        adds r2, #0x10\n\
        ldrh r0, [r5, #0x10]\n\
        movs r6, #0x80\n\
        lsls r6, r6, #1\n\
        adds r1, r6, #0\n\
        orrs r0, r1\n\
        strh r0, [r5, #0x10]\n\
        mov r1, sp\n\
        ldr r0, .L080147A4 @ =0x00001F0C\n\
        strh r0, [r1]\n\
        strh r0, [r5, #0x18]\n\
        mov r0, sp\n\
        movs r7, #0\n\
        strh r7, [r0]\n\
        movs r0, #0\n\
        strh r0, [r2, #0x10]\n\
        mov r0, sp\n\
        movs r1, #0\n\
        strh r1, [r0]\n\
        strh r1, [r5, #0x22]\n\
        ldrh r1, [r3]\n\
        mov r8, r5\n\
        add r0, sp, #4\n\
        ldr r2, .L080147A8 @ =0x05000002\n\
        movs r3, #2\n\
        bl DmaCommand_InitializeFill\n\
        add r2, sp, #4\n\
        mov sb, r2\n\
        ldr r1, [r5, #4]\n\
        ldr r0, [r5, #0xc]\n\
        cmp r1, r0\n\
        beq .L080147AC\n\
        cmp r1, #0\n\
        beq .L0801476C\n\
        adds r0, r1, #0\n\
        mov r1, sb\n\
        ldm r1!, {r3, r4, r6}\n\
        stm r0!, {r3, r4, r6}\n\
        ldr r1, [r1]\n\
        str r1, [r0]\n\
        .L0801476C:\n\
        ldr r0, [r5, #4]\n\
        adds r0, #0x10\n\
        str r0, [r5, #4]\n\
        movs r7, #3\n\
        lsls r7, r7, #9\n\
        str r7, [sp, #0x38]\n\
        movs r0, #0\n\
        str r0, [sp, #0x3c]\n\
        movs r1, #0x1f\n\
        lsls r1, r1, #0xb\n\
        str r1, [sp, #0x40]\n\
        adds r2, r5, #0\n\
        adds r2, #0x60\n\
        str r2, [sp, #0x44]\n\
        adds r3, r5, #0\n\
        adds r3, #0xee\n\
        str r3, [sp, #0x30]\n\
        adds r4, r5, #0\n\
        adds r4, #0x62\n\
        str r4, [sp, #0x48]\n\
        adds r6, r5, #0\n\
        adds r6, #0xef\n\
        str r6, [sp, #0x34]\n\
        adds r7, r5, #0\n\
        adds r7, #0x9c\n\
        str r7, [sp, #0x2c]\n\
        b .L080148A0\n\
        .align 2, 0\n\
        .L080147A4: .4byte 0x00001F0C\n\
        .L080147A8: .4byte 0x05000002\n\
        .L080147AC:\n\
        str r1, [sp, #0x4c]\n\
        str r4, [sp, #0x18]\n\
        ldr r0, [r5]\n\
        subs r0, r1, r0\n\
        asrs r4, r0, #4\n\
        str r4, [sp, #0x14]\n\
        add r1, sp, #0x18\n\
        add r0, sp, #0x14\n\
        cmp r4, #1\n\
        bhs .L080147C2\n\
        adds r0, r1, #0\n\
        .L080147C2:\n\
        ldr r0, [r0]\n\
        adds r0, r4, r0\n\
        cmp r0, #0\n\
        beq .L080147E0\n\
        lsls r4, r0, #4\n\
        adds r0, r4, #0\n\
        bl malloc\n\
        mov sl, r4\n\
        cmp r0, #0\n\
        bne .L080147E4\n\
        mov r0, sl\n\
        bl func_080D3BC0\n\
        b .L080147E4\n\
        .L080147E0:\n\
        movs r0, #0\n\
        mov sl, r0\n\
        .L080147E4:\n\
        adds r4, r0, #0\n\
        str r4, [sp, #0x50]\n\
        mov r3, r8\n\
        ldr r2, [r3]\n\
        adds r3, r4, #0\n\
        movs r4, #3\n\
        lsls r4, r4, #9\n\
        str r4, [sp, #0x38]\n\
        movs r6, #0\n\
        lsls r6, r6, #0xc\n\
        str r6, [sp, #0x3c]\n\
        movs r7, #0x1f\n\
        lsls r7, r7, #0xb\n\
        str r7, [sp, #0x40]\n\
        adds r0, r5, #0\n\
        adds r0, #0x60\n\
        str r0, [sp, #0x44]\n\
        adds r1, r5, #0\n\
        adds r1, #0xee\n\
        str r1, [sp, #0x30]\n\
        adds r4, r5, #0\n\
        adds r4, #0x62\n\
        str r4, [sp, #0x48]\n\
        adds r6, r5, #0\n\
        adds r6, #0xef\n\
        str r6, [sp, #0x34]\n\
        adds r7, r5, #0\n\
        adds r7, #0x9c\n\
        str r7, [sp, #0x2c]\n\
        b .L08014834\n\
        .L08014820:\n\
        cmp r3, #0\n\
        beq .L08014830\n\
        adds r0, r3, #0\n\
        adds r1, r2, #0\n\
        ldm r1!, {r4, r6, r7}\n\
        stm r0!, {r4, r6, r7}\n\
        ldr r1, [r1]\n\
        str r1, [r0]\n\
        .L08014830:\n\
        adds r2, #0x10\n\
        adds r3, #0x10\n\
        .L08014834:\n\
        ldr r0, [sp, #0x4c]\n\
        cmp r2, r0\n\
        bne .L08014820\n\
        adds r4, r3, #0\n\
        ldr r0, [sp, #0x18]\n\
        cmp r0, #1\n\
        bne .L08014856\n\
        cmp r4, #0\n\
        beq .L08014852\n\
        adds r0, r4, #0\n\
        mov r1, sb\n\
        ldm r1!, {r2, r3, r6}\n\
        stm r0!, {r2, r3, r6}\n\
        ldr r1, [r1]\n\
        str r1, [r0]\n\
        .L08014852:\n\
        adds r4, #0x10\n\
        b .L08014878\n\
        .L08014856:\n\
        adds r3, r0, #0\n\
        adds r2, r4, #0\n\
        cmp r3, #0\n\
        beq .L08014876\n\
        .L0801485E:\n\
        cmp r2, #0\n\
        beq .L0801486E\n\
        adds r0, r2, #0\n\
        mov r1, sb\n\
        ldm r1!, {r4, r6, r7}\n\
        stm r0!, {r4, r6, r7}\n\
        ldr r1, [r1]\n\
        str r1, [r0]\n\
        .L0801486E:\n\
        subs r3, #1\n\
        adds r2, #0x10\n\
        cmp r3, #0\n\
        bne .L0801485E\n\
        .L08014876:\n\
        adds r4, r2, #0\n\
        .L08014878:\n\
        mov r7, r8\n\
        ldr r2, [r7, #4]\n\
        ldr r0, [r7]\n\
        adds r1, r0, #0\n\
        cmp r0, r2\n\
        beq .L0801488A\n\
        .L08014884:\n\
        adds r1, #0x10\n\
        cmp r1, r2\n\
        bne .L08014884\n\
        .L0801488A:\n\
        cmp r0, #0\n\
        beq .L08014892\n\
        bl free\n\
        .L08014892:\n\
        ldr r0, [sp, #0x50]\n\
        add r0, sl\n\
        ldr r1, [sp, #0x50]\n\
        mov r2, r8\n\
        str r1, [r2]\n\
        str r4, [r2, #4]\n\
        str r0, [r2, #0xc]\n\
        .L080148A0:\n\
        ldr r1, .L080148E0 @ =0x11111111\n\
        ldr r3, [sp, #0x38]\n\
        movs r4, #0xf4\n\
        lsls r4, r4, #1\n\
        adds r2, r3, r4\n\
        mov r8, r5\n\
        lsls r2, r2, #5\n\
        movs r6, #0xc0\n\
        lsls r6, r6, #0x13\n\
        adds r2, r2, r6\n\
        mov r0, sp\n\
        movs r3, #0x20\n\
        bl DmaCommand_InitializeFill\n\
        mov sl, sp\n\
        ldr r1, [r5, #4]\n\
        ldr r0, [r5, #0xc]\n\
        cmp r1, r0\n\
        beq .L080148E4\n\
        cmp r1, #0\n\
        beq .L080148D6\n\
        adds r0, r1, #0\n\
        mov r1, sp\n\
        ldm r1!, {r2, r3, r7}\n\
        stm r0!, {r2, r3, r7}\n\
        ldr r1, [r1]\n\
        str r1, [r0]\n\
        .L080148D6:\n\
        ldr r0, [r5, #4]\n\
        adds r0, #0x10\n\
        str r0, [r5, #4]\n\
        b .L080149B0\n\
        .align 2, 0\n\
        .L080148E0: .4byte 0x11111111\n\
        .L080148E4:\n\
        str r1, [sp, #0x4c]\n\
        movs r0, #1\n\
        str r0, [sp, #0x20]\n\
        ldr r0, [r5]\n\
        adds r4, r1, #0\n\
        subs r0, r4, r0\n\
        asrs r4, r0, #4\n\
        str r4, [sp, #0x1c]\n\
        add r1, sp, #0x20\n\
        add r0, sp, #0x1c\n\
        cmp r4, #1\n\
        bhs .L080148FE\n\
        adds r0, r1, #0\n\
        .L080148FE:\n\
        ldr r0, [r0]\n\
        adds r0, r4, r0\n\
        cmp r0, #0\n\
        beq .L0801491C\n\
        lsls r4, r0, #4\n\
        adds r0, r4, #0\n\
        bl malloc\n\
        mov sb, r4\n\
        cmp r0, #0\n\
        bne .L08014920\n\
        mov r0, sb\n\
        bl func_080D3BC0\n\
        b .L08014920\n\
        .L0801491C:\n\
        movs r0, #0\n\
        mov sb, r0\n\
        .L08014920:\n\
        adds r4, r0, #0\n\
        str r4, [sp, #0x50]\n\
        mov r6, r8\n\
        ldr r2, [r6]\n\
        adds r3, r4, #0\n\
        ldr r7, [sp, #0x4c]\n\
        cmp r2, r7\n\
        beq .L0801494A\n\
        .L08014930:\n\
        cmp r3, #0\n\
        beq .L08014940\n\
        adds r0, r3, #0\n\
        adds r1, r2, #0\n\
        ldm r1!, {r4, r6, r7}\n\
        stm r0!, {r4, r6, r7}\n\
        ldr r1, [r1]\n\
        str r1, [r0]\n\
        .L08014940:\n\
        adds r2, #0x10\n\
        adds r3, #0x10\n\
        ldr r0, [sp, #0x4c]\n\
        cmp r2, r0\n\
        bne .L08014930\n\
        .L0801494A:\n\
        adds r4, r3, #0\n\
        ldr r0, [sp, #0x20]\n\
        cmp r0, #1\n\
        bne .L08014966\n\
        cmp r4, #0\n\
        beq .L08014962\n\
        adds r0, r4, #0\n\
        mov r1, sl\n\
        ldm r1!, {r2, r3, r6}\n\
        stm r0!, {r2, r3, r6}\n\
        ldr r1, [r1]\n\
        str r1, [r0]\n\
        .L08014962:\n\
        adds r4, #0x10\n\
        b .L08014988\n\
        .L08014966:\n\
        adds r3, r0, #0\n\
        adds r2, r4, #0\n\
        cmp r3, #0\n\
        beq .L08014986\n\
        .L0801496E:\n\
        cmp r2, #0\n\
        beq .L0801497E\n\
        adds r0, r2, #0\n\
        mov r1, sl\n\
        ldm r1!, {r4, r6, r7}\n\
        stm r0!, {r4, r6, r7}\n\
        ldr r1, [r1]\n\
        str r1, [r0]\n\
        .L0801497E:\n\
        subs r3, #1\n\
        adds r2, #0x10\n\
        cmp r3, #0\n\
        bne .L0801496E\n\
        .L08014986:\n\
        adds r4, r2, #0\n\
        .L08014988:\n\
        mov r7, r8\n\
        ldr r2, [r7, #4]\n\
        ldr r0, [r7]\n\
        adds r1, r0, #0\n\
        cmp r0, r2\n\
        beq .L0801499A\n\
        .L08014994:\n\
        adds r1, #0x10\n\
        cmp r1, r2\n\
        bne .L08014994\n\
        .L0801499A:\n\
        cmp r0, #0\n\
        beq .L080149A2\n\
        bl free\n\
        .L080149A2:\n\
        ldr r0, [sp, #0x50]\n\
        add r0, sb\n\
        ldr r1, [sp, #0x50]\n\
        mov r2, r8\n\
        str r1, [r2]\n\
        str r4, [r2, #4]\n\
        str r0, [r2, #0xc]\n\
        .L080149B0:\n\
        movs r3, #0xf0\n\
        lsls r3, r3, #8\n\
        adds r0, r3, #0\n\
        ldr r1, [sp, #0x3c]\n\
        ands r1, r0\n\
        movs r4, #0xf4\n\
        lsls r4, r4, #1\n\
        orrs r1, r4\n\
        lsls r0, r1, #0x10\n\
        orrs r1, r0\n\
        ldr r6, [sp, #0x40]\n\
        movs r7, #0xc0\n\
        lsls r7, r7, #0x13\n\
        adds r2, r6, r7\n\
        mov r0, sp\n\
        movs r3, #0xa0\n\
        lsls r3, r3, #3\n\
        bl DmaCommand_InitializeFill\n\
        mov sb, sp\n\
        ldr r1, [r5, #4]\n\
        ldr r0, [r5, #0xc]\n\
        cmp r1, r0\n\
        beq .L080149F8\n\
        cmp r1, #0\n\
        beq .L080149F0\n\
        adds r0, r1, #0\n\
        mov r1, sp\n\
        ldm r1!, {r2, r3, r4}\n\
        stm r0!, {r2, r3, r4}\n\
        ldr r1, [r1]\n\
        str r1, [r0]\n\
        .L080149F0:\n\
        ldr r0, [r5, #4]\n\
        adds r0, #0x10\n\
        str r0, [r5, #4]\n\
        b .L08014AB8\n\
        .L080149F8:\n\
        mov sl, r1\n\
        movs r0, #1\n\
        str r0, [sp, #0x28]\n\
        ldr r0, [r5]\n\
        subs r0, r1, r0\n\
        asrs r4, r0, #4\n\
        str r4, [sp, #0x24]\n\
        add r1, sp, #0x28\n\
        add r0, sp, #0x24\n\
        cmp r4, #1\n\
        bhs .L08014A10\n\
        adds r0, r1, #0\n\
        .L08014A10:\n\
        ldr r0, [r0]\n\
        adds r0, r4, r0\n\
        cmp r0, #0\n\
        beq .L08014A2E\n\
        lsls r4, r0, #4\n\
        adds r0, r4, #0\n\
        bl malloc\n\
        mov r8, r4\n\
        cmp r0, #0\n\
        bne .L08014A32\n\
        mov r0, r8\n\
        bl func_080D3BC0\n\
        b .L08014A32\n\
        .L08014A2E:\n\
        movs r0, #0\n\
        mov r8, r0\n\
        .L08014A32:\n\
        adds r4, r0, #0\n\
        str r4, [sp, #0x50]\n\
        ldr r2, [r5]\n\
        adds r3, r4, #0\n\
        cmp r2, sl\n\
        beq .L08014A56\n\
        .L08014A3E:\n\
        cmp r3, #0\n\
        beq .L08014A4E\n\
        adds r0, r3, #0\n\
        adds r1, r2, #0\n\
        ldm r1!, {r4, r6, r7}\n\
        stm r0!, {r4, r6, r7}\n\
        ldr r1, [r1]\n\
        str r1, [r0]\n\
        .L08014A4E:\n\
        adds r2, #0x10\n\
        adds r3, #0x10\n\
        cmp r2, sl\n\
        bne .L08014A3E\n\
        .L08014A56:\n\
        adds r4, r3, #0\n\
        ldr r0, [sp, #0x28]\n\
        cmp r0, #1\n\
        bne .L08014A72\n\
        cmp r4, #0\n\
        beq .L08014A6E\n\
        adds r0, r4, #0\n\
        mov r1, sb\n\
        ldm r1!, {r2, r6, r7}\n\
        stm r0!, {r2, r6, r7}\n\
        ldr r1, [r1]\n\
        str r1, [r0]\n\
        .L08014A6E:\n\
        adds r4, #0x10\n\
        b .L08014A94\n\
        .L08014A72:\n\
        adds r3, r0, #0\n\
        adds r2, r4, #0\n\
        cmp r3, #0\n\
        beq .L08014A92\n\
        .L08014A7A:\n\
        cmp r2, #0\n\
        beq .L08014A8A\n\
        adds r0, r2, #0\n\
        mov r1, sb\n\
        ldm r1!, {r4, r6, r7}\n\
        stm r0!, {r4, r6, r7}\n\
        ldr r1, [r1]\n\
        str r1, [r0]\n\
        .L08014A8A:\n\
        subs r3, #1\n\
        adds r2, #0x10\n\
        cmp r3, #0\n\
        bne .L08014A7A\n\
        .L08014A92:\n\
        adds r4, r2, #0\n\
        .L08014A94:\n\
        ldr r2, [r5, #4]\n\
        ldr r0, [r5]\n\
        adds r1, r0, #0\n\
        cmp r0, r2\n\
        beq .L08014AA4\n\
        .L08014A9E:\n\
        adds r1, #0x10\n\
        cmp r1, r2\n\
        bne .L08014A9E\n\
        .L08014AA4:\n\
        cmp r0, #0\n\
        beq .L08014AAC\n\
        bl free\n\
        .L08014AAC:\n\
        ldr r0, [sp, #0x50]\n\
        add r0, r8\n\
        ldr r1, [sp, #0x50]\n\
        str r1, [r5]\n\
        str r4, [r5, #4]\n\
        str r0, [r5, #0xc]\n\
        .L08014AB8:\n\
        mov r1, sp\n\
        ldr r2, .L08014AF0 @ =0x00003E41\n\
        adds r0, r2, #0\n\
        strh r0, [r1]\n\
        ldr r3, [sp, #0x44]\n\
        strh r0, [r3]\n\
        movs r2, #0\n\
        movs r0, #0x10\n\
        ldr r4, [sp, #0x30]\n\
        strb r0, [r4]\n\
        ldr r0, .L08014AF4 @ =0x00001010\n\
        strh r0, [r1]\n\
        ldr r6, [sp, #0x48]\n\
        strh r0, [r6]\n\
        ldr r7, [sp, #0x34]\n\
        strb r2, [r7]\n\
        movs r0, #0x1a\n\
        ldr r1, [sp, #0x2c]\n\
        str r0, [r1]\n\
        add sp, #0x54\n\
        pop {r3, r4, r5}\n\
        mov r8, r3\n\
        mov sb, r4\n\
        mov sl, r5\n\
        pop {r4, r5, r6, r7}\n\
        pop {r0}\n\
        bx r0\n\
        .align 2, 0\n\
        .L08014AF0: .4byte 0x00003E41\n\
        .L08014AF4: .4byte 0x00001010");
}

#endif

// 0x0801531C
#if defined(NONMATCHING) && NONMATCHING != 0

EC void SECTION(".text.game_state_0801531C") GameScript_ShowLivestockLossReportState1(GameStateScript & script)
{
    GameStateRuntime * runtime = script.runtime;
    if (runtime->temporaryText != nullptr)
        __builtin_delete(runtime->temporaryText);
    runtime->temporaryText = nullptr;

    char buffer[0x384];
    buffer[0] = '\0';
    char lineBreak[3];
    memcpy(lineBreak, gUnk_080F0654, sizeof(lineBreak));
    char tail[2];
    memcpy(tail, gUnk_080F0658, sizeof(tail));
    char tail2[2];
    memcpy(tail2, gUnk_080F065C, sizeof(tail2));

    GameStateAppendBounded(buffer, gUnk_080F0660, '\0');
    GameStateAppendBounded(buffer, gUnk_080F0654, '\0');
    GameStateAppendBounded(buffer, gUnk_080F067C, '\0');
    GameStateAppendBounded(buffer, Farm_GetName(reinterpret_cast<Farm const *>(runtime->saveData + 0x14)), '\0');
    GameStateAppendBounded(buffer, gUnk_080F0684, '\0');
    GameStateAppendBounded(buffer, gUnk_080F0654, '\0');
    GameStateAppendBounded(buffer, gUnk_080F068C, '\0');
    GameStateAppendBounded(buffer, gUnk_080F0658, '\0');
    GameStateAppendBounded(buffer, gUnk_080F0654, '\0');
    GameStateAppendBounded(buffer, gUnk_080F069C, '\0');
    GameStateAppendBounded(buffer, gUnk_080F0658, '\0');
    GameStateAppendBounded(buffer, gUnk_080F0654, '\0');
    GameStateAppendBounded(buffer, gUnk_080F065C, '\0');
    GameState_AppendLivestockStateNames(reinterpret_cast<GameStateLivestockOwnerView *>(runtime), 1, buffer);
    GameStateAppendBounded(buffer, gUnk_080F065C, '\0');
    GameStateAppendBounded(buffer, gUnk_080F06B4, '\0');
    GameStateAppendBounded(buffer, gUnk_080F0654, '\0');
    GameStateAppendBounded(buffer, gUnk_080F06D0, '\0');
    GameStateAppendBounded(buffer, gUnk_080F0658, '\0');

    char * text = static_cast<char *>(__builtin_new(0x384));
    strcpy(text, buffer);
    runtime->temporaryText = text;

    if (runtime->dialogue.Get() != nullptr)
    {
        SetMessageWindowTextOptions(runtime->dialogue.Get(), text, 0x100, runtime->textVariables);
        runtime->pendingCommand = 0x10;
    }
}

#else

EC void NAKED SECTION(".text.game_state_0801531C") GameScript_ShowLivestockLossReportState1(GameStateScript & script)
{
    asm_unified("\
        push {r4, r5, r6, r7, lr}\n\
        mov r7, sl\n\
        mov r6, sb\n\
        mov r5, r8\n\
        push {r5, r6, r7}\n\
        ldr r4, .L0801568C @ =0xFFFFFC70\n\
        add sp, r4\n\
        ldr r0, [r0, #4]\n\
        mov sl, r0\n\
        mov r4, sl\n\
        adds r4, #0xf0\n\
        movs r7, #0\n\
        ldr r0, [r4]\n\
        cmp r7, r0\n\
        beq .L0801533E\n\
        bl __builtin_delete\n\
        .L0801533E:\n\
        str r7, [r4]\n\
        mov r0, sp\n\
        strb r7, [r0]\n\
        ldr r1, .L08015690 @ =gUnk_080F0654\n\
        add r0, sp, #0x384\n\
        movs r2, #3\n\
        bl memcpy\n\
        ldr r1, .L08015694 @ =gUnk_080F0658\n\
        add r0, sp, #0x388\n\
        movs r2, #2\n\
        bl memcpy\n\
        ldr r1, .L08015698 @ =gUnk_080F065C\n\
        add r0, sp, #0x38c\n\
        movs r2, #2\n\
        bl memcpy\n\
        mov sb, sp\n\
        ldr r0, .L0801569C @ =gUnk_080F0660\n\
        mov r8, r0\n\
        mov r0, sp\n\
        bl strlen\n\
        mov r1, sp\n\
        adds r6, r1, r0\n\
        ldr r1, .L080156A0 @ =0x00000383\n\
        subs r5, r1, r0\n\
        cmp r5, #0\n\
        beq .L08015396\n\
        mov r0, r8\n\
        bl strlen\n\
        adds r4, r0, #0\n\
        cmp r4, r5\n\
        bls .L08015388\n\
        adds r4, r5, #0\n\
        .L08015388:\n\
        adds r0, r6, #0\n\
        mov r1, r8\n\
        adds r2, r4, #0\n\
        bl memcpy\n\
        adds r0, r6, r4\n\
        strb r7, [r0]\n\
        .L08015396:\n\
        mov r6, sb\n\
        ldr r0, .L08015690 @ =gUnk_080F0654\n\
        mov r8, r0\n\
        adds r0, r6, #0\n\
        bl strlen\n\
        adds r7, r6, r0\n\
        ldr r1, .L080156A0 @ =0x00000383\n\
        subs r5, r1, r0\n\
        cmp r5, #0\n\
        beq .L080153CA\n\
        mov r0, r8\n\
        bl strlen\n\
        adds r4, r0, #0\n\
        cmp r4, r5\n\
        bls .L080153BA\n\
        adds r4, r5, #0\n\
        .L080153BA:\n\
        adds r0, r7, #0\n\
        mov r1, r8\n\
        adds r2, r4, #0\n\
        bl memcpy\n\
        adds r1, r7, r4\n\
        movs r0, #0\n\
        strb r0, [r1]\n\
        .L080153CA:\n\
        ldr r1, .L080156A4 @ =gUnk_080F067C\n\
        mov r8, r1\n\
        adds r0, r6, #0\n\
        bl strlen\n\
        adds r7, r6, r0\n\
        ldr r1, .L080156A0 @ =0x00000383\n\
        subs r5, r1, r0\n\
        cmp r5, #0\n\
        beq .L080153FC\n\
        mov r0, r8\n\
        bl strlen\n\
        adds r4, r0, #0\n\
        cmp r4, r5\n\
        bls .L080153EC\n\
        adds r4, r5, #0\n\
        .L080153EC:\n\
        adds r0, r7, #0\n\
        mov r1, r8\n\
        adds r2, r4, #0\n\
        bl memcpy\n\
        adds r1, r7, r4\n\
        movs r0, #0\n\
        strb r0, [r1]\n\
        .L080153FC:\n\
        mov r0, sl\n\
        adds r0, #0x8c\n\
        ldr r0, [r0]\n\
        adds r0, #0x14\n\
        bl GetName__C4Farm\n\
        mov r8, r0\n\
        mov r4, r8\n\
        adds r0, r6, #0\n\
        bl strlen\n\
        adds r7, r6, r0\n\
        ldr r1, .L080156A0 @ =0x00000383\n\
        subs r5, r1, r0\n\
        cmp r5, #0\n\
        beq .L0801543A\n\
        adds r0, r4, #0\n\
        bl strlen\n\
        adds r4, r0, #0\n\
        cmp r4, r5\n\
        bls .L0801542A\n\
        adds r4, r5, #0\n\
        .L0801542A:\n\
        adds r0, r7, #0\n\
        mov r1, r8\n\
        adds r2, r4, #0\n\
        bl memcpy\n\
        adds r1, r7, r4\n\
        movs r0, #0\n\
        strb r0, [r1]\n\
        .L0801543A:\n\
        ldr r0, .L080156A8 @ =gUnk_080F0684\n\
        mov r8, r0\n\
        adds r0, r6, #0\n\
        bl strlen\n\
        adds r7, r6, r0\n\
        ldr r1, .L080156A0 @ =0x00000383\n\
        subs r5, r1, r0\n\
        cmp r5, #0\n\
        beq .L0801546C\n\
        mov r0, r8\n\
        bl strlen\n\
        adds r4, r0, #0\n\
        cmp r4, r5\n\
        bls .L0801545C\n\
        adds r4, r5, #0\n\
        .L0801545C:\n\
        adds r0, r7, #0\n\
        mov r1, r8\n\
        adds r2, r4, #0\n\
        bl memcpy\n\
        adds r1, r7, r4\n\
        movs r0, #0\n\
        strb r0, [r1]\n\
        .L0801546C:\n\
        ldr r1, .L08015690 @ =gUnk_080F0654\n\
        mov r8, r1\n\
        adds r0, r6, #0\n\
        bl strlen\n\
        adds r7, r6, r0\n\
        ldr r1, .L080156A0 @ =0x00000383\n\
        subs r5, r1, r0\n\
        cmp r5, #0\n\
        beq .L0801549E\n\
        mov r0, r8\n\
        bl strlen\n\
        adds r4, r0, #0\n\
        cmp r4, r5\n\
        bls .L0801548E\n\
        adds r4, r5, #0\n\
        .L0801548E:\n\
        adds r0, r7, #0\n\
        mov r1, r8\n\
        adds r2, r4, #0\n\
        bl memcpy\n\
        adds r1, r7, r4\n\
        movs r0, #0\n\
        strb r0, [r1]\n\
        .L0801549E:\n\
        ldr r0, .L080156AC @ =gUnk_080F068C\n\
        mov r8, r0\n\
        adds r0, r6, #0\n\
        bl strlen\n\
        adds r7, r6, r0\n\
        ldr r1, .L080156A0 @ =0x00000383\n\
        subs r5, r1, r0\n\
        cmp r5, #0\n\
        beq .L080154D0\n\
        mov r0, r8\n\
        bl strlen\n\
        adds r4, r0, #0\n\
        cmp r4, r5\n\
        bls .L080154C0\n\
        adds r4, r5, #0\n\
        .L080154C0:\n\
        adds r0, r7, #0\n\
        mov r1, r8\n\
        adds r2, r4, #0\n\
        bl memcpy\n\
        adds r1, r7, r4\n\
        movs r0, #0\n\
        strb r0, [r1]\n\
        .L080154D0:\n\
        ldr r1, .L08015694 @ =gUnk_080F0658\n\
        mov r8, r1\n\
        adds r0, r6, #0\n\
        bl strlen\n\
        adds r7, r6, r0\n\
        ldr r1, .L080156A0 @ =0x00000383\n\
        subs r5, r1, r0\n\
        cmp r5, #0\n\
        beq .L08015502\n\
        mov r0, r8\n\
        bl strlen\n\
        adds r4, r0, #0\n\
        cmp r4, r5\n\
        bls .L080154F2\n\
        adds r4, r5, #0\n\
        .L080154F2:\n\
        adds r0, r7, #0\n\
        mov r1, r8\n\
        adds r2, r4, #0\n\
        bl memcpy\n\
        adds r1, r7, r4\n\
        movs r0, #0\n\
        strb r0, [r1]\n\
        .L08015502:\n\
        ldr r0, .L08015690 @ =gUnk_080F0654\n\
        mov r8, r0\n\
        adds r0, r6, #0\n\
        bl strlen\n\
        adds r7, r6, r0\n\
        ldr r1, .L080156A0 @ =0x00000383\n\
        subs r5, r1, r0\n\
        cmp r5, #0\n\
        beq .L08015534\n\
        mov r0, r8\n\
        bl strlen\n\
        adds r4, r0, #0\n\
        cmp r4, r5\n\
        bls .L08015524\n\
        adds r4, r5, #0\n\
        .L08015524:\n\
        adds r0, r7, #0\n\
        mov r1, r8\n\
        adds r2, r4, #0\n\
        bl memcpy\n\
        adds r1, r7, r4\n\
        movs r0, #0\n\
        strb r0, [r1]\n\
        .L08015534:\n\
        ldr r1, .L080156B0 @ =gUnk_080F069C\n\
        mov r8, r1\n\
        adds r0, r6, #0\n\
        bl strlen\n\
        adds r7, r6, r0\n\
        ldr r1, .L080156A0 @ =0x00000383\n\
        subs r5, r1, r0\n\
        cmp r5, #0\n\
        beq .L08015566\n\
        mov r0, r8\n\
        bl strlen\n\
        adds r4, r0, #0\n\
        cmp r4, r5\n\
        bls .L08015556\n\
        adds r4, r5, #0\n\
        .L08015556:\n\
        adds r0, r7, #0\n\
        mov r1, r8\n\
        adds r2, r4, #0\n\
        bl memcpy\n\
        adds r1, r7, r4\n\
        movs r0, #0\n\
        strb r0, [r1]\n\
        .L08015566:\n\
        ldr r0, .L08015694 @ =gUnk_080F0658\n\
        mov r8, r0\n\
        adds r0, r6, #0\n\
        bl strlen\n\
        adds r7, r6, r0\n\
        ldr r1, .L080156A0 @ =0x00000383\n\
        subs r5, r1, r0\n\
        cmp r5, #0\n\
        beq .L08015598\n\
        mov r0, r8\n\
        bl strlen\n\
        adds r4, r0, #0\n\
        cmp r4, r5\n\
        bls .L08015588\n\
        adds r4, r5, #0\n\
        .L08015588:\n\
        adds r0, r7, #0\n\
        mov r1, r8\n\
        adds r2, r4, #0\n\
        bl memcpy\n\
        adds r1, r7, r4\n\
        movs r0, #0\n\
        strb r0, [r1]\n\
        .L08015598:\n\
        ldr r1, .L08015690 @ =gUnk_080F0654\n\
        mov r8, r1\n\
        adds r0, r6, #0\n\
        bl strlen\n\
        adds r7, r6, r0\n\
        ldr r1, .L080156A0 @ =0x00000383\n\
        subs r5, r1, r0\n\
        cmp r5, #0\n\
        beq .L080155CA\n\
        mov r0, r8\n\
        bl strlen\n\
        adds r4, r0, #0\n\
        cmp r4, r5\n\
        bls .L080155BA\n\
        adds r4, r5, #0\n\
        .L080155BA:\n\
        adds r0, r7, #0\n\
        mov r1, r8\n\
        adds r2, r4, #0\n\
        bl memcpy\n\
        adds r1, r7, r4\n\
        movs r0, #0\n\
        strb r0, [r1]\n\
        .L080155CA:\n\
        ldr r7, .L08015698 @ =gUnk_080F065C\n\
        adds r0, r6, #0\n\
        bl strlen\n\
        adds r6, r6, r0\n\
        ldr r1, .L080156A0 @ =0x00000383\n\
        subs r5, r1, r0\n\
        cmp r5, #0\n\
        beq .L080155FA\n\
        adds r0, r7, #0\n\
        bl strlen\n\
        adds r4, r0, #0\n\
        cmp r4, r5\n\
        bls .L080155EA\n\
        adds r4, r5, #0\n\
        .L080155EA:\n\
        adds r0, r6, #0\n\
        adds r1, r7, #0\n\
        adds r2, r4, #0\n\
        bl memcpy\n\
        adds r1, r6, r4\n\
        movs r0, #0\n\
        strb r0, [r1]\n\
        .L080155FA:\n\
        mov r0, sl\n\
        movs r1, #1\n\
        mov r2, sp\n\
        bl GameState_AppendLivestockStateNames\n\
        mov r8, sp\n\
        ldr r7, .L08015698 @ =gUnk_080F065C\n\
        mov r0, sp\n\
        bl strlen\n\
        mov r1, sp\n\
        adds r6, r1, r0\n\
        ldr r1, .L080156A0 @ =0x00000383\n\
        subs r5, r1, r0\n\
        cmp r5, #0\n\
        beq .L08015638\n\
        adds r0, r7, #0\n\
        bl strlen\n\
        adds r4, r0, #0\n\
        cmp r4, r5\n\
        bls .L08015628\n\
        adds r4, r5, #0\n\
        .L08015628:\n\
        adds r0, r6, #0\n\
        adds r1, r7, #0\n\
        adds r2, r4, #0\n\
        bl memcpy\n\
        adds r1, r6, r4\n\
        movs r0, #0\n\
        strb r0, [r1]\n\
        .L08015638:\n\
        mov r6, r8\n\
        ldr r0, .L080156B4 @ =gUnk_080F06B4\n\
        mov r8, r0\n\
        adds r0, r6, #0\n\
        bl strlen\n\
        adds r7, r6, r0\n\
        ldr r1, .L080156A0 @ =0x00000383\n\
        subs r5, r1, r0\n\
        cmp r5, #0\n\
        beq .L0801566C\n\
        mov r0, r8\n\
        bl strlen\n\
        adds r4, r0, #0\n\
        cmp r4, r5\n\
        bls .L0801565C\n\
        adds r4, r5, #0\n\
        .L0801565C:\n\
        adds r0, r7, #0\n\
        mov r1, r8\n\
        adds r2, r4, #0\n\
        bl memcpy\n\
        adds r1, r7, r4\n\
        movs r0, #0\n\
        strb r0, [r1]\n\
        .L0801566C:\n\
        ldr r1, .L08015690 @ =gUnk_080F0654\n\
        mov r8, r1\n\
        adds r0, r6, #0\n\
        bl strlen\n\
        adds r7, r6, r0\n\
        ldr r1, .L080156A0 @ =0x00000383\n\
        subs r5, r1, r0\n\
        cmp r5, #0\n\
        beq .L080156CC\n\
        mov r0, r8\n\
        bl strlen\n\
        adds r4, r0, #0\n\
        cmp r4, r5\n\
        b .L080156B8\n\
        .align 2, 0\n\
        .L0801568C: .4byte 0xFFFFFC70\n\
        .L08015690: .4byte gUnk_080F0654\n\
        .L08015694: .4byte gUnk_080F0658\n\
        .L08015698: .4byte gUnk_080F065C\n\
        .L0801569C: .4byte gUnk_080F0660\n\
        .L080156A0: .4byte 0x00000383\n\
        .L080156A4: .4byte gUnk_080F067C\n\
        .L080156A8: .4byte gUnk_080F0684\n\
        .L080156AC: .4byte gUnk_080F068C\n\
        .L080156B0: .4byte gUnk_080F069C\n\
        .L080156B4: .4byte gUnk_080F06B4\n\
        .L080156B8:\n\
        bls .L080156BC\n\
        adds r4, r5, #0\n\
        .L080156BC:\n\
        adds r0, r7, #0\n\
        mov r1, r8\n\
        adds r2, r4, #0\n\
        bl memcpy\n\
        adds r1, r7, r4\n\
        movs r0, #0\n\
        strb r0, [r1]\n\
        .L080156CC:\n\
        ldr r0, .L08015784 @ =gUnk_080F06D0\n\
        mov r8, r0\n\
        adds r0, r6, #0\n\
        bl strlen\n\
        adds r7, r6, r0\n\
        ldr r1, .L08015788 @ =0x00000383\n\
        subs r5, r1, r0\n\
        cmp r5, #0\n\
        beq .L080156FE\n\
        mov r0, r8\n\
        bl strlen\n\
        adds r4, r0, #0\n\
        cmp r4, r5\n\
        bls .L080156EE\n\
        adds r4, r5, #0\n\
        .L080156EE:\n\
        adds r0, r7, #0\n\
        mov r1, r8\n\
        adds r2, r4, #0\n\
        bl memcpy\n\
        adds r1, r7, r4\n\
        movs r0, #0\n\
        strb r0, [r1]\n\
        .L080156FE:\n\
        ldr r7, .L0801578C @ =gUnk_080F0658\n\
        adds r0, r6, #0\n\
        bl strlen\n\
        adds r6, r6, r0\n\
        ldr r1, .L08015788 @ =0x00000383\n\
        subs r5, r1, r0\n\
        cmp r5, #0\n\
        beq .L0801572E\n\
        adds r0, r7, #0\n\
        bl strlen\n\
        adds r4, r0, #0\n\
        cmp r4, r5\n\
        bls .L0801571E\n\
        adds r4, r5, #0\n\
        .L0801571E:\n\
        adds r0, r6, #0\n\
        adds r1, r7, #0\n\
        adds r2, r4, #0\n\
        bl memcpy\n\
        adds r1, r6, r4\n\
        movs r0, #0\n\
        strb r0, [r1]\n\
        .L0801572E:\n\
        movs r0, #0xe1\n\
        lsls r0, r0, #2\n\
        bl __builtin_new\n\
        adds r4, r0, #0\n\
        mov r1, sp\n\
        bl strcpy\n\
        mov r5, sl\n\
        adds r5, #0xf0\n\
        ldr r0, [r5]\n\
        cmp r4, r0\n\
        beq .L0801574C\n\
        bl __builtin_delete\n\
        .L0801574C:\n\
        str r4, [r5]\n\
        mov r0, sl\n\
        adds r0, #0xac\n\
        ldr r1, [r0]\n\
        cmp r1, #0\n\
        beq .L08015770\n\
        adds r0, #4\n\
        ldr r3, [r0]\n\
        adds r0, r1, #0\n\
        adds r1, r4, #0\n\
        movs r2, #0x80\n\
        lsls r2, r2, #1\n\
        bl SetMessageWindowTextOptions\n\
        mov r1, sl\n\
        adds r1, #0x9c\n\
        movs r0, #0x10\n\
        str r0, [r1]\n\
        .L08015770:\n\
        movs r3, #0xe4\n\
        lsls r3, r3, #2\n\
        add sp, r3\n\
        pop {r3, r4, r5}\n\
        mov r8, r3\n\
        mov sb, r4\n\
        mov sl, r5\n\
        pop {r4, r5, r6, r7}\n\
        pop {r0}\n\
        bx r0\n\
        .align 2, 0\n\
        .L08015784: .4byte gUnk_080F06D0\n\
        .L08015788: .4byte 0x00000383\n\
        .L0801578C: .4byte gUnk_080F0658");
}

#endif

// 0x08014D9C
#if defined(NONMATCHING) && NONMATCHING != 0

extern char const gUnk_080F0660[];
extern char const gUnk_080F067C[];
extern char const gUnk_080F0684[];
extern char const gUnk_080F068C[];
extern char const gUnk_080F069C[];
extern char const gUnk_080F06B4[];
extern char const gUnk_080F06D0[];

EC char const * Farm_GetName(Farm const * farm) asm("GetName__C4Farm");
EC void SetMessageWindowTextOptions(void * handle, char const * text, u16 speed, void const * substitutions);

EC void SECTION(".text.game_state_08014D9C") GameScript_ShowLivestockLossReportState2(GameStateScript & script)
{
    GameStateRuntime * runtime = script.runtime;
    if (runtime->temporaryText != nullptr)
        __builtin_delete(runtime->temporaryText);
    runtime->temporaryText = nullptr;

    char buffer[0x384];
    buffer[0] = '\0';
    char lineBreak[3];
    memcpy(lineBreak, gUnk_080F0654, sizeof(lineBreak));
    char tail[2];
    memcpy(tail, gUnk_080F0658, sizeof(tail));
    char tail2[2];
    memcpy(tail2, gUnk_080F065C, sizeof(tail2));

    GameStateAppendBounded(buffer, gUnk_080F0660, '\0');
    GameStateAppendBounded(buffer, gUnk_080F0654, '\0');
    GameStateAppendBounded(buffer, gUnk_080F067C, '\0');
    GameStateAppendBounded(buffer, Farm_GetName(reinterpret_cast<Farm const *>(runtime->saveData + 0x14)), '\0');
    GameStateAppendBounded(buffer, gUnk_080F0684, '\0');
    GameStateAppendBounded(buffer, gUnk_080F0654, '\0');
    GameStateAppendBounded(buffer, gUnk_080F068C, '\0');
    GameStateAppendBounded(buffer, gUnk_080F0658, '\0');
    GameStateAppendBounded(buffer, gUnk_080F0654, '\0');
    GameStateAppendBounded(buffer, gUnk_080F069C, '\0');
    GameStateAppendBounded(buffer, gUnk_080F0658, '\0');
    GameStateAppendBounded(buffer, gUnk_080F0654, '\0');
    GameStateAppendBounded(buffer, gUnk_080F065C, '\0');
    GameState_AppendLivestockStateNames(reinterpret_cast<GameStateLivestockOwnerView *>(runtime), 2, buffer);
    GameStateAppendBounded(buffer, gUnk_080F065C, '\0');
    GameStateAppendBounded(buffer, gUnk_080F06B4, '\0');
    GameStateAppendBounded(buffer, gUnk_080F0654, '\0');
    GameStateAppendBounded(buffer, gUnk_080F06D0, '\0');
    GameStateAppendBounded(buffer, gUnk_080F0658, '\0');

    char * text = static_cast<char *>(__builtin_new(0x384));
    strcpy(text, buffer);
    runtime->temporaryText = text;

    if (runtime->dialogue.Get() != nullptr)
    {
        SetMessageWindowTextOptions(runtime->dialogue.Get(), text, 0x100, runtime->textVariables);
        runtime->pendingCommand = 0x10;
    }
}

#else

EC void NAKED SECTION(".text.game_state_08014D9C") GameScript_ShowLivestockLossReportState2(GameStateScript & script)
{
    asm_unified("\
        push {r4, r5, r6, r7, lr}\n\
        mov r7, sl\n\
        mov r6, sb\n\
        mov r5, r8\n\
        push {r5, r6, r7}\n\
        ldr r4, .L0801510C @ =0xFFFFFC70\n\
        add sp, r4\n\
        ldr r0, [r0, #4]\n\
        mov sl, r0\n\
        mov r4, sl\n\
        adds r4, #0xf0\n\
        movs r7, #0\n\
        ldr r0, [r4]\n\
        cmp r7, r0\n\
        beq .L08014DBE\n\
        bl __builtin_delete\n\
        .L08014DBE:\n\
        str r7, [r4]\n\
        mov r0, sp\n\
        strb r7, [r0]\n\
        ldr r1, .L08015110 @ =gUnk_080F0654\n\
        add r0, sp, #0x384\n\
        movs r2, #3\n\
        bl memcpy\n\
        ldr r1, .L08015114 @ =gUnk_080F0658\n\
        add r0, sp, #0x388\n\
        movs r2, #2\n\
        bl memcpy\n\
        ldr r1, .L08015118 @ =gUnk_080F065C\n\
        add r0, sp, #0x38c\n\
        movs r2, #2\n\
        bl memcpy\n\
        mov sb, sp\n\
        ldr r0, .L0801511C @ =gUnk_080F0660\n\
        mov r8, r0\n\
        mov r0, sp\n\
        bl strlen\n\
        mov r1, sp\n\
        adds r6, r1, r0\n\
        ldr r1, .L08015120 @ =0x00000383\n\
        subs r5, r1, r0\n\
        cmp r5, #0\n\
        beq .L08014E16\n\
        mov r0, r8\n\
        bl strlen\n\
        adds r4, r0, #0\n\
        cmp r4, r5\n\
        bls .L08014E08\n\
        adds r4, r5, #0\n\
        .L08014E08:\n\
        adds r0, r6, #0\n\
        mov r1, r8\n\
        adds r2, r4, #0\n\
        bl memcpy\n\
        adds r0, r6, r4\n\
        strb r7, [r0]\n\
        .L08014E16:\n\
        mov r6, sb\n\
        ldr r0, .L08015110 @ =gUnk_080F0654\n\
        mov r8, r0\n\
        adds r0, r6, #0\n\
        bl strlen\n\
        adds r7, r6, r0\n\
        ldr r1, .L08015120 @ =0x00000383\n\
        subs r5, r1, r0\n\
        cmp r5, #0\n\
        beq .L08014E4A\n\
        mov r0, r8\n\
        bl strlen\n\
        adds r4, r0, #0\n\
        cmp r4, r5\n\
        bls .L08014E3A\n\
        adds r4, r5, #0\n\
        .L08014E3A:\n\
        adds r0, r7, #0\n\
        mov r1, r8\n\
        adds r2, r4, #0\n\
        bl memcpy\n\
        adds r1, r7, r4\n\
        movs r0, #0\n\
        strb r0, [r1]\n\
        .L08014E4A:\n\
        ldr r1, .L08015124 @ =gUnk_080F067C\n\
        mov r8, r1\n\
        adds r0, r6, #0\n\
        bl strlen\n\
        adds r7, r6, r0\n\
        ldr r1, .L08015120 @ =0x00000383\n\
        subs r5, r1, r0\n\
        cmp r5, #0\n\
        beq .L08014E7C\n\
        mov r0, r8\n\
        bl strlen\n\
        adds r4, r0, #0\n\
        cmp r4, r5\n\
        bls .L08014E6C\n\
        adds r4, r5, #0\n\
        .L08014E6C:\n\
        adds r0, r7, #0\n\
        mov r1, r8\n\
        adds r2, r4, #0\n\
        bl memcpy\n\
        adds r1, r7, r4\n\
        movs r0, #0\n\
        strb r0, [r1]\n\
        .L08014E7C:\n\
        mov r0, sl\n\
        adds r0, #0x8c\n\
        ldr r0, [r0]\n\
        adds r0, #0x14\n\
        bl GetName__C4Farm\n\
        mov r8, r0\n\
        mov r4, r8\n\
        adds r0, r6, #0\n\
        bl strlen\n\
        adds r7, r6, r0\n\
        ldr r1, .L08015120 @ =0x00000383\n\
        subs r5, r1, r0\n\
        cmp r5, #0\n\
        beq .L08014EBA\n\
        adds r0, r4, #0\n\
        bl strlen\n\
        adds r4, r0, #0\n\
        cmp r4, r5\n\
        bls .L08014EAA\n\
        adds r4, r5, #0\n\
        .L08014EAA:\n\
        adds r0, r7, #0\n\
        mov r1, r8\n\
        adds r2, r4, #0\n\
        bl memcpy\n\
        adds r1, r7, r4\n\
        movs r0, #0\n\
        strb r0, [r1]\n\
        .L08014EBA:\n\
        ldr r0, .L08015128 @ =gUnk_080F0684\n\
        mov r8, r0\n\
        adds r0, r6, #0\n\
        bl strlen\n\
        adds r7, r6, r0\n\
        ldr r1, .L08015120 @ =0x00000383\n\
        subs r5, r1, r0\n\
        cmp r5, #0\n\
        beq .L08014EEC\n\
        mov r0, r8\n\
        bl strlen\n\
        adds r4, r0, #0\n\
        cmp r4, r5\n\
        bls .L08014EDC\n\
        adds r4, r5, #0\n\
        .L08014EDC:\n\
        adds r0, r7, #0\n\
        mov r1, r8\n\
        adds r2, r4, #0\n\
        bl memcpy\n\
        adds r1, r7, r4\n\
        movs r0, #0\n\
        strb r0, [r1]\n\
        .L08014EEC:\n\
        ldr r1, .L08015110 @ =gUnk_080F0654\n\
        mov r8, r1\n\
        adds r0, r6, #0\n\
        bl strlen\n\
        adds r7, r6, r0\n\
        ldr r1, .L08015120 @ =0x00000383\n\
        subs r5, r1, r0\n\
        cmp r5, #0\n\
        beq .L08014F1E\n\
        mov r0, r8\n\
        bl strlen\n\
        adds r4, r0, #0\n\
        cmp r4, r5\n\
        bls .L08014F0E\n\
        adds r4, r5, #0\n\
        .L08014F0E:\n\
        adds r0, r7, #0\n\
        mov r1, r8\n\
        adds r2, r4, #0\n\
        bl memcpy\n\
        adds r1, r7, r4\n\
        movs r0, #0\n\
        strb r0, [r1]\n\
        .L08014F1E:\n\
        ldr r0, .L0801512C @ =gUnk_080F068C\n\
        mov r8, r0\n\
        adds r0, r6, #0\n\
        bl strlen\n\
        adds r7, r6, r0\n\
        ldr r1, .L08015120 @ =0x00000383\n\
        subs r5, r1, r0\n\
        cmp r5, #0\n\
        beq .L08014F50\n\
        mov r0, r8\n\
        bl strlen\n\
        adds r4, r0, #0\n\
        cmp r4, r5\n\
        bls .L08014F40\n\
        adds r4, r5, #0\n\
        .L08014F40:\n\
        adds r0, r7, #0\n\
        mov r1, r8\n\
        adds r2, r4, #0\n\
        bl memcpy\n\
        adds r1, r7, r4\n\
        movs r0, #0\n\
        strb r0, [r1]\n\
        .L08014F50:\n\
        ldr r1, .L08015114 @ =gUnk_080F0658\n\
        mov r8, r1\n\
        adds r0, r6, #0\n\
        bl strlen\n\
        adds r7, r6, r0\n\
        ldr r1, .L08015120 @ =0x00000383\n\
        subs r5, r1, r0\n\
        cmp r5, #0\n\
        beq .L08014F82\n\
        mov r0, r8\n\
        bl strlen\n\
        adds r4, r0, #0\n\
        cmp r4, r5\n\
        bls .L08014F72\n\
        adds r4, r5, #0\n\
        .L08014F72:\n\
        adds r0, r7, #0\n\
        mov r1, r8\n\
        adds r2, r4, #0\n\
        bl memcpy\n\
        adds r1, r7, r4\n\
        movs r0, #0\n\
        strb r0, [r1]\n\
        .L08014F82:\n\
        ldr r0, .L08015110 @ =gUnk_080F0654\n\
        mov r8, r0\n\
        adds r0, r6, #0\n\
        bl strlen\n\
        adds r7, r6, r0\n\
        ldr r1, .L08015120 @ =0x00000383\n\
        subs r5, r1, r0\n\
        cmp r5, #0\n\
        beq .L08014FB4\n\
        mov r0, r8\n\
        bl strlen\n\
        adds r4, r0, #0\n\
        cmp r4, r5\n\
        bls .L08014FA4\n\
        adds r4, r5, #0\n\
        .L08014FA4:\n\
        adds r0, r7, #0\n\
        mov r1, r8\n\
        adds r2, r4, #0\n\
        bl memcpy\n\
        adds r1, r7, r4\n\
        movs r0, #0\n\
        strb r0, [r1]\n\
        .L08014FB4:\n\
        ldr r1, .L08015130 @ =gUnk_080F069C\n\
        mov r8, r1\n\
        adds r0, r6, #0\n\
        bl strlen\n\
        adds r7, r6, r0\n\
        ldr r1, .L08015120 @ =0x00000383\n\
        subs r5, r1, r0\n\
        cmp r5, #0\n\
        beq .L08014FE6\n\
        mov r0, r8\n\
        bl strlen\n\
        adds r4, r0, #0\n\
        cmp r4, r5\n\
        bls .L08014FD6\n\
        adds r4, r5, #0\n\
        .L08014FD6:\n\
        adds r0, r7, #0\n\
        mov r1, r8\n\
        adds r2, r4, #0\n\
        bl memcpy\n\
        adds r1, r7, r4\n\
        movs r0, #0\n\
        strb r0, [r1]\n\
        .L08014FE6:\n\
        ldr r0, .L08015114 @ =gUnk_080F0658\n\
        mov r8, r0\n\
        adds r0, r6, #0\n\
        bl strlen\n\
        adds r7, r6, r0\n\
        ldr r1, .L08015120 @ =0x00000383\n\
        subs r5, r1, r0\n\
        cmp r5, #0\n\
        beq .L08015018\n\
        mov r0, r8\n\
        bl strlen\n\
        adds r4, r0, #0\n\
        cmp r4, r5\n\
        bls .L08015008\n\
        adds r4, r5, #0\n\
        .L08015008:\n\
        adds r0, r7, #0\n\
        mov r1, r8\n\
        adds r2, r4, #0\n\
        bl memcpy\n\
        adds r1, r7, r4\n\
        movs r0, #0\n\
        strb r0, [r1]\n\
        .L08015018:\n\
        ldr r1, .L08015110 @ =gUnk_080F0654\n\
        mov r8, r1\n\
        adds r0, r6, #0\n\
        bl strlen\n\
        adds r7, r6, r0\n\
        ldr r1, .L08015120 @ =0x00000383\n\
        subs r5, r1, r0\n\
        cmp r5, #0\n\
        beq .L0801504A\n\
        mov r0, r8\n\
        bl strlen\n\
        adds r4, r0, #0\n\
        cmp r4, r5\n\
        bls .L0801503A\n\
        adds r4, r5, #0\n\
        .L0801503A:\n\
        adds r0, r7, #0\n\
        mov r1, r8\n\
        adds r2, r4, #0\n\
        bl memcpy\n\
        adds r1, r7, r4\n\
        movs r0, #0\n\
        strb r0, [r1]\n\
        .L0801504A:\n\
        ldr r7, .L08015118 @ =gUnk_080F065C\n\
        adds r0, r6, #0\n\
        bl strlen\n\
        adds r6, r6, r0\n\
        ldr r1, .L08015120 @ =0x00000383\n\
        subs r5, r1, r0\n\
        cmp r5, #0\n\
        beq .L0801507A\n\
        adds r0, r7, #0\n\
        bl strlen\n\
        adds r4, r0, #0\n\
        cmp r4, r5\n\
        bls .L0801506A\n\
        adds r4, r5, #0\n\
        .L0801506A:\n\
        adds r0, r6, #0\n\
        adds r1, r7, #0\n\
        adds r2, r4, #0\n\
        bl memcpy\n\
        adds r1, r6, r4\n\
        movs r0, #0\n\
        strb r0, [r1]\n\
        .L0801507A:\n\
        mov r0, sl\n\
        movs r1, #2\n\
        mov r2, sp\n\
        bl GameState_AppendLivestockStateNames\n\
        mov r8, sp\n\
        ldr r7, .L08015118 @ =gUnk_080F065C\n\
        mov r0, sp\n\
        bl strlen\n\
        mov r1, sp\n\
        adds r6, r1, r0\n\
        ldr r1, .L08015120 @ =0x00000383\n\
        subs r5, r1, r0\n\
        cmp r5, #0\n\
        beq .L080150B8\n\
        adds r0, r7, #0\n\
        bl strlen\n\
        adds r4, r0, #0\n\
        cmp r4, r5\n\
        bls .L080150A8\n\
        adds r4, r5, #0\n\
        .L080150A8:\n\
        adds r0, r6, #0\n\
        adds r1, r7, #0\n\
        adds r2, r4, #0\n\
        bl memcpy\n\
        adds r1, r6, r4\n\
        movs r0, #0\n\
        strb r0, [r1]\n\
        .L080150B8:\n\
        mov r6, r8\n\
        ldr r0, .L08015134 @ =gUnk_080F06B4\n\
        mov r8, r0\n\
        adds r0, r6, #0\n\
        bl strlen\n\
        adds r7, r6, r0\n\
        ldr r1, .L08015120 @ =0x00000383\n\
        subs r5, r1, r0\n\
        cmp r5, #0\n\
        beq .L080150EC\n\
        mov r0, r8\n\
        bl strlen\n\
        adds r4, r0, #0\n\
        cmp r4, r5\n\
        bls .L080150DC\n\
        adds r4, r5, #0\n\
        .L080150DC:\n\
        adds r0, r7, #0\n\
        mov r1, r8\n\
        adds r2, r4, #0\n\
        bl memcpy\n\
        adds r1, r7, r4\n\
        movs r0, #0\n\
        strb r0, [r1]\n\
        .L080150EC:\n\
        ldr r1, .L08015110 @ =gUnk_080F0654\n\
        mov r8, r1\n\
        adds r0, r6, #0\n\
        bl strlen\n\
        adds r7, r6, r0\n\
        ldr r1, .L08015120 @ =0x00000383\n\
        subs r5, r1, r0\n\
        cmp r5, #0\n\
        beq .L0801514C\n\
        mov r0, r8\n\
        bl strlen\n\
        adds r4, r0, #0\n\
        cmp r4, r5\n\
        b .L08015138\n\
        .align 2, 0\n\
        .L0801510C: .4byte 0xFFFFFC70\n\
        .L08015110: .4byte gUnk_080F0654\n\
        .L08015114: .4byte gUnk_080F0658\n\
        .L08015118: .4byte gUnk_080F065C\n\
        .L0801511C: .4byte gUnk_080F0660\n\
        .L08015120: .4byte 0x00000383\n\
        .L08015124: .4byte gUnk_080F067C\n\
        .L08015128: .4byte gUnk_080F0684\n\
        .L0801512C: .4byte gUnk_080F068C\n\
        .L08015130: .4byte gUnk_080F069C\n\
        .L08015134: .4byte gUnk_080F06B4\n\
        .L08015138:\n\
        bls .L0801513C\n\
        adds r4, r5, #0\n\
        .L0801513C:\n\
        adds r0, r7, #0\n\
        mov r1, r8\n\
        adds r2, r4, #0\n\
        bl memcpy\n\
        adds r1, r7, r4\n\
        movs r0, #0\n\
        strb r0, [r1]\n\
        .L0801514C:\n\
        ldr r0, .L08015204 @ =gUnk_080F06D0\n\
        mov r8, r0\n\
        adds r0, r6, #0\n\
        bl strlen\n\
        adds r7, r6, r0\n\
        ldr r1, .L08015208 @ =0x00000383\n\
        subs r5, r1, r0\n\
        cmp r5, #0\n\
        beq .L0801517E\n\
        mov r0, r8\n\
        bl strlen\n\
        adds r4, r0, #0\n\
        cmp r4, r5\n\
        bls .L0801516E\n\
        adds r4, r5, #0\n\
        .L0801516E:\n\
        adds r0, r7, #0\n\
        mov r1, r8\n\
        adds r2, r4, #0\n\
        bl memcpy\n\
        adds r1, r7, r4\n\
        movs r0, #0\n\
        strb r0, [r1]\n\
        .L0801517E:\n\
        ldr r7, .L0801520C @ =gUnk_080F0658\n\
        adds r0, r6, #0\n\
        bl strlen\n\
        adds r6, r6, r0\n\
        ldr r1, .L08015208 @ =0x00000383\n\
        subs r5, r1, r0\n\
        cmp r5, #0\n\
        beq .L080151AE\n\
        adds r0, r7, #0\n\
        bl strlen\n\
        adds r4, r0, #0\n\
        cmp r4, r5\n\
        bls .L0801519E\n\
        adds r4, r5, #0\n\
        .L0801519E:\n\
        adds r0, r6, #0\n\
        adds r1, r7, #0\n\
        adds r2, r4, #0\n\
        bl memcpy\n\
        adds r1, r6, r4\n\
        movs r0, #0\n\
        strb r0, [r1]\n\
        .L080151AE:\n\
        movs r0, #0xe1\n\
        lsls r0, r0, #2\n\
        bl __builtin_new\n\
        adds r4, r0, #0\n\
        mov r1, sp\n\
        bl strcpy\n\
        mov r5, sl\n\
        adds r5, #0xf0\n\
        ldr r0, [r5]\n\
        cmp r4, r0\n\
        beq .L080151CC\n\
        bl __builtin_delete\n\
        .L080151CC:\n\
        str r4, [r5]\n\
        mov r0, sl\n\
        adds r0, #0xac\n\
        ldr r1, [r0]\n\
        cmp r1, #0\n\
        beq .L080151F0\n\
        adds r0, #4\n\
        ldr r3, [r0]\n\
        adds r0, r1, #0\n\
        adds r1, r4, #0\n\
        movs r2, #0x80\n\
        lsls r2, r2, #1\n\
        bl SetMessageWindowTextOptions\n\
        mov r1, sl\n\
        adds r1, #0x9c\n\
        movs r0, #0x10\n\
        str r0, [r1]\n\
        .L080151F0:\n\
        movs r3, #0xe4\n\
        lsls r3, r3, #2\n\
        add sp, r3\n\
        pop {r3, r4, r5}\n\
        mov r8, r3\n\
        mov sb, r4\n\
        mov sl, r5\n\
        pop {r4, r5, r6, r7}\n\
        pop {r0}\n\
        bx r0\n\
        .align 2, 0\n\
        .L08015204: .4byte gUnk_080F06D0\n\
        .L08015208: .4byte 0x00000383\n\
        .L0801520C: .4byte gUnk_080F0658");
}

#endif

// 0x08011934
struct GameStateLivestockSaveView
{
    STRUCT_PAD(0x0, 0x14);
    Farm farm;
};

struct GameStateLivestockOwnerView
{
    STRUCT_PAD(0x0, 0x8C);
    GameStateLivestockSaveView * saveData;
};

#if defined(NONMATCHING) && NONMATCHING != 0

extern char const gUnk_080F0654[];
extern char const gUnk_080F0658[];

void SECTION(".text.game_state_08017C30") GameStateAppendBounded(char * buffer, char const * text, u8 terminator)
{
    char * dest = buffer + strlen(buffer);
    u32 room = 0x383 - strlen(buffer);
    if (room != 0)
    {
        u32 length = strlen(text);
        if (length > room)
            length = room;
        memcpy(dest, text, length);
        dest[length] = terminator;
    }
}

EC void SECTION(".text.game_state_08011934") GameState_AppendLivestockStateNames(
    GameStateLivestockOwnerView * self, u32 state, char * buffer)
{
    char lineBreak[3];
    memcpy(lineBreak, gUnk_080F0654, sizeof(lineBreak));
    char tail[2];
    memcpy(tail, gUnk_080F0658, sizeof(tail));
    u8 first = 1;
    u32 count = 0;

    u32 capacity = self->saveData->farm.coop.GetCapacity();
    for (u32 i = 0; i < capacity; i++)
    {
        Chicken const * animal = self->saveData->farm.coop.GetChicken(i);
        if (animal == nullptr || animal->method_0809B514() != state)
            continue;
        if (first)
            first = 0;
        else
            GameStateAppendBounded(buffer, gUnk_080F0654, first);
        GameStateAppendBounded(buffer, animal->GetName(), '\0');
        if (++count > 2)
        {
            GameStateAppendBounded(buffer, gUnk_080F0658, '\0');
            count = 0;
        }
    }

    capacity = self->saveData->farm.barn.GetCapacity();
    for (u32 i = 0; i < capacity; i++)
    {
        Cow const * animal = self->saveData->farm.barn.GetCow(i);
        if (animal == nullptr || animal->method_0809B514() != state)
            continue;
        if (first)
            first = 0;
        else
            GameStateAppendBounded(buffer, gUnk_080F0654, first);
        GameStateAppendBounded(buffer, animal->GetName(), '\0');
        if (++count > 2)
        {
            GameStateAppendBounded(buffer, gUnk_080F0658, '\0');
            count = 0;
        }
    }

    for (u32 i = 0; i < capacity; i++)
    {
        Sheep const * animal = self->saveData->farm.barn.GetSheep(i);
        if (animal == nullptr || animal->method_0809B514() != state)
            continue;
        if (first)
            first = 0;
        else
            GameStateAppendBounded(buffer, gUnk_080F0654, first);
        GameStateAppendBounded(buffer, animal->GetName(), '\0');
        if (++count > 2)
        {
            GameStateAppendBounded(buffer, gUnk_080F0658, '\0');
            count = 0;
        }
    }

    if (count != 0)
        GameStateAppendBounded(buffer, gUnk_080F0658, '\0');
}

#else

EC void NAKED SECTION(".text.game_state_08011934") GameState_AppendLivestockStateNames(
    GameStateLivestockOwnerView * self, u32 state, char * buffer)
{
    asm_unified("\
        push {r4, r5, r6, r7, lr}\n\
        mov r7, sl\n\
        mov r6, sb\n\
        mov r5, r8\n\
        push {r5, r6, r7}\n\
        sub sp, #0x2c\n\
        str r0, [sp, #8]\n\
        str r1, [sp, #0xc]\n\
        mov sb, r2\n\
        ldr r1, .L080119AC @ =gUnk_080F0654\n\
        mov r0, sp\n\
        movs r2, #3\n\
        bl memcpy\n\
        add r0, sp, #4\n\
        ldr r1, .L080119B0 @ =gUnk_080F0658\n\
        movs r2, #2\n\
        bl memcpy\n\
        movs r0, #1\n\
        str r0, [sp, #0x10]\n\
        movs r1, #0\n\
        mov sl, r1\n\
        ldr r0, [sp, #8]\n\
        adds r0, #0x8c\n\
        ldr r0, [r0]\n\
        movs r2, #0x82\n\
        lsls r2, r2, #3\n\
        adds r0, r0, r2\n\
        bl GetCapacity__C4Coop\n\
        str r0, [sp, #0x14]\n\
        movs r0, #0\n\
        str r0, [sp, #0x18]\n\
        ldr r1, [sp, #0x14]\n\
        cmp sl, r1\n\
        bhs .L08011A70\n\
        .L0801197E:\n\
        ldr r0, [sp, #8]\n\
        adds r0, #0x8c\n\
        ldr r0, [r0]\n\
        movs r2, #0x82\n\
        lsls r2, r2, #3\n\
        adds r0, r0, r2\n\
        ldr r1, [sp, #0x18]\n\
        bl GetChicken__4CoopUi\n\
        adds r7, r0, #0\n\
        cmp r7, #0\n\
        beq .L08011A64\n\
        bl method_0809B514__C9Livestock\n\
        ldr r1, [sp, #0xc]\n\
        cmp r0, r1\n\
        bne .L08011A64\n\
        ldr r2, [sp, #0x10]\n\
        cmp r2, #0\n\
        beq .L080119B4\n\
        movs r0, #0\n\
        str r0, [sp, #0x10]\n\
        b .L080119EA\n\
        .align 2, 0\n\
        .L080119AC: .4byte gUnk_080F0654\n\
        .L080119B0: .4byte gUnk_080F0658\n\
        .L080119B4:\n\
        ldr r1, .L08011ABC @ =gUnk_080F0654\n\
        mov r8, r1\n\
        mov r0, sb\n\
        bl strlen\n\
        mov r2, sb\n\
        adds r6, r2, r0\n\
        ldr r1, .L08011AC0 @ =0x00000383\n\
        subs r5, r1, r0\n\
        cmp r5, #0\n\
        beq .L080119EA\n\
        mov r0, r8\n\
        bl strlen\n\
        adds r4, r0, #0\n\
        cmp r4, r5\n\
        bls .L080119D8\n\
        adds r4, r5, #0\n\
        .L080119D8:\n\
        adds r0, r6, #0\n\
        mov r1, r8\n\
        adds r2, r4, #0\n\
        bl memcpy\n\
        adds r0, r6, r4\n\
        mov r2, sp\n\
        ldrb r2, [r2, #0x10]\n\
        strb r2, [r0]\n\
        .L080119EA:\n\
        adds r0, r7, #0\n\
        bl GetName__C6Animal\n\
        adds r7, r0, #0\n\
        adds r4, r7, #0\n\
        mov r0, sb\n\
        bl strlen\n\
        mov r1, sb\n\
        adds r6, r1, r0\n\
        ldr r2, .L08011AC0 @ =0x00000383\n\
        subs r5, r2, r0\n\
        cmp r5, #0\n\
        beq .L08011A24\n\
        adds r0, r4, #0\n\
        bl strlen\n\
        adds r4, r0, #0\n\
        cmp r4, r5\n\
        bls .L08011A14\n\
        adds r4, r5, #0\n\
        .L08011A14:\n\
        adds r0, r6, #0\n\
        adds r1, r7, #0\n\
        adds r2, r4, #0\n\
        bl memcpy\n\
        adds r1, r6, r4\n\
        movs r0, #0\n\
        strb r0, [r1]\n\
        .L08011A24:\n\
        movs r0, #1\n\
        add sl, r0\n\
        mov r1, sl\n\
        cmp r1, #2\n\
        bls .L08011A64\n\
        ldr r7, .L08011AC4 @ =gUnk_080F0658\n\
        mov r0, sb\n\
        bl strlen\n\
        mov r2, sb\n\
        adds r6, r2, r0\n\
        ldr r1, .L08011AC0 @ =0x00000383\n\
        subs r5, r1, r0\n\
        cmp r5, #0\n\
        beq .L08011A60\n\
        adds r0, r7, #0\n\
        bl strlen\n\
        adds r4, r0, #0\n\
        cmp r4, r5\n\
        bls .L08011A50\n\
        adds r4, r5, #0\n\
        .L08011A50:\n\
        adds r0, r6, #0\n\
        adds r1, r7, #0\n\
        adds r2, r4, #0\n\
        bl memcpy\n\
        adds r1, r6, r4\n\
        movs r0, #0\n\
        strb r0, [r1]\n\
        .L08011A60:\n\
        movs r2, #0\n\
        mov sl, r2\n\
        .L08011A64:\n\
        ldr r0, [sp, #0x18]\n\
        adds r0, #1\n\
        str r0, [sp, #0x18]\n\
        ldr r1, [sp, #0x14]\n\
        cmp r0, r1\n\
        blo .L0801197E\n\
        .L08011A70:\n\
        ldr r4, [sp, #8]\n\
        adds r4, #0x8c\n\
        ldr r0, [r4]\n\
        movs r2, #0xbe\n\
        lsls r2, r2, #3\n\
        adds r0, r0, r2\n\
        bl GetCapacity__C4Barn\n\
        str r0, [sp, #0x1c]\n\
        movs r0, #0\n\
        str r0, [sp, #0x20]\n\
        str r4, [sp, #0x28]\n\
        ldr r1, [sp, #0x1c]\n\
        cmp r0, r1\n\
        bhs .L08011B84\n\
        .L08011A8E:\n\
        ldr r2, [sp, #0x28]\n\
        ldr r0, [r2]\n\
        movs r1, #0xbe\n\
        lsls r1, r1, #3\n\
        adds r0, r0, r1\n\
        ldr r1, [sp, #0x20]\n\
        bl GetCow__4BarnUi\n\
        adds r7, r0, #0\n\
        cmp r7, #0\n\
        beq .L08011B78\n\
        bl method_0809B514__C9Livestock\n\
        ldr r2, [sp, #0xc]\n\
        cmp r0, r2\n\
        bne .L08011B78\n\
        ldr r0, [sp, #0x10]\n\
        cmp r0, #0\n\
        beq .L08011AC8\n\
        movs r1, #0\n\
        str r1, [sp, #0x10]\n\
        b .L08011AFE\n\
        .align 2, 0\n\
        .L08011ABC: .4byte gUnk_080F0654\n\
        .L08011AC0: .4byte 0x00000383\n\
        .L08011AC4: .4byte gUnk_080F0658\n\
        .L08011AC8:\n\
        ldr r2, .L08011BBC @ =gUnk_080F0654\n\
        mov r8, r2\n\
        mov r0, sb\n\
        bl strlen\n\
        mov r1, sb\n\
        adds r6, r1, r0\n\
        ldr r2, .L08011BC0 @ =0x00000383\n\
        subs r5, r2, r0\n\
        cmp r5, #0\n\
        beq .L08011AFE\n\
        mov r0, r8\n\
        bl strlen\n\
        adds r4, r0, #0\n\
        cmp r4, r5\n\
        bls .L08011AEC\n\
        adds r4, r5, #0\n\
        .L08011AEC:\n\
        adds r0, r6, #0\n\
        mov r1, r8\n\
        adds r2, r4, #0\n\
        bl memcpy\n\
        adds r0, r6, r4\n\
        mov r1, sp\n\
        ldrb r1, [r1, #0x10]\n\
        strb r1, [r0]\n\
        .L08011AFE:\n\
        adds r0, r7, #0\n\
        bl GetName__C6Animal\n\
        mov r8, r0\n\
        mov r6, r8\n\
        mov r0, sb\n\
        bl strlen\n\
        mov r2, sb\n\
        adds r7, r2, r0\n\
        ldr r1, .L08011BC0 @ =0x00000383\n\
        subs r5, r1, r0\n\
        cmp r5, #0\n\
        beq .L08011B38\n\
        adds r0, r6, #0\n\
        bl strlen\n\
        adds r4, r0, #0\n\
        cmp r4, r5\n\
        bls .L08011B28\n\
        adds r4, r5, #0\n\
        .L08011B28:\n\
        adds r0, r7, #0\n\
        mov r1, r8\n\
        adds r2, r4, #0\n\
        bl memcpy\n\
        adds r1, r7, r4\n\
        movs r0, #0\n\
        strb r0, [r1]\n\
        .L08011B38:\n\
        movs r2, #1\n\
        add sl, r2\n\
        mov r0, sl\n\
        cmp r0, #2\n\
        bls .L08011B78\n\
        ldr r7, .L08011BC4 @ =gUnk_080F0658\n\
        mov r0, sb\n\
        bl strlen\n\
        mov r1, sb\n\
        adds r6, r1, r0\n\
        ldr r2, .L08011BC0 @ =0x00000383\n\
        subs r5, r2, r0\n\
        cmp r5, #0\n\
        beq .L08011B74\n\
        adds r0, r7, #0\n\
        bl strlen\n\
        adds r4, r0, #0\n\
        cmp r4, r5\n\
        bls .L08011B64\n\
        adds r4, r5, #0\n\
        .L08011B64:\n\
        adds r0, r6, #0\n\
        adds r1, r7, #0\n\
        adds r2, r4, #0\n\
        bl memcpy\n\
        adds r1, r6, r4\n\
        movs r0, #0\n\
        strb r0, [r1]\n\
        .L08011B74:\n\
        movs r0, #0\n\
        mov sl, r0\n\
        .L08011B78:\n\
        ldr r1, [sp, #0x20]\n\
        adds r1, #1\n\
        str r1, [sp, #0x20]\n\
        ldr r2, [sp, #0x1c]\n\
        cmp r1, r2\n\
        blo .L08011A8E\n\
        .L08011B84:\n\
        movs r0, #0\n\
        str r0, [sp, #0x24]\n\
        ldr r1, [sp, #0x1c]\n\
        cmp r0, r1\n\
        bhs .L08011C84\n\
        .L08011B8E:\n\
        ldr r2, [sp, #0x28]\n\
        ldr r0, [r2]\n\
        movs r1, #0xbe\n\
        lsls r1, r1, #3\n\
        adds r0, r0, r1\n\
        ldr r1, [sp, #0x24]\n\
        bl GetSheep__4BarnUi\n\
        adds r7, r0, #0\n\
        cmp r7, #0\n\
        beq .L08011C78\n\
        bl method_0809B514__C9Livestock\n\
        ldr r2, [sp, #0xc]\n\
        cmp r0, r2\n\
        bne .L08011C78\n\
        ldr r0, [sp, #0x10]\n\
        cmp r0, #0\n\
        beq .L08011BC8\n\
        movs r1, #0\n\
        str r1, [sp, #0x10]\n\
        b .L08011BFE\n\
        .align 2, 0\n\
        .L08011BBC: .4byte gUnk_080F0654\n\
        .L08011BC0: .4byte 0x00000383\n\
        .L08011BC4: .4byte gUnk_080F0658\n\
        .L08011BC8:\n\
        ldr r2, .L08011CCC @ =gUnk_080F0654\n\
        mov r8, r2\n\
        mov r0, sb\n\
        bl strlen\n\
        mov r1, sb\n\
        adds r6, r1, r0\n\
        ldr r2, .L08011CD0 @ =0x00000383\n\
        subs r5, r2, r0\n\
        cmp r5, #0\n\
        beq .L08011BFE\n\
        mov r0, r8\n\
        bl strlen\n\
        adds r4, r0, #0\n\
        cmp r4, r5\n\
        bls .L08011BEC\n\
        adds r4, r5, #0\n\
        .L08011BEC:\n\
        adds r0, r6, #0\n\
        mov r1, r8\n\
        adds r2, r4, #0\n\
        bl memcpy\n\
        adds r0, r6, r4\n\
        mov r1, sp\n\
        ldrb r1, [r1, #0x10]\n\
        strb r1, [r0]\n\
        .L08011BFE:\n\
        adds r0, r7, #0\n\
        bl GetName__C6Animal\n\
        mov r8, r0\n\
        mov r6, r8\n\
        mov r0, sb\n\
        bl strlen\n\
        mov r2, sb\n\
        adds r7, r2, r0\n\
        ldr r1, .L08011CD0 @ =0x00000383\n\
        subs r5, r1, r0\n\
        cmp r5, #0\n\
        beq .L08011C38\n\
        adds r0, r6, #0\n\
        bl strlen\n\
        adds r4, r0, #0\n\
        cmp r4, r5\n\
        bls .L08011C28\n\
        adds r4, r5, #0\n\
        .L08011C28:\n\
        adds r0, r7, #0\n\
        mov r1, r8\n\
        adds r2, r4, #0\n\
        bl memcpy\n\
        adds r1, r7, r4\n\
        movs r0, #0\n\
        strb r0, [r1]\n\
        .L08011C38:\n\
        movs r2, #1\n\
        add sl, r2\n\
        mov r0, sl\n\
        cmp r0, #2\n\
        bls .L08011C78\n\
        ldr r7, .L08011CD4 @ =gUnk_080F0658\n\
        mov r0, sb\n\
        bl strlen\n\
        mov r1, sb\n\
        adds r6, r1, r0\n\
        ldr r2, .L08011CD0 @ =0x00000383\n\
        subs r5, r2, r0\n\
        cmp r5, #0\n\
        beq .L08011C74\n\
        adds r0, r7, #0\n\
        bl strlen\n\
        adds r4, r0, #0\n\
        cmp r4, r5\n\
        bls .L08011C64\n\
        adds r4, r5, #0\n\
        .L08011C64:\n\
        adds r0, r6, #0\n\
        adds r1, r7, #0\n\
        adds r2, r4, #0\n\
        bl memcpy\n\
        adds r1, r6, r4\n\
        movs r0, #0\n\
        strb r0, [r1]\n\
        .L08011C74:\n\
        movs r0, #0\n\
        mov sl, r0\n\
        .L08011C78:\n\
        ldr r1, [sp, #0x24]\n\
        adds r1, #1\n\
        str r1, [sp, #0x24]\n\
        ldr r2, [sp, #0x1c]\n\
        cmp r1, r2\n\
        blo .L08011B8E\n\
        .L08011C84:\n\
        mov r0, sl\n\
        cmp r0, #0\n\
        beq .L08011CBC\n\
        ldr r7, .L08011CD4 @ =gUnk_080F0658\n\
        mov r0, sb\n\
        bl strlen\n\
        mov r1, sb\n\
        adds r6, r1, r0\n\
        ldr r1, .L08011CD0 @ =0x00000383\n\
        subs r5, r1, r0\n\
        cmp r5, #0\n\
        beq .L08011CBC\n\
        adds r0, r7, #0\n\
        bl strlen\n\
        adds r4, r0, #0\n\
        cmp r4, r5\n\
        bls .L08011CAC\n\
        adds r4, r5, #0\n\
        .L08011CAC:\n\
        adds r0, r6, #0\n\
        adds r1, r7, #0\n\
        adds r2, r4, #0\n\
        bl memcpy\n\
        adds r1, r6, r4\n\
        movs r0, #0\n\
        strb r0, [r1]\n\
        .L08011CBC:\n\
        add sp, #0x2c\n\
        pop {r3, r4, r5}\n\
        mov r8, r3\n\
        mov sb, r4\n\
        mov sl, r5\n\
        pop {r4, r5, r6, r7}\n\
        pop {r0}\n\
        bx r0\n\
        .align 2, 0\n\
        .L08011CCC: .4byte gUnk_080F0654\n\
        .L08011CD0: .4byte 0x00000383\n\
        .L08011CD4: .4byte gUnk_080F0658");
}

#endif

EC void SECTION(".text.game_state_08011CD8") GameState_RunVBlankFrameTasks(GameStateRuntime & runtime, void * oamBuffer)
{
    u8 * hardware = reinterpret_cast<u8 *>(&runtime);
    GameStateFrameTask<vtable_unk_080E5AF0> display(hardware + 0x10);
    GameStateFrameTask<vtable_unk_080E5AE0> oam(oamBuffer);
    GameStateFrameTask<vtable_unk_080E5AD0> dma(hardware);
    GameStateFrameTaskList tasks;
    TaskList_Append(&tasks, hardware + 0x6C);
    TaskList_Append(&tasks, &display);
    TaskList_Append(&tasks, &dma);
    TaskList_Append(&tasks, &oam);
    void * dispatcher = hardware + 0x68;
    VBlankDispatcher_GetTasks(dispatcher).Append(&tasks);
    VBlankDispatcher_Wait(dispatcher);
    VBlankDispatcher_GetTasks(dispatcher).Remove(&tasks);
}

// 0x08012BBC
EC void SECTION(".text.game_state_08012BBC") GameScript_QueueSceneVariant0A(GameStateScript & script)
{
    GameStateRuntime & runtime = *script.runtime;
    GameScriptSceneSpec spec;
    spec.variant = 0x0A;
    GameStateSavedSceneFactoryOwner factory(reinterpret_cast<GameStateSceneFactory *>(new GameScriptSceneFactory(runtime.GetSaveData(), spec)));
    runtime.pendingSceneFactory = reinterpret_cast<GameStateSceneFactory *>(new GameStateSavedSceneFactory<vtable_unk_080E5E34>(factory, runtime.GetSaveData()));
    runtime.pendingCommand = 0x18;
}

// 0x08012CF4
EC void SECTION(".text.game_state_08012CF4") GameScript_QueueSceneVariant0C(GameStateScript & script)
{
    GameStateRuntime & runtime = *script.runtime;
    GameScriptSceneSpec spec;
    spec.variant = 0x0C;
    GameStateSavedSceneFactoryOwner factory(reinterpret_cast<GameStateSceneFactory *>(new GameScriptSceneFactory(runtime.GetSaveData(), spec)));
    runtime.pendingSceneFactory = reinterpret_cast<GameStateSceneFactory *>(new GameStateSavedSceneFactory<vtable_unk_080E5DE4>(factory, runtime.GetSaveData()));
    runtime.pendingCommand = 0x18;
}

// 0x08012D88
EC void SECTION(".text.game_state_08012D88") GameScript_QueueSceneVariant0D(GameStateScript & script)
{
    GameStateRuntime & runtime = *script.runtime;
    GameScriptSceneSpec spec;
    spec.variant = 0x0D;
    GameStateSavedSceneFactoryOwner factory(reinterpret_cast<GameStateSceneFactory *>(new GameScriptSceneFactory(runtime.GetSaveData(), spec)));
    runtime.pendingSceneFactory = reinterpret_cast<GameStateSceneFactory *>(new GameStateSavedSceneFactory<vtable_unk_080E5DF4>(factory, runtime.GetSaveData()));
    runtime.pendingCommand = 0x18;
}

// 0x08012EC0
EC void SECTION(".text.game_state_08012EC0") GameScript_QueueSceneVariant0F(GameStateScript & script)
{
    GameStateRuntime & runtime = *script.runtime;
    GameScriptSceneSpec spec;
    spec.variant = 0x0F;
    GameStateSavedSceneFactoryOwner factory(reinterpret_cast<GameStateSceneFactory *>(new GameScriptSceneFactory(runtime.GetSaveData(), spec)));
    runtime.pendingSceneFactory = reinterpret_cast<GameStateSceneFactory *>(new GameStateSavedSceneFactory<vtable_unk_080E5E04>(factory, runtime.GetSaveData()));
    runtime.pendingCommand = 0x18;
}

// 0x08012F54
EC void SECTION(".text.game_state_08012F54") GameScript_QueueSceneVariant10(GameStateScript & script)
{
    GameStateRuntime & runtime = *script.runtime;
    GameScriptSceneSpec spec;
    spec.variant = 0x10;
    GameStateSavedSceneFactoryOwner factory(reinterpret_cast<GameStateSceneFactory *>(new GameScriptSceneFactory(runtime.GetSaveData(), spec)));
    runtime.pendingSceneFactory = reinterpret_cast<GameStateSceneFactory *>(new GameStateSavedSceneFactory<vtable_unk_080E5DD4>(factory, runtime.GetSaveData()));
    runtime.pendingCommand = 0x18;
}

// 0x08013080
EC void SECTION(".text.game_state_08013080") GameScript_QueueSceneVariant12(GameStateScript & script)
{
    GameStateRuntime & runtime = *script.runtime;
    GameScriptSceneSpec spec;
    spec.variant = 0x12;
    GameStateSavedSceneFactoryOwner factory(reinterpret_cast<GameStateSceneFactory *>(new GameScriptSceneFactory(runtime.GetSaveData(), spec)));
    runtime.pendingSceneFactory = reinterpret_cast<GameStateSceneFactory *>(new GameStateSavedSceneFactory<vtable_unk_080E5DB4>(factory, runtime.GetSaveData()));
    runtime.pendingCommand = 0x18;
}

// 0x08013114
EC void SECTION(".text.game_state_08013114") GameScript_QueueSceneVariant13(GameStateScript & script)
{
    GameStateRuntime & runtime = *script.runtime;
    GameScriptSceneSpec spec;
    spec.variant = 0x13;
    GameStateSavedSceneFactoryOwner factory(reinterpret_cast<GameStateSceneFactory *>(new GameScriptSceneFactory(runtime.GetSaveData(), spec)));
    runtime.pendingSceneFactory = reinterpret_cast<GameStateSceneFactory *>(new GameStateSavedSceneFactory<vtable_unk_080E5DC4>(factory, runtime.GetSaveData()));
    runtime.pendingCommand = 0x18;
}

// 0x080131A8
EC void SECTION(".text.game_state_080131A8") GameScript_QueueSceneVariant14(GameStateScript & script)
{
    GameStateRuntime & runtime = *script.runtime;
    GameScriptSceneSpec spec;
    spec.variant = 0x14;
    GameStateSavedSceneFactoryOwner factory(reinterpret_cast<GameStateSceneFactory *>(new GameScriptSceneFactory(runtime.GetSaveData(), spec)));
    runtime.pendingSceneFactory = reinterpret_cast<GameStateSceneFactory *>(new GameStateSavedSceneArgumentFactory<vtable_unk_080E5DA4, u32>(factory, runtime.GetSaveData(), 0));
    runtime.pendingCommand = 0x18;
}

// 0x0801323C
EC void SECTION(".text.game_state_0801323C") GameScript_QueueSceneVariant16(GameStateScript & script)
{
    GameStateRuntime & runtime = *script.runtime;
    GameScriptSceneSpec spec;
    spec.variant = 0x16;
    GameStateSavedSceneFactoryOwner factory(reinterpret_cast<GameStateSceneFactory *>(new GameScriptSceneFactory(runtime.GetSaveData(), spec)));
    runtime.pendingSceneFactory = reinterpret_cast<GameStateSceneFactory *>(new GameStateSavedSceneFactory<vtable_unk_080E5D64>(factory, runtime.GetSaveData()));
    runtime.pendingCommand = 0x18;
}

// 0x080132D0
EC void SECTION(".text.game_state_080132D0") GameScript_QueueSceneVariant17(GameStateScript & script)
{
    GameStateRuntime & runtime = *script.runtime;
    GameScriptSceneSpec spec;
    spec.variant = 0x17;
    GameStateSavedSceneFactoryOwner factory(reinterpret_cast<GameStateSceneFactory *>(new GameScriptSceneFactory(runtime.GetSaveData(), spec)));
    runtime.pendingSceneFactory = reinterpret_cast<GameStateSceneFactory *>(new GameStateSavedSceneFactory<vtable_unk_080E5D84>(factory, runtime.GetSaveData()));
    runtime.pendingCommand = 0x18;
}

// 0x08013544
EC void SECTION(".text.game_state_08013544") GameScript_QueueSceneVariant19(GameStateScript & script)
{
    GameStateRuntime & runtime = *script.runtime;
    GameScriptSceneSpec spec;
    spec.variant = 0x19;
    GameStateSavedSceneFactoryOwner factory(reinterpret_cast<GameStateSceneFactory *>(new GameScriptSceneFactory(runtime.GetSaveData(), spec)));
    runtime.pendingSceneFactory = reinterpret_cast<GameStateSceneFactory *>(new GameStateSavedSceneFactory<vtable_unk_080E5CB4>(factory, runtime.GetSaveData()));
    runtime.pendingCommand = 0x18;
}

// 0x080135D8
EC void SECTION(".text.game_state_080135D8") GameScript_QueueSceneVariant1A(GameStateScript & script)
{
    GameStateRuntime & runtime = *script.runtime;
    GameScriptSceneSpec spec;
    spec.variant = 0x1A;
    GameStateSavedSceneFactoryOwner factory(reinterpret_cast<GameStateSceneFactory *>(new GameScriptSceneFactory(runtime.GetSaveData(), spec)));
    runtime.pendingSceneFactory = reinterpret_cast<GameStateSceneFactory *>(new GameStateSavedSceneFactory<vtable_unk_080E5CE4>(factory, runtime.GetSaveData()));
    runtime.pendingCommand = 0x18;
}

// 0x0801366C
EC void SECTION(".text.game_state_0801366C") GameScript_QueueSceneVariant1B(GameStateScript & script)
{
    GameStateRuntime & runtime = *script.runtime;
    GameScriptSceneSpec spec;
    spec.variant = 0x1B;
    GameStateSavedSceneFactoryOwner factory(reinterpret_cast<GameStateSceneFactory *>(new GameScriptSceneFactory(runtime.GetSaveData(), spec)));
    runtime.pendingSceneFactory = reinterpret_cast<GameStateSceneFactory *>(new GameStateSavedSceneFactory<vtable_unk_080E5CC4>(factory, runtime.GetSaveData()));
    runtime.pendingCommand = 0x18;
}

// 0x08013700
EC void SECTION(".text.game_state_08013700") GameScript_QueueSceneVariant1C(GameStateScript & script)
{
    GameStateRuntime & runtime = *script.runtime;
    GameScriptSceneSpec spec;
    spec.variant = 0x1C;
    GameStateSavedSceneFactoryOwner factory(reinterpret_cast<GameStateSceneFactory *>(new GameScriptSceneFactory(runtime.GetSaveData(), spec)));
    runtime.pendingSceneFactory = reinterpret_cast<GameStateSceneFactory *>(new GameStateSavedSceneFactory<vtable_unk_080E5CD4>(factory, runtime.GetSaveData()));
    runtime.pendingCommand = 0x18;
}

// 0x08013794
EC void SECTION(".text.game_state_08013794") GameScript_QueueSceneVariant1D(GameStateScript & script)
{
    GameStateRuntime & runtime = *script.runtime;
    GameScriptSceneSpec spec;
    spec.variant = 0x1D;
    GameStateSavedSceneFactoryOwner factory(reinterpret_cast<GameStateSceneFactory *>(new GameScriptSceneFactory(runtime.GetSaveData(), spec)));
    runtime.pendingSceneFactory = reinterpret_cast<GameStateSceneFactory *>(new GameStateSavedSceneFactory<vtable_unk_080E5E54>(factory, runtime.GetSaveData()));
    runtime.pendingCommand = 0x18;
}

// 0x0801395C
EC void SECTION(".text.game_state_0801395C") GameScript_QueueSceneVariant20(GameStateScript & script)
{
    GameStateRuntime & runtime = *script.runtime;
    GameScriptSceneSpec spec;
    spec.variant = 0x20;
    GameStateSavedSceneFactoryOwner factory(reinterpret_cast<GameStateSceneFactory *>(new GameScriptSceneFactory(runtime.GetSaveData(), spec)));
    runtime.pendingSceneFactory = reinterpret_cast<GameStateSceneFactory *>(new GameStateSavedSceneFactory<vtable_unk_080E5C34>(factory, runtime.GetSaveData()));
    runtime.pendingCommand = 0x18;
}

// 0x08013BDC
EC void SECTION(".text.game_state_08013BDC") GameScript_QueueSceneVariant29(GameStateScript & script)
{
    GameStateRuntime & runtime = *script.runtime;
    GameScriptSceneSpec spec;
    spec.variant = 0x29;
    GameStateSavedSceneFactoryOwner factory(reinterpret_cast<GameStateSceneFactory *>(new GameScriptSceneFactory(runtime.GetSaveData(), spec)));
    runtime.pendingSceneFactory = reinterpret_cast<GameStateSceneFactory *>(new GameStateSavedSceneFactory<vtable_unk_080E5C44>(factory, runtime.GetSaveData()));
    runtime.pendingCommand = 0x18;
}

// 0x08013C70
EC void SECTION(".text.game_state_08013C70") GameScript_QueueSceneVariant2B(GameStateScript & script)
{
    GameStateRuntime & runtime = *script.runtime;
    GameScriptSceneSpec spec;
    spec.variant = 0x2B;
    GameStateSavedSceneFactoryOwner factory(reinterpret_cast<GameStateSceneFactory *>(new GameScriptSceneFactory(runtime.GetSaveData(), spec)));
    runtime.pendingSceneFactory = reinterpret_cast<GameStateSceneFactory *>(new GameStateSavedSceneFactory<vtable_unk_080E5CF4>(factory, runtime.GetSaveData()));
    runtime.pendingCommand = 0x18;
}

// 0x0801437C
EC void SECTION(".text.game_state_0801437C") GameScript_QueueSceneVariant24(GameStateScript & script)
{
    GameStateRuntime & runtime = *script.runtime;
    GameScriptSceneSpec spec;
    spec.variant = 0x24;
    GameStateSavedSceneFactoryOwner factory(reinterpret_cast<GameStateSceneFactory *>(new GameScriptSceneFactory(runtime.GetSaveData(), spec)));
    runtime.pendingSceneFactory = reinterpret_cast<GameStateSceneFactory *>(new GameStateSavedSceneFactory<vtable_unk_080E5CA4>(factory, runtime.GetSaveData()));
    runtime.pendingCommand = 0x18;
}

// 0x080144BC
EC void SECTION(".text.game_state_080144BC") GameScript_QueueSceneVariant26(GameStateScript & script)
{
    GameStateRuntime & runtime = *script.runtime;
    GameScriptSceneSpec spec;
    spec.variant = 0x26;
    GameStateSavedSceneFactoryOwner factory(reinterpret_cast<GameStateSceneFactory *>(new GameScriptSceneFactory(runtime.GetSaveData(), spec)));
    runtime.pendingSceneFactory = reinterpret_cast<GameStateSceneFactory *>(new GameStateSavedSceneFactory<vtable_unk_080E5D24>(factory, runtime.GetSaveData()));
    runtime.pendingCommand = 0x18;
}

// 0x08012C50
EC void SECTION(".text.game_state_08012C50") GameScript_QueueSceneVariant0B(GameStateScript & script, u32 argument)
{
    GameStateRuntime & runtime = *script.runtime;
    GameScriptSceneSpec spec;
    spec.variant = 0x0B;
    GameStateSavedSceneFactoryOwner factory(reinterpret_cast<GameStateSceneFactory *>(new GameScriptSceneFactory(runtime.GetSaveData(), spec)));
    runtime.pendingSceneFactory = reinterpret_cast<GameStateSceneFactory *>(new GameStateSavedSceneArgumentFactory<vtable_unk_080E5E24, u32>(factory, runtime.GetSaveData(), argument));
    runtime.pendingCommand = 0x18;
}

// 0x08012FE8
EC void SECTION(".text.game_state_08012FE8") GameScript_QueueSceneVariant11(GameStateScript & script)
{
    GameStateRuntime & runtime = *script.runtime;
    GameScriptSceneSpec spec;
    spec.variant = 0x11;
    GameStateSavedSceneFactoryOwner factory(reinterpret_cast<GameStateSceneFactory *>(new GameScriptSceneFactory(runtime.GetSaveData(), spec)));
    runtime.pendingSceneFactory = reinterpret_cast<GameStateSceneFactory *>(new GameStateSavedSceneArgumentFactory<vtable_unk_080E5D94, u32>(factory, runtime.GetSaveData(), 0));
    runtime.pendingCommand = 0x18;
}

// 0x08013364
EC void SECTION(".text.game_state_08013364") GameScript_QueueSceneVariant18(GameStateScript & script, u32 argument)
{
    GameStateRuntime & runtime = *script.runtime;
    GameScriptSceneSpec spec;
    spec.variant = 0x18;
    GameStateSavedSceneFactoryOwner factory(reinterpret_cast<GameStateSceneFactory *>(new GameScriptSceneFactory(runtime.GetSaveData(), spec)));
    runtime.pendingSceneFactory = reinterpret_cast<GameStateSceneFactory *>(new GameStateSavedSceneArgumentFactory<vtable_unk_080E5D54, u32>(factory, runtime.GetSaveData(), argument));
    runtime.pendingCommand = 0x18;
}

// 0x08013828
EC void SECTION(".text.game_state_08013828") GameScript_QueueSceneVariant1E(GameStateScript & script)
{
    GameStateRuntime & runtime = *script.runtime;
    GameScriptSceneSpec spec;
    spec.variant = 0x1E;
    GameStateSavedSceneFactoryOwner factory(reinterpret_cast<GameStateSceneFactory *>(new GameScriptSceneFactory(runtime.GetSaveData(), spec)));
    runtime.pendingSceneFactory = reinterpret_cast<GameStateSceneFactory *>(new GameStateSavedSceneArgumentFactory<vtable_unk_080E5D44, bool>(factory, runtime.GetSaveData(), false));
    runtime.pendingCommand = 0x18;
}

// 0x080139F0
EC void SECTION(".text.game_state_080139F0") GameScript_QueueSceneVariant21(GameStateScript & script, u32 argument)
{
    GameStateRuntime & runtime = *script.runtime;
    GameScriptSceneSpec spec;
    spec.variant = 0x21;
    GameStateSavedSceneFactoryOwner factory(reinterpret_cast<GameStateSceneFactory *>(new GameScriptSceneFactory(runtime.GetSaveData(), spec)));
    runtime.pendingSceneFactory = reinterpret_cast<GameStateSceneFactory *>(new GameStateSavedSceneArgumentFactory<vtable_unk_080E5C94, u32>(factory, runtime.GetSaveData(), argument));
    runtime.pendingCommand = 0x18;
}

// 0x08013A94
EC void SECTION(".text.game_state_08013A94") GameScript_QueueSceneVariant22(GameStateScript & script, u32 argument)
{
    GameStateRuntime & runtime = *script.runtime;
    GameScriptSceneSpec spec;
    spec.variant = 0x22;
    GameStateSavedSceneFactoryOwner factory(reinterpret_cast<GameStateSceneFactory *>(new GameScriptSceneFactory(runtime.GetSaveData(), spec)));
    runtime.pendingSceneFactory = reinterpret_cast<GameStateSceneFactory *>(new GameStateSavedSceneArgumentFactory<vtable_unk_080E5C84, u32>(factory, runtime.GetSaveData(), argument));
    runtime.pendingCommand = 0x18;
}

// 0x08013B38
EC void SECTION(".text.game_state_08013B38") GameScript_QueueSceneVariant23(GameStateScript & script, u32 argument)
{
    GameStateRuntime & runtime = *script.runtime;
    GameScriptSceneSpec spec;
    spec.variant = 0x23;
    GameStateSavedSceneFactoryOwner factory(reinterpret_cast<GameStateSceneFactory *>(new GameScriptSceneFactory(runtime.GetSaveData(), spec)));
    runtime.pendingSceneFactory = reinterpret_cast<GameStateSceneFactory *>(new GameStateSavedSceneArgumentFactory<vtable_unk_080E5C74, u32>(factory, runtime.GetSaveData(), argument));
    runtime.pendingCommand = 0x18;
}

// 0x08013DC8
EC void SECTION(".text.game_state_08013DC8") GameScript_QueueSceneVariant2D(GameStateScript & script, u32 argument)
{
    GameStateRuntime & runtime = *script.runtime;
    GameScriptSceneSpec spec;
    spec.variant = 0x2D;
    GameStateSavedSceneFactoryOwner factory(reinterpret_cast<GameStateSceneFactory *>(new GameScriptSceneFactory(runtime.GetSaveData(), spec)));
    runtime.pendingSceneFactory = reinterpret_cast<GameStateSceneFactory *>(new GameStateSavedSceneArgumentFactory<vtable_unk_080E5C54, u32>(factory, runtime.GetSaveData(), argument));
    runtime.pendingCommand = 0x18;
}

// 0x08014550
EC void SECTION(".text.game_state_08014550") GameScript_QueueSceneVariant27(GameStateScript & script, u8 argument)
{
    GameStateRuntime & runtime = *script.runtime;
    GameScriptSceneSpec spec;
    spec.variant = 0x27;
    GameStateSavedSceneFactoryOwner factory(reinterpret_cast<GameStateSceneFactory *>(new GameScriptSceneFactory(runtime.GetSaveData(), spec)));
    runtime.pendingSceneFactory = reinterpret_cast<GameStateSceneFactory *>(new GameStateSavedSceneArgumentFactory<vtable_unk_080E5D14, u8>(factory, runtime.GetSaveData(), argument));
    runtime.pendingCommand = 0x18;
}

// 0x080145F8
EC void SECTION(".text.game_state_080145F8") GameScript_QueueSceneVariant28(GameStateScript & script)
{
    GameStateRuntime & runtime = *script.runtime;
    GameScriptSceneSpec spec;
    spec.variant = 0x28;
    GameStateSavedSceneFactoryOwner factory(reinterpret_cast<GameStateSceneFactory *>(new GameScriptSceneFactory(runtime.GetSaveData(), spec)));
    runtime.pendingSceneFactory = reinterpret_cast<GameStateSceneFactory *>(new GameStateSavedSceneFactory<vtable_unk_080E5D04>(factory, runtime.GetSaveData()));
    runtime.pendingCommand = 0x18;
}

// 0x08012E1C
EC void SECTION(".text.game_state_08012E1C") GameScript_QueueSceneVariant0E(GameStateScript & script)
{
    GameStateRuntime & runtime = *script.runtime;
    GameScriptSceneSpec spec;
    spec.variant = 0x0E;
    GameStateSavedSceneFactoryOwner factory(reinterpret_cast<GameStateSceneFactory *>(new GameScriptSceneFactory(runtime.GetSaveData(), spec)));
    runtime.pendingSceneFactory = reinterpret_cast<GameStateSceneFactory *>(new GameStateSavedSceneFactory<vtable_unk_080E5E14>(factory, runtime.GetSaveData()));
    runtime.pendingCommand = 0x18;
}

// 0x08013F88
EC void SECTION(".text.game_state_08013F88") GameScript_QueueSceneVariant2C(GameStateScript & script, u32 argument, u32 flags)
{
    GameStateRuntime & runtime = *script.runtime;
    GameScriptSceneSpec spec;
    spec.variant = 0x2C;
    GameStateSavedSceneFactoryOwner factory(reinterpret_cast<GameStateSceneFactory *>(new GameScriptSceneFactory(runtime.GetSaveData(), spec)));
    runtime.pendingSceneFactory = reinterpret_cast<GameStateSceneFactory *>(new GameStateSavedSceneFlaggedArgumentFactory<vtable_unk_080E5C64>(factory, runtime.GetSaveData(), argument, flags));
    runtime.pendingCommand = 0x18;
}

// 0x080138C0
EC void SECTION(".text.game_state_080138C0") GameScript_QueueSceneVariant1F(GameStateScript & script)
{
    GameStateRuntime & runtime = *script.runtime;
    GameScriptSceneSpec spec;
    spec.variant = 0x1F;
    GameStateSavedSceneFactoryOwner factory(reinterpret_cast<GameStateSceneFactory *>(new GameScriptSceneFactory(runtime.GetSaveData(), spec)));
    runtime.pendingSceneFactory = reinterpret_cast<GameStateSceneFactory *>(new GameStateSavedSceneArgumentFactory<vtable_unk_080E5D44, u8>(factory,
        ({ register u8 * saveData asm("r4") = runtime.GetSaveData(); asm("" : "+l"(saveData)); saveData; }),
        ({ register u8 flag asm("r5") = 1; asm("" : "+l"(flag)); flag; })));
    runtime.pendingCommand = 0x18;
}

// 0x080134A4
EC void SECTION(".text.game_state_080134A4") GameScript_QueueSceneVariant18Preset1001(GameStateScript & script)
{
    GameStateRuntime & runtime = *script.runtime;
    GameScriptSceneSpec spec;
    spec.variant = 0x18;
    GameStateSavedSceneFactoryOwner factory(reinterpret_cast<GameStateSceneFactory *>(new GameScriptSceneFactory(runtime.GetSaveData(), spec)));
    runtime.pendingSceneFactory = reinterpret_cast<GameStateSceneFactory *>(new GameStateSavedSceneArgumentFactory<vtable_unk_080E5D54, u32>(factory,
        ({ register u8 * saveData asm("r4") = runtime.GetSaveData(); asm("" : "+l"(saveData)); saveData; }),
        ({ register u32 preset asm("r5") = 0x1001; asm("" : "+l"(preset)); preset; })));
    runtime.pendingCommand = 0x18;
}

// 0x08013408
EC void SECTION(".text.game_state_08013408") GameScript_QueueSceneVariant18Preset1000(GameStateScript & script)
{
    GameStateRuntime & runtime = *script.runtime;
    GameScriptSceneSpec spec;
    spec.variant = 0x18;
    GameStateSavedSceneFactoryOwner factory(reinterpret_cast<GameStateSceneFactory *>(new GameScriptSceneFactory(runtime.GetSaveData(), spec)));
    runtime.pendingSceneFactory = reinterpret_cast<GameStateSceneFactory *>(new GameStateSavedSceneArgumentFactory<vtable_unk_080E5D54, u32>(factory,
        ({ register u8 * saveData asm("r4") = runtime.GetSaveData(); asm("" : "+l"(saveData)); saveData; }),
        ({ register u32 preset asm("r5") = 0x1000; asm("" : "+l"(preset)); preset; })));
    runtime.pendingCommand = 0x18;
}

// 0x08013E6C
EC void SECTION(".text.game_state_08013E6C") GameScript_QueueSceneVariant2E(GameStateScript & script)
{
    GameStateRuntime & runtime = *script.runtime;
    GameScriptSceneSpec spec;
    spec.variant = 0x2E;
    GameStateSceneFactoryOwner factory(reinterpret_cast<GameStateSceneFactory *>(new GameScriptSceneFactory(runtime.GetSaveData(), spec)));
    runtime.pendingSceneFactory = reinterpret_cast<GameStateSceneFactory *>(new GameStateNestedSceneFactory(factory));
    runtime.pendingCommand = 0x18;
}

struct GameStateSceneContainerFactory
{
    void const * vtable;
    GameStateSceneFactory * factory;
    void * argument;
};

EC GameStateSceneContainerFactory & InitializeScriptSceneFactory(GameStateSceneContainerFactory & self, GameStateSceneFactoryOwner factory, void * argument);

// 0x08013EF8
EC void SECTION(".text.game_state_08013EF8") GameScript_QueueSceneVariant2F(GameStateScript & script, void * argument)
{
    GameStateRuntime & runtime = *script.runtime;
    GameScriptSceneSpec spec;
    spec.variant = 0x2F;
    GameStateSceneFactoryOwner factory(reinterpret_cast<GameStateSceneFactory *>(new GameScriptSceneFactory(runtime.GetSaveData(), spec)));
    runtime.pendingSceneFactory = reinterpret_cast<GameStateSceneFactory *>(&InitializeScriptSceneFactory(*new GameStateSceneContainerFactory, factory, argument));
    runtime.pendingCommand = 0x18;
}

// 0x080125EC
EC void SECTION(".text.game_state_080125EC") GameScript_CloseDialoguePanels(GameStateScript & script)
{
    GameStateRuntime & runtime = *script.runtime;
    runtime.textPanel = nullptr;
    runtime.secondaryTextPanel = nullptr;
    runtime.dialogue = nullptr;
    runtime.displayControl &= ~0x100;
}



struct GameStateShippingView
{
    ShippingBin & GetShippingBin() { return shippingBin; }

    STRUCT_PAD(0x00, 0x54);
    ShippingBin shippingBin;
    u8 reserved[0x1AA8 - 0x54 - sizeof(ShippingBin)];
    u8 earnings[0x34C5 - 0x1AA8];
    u8 doubleShippingValue;
};

struct GameStateMapQuery
{
    struct MapContext
    {
        u32 reserved;
        u32 mapId;
    };

    u32 vtable;
    MapContext * context;
    STRUCT_PAD(0x08, 0x103C);
    u8 forceInterior;
};

EC MapData const * GetMapData(u32 mapId);
EC void func_0809ABD8(void * earnings, u32 amount);

// 0x0801140C
EC bool SECTION(".text.game_state_0801140C") SaveData_CollectShippingValue(GameStateShippingView & save)
{
    ShippingBin & shipping = save.GetShippingBin();
    u32 amount = shipping.GetValueShipped();
    void * earnings = save.earnings;
    func_0809ABD8(earnings, amount);
    u8 & doubled = save.doubleShippingValue;
    if (doubled != 0)
    {
        func_0809ABD8(earnings, amount);
        doubled = 0;
    }
    shipping.ResetValueShipped();
    return amount != 0;
}


// 0x08017C00
EC u32 SECTION(".text.game_state_08017C00") GameMap_IsInteriorOrForced(GameStateMapQuery & query)
{
    if (query.forceInterior != 0)
        goto interior;
    if (!GetMapData(query.context->mapId)->is_interior)
        return 0;
interior:
    return 1;
}


struct GameStateGlobalStatus
{
    u32 GetMapId() const { return mapId; }

    u8 hasReturnLocation;
    u32 mapId;
    u16 savedTime;
};

struct GameStateScriptEngine : public ScriptEngine
{
    GameStateScriptEngine();

    virtual int OnCall(int id);
};


template <u32 Capacity> struct GameStateScriptEventQueue
{
    void Push(GameStateScriptEvent const & event)
    {
        if (count < Capacity)
        {
            u32 offset = sizeof(count) + count * sizeof(GameStateScriptEvent);
            new (reinterpret_cast<u8 *>(this) + offset) GameStateScriptEvent(event);
            count++;
        }
    }

    u32 count;
    GameStateScriptEvent events[Capacity];
};

struct GameStateGlobal
{
    GameStateGlobal();

    STRUCT_PAD(0x000, 0x008);
    GameStateScriptEngine engine;
    STRUCT_PAD(0x364, 0x36C);
    GameStateGlobalStatus status;
    GameStateScriptEventQueue<2> smallEventQueue;
    GameStateScriptEventQueue<40> largeEventQueue;
    GameStateScriptEventQueue<1> singleEventQueue;
};

extern GameStateGlobal * gActiveGameScene;

// 0x08011DC4
EC GameStateScript * GameScript_InitializeWithSceneSpec(GameStateScript * script, u8 * saveData, GameScriptSceneSpec const & sceneSpec);

// 0x08011ED8
EC GameStateScript * GameScript_InitializeDefaultScene(GameStateScript * script, u8 * saveData);

// 0x08012B24
EC void SECTION(".text.game_state_08012B24") GameScript_QueueSceneEvent(GameStateScript & script, GameStateScriptEvent const & event, i32 queue)
{
    GameStateGlobal & game = *gActiveGameScene;
    GameStateScriptEventQueue<2> & small = game.smallEventQueue;
    switch (queue)
    {
    case 0:
        small.Push(event);
        break;
    case 1:
        game.largeEventQueue.Push(event);
        break;
    case 2:
        game.singleEventQueue.Push(event);
        break;
    }
}


extern u8 const vtable_unk_080E5E64[];
extern u8 const vtable_unk_080E5C08[];
asm(".set __vt_23GameStateRuntimeStorage, vtable_unk_080E5C08");
EC void * DisplayRegisters_Initialize(void * registers);
EC void * VBlankDispatcher_Initialize(void * dispatcher);
EC void * AudioPlayer_Initialize(void * player, u8 index);

struct GameStateRuntimeAllocationStorage
{
    GameStateRuntimeAllocationStorage() : capacityEnd(nullptr) {}

    u32 state;
    void * capacityEnd;
};

struct GameStateRuntimeQueueStorage
{
    GameStateRuntimeQueueStorage() : begin(nullptr), end(nullptr) {}

    void * begin;
    void * end;
    GameStateRuntimeAllocationStorage allocation;
};

struct GameStateRuntimeDisplayStorage
{
    GameStateRuntimeDisplayStorage() { DisplayRegisters_Initialize(this); }

    union
    {
        u32 control;
        u16 halfwords[0x2B];
    };
};

struct GameStateRuntimeDispatcherStorage
{
    GameStateRuntimeDispatcherStorage() { VBlankDispatcher_Initialize(this); }

    void * state;
};

struct GameStateRuntimeAudioPlayerStorage
{
    GameStateRuntimeAudioPlayerStorage(u8 index) { AudioPlayer_Initialize(this, index); }

    void * player;
};

struct GameStateRuntimeStorage
{
    GameStateRuntimeStorage(GameStateScript * script, u8 * saveData, GameScriptSceneSpec const & sceneSpec)
        : script(script), saveData(saveData), sceneSpec(sceneSpec),
          displayFade(nullptr), pendingFactory(nullptr), scene(nullptr), dialogue(nullptr),
          textVariables(nullptr), textPanel(nullptr), secondaryTextPanel(nullptr),
          music(0), sound1(1), sound2(2), sound3(3), sound4(4),
          fadeState(false), scriptBackgroundEnabled(false), temporaryText(nullptr)
    {
        u32 displayStatus = display.halfwords[2];
        displayStatus |= 8;
        display.halfwords[2] = displayStatus;
        *reinterpret_cast<u16 volatile *>(0x04000004) = displayStatus;
    }

    GameStateRuntimeQueueStorage dmaQueue;
    GameStateRuntimeDisplayStorage display;
    GameStateRuntimeDispatcherStorage dispatcher;
    GameStateFrameTaskList frameTasks;
    GameStateScript * script;
    u8 * saveData;
    GameScriptSceneSpec sceneSpec;
    u32 pendingCommand;
    void * displayFade;
    GameStateSceneFactory * pendingFactory;
    GameStateObject * scene;
    void * dialogue;
    GameScriptTextVariables * textVariables;
    GameStateTextPanel * textPanel;
    GameStateTextPanel * secondaryTextPanel;
    GameStateRuntimeAudioPlayerStorage music;
    GameStateRuntimeAudioPlayerStorage sound1;
    GameStateRuntimeAudioPlayerStorage sound2;
    GameStateRuntimeAudioPlayerStorage sound3;
    GameStateRuntimeAudioPlayerStorage sound4;
    GameStateRuntimeQueueStorage soundPlayers;
    u16 pendingArgument;
    STRUCT_PAD(0xE2, 0xE4);
    GameStateActorEntity * waitActor;
    bool fadeState;
    u8 fadeTarget;
    bool scriptBackgroundEnabled;
    u16 scriptBackgroundColor;
    char * temporaryText;
    virtual ~GameStateRuntimeStorage();
};

// 0x08011DC4
EC SECTION(".text.game_state_08011DC4") GameStateScript * GameScript_InitializeWithSceneSpec(GameStateScript * script, u8 * saveData, GameScriptSceneSpec const & sceneSpec)
{
    u32 constructorScratch[2];
    asm volatile("" : "=m"(constructorScratch));
    script->vtable = u32(vtable_unk_080E5E64);
    script->runtime = reinterpret_cast<GameStateRuntime *>(new GameStateRuntimeStorage(script, saveData, sceneSpec));
    gActiveGameScene->engine.SetUnk(script);
    return script;
}

struct GameStateDefaultSceneSpec : GameScriptSceneSpec
{
    GameStateDefaultSceneSpec() { variant = 2; }
};

// 0x08011ED8
EC SECTION(".text.game_state_08011ED8") GameStateScript * GameScript_InitializeDefaultScene(GameStateScript * script, u8 * saveData)
{
    u32 constructorScratch[2];
    asm volatile("" : "=m"(constructorScratch));
    script->vtable = u32(vtable_unk_080E5E64);
    script->runtime = reinterpret_cast<GameStateRuntime *>(new GameStateRuntimeStorage(script, saveData, GameStateDefaultSceneSpec()));
    gActiveGameScene->engine.SetUnk(script);
    return script;
}

// 0x08016D9C
EC u32 SECTION(".text.game_state_08016D9C") GameScript_GetReturnMap()
{
    return gActiveGameScene->status.GetMapId();
}

EC void Audio_StopAllPlayers();
EC void AudioPlayer_Stop(void * self);
EC u32 AudioPlayer_IsPlaying(void * self);
EC void ClearMessageWindowSpeakerName(void * self);
EC void ClearMessageWindowPortrait(void * self);
EC void ClearMessageWindowIndicator(void * self);
EC void func_080323C8(AActorEntity & self);
EC void func_08032308(AActorEntity & self, u32 target, i32 speed);
EC void func_0803233C(AActorEntity & self, u32 target, i32 speed);
EC void func_080323E0(AActorEntity & self, u32 value);
EC void CreateSideEntityEffectSprite(void * self);
EC void ClearSideEntityEffectSprite(void * self);
EC void BeginSideEntityTransition(void * self);
EC void CreateSideEntityParticleSprites(void * self);
EC void func_080D7F3C(GameStateRuntime & self);
EC void FormatMessageInteger(i32 value, char * text, u32 digits);
EC void func_08032384(AActorEntity & self, u32 value, bool enabled);
EC u32 IsSpriteWorkerOutOfTasks(AActorEntity & self);
EC void CloseMessageWindow(void * self);
EC void func_080D7F88(GameStateRuntime & self);
EC void func_080D7F74(GameStateRuntime & self);
EC void func_080D7F60(GameStateRuntime & self);
EC void SetMessageWindowSpeakerName(void * self, const char * name);
EC void SetMessageWindowPortrait(void * self, u32 value);
EC u32 GetRosterNpcName(void * self, u32 value);
EC void ShowSpriteWorkerEffect(AActorEntity & self, u32 map, i32 x, i32 y);
extern u8 const vtable_unk_080E5E64[];
EC void Scene_DestroyBase(GameStateScript & self, u32 flags);
EC void ActivateRosterNamedNpc(void * self, void * value);
EC void AudioPlayer_StartSongIfStoppedOrChanged(void * self, u16 amount);
EC void AudioPlayer_StartOrResumeSong(void * self, u16 amount);
EC void AudioPlayer_FadeOut(void * self, u32 speed);
EC void AudioPlayer_ResetChannels(void * player);
EC void AudioPlayer_SetTempo(void * player, u16 tempo);
EC void AudioPlayer_SetTrackVolume(void * player, u16 volume, u16 tracks);
EC void AudioPlayer_SetTrackPitch(void * player, i16 pitch, u16 tracks);
EC void AudioPlayer_SetTrackPan(void * player, i8 pan, u16 tracks);
EC void AudioPlayer_SetTrackModDepth(void * player, u8 depth, u16 tracks);
EC void AudioPlayer_SetTrackLfoSpeed(void * player, u8 speed, u16 tracks);

struct GameStateScriptMusicSettings
{
    u16 tempo;
    u16 volume;
    i16 pitch;
    i8 pan;
    u8 modulation;
    u8 lfoSpeed;
};

struct GameStateMusicPlayer
{
    void StartWithMode(i32 mode, u16 song)
    {
        switch (mode)
        {
        case 0:
            AudioPlayer_StartSong(this, song);
            break;
        case 1:
            AudioPlayer_StartSongIfStoppedOrChanged(this, song);
            break;
        case 2:
            AudioPlayer_StartOrResumeSong(this, song);
            break;
        }
    }

    void ResetChannels() { AudioPlayer_ResetChannels(this); }
    void SetTempo(u16 tempo) { AudioPlayer_SetTempo(this, tempo); }
    void SetVolume(u16 volume) { AudioPlayer_SetTrackVolume(this, volume, 0xFFFF); }
    void SetPitch(i16 pitch) { AudioPlayer_SetTrackPitch(this, pitch, 0xFFFF); }
    void SetPan(i8 pan) { AudioPlayer_SetTrackPan(this, pan, 0xFFFF); }
    void SetModulation(u8 depth) { AudioPlayer_SetTrackModDepth(this, depth, 0xFFFF); }
    void SetLfoSpeed(u8 speed) { AudioPlayer_SetTrackLfoSpeed(this, speed, 0xFFFF); }
};

// 0x080123CC
EC void SECTION(".text.game_state_080123CC") GameScript_ConfigureMusic(GameStateScript & script, i32 mode, u32 songId, GameStateScriptMusicSettings const & settings)
{
    GameStateRuntime & runtime = *script.runtime;
    reinterpret_cast<GameStateMusicPlayer *>(runtime.musicPlayer)->StartWithMode(mode, songId);
    GameStateMusicPlayer * music = reinterpret_cast<GameStateMusicPlayer *>(runtime.musicPlayer);
    music->ResetChannels();
    music->SetTempo(settings.tempo);
    music->SetVolume(settings.volume);
    music->SetPitch(settings.pitch);
    music->SetPan(settings.pan);
    music->SetModulation(settings.modulation);
    music->SetLfoSpeed(settings.lfoSpeed);
}

struct G1NpcSchedule;
EC void AdvanceNpcScheduleDailyCounter(G1NpcSchedule * schedule);

// 0x08016FA4
EC void SECTION(".text.game_state_08016FA4") GameScript_SetActorMapLocation(GameStateScript & script, i32 actorId, u32 mapId, i32 x, i32 y, i32 facing)
{
    GameStateRuntime & runtime = *script.runtime;
    u32 targetMapId = mapId;
    if (actorId <= 0x49)
    {
        AActorEntity * actor = runtime.scene->GetActor(actorId);
        if (actor != nullptr)
        {
            actor->SetLocation(ActorLocation(Location(targetMapId, x, y), facing));
            actor->vfunc_20();
        }
    }
    else
    {
        AEntity * entity = runtime.scene->GetActor(actorId);
        if (entity != nullptr)
        {
            entity->SetLocation(Location(targetMapId, x, y));
            entity->vfunc_20();
        }
    }
    if (actorId == 0)
    {
        if (targetMapId == 0x19)
            AdvanceNpcScheduleDailyCounter(reinterpret_cast<G1NpcSchedule *>(runtime.saveData + 0x1CD4));
        i32 mineFloor = 0;
        if (targetMapId - 0x35 <= 0xFE)
            mineFloor = targetMapId - 0x34;
        else if (targetMapId - 0x135 <= 0xFE)
            mineFloor = targetMapId - 0x134;
        if (mineFloor > 0)
            func_0800EECC(*reinterpret_cast<Farmer *>(runtime.saveData + 0x1BD8), mineFloor);
    }
}

// 0x080122E0
EC void SECTION(".text.game_state_080122E0") GameScript_WarpToLocation(GameStateScript & script, u32 mapId, i32 x, i32 y)
{
    GameStateRuntime & runtime = *script.runtime;
    runtime.scene->WarpToLocation(Location(mapId, x, y), true);
    func_080D7F08(&runtime);
}

EC Bachelorette const * GetRosterBacheloretteByIdConst(void * data, u32 characterId);
EC void SetMessageWindowIndicator(void * dialogue, u32 level);
EC void ConfigureMessageWindowChoices(void * dialogue, char const * first, char const * second, char const * third, char const * fourth, char const * fifth, char const * sixth, void const * substitutions);
EC void ConfigureMessageWindowPromptChoices(void * dialogue, char const * prompt, char const * first, char const * second, char const * third, char const * fourth, void const * substitutions);

// 0x08012860
EC void SECTION(".text.game_state_08012860") GameScript_StartPromptChoices(GameStateScript & script, char const * prompt, char const * first, char const * second, char const * third, char const * fourth)
{
    GameStateRuntime & runtime = *script.runtime;
    if (runtime.dialogue.Get() != nullptr && first != nullptr && second != nullptr)
    {
        if (third == nullptr)
            ConfigureMessageWindowPromptChoices(runtime.dialogue.Get(), prompt, first, second, nullptr, nullptr, runtime.GetTextVariables());
        else if (fourth == nullptr)
            ConfigureMessageWindowPromptChoices(runtime.dialogue.Get(), prompt, first, second, third, nullptr, runtime.GetTextVariables());
        else
            ConfigureMessageWindowPromptChoices(runtime.dialogue.Get(), prompt, first, second, third, fourth, runtime.GetTextVariables());
        runtime.pendingCommand = 0x14;
    }
}

// 0x080128D0
EC void SECTION(".text.game_state_080128D0") GameScript_StartChoices(GameStateScript & script, char const * first, char const * second, char const * third, char const * fourth, char const * fifth, char const * sixth)
{
    GameStateRuntime & runtime = *script.runtime;
    if (runtime.dialogue.Get() != nullptr && first != nullptr && second != nullptr)
    {
        if (third == nullptr)
            ConfigureMessageWindowChoices(runtime.dialogue.Get(), first, second, nullptr, nullptr, nullptr, nullptr, runtime.GetTextVariables());
        else if (fourth == nullptr)
            ConfigureMessageWindowChoices(runtime.dialogue.Get(), first, second, third, nullptr, nullptr, nullptr, runtime.GetTextVariables());
        else if (fifth == nullptr)
            ConfigureMessageWindowChoices(runtime.dialogue.Get(), first, second, third, fourth, nullptr, nullptr, runtime.GetTextVariables());
        else if (sixth == nullptr)
            ConfigureMessageWindowChoices(runtime.dialogue.Get(), first, second, third, fourth, fifth, nullptr, runtime.GetTextVariables());
        else
            ConfigureMessageWindowChoices(runtime.dialogue.Get(), first, second, third, fourth, fifth, sixth, runtime.GetTextVariables());
        runtime.pendingCommand = 0x14;
    }
}

// 0x08016AFC
EC i32 SECTION(".text.game_state_08016AFC") GameScript_GetFarmAnimalEventIndex(GameStateScript & script, u32 kind)
{
    GameStateRuntime & runtime = *script.runtime;
    i32 index;
    u32 eventFlag;
    switch (kind)
    {
    case 0:
        if ((runtime.saveData[0x219A] & 2) != 0 || (runtime.saveData[0x21A1] & 4) != 0)
            goto firstAnimal;
    default:
        index = -1;
        break;
    case 4:
    {
        eventFlag = runtime.saveData[0x219C] & 0x10;
        index = -1;
        if (eventFlag != 0)
        {
        firstAnimal:
            index = 0;
        }
        break;
    }
    case 1:
    case 2:
        index = reinterpret_cast<Barn const *>(runtime.saveData + 0x5F0)->method_0800D058();
        break;
    case 3:
        index = reinterpret_cast<Coop const *>(runtime.saveData + 0x410)->GetUnkEnt();
        break;
    }
    return index;
}


// 0x08016834
EC void SECTION(".text.game_state_08016834") GameScript_ClearFarmAnimalActor(GameStateScript & script, u32 kind, u32 index)
{
    GameStateRuntime & runtime = *script.runtime;
    switch (kind)
    {
    case 0:
        runtime.scene->RemoveActor(0x2C);
        break;
    case 4:
        runtime.scene->RemoveActor(0x2B);
        break;
    case 1:
    case 2:
        reinterpret_cast<Barn *>(runtime.saveData + 0x5F0)->method_0800D80C(index);
        runtime.scene->RemoveActor(index + 0x36);
        break;
    case 3:
        reinterpret_cast<Coop *>(runtime.saveData + 0x410)->method_0800CB7C(index);
        runtime.scene->RemoveActor(index + 0x2E);
        break;
    }
}

// 0x080168D4
#if defined(NONMATCHING) && NONMATCHING != 0

EC void SECTION(".text.game_state_080168D4") GameScript_RelocateSelectedAnimalActor(GameStateScript & script, u32 selection)
{
    GameStateRuntime & runtime = *script.runtime;
    GameStateActorEntity * actor;

    switch (selection)
    {
    case 0:
        if (runtime.scene->GetActor(0x2C) != nullptr)
            return;
        runtime.scene->CreateActor(0x2C);
        actor = runtime.scene->GetActor(0x2C);
        if (actor != nullptr && !actor->vfunc_28())
            actor->vfunc_20();
        if (actor == nullptr)
            return;
        actor->AEntity::SetLocation(2, 0x2F0, 0x84);
        break;
    case 1:
    case 2:
    {
        Barn * barn = reinterpret_cast<Barn *>(runtime.saveData + 0x5F0);
        i32 index = barn->method_0800D058();
        if (index == -1)
            return;
        barn->method_0800D858();
        u32 actorKind = index + 0x36;
        runtime.scene->CreateActor(actorKind);
        actor = runtime.scene->GetActor(actorKind);
        if (actor != nullptr && !actor->vfunc_28())
            actor->vfunc_20();
        if (actor == nullptr)
            return;
        Vec2 position = barn->method_0800D074(index);
        actor->AEntity::SetLocation(0x25, position.x, position.y);
        break;
    }
    case 3:
    {
        Coop * coop = reinterpret_cast<Coop *>(runtime.saveData + 0x410);
        i32 index = coop->GetUnkEnt();
        if (index == -1)
            return;
        coop->method_0800CBC0();
        u32 actorKind = index + 0x2E;
        runtime.scene->CreateActor(actorKind);
        actor = runtime.scene->GetActor(actorKind);
        if (actor != nullptr && !actor->vfunc_28())
            actor->vfunc_20();
        if (actor == nullptr)
            return;
        Vec2 position = coop->method_0800C6F0(index);
        actor->AEntity::SetLocation(0x11, position.x, position.y);
        break;
    }
    case 4:
        if (runtime.scene->GetActor(0x2B) != nullptr)
            return;
        runtime.scene->CreateActor(0x2B);
        actor = runtime.scene->GetActor(0x2B);
        if (actor != nullptr && !actor->vfunc_28())
            actor->vfunc_20();
        if (actor == nullptr)
            return;
        actor->AEntity::SetLocation(2, 0x17E, 0x52);
        break;
    }
}

#else

EC void NAKED SECTION(".text.game_state_080168D4") GameScript_RelocateSelectedAnimalActor(GameStateScript & script, u32 selection)
{
    asm_unified("\
        push {r4, r5, r6, r7, lr}\n\
        mov r7, r8\n\
        push {r7}\n\
        sub sp, #8\n\
        ldr r6, [r0, #4]\n\
        cmp r1, #4\n\
        bls .L080168E4\n\
        b .L08016AF0\n\
        .L080168E4:\n\
        lsls r0, r1, #2\n\
        ldr r1, .L080168F0 @ =.L080168F4\n\
        adds r0, r0, r1\n\
        ldr r0, [r0]\n\
        mov pc, r0\n\
        .align 2, 0\n\
        .L080168F0: .4byte .L080168F4\n\
        .L080168F4: @ jump table\n\
        .4byte .L08016908 @ case 0\n\
        .4byte .L0801696C @ case 1\n\
        .4byte .L0801696C @ case 2\n\
        .4byte .L08016A02 @ case 3\n\
        .4byte .L08016A92 @ case 4\n\
        .L08016908:\n\
        adds r4, r6, #0\n\
        adds r4, #0xa8\n\
        ldr r0, [r4]\n\
        ldr r1, [r0]\n\
        ldr r2, [r1, #0x40]\n\
        movs r1, #0x2c\n\
        bl _call_via_r2\n\
        cmp r0, #0\n\
        beq .L0801691E\n\
        b .L08016AF0\n\
        .L0801691E:\n\
        ldr r0, [r4]\n\
        ldr r1, [r0]\n\
        ldr r2, [r1, #0x38]\n\
        movs r1, #0x2c\n\
        bl _call_via_r2\n\
        ldr r0, [r4]\n\
        ldr r1, [r0]\n\
        ldr r2, [r1, #0x40]\n\
        movs r1, #0x2c\n\
        bl _call_via_r2\n\
        adds r4, r0, #0\n\
        cmp r4, #0\n\
        beq .L08016956\n\
        ldr r0, [r4, #0x14]\n\
        ldr r1, [r0, #0x28]\n\
        adds r0, r4, #0\n\
        bl _call_via_r1\n\
        lsls r0, r0, #0x18\n\
        cmp r0, #0\n\
        bne .L08016956\n\
        ldr r0, [r4, #0x14]\n\
        ldr r1, [r0, #0x20]\n\
        adds r0, r4, #0\n\
        bl _call_via_r1\n\
        .L08016956:\n\
        cmp r4, #0\n\
        bne .L0801695C\n\
        b .L08016AF0\n\
        .L0801695C:\n\
        adds r0, r4, #0\n\
        movs r1, #2\n\
        movs r2, #0xbc\n\
        lsls r2, r2, #2\n\
        movs r3, #0x84\n\
        bl SetLocation__7AEntityUiii\n\
        b .L08016AF0\n\
        .L0801696C:\n\
        adds r4, r6, #0\n\
        adds r4, #0x8c\n\
        ldr r0, [r4]\n\
        movs r1, #0xbe\n\
        lsls r1, r1, #3\n\
        adds r0, r0, r1\n\
        bl method_0800D058__C4Barn\n\
        adds r7, r0, #0\n\
        movs r0, #1\n\
        rsbs r0, r0, #0\n\
        mov r8, r4\n\
        cmp r7, r0\n\
        bne .L0801698A\n\
        b .L08016AF0\n\
        .L0801698A:\n\
        ldr r0, [r4]\n\
        movs r1, #0xbe\n\
        lsls r1, r1, #3\n\
        adds r0, r0, r1\n\
        bl method_0800D858__4Barn\n\
        adds r5, r7, #0\n\
        adds r5, #0x36\n\
        adds r4, #0x1c\n\
        ldr r0, [r4]\n\
        ldr r1, [r0]\n\
        ldr r2, [r1, #0x38]\n\
        adds r1, r5, #0\n\
        bl _call_via_r2\n\
        ldr r0, [r4]\n\
        ldr r1, [r0]\n\
        ldr r2, [r1, #0x40]\n\
        adds r1, r5, #0\n\
        bl _call_via_r2\n\
        adds r5, r0, #0\n\
        cmp r5, #0\n\
        beq .L080169D4\n\
        ldr r0, [r5, #0x14]\n\
        ldr r1, [r0, #0x28]\n\
        adds r0, r5, #0\n\
        bl _call_via_r1\n\
        lsls r0, r0, #0x18\n\
        cmp r0, #0\n\
        bne .L080169D4\n\
        ldr r0, [r5, #0x14]\n\
        ldr r1, [r0, #0x20]\n\
        adds r0, r5, #0\n\
        bl _call_via_r1\n\
        .L080169D4:\n\
        mov r0, r8\n\
        ldr r1, [r0]\n\
        movs r0, #0xbe\n\
        lsls r0, r0, #3\n\
        adds r1, r1, r0\n\
        mov r4, sp\n\
        mov r0, sp\n\
        adds r2, r7, #0\n\
        bl method_0800D074__C4BarnUi\n\
        cmp r5, #0\n\
        bne .L080169EE\n\
        b .L08016AF0\n\
        .L080169EE:\n\
        mov r0, sp\n\
        movs r1, #0\n\
        ldrsh r2, [r0, r1]\n\
        movs r0, #2\n\
        ldrsh r3, [r4, r0]\n\
        adds r0, r5, #0\n\
        movs r1, #0x25\n\
        bl SetLocation__7AEntityUiii\n\
        b .L08016AF0\n\
        .L08016A02:\n\
        adds r4, r6, #0\n\
        adds r4, #0x8c\n\
        ldr r0, [r4]\n\
        movs r1, #0x82\n\
        lsls r1, r1, #3\n\
        adds r0, r0, r1\n\
        bl GetUnkEnt__C4Coop\n\
        adds r7, r0, #0\n\
        movs r0, #1\n\
        rsbs r0, r0, #0\n\
        mov r8, r4\n\
        cmp r7, r0\n\
        beq .L08016AF0\n\
        ldr r0, [r4]\n\
        movs r1, #0x82\n\
        lsls r1, r1, #3\n\
        adds r0, r0, r1\n\
        bl method_0800CBC0__4Coop\n\
        adds r5, r7, #0\n\
        adds r5, #0x2e\n\
        adds r4, #0x1c\n\
        ldr r0, [r4]\n\
        ldr r1, [r0]\n\
        ldr r2, [r1, #0x38]\n\
        adds r1, r5, #0\n\
        bl _call_via_r2\n\
        ldr r0, [r4]\n\
        ldr r1, [r0]\n\
        ldr r2, [r1, #0x40]\n\
        adds r1, r5, #0\n\
        bl _call_via_r2\n\
        adds r4, r0, #0\n\
        cmp r4, #0\n\
        beq .L08016A68\n\
        ldr r0, [r4, #0x14]\n\
        ldr r1, [r0, #0x28]\n\
        adds r0, r4, #0\n\
        bl _call_via_r1\n\
        lsls r0, r0, #0x18\n\
        cmp r0, #0\n\
        bne .L08016A68\n\
        ldr r0, [r4, #0x14]\n\
        ldr r1, [r0, #0x20]\n\
        adds r0, r4, #0\n\
        bl _call_via_r1\n\
        .L08016A68:\n\
        mov r0, r8\n\
        ldr r1, [r0]\n\
        movs r0, #0x82\n\
        lsls r0, r0, #3\n\
        adds r1, r1, r0\n\
        add r5, sp, #4\n\
        adds r0, r5, #0\n\
        adds r2, r7, #0\n\
        bl method_0800C6F0__C4CoopUi\n\
        cmp r4, #0\n\
        beq .L08016AF0\n\
        movs r1, #0\n\
        ldrsh r2, [r5, r1]\n\
        movs r0, #2\n\
        ldrsh r3, [r5, r0]\n\
        adds r0, r4, #0\n\
        movs r1, #0x11\n\
        bl SetLocation__7AEntityUiii\n\
        b .L08016AF0\n\
        .L08016A92:\n\
        adds r4, r6, #0\n\
        adds r4, #0xa8\n\
        ldr r0, [r4]\n\
        ldr r1, [r0]\n\
        ldr r2, [r1, #0x40]\n\
        movs r1, #0x2b\n\
        bl _call_via_r2\n\
        cmp r0, #0\n\
        bne .L08016AF0\n\
        ldr r0, [r4]\n\
        ldr r1, [r0]\n\
        ldr r2, [r1, #0x38]\n\
        movs r1, #0x2b\n\
        bl _call_via_r2\n\
        ldr r0, [r4]\n\
        ldr r1, [r0]\n\
        ldr r2, [r1, #0x40]\n\
        movs r1, #0x2b\n\
        bl _call_via_r2\n\
        adds r4, r0, #0\n\
        cmp r4, #0\n\
        beq .L08016ADE\n\
        ldr r0, [r4, #0x14]\n\
        ldr r1, [r0, #0x28]\n\
        adds r0, r4, #0\n\
        bl _call_via_r1\n\
        lsls r0, r0, #0x18\n\
        cmp r0, #0\n\
        bne .L08016ADE\n\
        ldr r0, [r4, #0x14]\n\
        ldr r1, [r0, #0x20]\n\
        adds r0, r4, #0\n\
        bl _call_via_r1\n\
        .L08016ADE:\n\
        cmp r4, #0\n\
        beq .L08016AF0\n\
        adds r0, r4, #0\n\
        movs r1, #2\n\
        movs r2, #0xbf\n\
        lsls r2, r2, #1\n\
        movs r3, #0x52\n\
        bl SetLocation__7AEntityUiii\n\
        .L08016AF0:\n\
        add sp, #8\n\
        pop {r3}\n\
        mov r8, r3\n\
        pop {r4, r5, r6, r7}\n\
        pop {r0}\n\
        bx r0");
}

#endif

struct ClockDisplay;
struct SavedCalendarDate;
EC void SetClockDateAndTimeTiles(ClockDisplay & display, SavedCalendarDate const & calendar, unsigned colonVisible);

struct GameStateClockHud
{
    u8 window[8];
    ClockDisplay & GetDisplay() { return *reinterpret_cast<ClockDisplay *>(displayData); }
    void RefreshDateAndTime(SavedCalendarDate const & calendar, bool colonVisible)
    {
        SetClockDateAndTimeTiles(GetDisplay(), calendar, colonVisible);
    }
    u8 displayData[4];
};

struct GameStateSavedClock
{
    STRUCT_PAD(0x00, 0x10);
    u16 calendar;
    u16 hour : 5;
    u16 minute : 6;
};

EC SmartPtr<AUnk_0800080C> sub_080D8178(GameStateRuntime & runtime);

// 0x08012028
EC SmartPtr<AUnk_0800080C> SECTION(".text.game_state_08012028") GameScript_RunRuntime(GameStateScript & script)
{
    return sub_080D8178(*script.runtime);
}

// 0x08014318
EC void SECTION(".text.game_state_08014318") GameScript_SetGameTime(GameStateScript & script, GameTime const & time)
{
    GameStateRuntime & runtime = *script.runtime;
    runtime.scene->SetGameTime(time);
    if (runtime.textPanel.Get() != nullptr)
    {
        GameStateClockHud * clock = reinterpret_cast<GameStateClockHud *>(runtime.textPanel.Get());
        clock->RefreshDateAndTime(*reinterpret_cast<SavedCalendarDate const *>(runtime.saveData + 0x10),
            runtime.scene->KeepClockColonVisible() || (reinterpret_cast<GameStateSavedClock const *>(runtime.saveData)->minute & 1));
    }
    func_080D7F08(&runtime);
}

struct GameStateMapOverlay;

struct GameStateMapCleanupResource
{
    u32 resourceState[9];
    virtual ~GameStateMapCleanupResource();
};

template <u32 Count>
struct GameStateMapCleanupOwners
{
    SmartPtr<GameStateMapCleanupResource> entries[Count];
};

struct GameStateMapCleanupSlot
{
    u8 reserved;
    u8 kind : 2;
    u8 action : 2;
    u16 reserved2;
    u16 tileX;
    u16 tileY;
    SmartPtr<GameStateMapCleanupResource> interaction;
};

struct GameStateMapCleanupSlots
{
    GameStateMapCleanupSlot entries[4];
};

typedef GameStateMapCleanupOwners<6> GameStateMapSpecialResources;
typedef GameStateMapCleanupOwners<2> GameStateMapResourcePair;

struct GameStateMapSceneCleanupView
{
    void const * vtable;
    u8 contents[0x1034];
    u8 * saveData;
    STRUCT_PAD(0x103C, 0x1050);
    u8 * tileWorkBuffer;
    STRUCT_PAD(0x1054, 0x1058);
    SmartPtr<GameStateMapCleanupResource> interaction;
    SmartPtr<GameStateMapCleanupResource> scenery;
    STRUCT_PAD(0x1060, 0x1064);
    SmartPtr<GameStateMapCleanupResource> timedInteraction;
    SmartPtr<GameStateMapCleanupResource> vaseDisplay;
    GameStateMapResourcePair pairedScenery;
    GameStateMapResourcePair seasonalScenery;
    GameStateMapOverlay * overlay;
    GameStateMapCleanupSlots fieldObjects;
    GameStateMapSpecialResources transitionIcons;
    bool dayUpdateRequested;
    bool skipDayUpdateEvents;
};

typedef char GameStateMapSceneCleanupLayout[
    sizeof(GameStateMapCleanupResource) == 0x28 &&
    sizeof(GameStateMapCleanupSlot) == 12 &&
    offsetof(GameStateMapCleanupSlot, interaction) == 8 &&
    offsetof(GameStateMapSceneCleanupView, saveData) == 0x1038 &&
    offsetof(GameStateMapSceneCleanupView, transitionIcons) == 0x10B0 &&
    offsetof(GameStateMapSceneCleanupView, skipDayUpdateEvents) == 0x10C9 ? 1 : -1];

// 0x080175B4
#if defined(NONMATCHING) && NONMATCHING != 0

struct GameStateMapInitSlot
{
    u8 reserved;
    u8 kind : 2;
    u8 action : 2;
    u16 reserved2;
    u16 tileX;
    u16 tileY;
    void * interaction;
};

struct GameStateMapSceneInitView
{
    void const * vtable;
    u32 * map_view;
    u8 entities[0x198 - 8];
    STRUCT_PAD(0x198, 0x1024);
    void * fixed_overlay;
    void * tile_effects;
    STRUCT_PAD(0x102C, 0x1038);
    u8 * state;
    bool entities_enabled;
    STRUCT_PAD(0x103D, 0x1040);
    u8 * clock;
    u8 clock_flag;
    STRUCT_PAD(0x1045, 0x1048);
    u32 daylight_band;
    u8 daylight_amount;
    STRUCT_PAD(0x104D, 0x1050);
    u8 * farm_terrain;
    void * script;
    void * interaction;
    void * scenery;
    u8 scenery_active;
    STRUCT_PAD(0x1061, 0x1064);
    void * timed_interaction;
    void * vase_display;
    void * paired_scenery[2];
    void * seasonal_scenery[2];
    GameStateMapOverlay * map_overlay;
    GameStateMapInitSlot field_objects[4];
    void * transition_icons[6];
    bool day_update_requested;
    bool skip_day_update_events;
};

struct GameStateMapClockView
{
    u32 : 16;
    u32 hour : 5;
    u32 minute : 6;
};

struct GameStateTransitionIconSpec
{
    u8 kind : 2;
    STRUCT_PAD(1, 2);
    u16 mapId : 10;
    STRUCT_PAD(4, 8);
    u16 resource;
    STRUCT_PAD(0xA, 0xC);
};

extern u8 const vtable_unk_080E5EC4[];
extern u8 const vtable_unk_080E6038[];
extern u8 const vtable_unk_080E602C[];
EC void InitializeMapSceneContents(void * contents, void ** contentsRef);
EC u32 GameStateGetTimeOfDayBand(GameStateMapSceneInitView const & scene, u32 hour);
EC u32 func_0800E324(u8 const * state);
EC u32 GetMapTimePalette(u32 hour, u32 minute, u32 variant, u32 band);
EC void LoadMapAtLocation(u32 * map_view, void const * location, u32 band, u32 amount, u32 complement);
EC void * __builtin_vec_new(u32 size);
EC void * __builtin_new(u32 size);
EC void GameStateMap_BuildFarmTerrain(u32 * terrain, Farm * farm, u8 flag);
EC u32 GameScript_IsMusicActive(GameStateScript & script);
EC void * InitializeFixedSpriteOverlay(void * storage, GameStateMapSceneInitView & scene);
EC void DestroyFixedSpriteOverlay(void * overlay, u32 flags);
EC void DestroyMapTileEffectQueue(void * queue, u32 flags);
EC void * func_080AAFC8(void * storage, GameStateMapSceneInitView & scene, u32 graphicsId);
EC void GameStateRespawnActor(GameStateMapSceneInitView & scene, u32 slot);
EC void GameStateCreateMapOverlay(GameStateMapSceneInitView & scene, u32 kind);
EC void GameStateRefreshMapScenery(GameStateMapSceneInitView & scene);
EC void GameStateRefreshVase(GameStateMapSceneInitView & scene);
EC void GameStateRefreshTimedMapInteraction(GameStateMapSceneInitView & scene);
EC void GameStateRefreshPairedScenery(GameStateMapSceneInitView & scene);
EC void GameStateRefreshSeasonalScenery(GameStateMapSceneInitView & scene);
EC void InitializeMapSpriteSinglePalette(void * storage, GameStateMapSceneInitView & scene, u32 layer, u32 palette);
EC void GameStateEnableEntities(GameStateMapSceneInitView & scene);
EC void GameStateDisableEntities(GameStateMapSceneInitView & scene);

EC SECTION(".text.game_state_080175B4") GameStateMapSceneInitView * GameStateMapScene_Initialize(
    GameStateMapSceneInitView * scene, u8 * state, void * script, void ** viewRef, u8 restoreEvents)
{
    scene->vtable = vtable_unk_080E6038;
    scene->vtable = vtable_unk_080E5EC4;
    void * contents = *viewRef;
    *viewRef = nullptr;
    InitializeMapSceneContents(reinterpret_cast<u8 *>(scene) + 4, &contents);
    scene->state = state;
    scene->entities_enabled = false;
    scene->clock = state + 0x10;
    scene->clock_flag = 0;
    GameStateMapClockView const & clock = *reinterpret_cast<GameStateMapClockView const *>(scene->clock);
    scene->daylight_band = GameStateGetTimeOfDayBand(*scene, clock.hour);
    scene->daylight_amount = GetMapTimePalette(
        clock.hour, clock.minute, func_0800E324(scene->clock), scene->daylight_band);
    scene->farm_terrain = reinterpret_cast<u8 *>(__builtin_vec_new(0xB000));
    scene->script = script;
    scene->interaction = nullptr;
    scene->scenery = nullptr;
    scene->timed_interaction = nullptr;
    scene->vase_display = nullptr;
    for (u32 i = 0; i < 2; i++)
        scene->paired_scenery[i] = nullptr;
    for (u32 i = 0; i < 2; i++)
        scene->seasonal_scenery[i] = nullptr;
    scene->map_overlay = nullptr;
    for (u32 i = 0; i < 4; i++)
    {
        scene->field_objects[i].kind = 0;
        scene->field_objects[i].interaction = nullptr;
    }
    for (u32 i = 0; i < 6; i++)
        scene->transition_icons[i] = nullptr;
    scene->day_update_requested = false;

    ActorLocation position = func_0800E924(*reinterpret_cast<Farmer const *>(state + 0x1BD8));
    LoadMapAtLocation(
        scene->map_view, &position, scene->daylight_band, scene->daylight_amount, 0x1E - scene->daylight_amount);
    if (scene->map_view[0] != 2)
        GameStateMap_BuildFarmTerrain(reinterpret_cast<u32 *>(scene->farm_terrain),
            reinterpret_cast<Farm *>(state + 0x14), func_0800E324(state + 0x10) == 3);
    if (restoreEvents && !(HasPendingScriptEvents(state + 0x214C) &&
        (u8) GameScript_IsMusicActive(*reinterpret_cast<GameStateScript *>(scene->script))))
        GameStateRefreshMapMusic(scene);

    void * overlay = InitializeFixedSpriteOverlay(__builtin_new(0xA0), *scene);
    if (overlay != scene->fixed_overlay && scene->fixed_overlay != nullptr)
        DestroyFixedSpriteOverlay(scene->fixed_overlay, 3);
    scene->fixed_overlay = overlay;
    if (scene->tile_effects != nullptr)
        DestroyMapTileEffectQueue(scene->tile_effects, 3);
    scene->tile_effects = nullptr;
    void * queue = func_080AAFC8(__builtin_new(4), *scene, scene->map_view[1]);
    if (queue != scene->tile_effects && scene->tile_effects != nullptr)
        DestroyMapTileEffectQueue(scene->tile_effects, 3);
    scene->tile_effects = queue;
    for (u32 slot = 0; slot < 100; slot++)
        GameStateRespawnActor(*scene, slot);
    scene->map_overlay = nullptr;

    if (!GetMapData(scene->map_view[1])->is_interior)
    {
        u32 selector = scene->map_view[0];
        u32 kind;
        if (selector == 0x2E)
            kind = 1;
        else if (selector == 0x2F)
            kind = 2;
        else if (selector >= 0x2C)
            kind = 0;
        else
            kind = *reinterpret_cast<u32 *>(state + 8);
        if (kind == 1)
            GameStateCreateMapOverlay(*scene, 1);
        else if (kind == 2)
            GameStateCreateMapOverlay(*scene, 0);
    }
    GameStateRefreshMapScenery(*scene);
    GameStateRefreshVase(*scene);
    GameStateRefreshTimedMapInteraction(*scene);
    GameStateRefreshPairedScenery(*scene);
    GameStateRefreshSeasonalScenery(*scene);

    GameStateTransitionIconSpec const * specs =
        reinterpret_cast<GameStateTransitionIconSpec const *>(reinterpret_cast<u8 *>(gActiveGameScene) + 0x4DC);
    for (u32 i = 0; i < 6; i++)
    {
        GameStateTransitionIconSpec const * spec = specs + i;
        if (spec->kind != 1 || spec->mapId != scene->map_view[0])
            continue;
        u8 * icon = reinterpret_cast<u8 *>(__builtin_new(0x4C));
        InitializeMapSpriteSinglePalette(icon, *scene, 2, 0x1B);
        *reinterpret_cast<void const **>(icon + 0x24) = vtable_unk_080E602C;
        struct GameStateTransitionIconClip
        {
            u16 const * keyframes;
            u16 length;
        };
        typedef void (* GameStateTransitionIconLoader)(GameStateTransitionIconClip * out, void * cell, u16 resource);
        typedef void (* GameStateTransitionIconApplier)(void * target, void * cell, u16 resource);
        void * cell = reinterpret_cast<u8 *>(scene) + 0xDE4;
        void ** methods = *reinterpret_cast<void ***>(cell);
        GameStateTransitionIconClip clip;
        (*reinterpret_cast<GameStateTransitionIconLoader *>(methods + 3))(&clip, cell, spec->resource);
        (*reinterpret_cast<GameStateTransitionIconApplier *>(methods + 4))(icon + 0x28, cell, *clip.keyframes);
        icon[0x48] = spec->kind;
        void * previous = scene->transition_icons[i];
        if (icon != previous && previous != nullptr)
        {
            typedef void (* GameStateIconDestroy)(void *, u32);
            reinterpret_cast<GameStateIconDestroy const *>(*reinterpret_cast<u8 **>(
                reinterpret_cast<u8 *>(previous) + 0x24))[2](previous, 3);
        }
        scene->transition_icons[i] = icon;
    }

    if (state[0x34C4] != 0)
    {
        GameStateEnableEntities(*scene);
        GameStateDisableEntities(*scene);
    }
    if (*viewRef != nullptr)
    {
        typedef void (* GameStateViewDestroy)(void *, u32);
        reinterpret_cast<GameStateViewDestroy const *>(reinterpret_cast<u8 *>(*viewRef) + 0x90)[2](*viewRef, 3);
    }
    return scene;
}

#else

EC void NAKED SECTION(".text.game_state_080175B4") GameStateMapScene_Initialize(
    void * scene, u8 * state, void * script, void ** viewRef, u8 restoreEvents)
{
    asm_unified("\
        push {r4, r5, r6, r7, lr}\n\
        mov r7, sl\n\
        mov r6, sb\n\
        mov r5, r8\n\
        push {r5, r6, r7}\n\
        sub sp, #0x30\n\
        adds r7, r0, #0\n\
        str r1, [sp, #0x18]\n\
        mov sl, r2\n\
        str r3, [sp, #0x1c]\n\
        add r0, sp, #0x50\n\
        ldrb r0, [r0]\n\
        str r0, [sp, #0x20]\n\
        ldr r0, .L08017834 @ =vtable_unk_080E6038\n\
        str r0, [r7]\n\
        ldr r1, .L08017838 @ =vtable_unk_080E5EC4\n\
        adds r0, r7, #0\n\
        stm r0!, {r1}\n\
        ldr r2, [sp, #0x1c]\n\
        ldr r1, [r2]\n\
        movs r3, #0\n\
        str r3, [r2]\n\
        str r1, [sp, #4]\n\
        add r1, sp, #4\n\
        bl InitializeMapSceneContents\n\
        ldr r0, .L0801783C @ =0x00001038\n\
        adds r0, r0, r7\n\
        mov r8, r0\n\
        ldr r1, [sp, #0x18]\n\
        str r1, [r0]\n\
        ldr r2, .L08017840 @ =0x0000103C\n\
        adds r0, r7, r2\n\
        movs r3, #0\n\
        strb r3, [r0]\n\
        movs r0, #0x82\n\
        lsls r0, r0, #5\n\
        adds r4, r7, r0\n\
        mov r2, r8\n\
        ldr r1, [r2]\n\
        adds r0, r1, #0\n\
        adds r0, #0x10\n\
        str r0, [r4]\n\
        strb r3, [r4, #4]\n\
        ldr r3, .L08017844 @ =0x00001048\n\
        adds r3, r3, r7\n\
        mov sb, r3\n\
        ldr r1, [r1, #0x10]\n\
        lsls r1, r1, #0xb\n\
        lsrs r1, r1, #0x1b\n\
        adds r0, r7, #0\n\
        bl GameStateGetTimeOfDayBand\n\
        mov r1, sb\n\
        str r0, [r1]\n\
        ldr r0, [r4]\n\
        ldr r4, [r0]\n\
        lsls r5, r4, #0xb\n\
        lsrs r5, r5, #0x1b\n\
        lsls r4, r4, #5\n\
        lsrs r4, r4, #0x1a\n\
        mov r2, r8\n\
        ldr r0, [r2]\n\
        adds r0, #0x10\n\
        bl func_0800E324\n\
        adds r2, r0, #0\n\
        mov r0, sb\n\
        ldr r3, [r0]\n\
        adds r0, r5, #0\n\
        adds r1, r4, #0\n\
        bl GetMapTimePalette\n\
        ldr r2, .L08017848 @ =0x0000104C\n\
        adds r1, r7, r2\n\
        strb r0, [r1]\n\
        ldr r3, .L0801784C @ =0x00001050\n\
        adds r4, r7, r3\n\
        movs r0, #0xb0\n\
        lsls r0, r0, #8\n\
        bl __builtin_vec_new\n\
        str r0, [r4]\n\
        ldr r1, .L08017850 @ =0x00001054\n\
        adds r0, r7, r1\n\
        mov r2, sl\n\
        str r2, [r0]\n\
        ldr r3, .L08017854 @ =0x00001058\n\
        adds r0, r7, r3\n\
        movs r1, #0\n\
        str r1, [r0]\n\
        ldr r2, .L08017858 @ =0x0000105C\n\
        adds r0, r7, r2\n\
        str r1, [r0]\n\
        adds r3, #0xc\n\
        adds r0, r7, r3\n\
        str r1, [r0]\n\
        ldr r1, .L0801785C @ =0x00001068\n\
        adds r0, r7, r1\n\
        movs r2, #0\n\
        str r2, [r0]\n\
        adds r3, #8\n\
        adds r1, r7, r3\n\
        movs r0, #1\n\
        add r2, sp, #8\n\
        mov r8, r2\n\
        movs r3, #0\n\
        movs r2, #1\n\
        rsbs r2, r2, #0\n\
        .L0801768E:\n\
        stm r1!, {r3}\n\
        subs r0, #1\n\
        cmp r0, r2\n\
        bne .L0801768E\n\
        ldr r3, .L08017860 @ =0x00001074\n\
        adds r1, r7, r3\n\
        movs r0, #1\n\
        ldr r2, .L08017864 @ =0x0000107C\n\
        adds r2, r2, r7\n\
        mov sb, r2\n\
        movs r3, #0\n\
        movs r2, #1\n\
        rsbs r2, r2, #0\n\
        .L080176A8:\n\
        stm r1!, {r3}\n\
        subs r0, #1\n\
        cmp r0, r2\n\
        bne .L080176A8\n\
        ldr r3, .L08017864 @ =0x0000107C\n\
        adds r1, r7, r3\n\
        movs r0, #0\n\
        str r0, [r1]\n\
        movs r0, #0x84\n\
        lsls r0, r0, #5\n\
        adds r2, r7, r0\n\
        movs r3, #3\n\
        movs r6, #4\n\
        rsbs r6, r6, #0\n\
        movs r5, #0\n\
        movs r4, #1\n\
        rsbs r4, r4, #0\n\
        .L080176CA:\n\
        ldrb r1, [r2, #1]\n\
        adds r0, r6, #0\n\
        ands r0, r1\n\
        strb r0, [r2, #1]\n\
        str r5, [r2, #8]\n\
        adds r2, #0xc\n\
        subs r3, #1\n\
        cmp r3, r4\n\
        bne .L080176CA\n\
        ldr r2, .L08017868 @ =0x000010B0\n\
        adds r1, r7, r2\n\
        movs r0, #5\n\
        movs r3, #0\n\
        movs r2, #1\n\
        rsbs r2, r2, #0\n\
        .L080176E8:\n\
        stm r1!, {r3}\n\
        subs r0, #1\n\
        cmp r0, r2\n\
        bne .L080176E8\n\
        ldr r3, .L0801786C @ =0x000010C8\n\
        adds r1, r7, r3\n\
        movs r0, #0\n\
        strb r0, [r1]\n\
        ldr r4, [r7, #4]\n\
        ldr r0, .L0801783C @ =0x00001038\n\
        adds r6, r7, r0\n\
        ldr r1, [r6]\n\
        ldr r2, .L08017870 @ =0x00001BD8\n\
        adds r1, r1, r2\n\
        mov r0, r8\n\
        bl func_0800E924\n\
        ldr r3, .L08017844 @ =0x00001048\n\
        adds r0, r7, r3\n\
        ldr r2, [r0]\n\
        ldr r1, .L08017848 @ =0x0000104C\n\
        adds r0, r7, r1\n\
        ldrb r3, [r0]\n\
        movs r0, #0x1e\n\
        subs r0, r0, r3\n\
        str r0, [sp]\n\
        adds r0, r4, #0\n\
        mov r1, r8\n\
        bl LoadMapAtLocation\n\
        ldr r0, [r7, #4]\n\
        ldr r0, [r0]\n\
        cmp r0, #2\n\
        beq .L0801774E\n\
        ldr r2, .L0801784C @ =0x00001050\n\
        adds r0, r7, r2\n\
        ldr r5, [r0]\n\
        ldr r0, [r6]\n\
        adds r4, r0, #0\n\
        adds r4, #0x14\n\
        adds r0, #0x10\n\
        bl func_0800E324\n\
        movs r2, #0\n\
        cmp r0, #3\n\
        bne .L08017746\n\
        movs r2, #1\n\
        .L08017746:\n\
        adds r0, r5, #0\n\
        adds r1, r4, #0\n\
        bl GameStateMap_BuildFarmTerrain\n\
        .L0801774E:\n\
        ldr r3, [sp, #0x20]\n\
        cmp r3, #0\n\
        beq .L0801777E\n\
        ldr r1, .L0801783C @ =0x00001038\n\
        adds r0, r7, r1\n\
        ldr r0, [r0]\n\
        ldr r2, .L08017874 @ =0x0000214C\n\
        adds r0, r0, r2\n\
        bl HasPendingScriptEvents\n\
        lsls r0, r0, #0x18\n\
        cmp r0, #0\n\
        beq .L08017778\n\
        ldr r3, .L08017850 @ =0x00001054\n\
        adds r0, r7, r3\n\
        ldr r0, [r0]\n\
        bl GameScript_IsMusicActive\n\
        lsls r0, r0, #0x18\n\
        cmp r0, #0\n\
        bne .L0801777E\n\
        .L08017778:\n\
        adds r0, r7, #0\n\
        bl GameStateRefreshMapMusic\n\
        .L0801777E:\n\
        movs r0, #0xa0\n\
        bl __builtin_new\n\
        adds r1, r7, #0\n\
        bl InitializeFixedSpriteOverlay\n\
        ldr r1, .L08017878 @ =0x00001024\n\
        adds r5, r7, r1\n\
        adds r4, r0, #0\n\
        ldr r0, [r5]\n\
        cmp r4, r0\n\
        beq .L080177A0\n\
        cmp r0, #0\n\
        beq .L080177A0\n\
        movs r1, #3\n\
        bl DestroyFixedSpriteOverlay\n\
        .L080177A0:\n\
        str r4, [r5]\n\
        ldr r2, .L0801787C @ =0x00001028\n\
        adds r4, r7, r2\n\
        movs r5, #0\n\
        ldr r0, [r4]\n\
        cmp r5, r0\n\
        beq .L080177B8\n\
        cmp r0, #0\n\
        beq .L080177B8\n\
        movs r1, #3\n\
        bl DestroyMapTileEffectQueue\n\
        .L080177B8:\n\
        str r5, [r4]\n\
        movs r0, #4\n\
        bl __builtin_new\n\
        ldr r1, [r7, #4]\n\
        ldr r2, [r1, #4]\n\
        adds r1, r7, #0\n\
        bl func_080AAFC8\n\
        ldr r3, .L0801787C @ =0x00001028\n\
        adds r5, r7, r3\n\
        adds r4, r0, #0\n\
        ldr r0, [r5]\n\
        cmp r4, r0\n\
        beq .L080177E0\n\
        cmp r0, #0\n\
        beq .L080177E0\n\
        movs r1, #3\n\
        bl DestroyMapTileEffectQueue\n\
        .L080177E0:\n\
        str r4, [r5]\n\
        movs r4, #0\n\
        .L080177E4:\n\
        adds r0, r7, #0\n\
        adds r1, r4, #0\n\
        bl GameStateRespawnActor\n\
        adds r4, #1\n\
        cmp r4, #0x63\n\
        bls .L080177E4\n\
        mov r4, sb\n\
        movs r5, #0\n\
        ldr r0, [r4]\n\
        cmp r5, r0\n\
        beq .L08017806\n\
        cmp r0, #0\n\
        beq .L08017806\n\
        movs r1, #3\n\
        bl DestroyGameStateMapOverlay\n\
        .L08017806:\n\
        str r5, [r4]\n\
        ldr r0, [r7, #4]\n\
        ldr r0, [r0, #4]\n\
        bl GetMapData\n\
        adds r0, #0x24\n\
        ldrb r0, [r0]\n\
        cmp r0, #0\n\
        bne .L080178AE\n\
        ldr r0, [r7, #4]\n\
        ldr r1, [r0]\n\
        ldr r2, .L0801783C @ =0x00001038\n\
        adds r0, r7, r2\n\
        ldr r0, [r0]\n\
        adds r0, #8\n\
        cmp r1, #0x2e\n\
        beq .L08017888\n\
        cmp r1, #0x2e\n\
        ble .L08017880\n\
        cmp r1, #0x2f\n\
        beq .L0801788C\n\
        b .L08017890\n\
        .align 2, 0\n\
        .L08017834: .4byte vtable_unk_080E6038\n\
        .L08017838: .4byte vtable_unk_080E5EC4\n\
        .L0801783C: .4byte 0x00001038\n\
        .L08017840: .4byte 0x0000103C\n\
        .L08017844: .4byte 0x00001048\n\
        .L08017848: .4byte 0x0000104C\n\
        .L0801784C: .4byte 0x00001050\n\
        .L08017850: .4byte 0x00001054\n\
        .L08017854: .4byte 0x00001058\n\
        .L08017858: .4byte 0x0000105C\n\
        .L0801785C: .4byte 0x00001068\n\
        .L08017860: .4byte 0x00001074\n\
        .L08017864: .4byte 0x0000107C\n\
        .L08017868: .4byte 0x000010B0\n\
        .L0801786C: .4byte 0x000010C8\n\
        .L08017870: .4byte 0x00001BD8\n\
        .L08017874: .4byte 0x0000214C\n\
        .L08017878: .4byte 0x00001024\n\
        .L0801787C: .4byte 0x00001028\n\
        .L08017880:\n\
        cmp r1, #0x2c\n\
        blt .L08017890\n\
        movs r0, #0\n\
        b .L08017892\n\
        .L08017888:\n\
        movs r0, #1\n\
        b .L08017892\n\
        .L0801788C:\n\
        movs r0, #2\n\
        b .L08017892\n\
        .L08017890:\n\
        ldr r0, [r0]\n\
        .L08017892:\n\
        cmp r0, #1\n\
        beq .L0801789C\n\
        cmp r0, #2\n\
        beq .L080178A6\n\
        b .L080178AE\n\
        .L0801789C:\n\
        adds r0, r7, #0\n\
        movs r1, #1\n\
        bl GameStateCreateMapOverlay\n\
        b .L080178AE\n\
        .L080178A6:\n\
        adds r0, r7, #0\n\
        movs r1, #0\n\
        bl GameStateCreateMapOverlay\n\
        .L080178AE:\n\
        adds r0, r7, #0\n\
        bl GameStateRefreshMapScenery\n\
        adds r0, r7, #0\n\
        bl GameStateRefreshVase\n\
        adds r0, r7, #0\n\
        bl GameStateRefreshTimedMapInteraction\n\
        adds r0, r7, #0\n\
        bl GameStateRefreshPairedScenery\n\
        adds r0, r7, #0\n\
        bl GameStateRefreshSeasonalScenery\n\
        ldr r0, .L080179B4 @ =gActiveGameScene\n\
        ldr r0, [r0]\n\
        movs r3, #0\n\
        str r3, [sp, #0x24]\n\
        ldr r1, .L080179B8 @ =0x00000DE4\n\
        adds r1, r7, r1\n\
        str r1, [sp, #0x28]\n\
        ldr r2, .L080179BC @ =0x000004DC\n\
        adds r6, r0, r2\n\
        .L080178DE:\n\
        ldrb r0, [r6]\n\
        lsls r0, r0, #0x1e\n\
        lsrs r0, r0, #0x1e\n\
        mov sl, r0\n\
        cmp r0, #1\n\
        bne .L08017964\n\
        ldrh r0, [r6, #2]\n\
        lsls r0, r0, #0x16\n\
        lsrs r0, r0, #0x16\n\
        ldr r1, [r7, #4]\n\
        ldr r1, [r1]\n\
        cmp r0, r1\n\
        bne .L08017964\n\
        ldr r3, .L080179C0 @ =0x000010B0\n\
        adds r3, r3, r7\n\
        mov r8, r3\n\
        ldr r1, [sp, #0x24]\n\
        lsls r0, r1, #2\n\
        add r8, r0\n\
        movs r0, #0x4c\n\
        bl __builtin_new\n\
        adds r4, r0, #0\n\
        ldrh r2, [r6, #8]\n\
        mov sb, r2\n\
        adds r1, r7, #0\n\
        movs r2, #2\n\
        movs r3, #0x1b\n\
        bl InitializeMapSpriteSinglePalette\n\
        ldr r0, .L080179C4 @ =vtable_unk_080E602C\n\
        str r0, [r4, #0x24]\n\
        adds r3, r4, #0\n\
        adds r3, #0x28\n\
        str r3, [sp, #0x2c]\n\
        ldr r0, [sp, #0x28]\n\
        ldr r5, [r0]\n\
        add r0, sp, #0x10\n\
        ldr r3, [r5, #0xc]\n\
        ldr r1, [sp, #0x28]\n\
        mov r2, sb\n\
        bl _call_via_r3\n\
        ldr r0, [sp, #0x10]\n\
        ldrh r2, [r0]\n\
        ldr r0, [sp, #0x2c]\n\
        ldr r3, [r5, #0x10]\n\
        ldr r1, [sp, #0x28]\n\
        bl _call_via_r3\n\
        adds r0, r4, #0\n\
        adds r0, #0x48\n\
        mov r1, sl\n\
        strb r1, [r0]\n\
        mov r5, r8\n\
        ldr r1, [r5]\n\
        cmp r4, r1\n\
        beq .L08017962\n\
        cmp r1, #0\n\
        beq .L08017962\n\
        ldr r0, [r1, #0x24]\n\
        ldr r2, [r0, #8]\n\
        adds r0, r1, #0\n\
        movs r1, #3\n\
        bl _call_via_r2\n\
        .L08017962:\n\
        str r4, [r5]\n\
        .L08017964:\n\
        adds r6, #0xc\n\
        ldr r2, [sp, #0x24]\n\
        adds r2, #1\n\
        str r2, [sp, #0x24]\n\
        cmp r2, #6\n\
        blo .L080178DE\n\
        ldr r3, [sp, #0x18]\n\
        ldr r1, .L080179C8 @ =0x000034C4\n\
        adds r0, r3, r1\n\
        ldrb r0, [r0]\n\
        cmp r0, #0\n\
        beq .L08017988\n\
        adds r0, r7, #0\n\
        bl GameStateEnableEntities\n\
        adds r0, r7, #0\n\
        bl GameStateDisableEntities\n\
        .L08017988:\n\
        ldr r2, [sp, #0x1c]\n\
        ldr r1, [r2]\n\
        cmp r1, #0\n\
        beq .L080179A0\n\
        adds r0, r1, #0\n\
        adds r0, #0x90\n\
        ldr r0, [r0]\n\
        ldr r2, [r0, #8]\n\
        adds r0, r1, #0\n\
        movs r1, #3\n\
        bl _call_via_r2\n\
        .L080179A0:\n\
        adds r0, r7, #0\n\
        add sp, #0x30\n\
        pop {r3, r4, r5}\n\
        mov r8, r3\n\
        mov sb, r4\n\
        mov sl, r5\n\
        pop {r4, r5, r6, r7}\n\
        pop {r1}\n\
        bx r1\n\
        .align 2, 0\n\
        .L080179B4: .4byte gActiveGameScene\n\
        .L080179B8: .4byte 0x00000DE4\n\
        .L080179BC: .4byte 0x000004DC\n\
        .L080179C0: .4byte 0x000010B0\n\
        .L080179C4: .4byte vtable_unk_080E602C\n\
        .L080179C8: .4byte 0x000034C4");
}

#endif

// 0x080179CC
#if defined(NONMATCHING) && NONMATCHING != 0

struct G1NpcRoster;
struct SavedScriptEvents;
extern u8 const vtable_unk_080E61A0[];
EC void __builtin_vec_delete(void * data);
EC void __builtin_delete(void * data);
EC void func_0800ED2C(Farmer & self);
EC u32 func_080A45A8(Location const * location);
EC void ApplyRosterLitteringPenalty(G1NpcRoster * roster, Location const * location, SavedScriptEvents const * state);
EC void DestroyGameStateMapOverlay(GameStateMapOverlay * overlay, u32 flags);
EC void DestroyMapSceneContents(void * contents, u32 flags);

EC void SECTION(".text.game_state_080179CC") GameStateMapScene_Destroy(GameStateMapSceneCleanupView * scene, u32 flags)
{
    scene->vtable = vtable_unk_080E5EC4;
    if (scene->dayUpdateRequested)
    {
        u8 * saveData = scene->saveData;
        func_0800ED2C(*reinterpret_cast<Farmer *>(saveData + 0x1BD8));
        Location const * location = reinterpret_cast<Location const *>(saveData + 0x1CCC);
        if (!scene->skipDayUpdateEvents)
        {
            GameStateAudioList * audioList = GameStateGetAudioList(scene);
            void ** end = audioList->end;
            void * player;
            void ** cursor = audioList->begin;
            if (cursor == end)
            {
                player = end[-1];
            }
            else
            {
                player = nullptr;
                while (cursor != end)
                {
                    if (!(u8) AudioPlayer_IsPlaying(*cursor))
                    {
                        player = *cursor;
                        break;
                    }
                    cursor++;
                }
                if (player == nullptr)
                    player = end[-1];
            }
            AudioPlayer_StartSong(player, 0x6D);
            if (func_080A45A8(location) != 2)
            {
                ApplyRosterLitteringPenalty(reinterpret_cast<G1NpcRoster *>(saveData + 0x1CD4),
                    location, reinterpret_cast<SavedScriptEvents const *>(saveData + 0x214C));
            }
            else
            {
                GameStateScriptEvent event(0x23B, 0);
                GameStateQueueScriptEvent(scene, event, 0);
            }
        }
    }
    if (scene->tileWorkBuffer != nullptr)
        __builtin_vec_delete(scene->tileWorkBuffer);
    for (i32 i = 6 - 1; i >= 0; i--)
        scene->transitionIcons.entries[i] = nullptr;
    for (i32 i = 4 - 1; i >= 0; i--)
        scene->fieldObjects.entries[i].interaction = nullptr;
    if (scene->overlay != nullptr)
        DestroyGameStateMapOverlay(scene->overlay, 3);
    for (i32 i = 2 - 1; i >= 0; i--)
        scene->seasonalScenery.entries[i] = nullptr;
    for (i32 i = 2 - 1; i >= 0; i--)
        scene->pairedScenery.entries[i] = nullptr;
    scene->vaseDisplay = nullptr;
    scene->timedInteraction = nullptr;
    scene->scenery = nullptr;
    scene->interaction = nullptr;
    DestroyMapSceneContents(reinterpret_cast<u8 *>(scene) + 4, 2);
    scene->vtable = vtable_unk_080E61A0;
    if (flags & 1)
        __builtin_delete(scene);
}

#else

EC void NAKED SECTION(".text.game_state_080179CC") GameStateMapScene_Destroy(GameStateMapSceneCleanupView * scene, u32 flags)
{
    asm_unified("\
        push {r4, r5, r6, r7, lr}\n\
        mov r7, r8\n\
        push {r7}\n\
        sub sp, #8\n\
        adds r6, r0, #0\n\
        mov r8, r1\n\
        ldr r0, .L08017A50 @ =vtable_unk_080E5EC4\n\
        str r0, [r6]\n\
        ldr r1, .L08017A54 @ =0x000010C8\n\
        adds r0, r6, r1\n\
        ldrb r0, [r0]\n\
        cmp r0, #0\n\
        beq .L08017A86\n\
        ldr r0, .L08017A58 @ =0x00001038\n\
        adds r4, r6, r0\n\
        ldr r0, [r4]\n\
        ldr r1, .L08017A5C @ =0x00001BD8\n\
        adds r0, r0, r1\n\
        bl func_0800ED2C\n\
        ldr r0, [r4]\n\
        ldr r1, .L08017A60 @ =0x00001CCC\n\
        adds r7, r0, r1\n\
        ldr r1, .L08017A64 @ =0x000010C9\n\
        adds r0, r6, r1\n\
        ldrb r0, [r0]\n\
        cmp r0, #0\n\
        bne .L08017A86\n\
        adds r0, r6, #0\n\
        bl GameStateGetAudioList\n\
        ldr r4, [r0]\n\
        ldr r5, [r0, #4]\n\
        cmp r4, r5\n\
        beq .L08017A24\n\
        .L08017A12:\n\
        ldr r0, [r4]\n\
        bl AudioPlayer_IsPlaying\n\
        lsls r0, r0, #0x18\n\
        cmp r0, #0\n\
        beq .L08017A70\n\
        adds r4, #4\n\
        cmp r4, r5\n\
        bne .L08017A12\n\
        .L08017A24:\n\
        subs r0, r5, #4\n\
        ldr r0, [r0]\n\
        .L08017A28:\n\
        movs r1, #0x6d\n\
        bl AudioPlayer_StartSong\n\
        adds r0, r7, #0\n\
        bl func_080A45A8\n\
        cmp r0, #2\n\
        beq .L08017A74\n\
        ldr r1, .L08017A58 @ =0x00001038\n\
        adds r0, r6, r1\n\
        ldr r2, [r0]\n\
        ldr r1, .L08017A68 @ =0x00001CD4\n\
        adds r0, r2, r1\n\
        ldr r1, .L08017A6C @ =0x0000214C\n\
        adds r2, r2, r1\n\
        adds r1, r7, #0\n\
        bl ApplyRosterLitteringPenalty\n\
        b .L08017A86\n\
        .align 2, 0\n\
        .L08017A50: .4byte vtable_unk_080E5EC4\n\
        .L08017A54: .4byte 0x000010C8\n\
        .L08017A58: .4byte 0x00001038\n\
        .L08017A5C: .4byte 0x00001BD8\n\
        .L08017A60: .4byte 0x00001CCC\n\
        .L08017A64: .4byte 0x000010C9\n\
        .L08017A68: .4byte 0x00001CD4\n\
        .L08017A6C: .4byte 0x0000214C\n\
        .L08017A70:\n\
        ldr r0, [r4]\n\
        b .L08017A28\n\
        .L08017A74:\n\
        ldr r0, .L08017ABC @ =0x0000023B\n\
        movs r1, #0\n\
        str r0, [sp]\n\
        str r1, [sp, #4]\n\
        adds r0, r6, #0\n\
        mov r1, sp\n\
        movs r2, #0\n\
        bl GameStateQueueScriptEvent\n\
        .L08017A86:\n\
        ldr r1, .L08017AC0 @ =0x00001050\n\
        adds r0, r6, r1\n\
        ldr r0, [r0]\n\
        cmp r0, #0\n\
        beq .L08017A94\n\
        bl __builtin_vec_delete\n\
        .L08017A94:\n\
        ldr r0, .L08017AC4 @ =0x000010B0\n\
        adds r5, r6, r0\n\
        adds r7, r6, #4\n\
        cmp r5, #0\n\
        beq .L08017ACC\n\
        ldr r1, .L08017AC8 @ =0x000010C8\n\
        adds r4, r6, r1\n\
        .L08017AA2:\n\
        cmp r5, r4\n\
        beq .L08017ACC\n\
        subs r4, #4\n\
        ldr r1, [r4]\n\
        cmp r1, #0\n\
        beq .L08017AA2\n\
        ldr r0, [r1, #0x24]\n\
        ldr r2, [r0, #8]\n\
        adds r0, r1, #0\n\
        movs r1, #3\n\
        bl _call_via_r2\n\
        b .L08017AA2\n\
        .align 2, 0\n\
        .L08017ABC: .4byte 0x0000023B\n\
        .L08017AC0: .4byte 0x00001050\n\
        .L08017AC4: .4byte 0x000010B0\n\
        .L08017AC8: .4byte 0x000010C8\n\
        .L08017ACC:\n\
        movs r1, #0x84\n\
        lsls r1, r1, #5\n\
        adds r0, r6, r1\n\
        cmp r0, #0\n\
        beq .L08017AFC\n\
        adds r1, #0x30\n\
        adds r4, r6, r1\n\
        cmp r0, r4\n\
        beq .L08017AFC\n\
        movs r0, #0x84\n\
        lsls r0, r0, #5\n\
        adds r5, r6, r0\n\
        .L08017AE4:\n\
        subs r4, #0xc\n\
        ldr r1, [r4, #8]\n\
        cmp r1, #0\n\
        beq .L08017AF8\n\
        ldr r0, [r1, #0x24]\n\
        ldr r2, [r0, #8]\n\
        adds r0, r1, #0\n\
        movs r1, #3\n\
        bl _call_via_r2\n\
        .L08017AF8:\n\
        cmp r5, r4\n\
        bne .L08017AE4\n\
        .L08017AFC:\n\
        ldr r1, .L08017BE0 @ =0x0000107C\n\
        adds r4, r6, r1\n\
        ldr r0, [r4]\n\
        cmp r0, #0\n\
        beq .L08017B0C\n\
        movs r1, #3\n\
        bl DestroyGameStateMapOverlay\n\
        .L08017B0C:\n\
        ldr r1, .L08017BE4 @ =0x00001074\n\
        adds r0, r6, r1\n\
        cmp r0, #0\n\
        beq .L08017B32\n\
        cmp r0, r4\n\
        beq .L08017B32\n\
        adds r5, r0, #0\n\
        .L08017B1A:\n\
        subs r4, #4\n\
        ldr r1, [r4]\n\
        cmp r1, #0\n\
        beq .L08017B2E\n\
        ldr r0, [r1, #0x24]\n\
        ldr r2, [r0, #8]\n\
        adds r0, r1, #0\n\
        movs r1, #3\n\
        bl _call_via_r2\n\
        .L08017B2E:\n\
        cmp r5, r4\n\
        bne .L08017B1A\n\
        .L08017B32:\n\
        ldr r1, .L08017BE8 @ =0x0000106C\n\
        adds r0, r6, r1\n\
        cmp r0, #0\n\
        beq .L08017B5E\n\
        adds r1, #8\n\
        adds r4, r6, r1\n\
        cmp r0, r4\n\
        beq .L08017B5E\n\
        ldr r0, .L08017BE8 @ =0x0000106C\n\
        adds r5, r6, r0\n\
        .L08017B46:\n\
        subs r4, #4\n\
        ldr r1, [r4]\n\
        cmp r1, #0\n\
        beq .L08017B5A\n\
        ldr r0, [r1, #0x24]\n\
        ldr r2, [r0, #8]\n\
        adds r0, r1, #0\n\
        movs r1, #3\n\
        bl _call_via_r2\n\
        .L08017B5A:\n\
        cmp r5, r4\n\
        bne .L08017B46\n\
        .L08017B5E:\n\
        ldr r1, .L08017BEC @ =0x00001068\n\
        adds r0, r6, r1\n\
        ldr r1, [r0]\n\
        cmp r1, #0\n\
        beq .L08017B74\n\
        ldr r0, [r1, #0x24]\n\
        ldr r2, [r0, #8]\n\
        adds r0, r1, #0\n\
        movs r1, #3\n\
        bl _call_via_r2\n\
        .L08017B74:\n\
        ldr r1, .L08017BF0 @ =0x00001064\n\
        adds r0, r6, r1\n\
        ldr r1, [r0]\n\
        cmp r1, #0\n\
        beq .L08017B8A\n\
        ldr r0, [r1, #0x24]\n\
        ldr r2, [r0, #8]\n\
        adds r0, r1, #0\n\
        movs r1, #3\n\
        bl _call_via_r2\n\
        .L08017B8A:\n\
        ldr r1, .L08017BF4 @ =0x0000105C\n\
        adds r0, r6, r1\n\
        ldr r1, [r0]\n\
        cmp r1, #0\n\
        beq .L08017BA0\n\
        ldr r0, [r1, #0x24]\n\
        ldr r2, [r0, #8]\n\
        adds r0, r1, #0\n\
        movs r1, #3\n\
        bl _call_via_r2\n\
        .L08017BA0:\n\
        ldr r1, .L08017BF8 @ =0x00001058\n\
        adds r0, r6, r1\n\
        ldr r1, [r0]\n\
        cmp r1, #0\n\
        beq .L08017BB6\n\
        ldr r0, [r1, #0x24]\n\
        ldr r2, [r0, #8]\n\
        adds r0, r1, #0\n\
        movs r1, #3\n\
        bl _call_via_r2\n\
        .L08017BB6:\n\
        adds r0, r7, #0\n\
        movs r1, #2\n\
        bl DestroyMapSceneContents\n\
        ldr r0, .L08017BFC @ =vtable_unk_080E61A0\n\
        str r0, [r6]\n\
        movs r0, #1\n\
        mov r1, r8\n\
        ands r0, r1\n\
        cmp r0, #0\n\
        beq .L08017BD2\n\
        adds r0, r6, #0\n\
        bl __builtin_delete\n\
        .L08017BD2:\n\
        add sp, #8\n\
        pop {r3}\n\
        mov r8, r3\n\
        pop {r4, r5, r6, r7}\n\
        pop {r0}\n\
        bx r0\n\
        .align 2, 0\n\
        .L08017BE0: .4byte 0x0000107C\n\
        .L08017BE4: .4byte 0x00001074\n\
        .L08017BE8: .4byte 0x0000106C\n\
        .L08017BEC: .4byte 0x00001068\n\
        .L08017BF0: .4byte 0x00001064\n\
        .L08017BF4: .4byte 0x0000105C\n\
        .L08017BF8: .4byte 0x00001058\n\
        .L08017BFC: .4byte vtable_unk_080E61A0");
}

#endif

// 0x080127A0
EC void SECTION(".text.game_state_080127A0") GameScript_SetDialogueLoveIndicator(GameStateScript & script, u32 characterId)
{
    GameStateRuntime & runtime = *script.runtime;
    if (runtime.dialogue.Get() != nullptr && (i32(u32(runtime.saveData[0x2210]) << 29) < 0) && characterId != 0x1F)
    {
        Bachelorette const * character = GetRosterBacheloretteByIdConst(runtime.saveData + 0x1CD4, characterId);
        if (character != nullptr)
        {
            u32 love = character->GetLove();
            u32 indicator;
            if (love >= 60000)
                indicator = 6;
            else if (love >= 50000)
                indicator = 5;
            else if (love >= 40000)
                indicator = 4;
            else if (love >= 30000)
                indicator = 3;
            else if (love >= 20000)
                indicator = 2;
            else if (love >= 10000)
                indicator = 1;
            else
                indicator = 0;
            SetMessageWindowIndicator(runtime.dialogue.Get(), indicator);
        }
    }
}
struct GameStateVariant
{
    u32 reserved : 2;
    u32 variant : 6;
};

// 0x0801740C
EC u32 SECTION(".text.game_state_0801740C") GameStateVariant_GetColumn(GameStateVariant const & header)
{
    switch (header.variant)
    {
    default:
    case 27: case 31: case 35:
        return 0;
    case 28: case 32: case 36:
        return 1;
    case 29: case 33: case 37:
        return 2;
    case 30: case 34: case 38:
        return 3;
    }
}

// 0x0801746C
EC u32 SECTION(".text.game_state_0801746C") GameStateVariant_GetRow(GameStateVariant const & header)
{
    switch (header.variant)
    {
    default:
    case 27: case 28: case 29: case 30:
        return 0;
    case 31: case 32: case 33: case 34:
        return 1;
    case 35: case 36: case 37: case 38:
        return 2;
    }
}


struct __attribute__((packed, aligned(2))) GameStateHalfCounter
{
    u16 reserved;
    struct __attribute__((packed, aligned(2)))
    {
        u16 reserved : 2;
        u16 counter : 7;
    } progress;
};

// 0x08010F14
EC u32 SECTION(".text.game_state_08010F14") GameProgress_GetHalfCounter(GameStateHalfCounter const & header)
{
    return header.progress.counter;
}

// 0x08011498
EC u32 SECTION(".text.game_state_08011498") GameProgress_RaiseHalfCounter(GameStateHalfCounter & header, u32 minimum)
{
    if (minimum > 99)
        minimum = 99;
    u32 changed;
    if (header.progress.counter >= minimum)
        changed = 0;
    else
    {
        header.progress.counter = minimum;
        changed = 1;
    }
    return changed;
}

// 0x0801412C
EC u32 SECTION(".text.game_state_0801412C") GameScript_BeginPlayerAction48(GameStateScript & script)
{
    GameStateRuntime & runtime = *script.runtime;
    u32 started;
    if (runtime.scene->GetActor(0)->vfunc_48())
    {
        runtime.pendingCommand = 0x19;
        started = 1;
    }
    else
        started = 0;
    return started;
}

// 0x08014BD8
EC void SECTION(".text.game_state_08014BD8") GameScript_SetNonPlayerActorMode(GameStateScript & script)
{
    GameStateRuntime & runtime = *script.runtime;
    u32 actorId = 1;
    GameStateObject * & scene = runtime.scene;
    for (; actorId <= 0x23; actorId++)
    {
        GameStateActorEntity * actor = scene->GetActor(actorId);
        if (actor != nullptr)
            actor->vfunc_3C(3);
    }
}

// 0x08016784
EC u32 SECTION(".text.game_state_08016784") GameScript_FadeMusicIfPlaying(GameStateScript & script)
{
    u8 * music = script.runtime->musicPlayer;
    u32 started;
    if ((u8) AudioPlayer_IsPlaying(music))
    {
        AudioPlayer_FadeOut(music, 5);
        started = 1;
    }
    else
        started = 0;
    return started;
}

// 0x08016D34
EC void SECTION(".text.game_state_08016D34") GameScript_RemoveSceneActor(GameStateScript & script, u32 actorId)
{
    script.runtime->scene->RemoveActor(actorId);
}

// 0x08012454
EC void SECTION(".text.game_state_08012454") GameScript_StopMusic(GameStateScript & script)
{
    AudioPlayer_Stop(script.runtime->musicPlayer);
}

// 0x080124C4
EC void SECTION(".text.game_state_080124C4") GameScript_ResetAudio()
{
    Audio_StopAllPlayers();
}

// 0x080124D0
#if defined(NONMATCHING) && NONMATCHING != 0

struct GameStateDialogueTilePool
{
    void * state;
};

struct GameStateDialogueResourcePool
{
    void * state;
};

EC void * __builtin_new(u32 size);
EC void TilePool_Initialize(GameStateDialogueTilePool * pool);
EC void TilePool_Destroy(GameStateDialogueTilePool * pool, u32 mode);
EC void ResourcePool_Initialize(GameStateDialogueResourcePool * pool);
EC void ResourcePool_Destroy(GameStateDialogueResourcePool * pool, u32 mode);
EC void * CreateMessageWindow(void * storage, u32 a, u32 b, u32 c, u32 flag,
                              GameStateDialogueTilePool * tiles, GameStateDialogueResourcePool * resources);
EC i32 GetMessageWindowPhase(void * window);
EC void OpenMessageWindow(void * window);

EC void SECTION(".text.game_state_080124D0") GameScript_EnsureDialogueWindowOpen(GameStateScript & script)
{
    GameStateRuntime & runtime = *script.runtime;
    runtime.textPanel = nullptr;
    runtime.secondaryTextPanel = nullptr;

    GameStateDialogueOwner & dialogue = runtime.dialogue;
    if (dialogue.Get() == nullptr)
    {
        void * storage = __builtin_new(4);
        GameStateDialogueTilePool tilePool;
        GameStateDialogueResourcePool resourcePool;
        u32 flag = runtime.fadeState ? 0 : 1;
        TilePool_Initialize(&tilePool);
        ResourcePool_Initialize(&resourcePool);
        dialogue = CreateMessageWindow(storage, 0, 0x1F, 0, flag, &tilePool, &resourcePool);
        ResourcePool_Destroy(&resourcePool, 2);
        TilePool_Destroy(&tilePool, 2);
    }

    if (GetMessageWindowPhase(dialogue.Get()) != 3)
    {
        OpenMessageWindow(dialogue.Get());
        runtime.pendingCommand = 0xE;
    }
}

#else

EC void NAKED SECTION(".text.game_state_080124D0") GameScript_EnsureDialogueWindowOpen(GameStateScript & script)
{
    asm_unified("\
        push {r4, r5, r6, r7, lr}\n\
        sub sp, #0x14\n\
        ldr r7, [r0, #4]\n\
        adds r4, r7, #0\n\
        adds r4, #0xb4\n\
        movs r5, #0\n\
        ldr r1, [r4]\n\
        cmp r5, r1\n\
        beq .L080124F2\n\
        cmp r1, #0\n\
        beq .L080124F2\n\
        ldr r0, [r1, #4]\n\
        ldr r2, [r0, #8]\n\
        adds r0, r1, #0\n\
        movs r1, #3\n\
        bl _call_via_r2\n\
        .L080124F2:\n\
        str r5, [r4]\n\
        adds r4, r7, #0\n\
        adds r4, #0xb8\n\
        movs r5, #0\n\
        ldr r1, [r4]\n\
        cmp r5, r1\n\
        beq .L08012510\n\
        cmp r1, #0\n\
        beq .L08012510\n\
        ldr r0, [r1, #4]\n\
        ldr r2, [r0, #8]\n\
        adds r0, r1, #0\n\
        movs r1, #3\n\
        bl _call_via_r2\n\
        .L08012510:\n\
        str r5, [r4]\n\
        adds r0, r7, #0\n\
        adds r0, #0xac\n\
        ldr r5, [r0]\n\
        adds r6, r0, #0\n\
        cmp r5, #0\n\
        bne .L080125CA\n\
        adds r0, #0x3c\n\
        ldrb r0, [r0]\n\
        cmp r0, #0\n\
        bne .L0801257A\n\
        movs r0, #4\n\
        bl __builtin_new\n\
        adds r4, r0, #0\n\
        add r0, sp, #0xc\n\
        bl TilePool_Initialize\n\
        add r0, sp, #0x10\n\
        bl ResourcePool_Initialize\n\
        add r1, sp, #0x10\n\
        movs r0, #1\n\
        str r0, [sp]\n\
        add r0, sp, #0xc\n\
        str r0, [sp, #4]\n\
        str r1, [sp, #8]\n\
        adds r0, r4, #0\n\
        movs r1, #0\n\
        movs r2, #0x1f\n\
        movs r3, #0\n\
        bl CreateMessageWindow\n\
        adds r5, r6, #0\n\
        adds r4, r0, #0\n\
        ldr r0, [r6]\n\
        cmp r4, r0\n\
        beq .L08012566\n\
        cmp r0, #0\n\
        beq .L08012566\n\
        movs r1, #3\n\
        bl DestroyMessageWindow\n\
        .L08012566:\n\
        str r4, [r5]\n\
        add r0, sp, #0x10\n\
        movs r1, #2\n\
        bl ResourcePool_Destroy\n\
        add r0, sp, #0xc\n\
        movs r1, #2\n\
        bl TilePool_Destroy\n\
        b .L080125CA\n\
        .L0801257A:\n\
        movs r0, #4\n\
        bl __builtin_new\n\
        adds r4, r0, #0\n\
        add r0, sp, #0xc\n\
        bl TilePool_Initialize\n\
        add r0, sp, #0x10\n\
        bl ResourcePool_Initialize\n\
        add r0, sp, #0x10\n\
        str r5, [sp]\n\
        add r1, sp, #0xc\n\
        str r1, [sp, #4]\n\
        str r0, [sp, #8]\n\
        adds r0, r4, #0\n\
        movs r1, #0\n\
        movs r2, #0x1f\n\
        movs r3, #0\n\
        bl CreateMessageWindow\n\
        adds r5, r6, #0\n\
        adds r4, r0, #0\n\
        ldr r0, [r6]\n\
        cmp r4, r0\n\
        beq .L080125B8\n\
        cmp r0, #0\n\
        beq .L080125B8\n\
        movs r1, #3\n\
        bl DestroyMessageWindow\n\
        .L080125B8:\n\
        str r4, [r5]\n\
        add r0, sp, #0x10\n\
        movs r1, #2\n\
        bl ResourcePool_Destroy\n\
        add r0, sp, #0xc\n\
        movs r1, #2\n\
        bl TilePool_Destroy\n\
        .L080125CA:\n\
        ldr r0, [r6]\n\
        bl GetMessageWindowPhase\n\
        cmp r0, #3\n\
        beq .L080125E2\n\
        ldr r0, [r6]\n\
        bl OpenMessageWindow\n\
        adds r1, r7, #0\n\
        adds r1, #0x9c\n\
        movs r0, #0xe\n\
        str r0, [r1]\n\
        .L080125E2:\n\
        add sp, #0x14\n\
        pop {r4, r5, r6, r7}\n\
        pop {r0}\n\
        bx r0\n\
        .align 2, 0");
}

#endif

// 0x0801274C
EC void SECTION(".text.game_state_0801274C") GameScript_ClearDialogueSpeakerName(GameStateScript & script)
{
    void * window = script.runtime->dialogue.Get();
    if (window != nullptr)
        ClearMessageWindowSpeakerName(window);
}

// 0x0801278C
EC void SECTION(".text.game_state_0801278C") GameScript_ClearDialoguePortrait(GameStateScript & script)
{
    void * window = script.runtime->dialogue.Get();
    if (window != nullptr)
        ClearMessageWindowPortrait(window);
}

// 0x0801284C
EC void SECTION(".text.game_state_0801284C") GameScript_ClearDialogueIndicator(GameStateScript & script)
{
    void * window = script.runtime->dialogue.Get();
    if (window != nullptr)
        ClearMessageWindowIndicator(window);
}

// 0x08012ACC
EC void SECTION(".text.game_state_08012ACC") GameScript_SetTextVariable(GameStateScript & script, u32 variableIndex, char const * text)
{
    SetGameScriptTextVariable(*script.runtime->textVariables, variableIndex, text);
}

// 0x08012BAC
EC void SECTION(".text.game_state_08012BAC") GameScript_SetPendingArgument(GameStateScript & script, u32 value)
{
    GameStateRuntime & runtime = *script.runtime;
    runtime.pendingArgument = value;
    runtime.pendingCommand = 0x15;
}

// 0x080142F0
EC void SECTION(".text.game_state_080142F0") GameScript_EnableSaveFlag(GameStateScript & script)
{
    script.runtime->saveData[0x34C4] = 1;
}

// 0x08014304
EC void SECTION(".text.game_state_08014304") GameScript_DisableSaveFlag(GameStateScript & script)
{
    script.runtime->saveData[0x34C4] = 0;
}

// 0x0801468C
EC SECTION(".text.game_state_0801468C") u8 * GameScript_GetSoundPlayers(GameStateScript & script)
{
    return reinterpret_cast<u8 *>(&script.runtime->soundPlayers);
}

// 0x080167CC
EC u32 SECTION(".text.game_state_080167CC") GameScript_IsMusicActive(GameStateScript & script)
{
    return AudioPlayer_IsPlaying(script.runtime->musicPlayer);
}

// 0x08016D80
EC void SECTION(".text.game_state_08016D80") GameScript_ClearReturnLocation()
{
    GameStateGlobalStatus & status = gActiveGameScene->status;
    status.hasReturnLocation = 0;
    status.mapId = 0x234;
}

// 0x08014034
EC void SECTION(".text.game_state_08014034") GameScript_ApplyRow15TilePatchVariant1(GameStateScript & script)
{
    script.runtime->scene->ApplyRow15TilePatchVariant1();
}

// 0x0801404C
EC void SECTION(".text.game_state_08014034") GameScript_ApplyRow15TilePatchVariant2(GameStateScript & script)
{
    script.runtime->scene->ApplyRow15TilePatchVariant2();
}

// 0x08014064
EC void SECTION(".text.game_state_08014034") GameScript_ApplyRow3TilePatchVariant1(GameStateScript & script)
{
    script.runtime->scene->ApplyRow3TilePatchVariant1();
}

// 0x0801407C
EC void SECTION(".text.game_state_08014034") GameScript_ApplyRow3TilePatchVariant2(GameStateScript & script)
{
    script.runtime->scene->ApplyRow3TilePatchVariant2();
}

// 0x08014094
EC void SECTION(".text.game_state_08014034") GameScript_ApplyRow2TilePatchVariant1(GameStateScript & script)
{
    script.runtime->scene->ApplyRow2TilePatchVariant1();
}

// 0x080140AC
EC void SECTION(".text.game_state_08014034") GameScript_ApplyRow2TilePatchVariant2(GameStateScript & script)
{
    script.runtime->scene->ApplyRow2TilePatchVariant2();
}

// 0x080140C4
EC void SECTION(".text.game_state_08014034") GameScript_ApplyMapTilePatchAtIndex(GameStateScript & script, u32 index)
{
    script.runtime->scene->ApplyMapTilePatchAtIndex(index);
}

// 0x080140DC
EC void SECTION(".text.game_state_08014034") GameScript_ApplyMapTilePatchInColumn(GameStateScript & script, u32 index)
{
    script.runtime->scene->ApplyMapTilePatchInColumn(index);
}

// 0x080140F4
EC void SECTION(".text.game_state_08014034") GameScript_InvokeSceneAction80(GameStateScript & script)
{
    script.runtime->scene->vfunc_80();
}

// 0x08014234
EC i32 SECTION(".text.game_state_08014234") GameScript_RemoveRecordPlayerAlbum(GameStateScript & script)
{
    return script.runtime->scene->RemoveRecordPlayerAlbum();
}

// 0x0801424C
EC i32 SECTION(".text.game_state_08014234") GameScript_SetRecordPlayerAlbum(GameStateScript & script, u32 albumId)
{
    return script.runtime->scene->SetRecordPlayerAlbum(albumId);
}

// 0x080142B8
EC void SECTION(".text.game_state_080142B8") GameScript_StartMapInteraction(GameStateScript & script, u32 animation)
{
    script.runtime->scene->StartMapInteraction(animation);
}

// 0x08016BDC
EC void SECTION(".text.game_state_08016BDC") GameScript_ApplyMapTilePatchAtRow20(GameStateScript & script)
{
    script.runtime->scene->ApplyMapTilePatchAtRow20();
}

// 0x08016BF4
EC void SECTION(".text.game_state_08016BDC") GameScript_ApplyMapTilePatchAtRow23(GameStateScript & script)
{
    script.runtime->scene->ApplyMapTilePatchAtRow23();
}

// 0x080114F8
EC void SECTION(".text.game_state_080114F8") SaveProgress_ResetPrimaryFlags(GameStateHeader & header)
{
    header.flagA = 0;
    header.flagB = 1;
    header.flagC = 1;
    header.flagD = 1;
}

// 0x08011524
EC bool SECTION(".text.game_state_08011524") Selection_IsPreviousReady(GameStateSelection const & selection)
{
    return selection.previous != 0x10 && selection.delay == 0;
}

// 0x08011550
EC void SECTION(".text.game_state_08011550") Selection_ClearPrevious(GameStateSelection & selection)
{
    if (selection.previous == selection.current)
        selection.current = 0x10;
    selection.previous = 0x10;
}

// 0x08011568
EC void SECTION(".text.game_state_08011568") Selection_TickDelay(GameStateSelection & selection)
{
    if (selection.current != 0x10 && selection.previous != 0x10 && selection.delay != 0)
        selection.delay--;
}

// 0x080122A0
EC void SECTION(".text.game_state_080122A0") GameScript_StopActorMovement(GameStateScript & script, u32 actorId)
{
    AActorEntity * entity = script.runtime->scene->GetActor(actorId);
    if (entity != nullptr)
        func_080323C8(*entity);
}

// 0x080142D4
EC void SECTION(".text.game_state_080142D4") GameScript_ClearMapInteraction(GameStateScript & script)
{
    script.runtime->scene->ClearMapInteraction();
}

// 0x08014694
EC void SECTION(".text.game_state_08014694") GameScript_InvokeSceneAction150(GameStateScript & script, u32 value)
{
    script.runtime->scene->vfunc_150(value);
}

// 0x080146B0
EC void SECTION(".text.game_state_080146B0") GameScript_InvokeSceneAction154(GameStateScript & script, u32 value)
{
    script.runtime->scene->vfunc_154(value);
}

// 0x08016BA4
EC void SECTION(".text.game_state_08016BA4") GameScript_SetMapTileVariant(GameStateScript & script, u32 index)
{
    script.runtime->scene->SetMapTileVariant(index);
}

// 0x08016BC0
EC void SECTION(".text.game_state_08016BC0") GameScript_ClearMapTileVariant(GameStateScript & script, u32 index)
{
    script.runtime->scene->ClearMapTileVariant(index);
}

// 0x08016C10
EC void SECTION(".text.game_state_08016C10") GameScript_QueueMapEvent1D(GameStateScript & script)
{
    script.runtime->scene->QueueMapEvent1D();
}

// 0x08016C2C
EC void SECTION(".text.game_state_08016C2C") GameScript_CreateSpecialActorEffectSprite(GameStateScript & script)
{
    CreateSideEntityEffectSprite(script.runtime->scene->GetActor(0x5D));
}

// 0x08016C6C
EC void SECTION(".text.game_state_08016C6C") GameScript_ClearSpecialActorEffectSprite(GameStateScript & script)
{
    ClearSideEntityEffectSprite(script.runtime->scene->GetActor(0x5D));
}

// 0x08016EF0
EC void SECTION(".text.game_state_08016EF0") GameScript_InvokeSceneAction164(GameStateScript & script, u32 value)
{
    script.runtime->scene->vfunc_164(value);
}

// 0x0801410C
EC u32 SECTION(".text.game_state_0801410C") GameScript_GetPlayerProperty40(GameStateScript & script)
{
    return script.runtime->scene->GetActor(0)->vfunc_40();
}

// 0x08014214
EC void SECTION(".text.game_state_08014214") GameScript_InvokePlayerAction54(GameStateScript & script)
{
    script.runtime->scene->GetActor(0)->vfunc_54();
}

// 0x08014D5C
EC u32 SECTION(".text.game_state_08014D5C") GameScript_GetPlayerProperty78(GameStateScript & script)
{
    return script.runtime->scene->GetActor(0)->vfunc_78();
}

// 0x08014D7C
EC u32 SECTION(".text.game_state_08014D7C") GameScript_GetPlayerProperty44(GameStateScript & script)
{
    return script.runtime->scene->GetActor(0)->vfunc_44();
}

// 0x08015950
EC u32 SECTION(".text.game_state_08015950") GameScript_GetPlayerProperty84(GameStateScript & script)
{
    return script.runtime->scene->GetActor(0)->vfunc_84();
}

// 0x08015970
EC u32 SECTION(".text.game_state_08015970") GameScript_GetPlayerProperty88(GameStateScript & script)
{
    return script.runtime->scene->GetActor(0)->vfunc_88();
}

// 0x08015990
EC u32 SECTION(".text.game_state_08015990") GameScript_GetPlayerProperty8C(GameStateScript & script)
{
    return script.runtime->scene->GetActor(0)->vfunc_8C();
}

// 0x080167AC
EC u32 SECTION(".text.game_state_080167AC") GameScript_GetPlayerProperty90(GameStateScript & script)
{
    return script.runtime->scene->GetActor(0)->vfunc_90();
}

// 0x08016CAC
EC void SECTION(".text.game_state_08016CAC") GameScript_InvokePlayerActionA8(GameStateScript & script)
{
    script.runtime->scene->GetActor(0)->vfunc_A8();
}

// 0x08016CCC
EC void SECTION(".text.game_state_08016CCC") GameScript_InvokePlayerActionAC(GameStateScript & script)
{
    script.runtime->scene->GetActor(0)->vfunc_AC();
}

// 0x08016E7C
EC void SECTION(".text.game_state_08016E7C") GameScript_InvokePlayerAction6C(GameStateScript & script)
{
    script.runtime->scene->GetActor(0)->vfunc_6C();
}

// 0x08016C48
EC void SECTION(".text.game_state_08016C48") GameScript_StartSpecialActorTransition(GameStateScript & script)
{
    GameStateRuntime & runtime = *script.runtime;
    BeginSideEntityTransition(runtime.scene->GetActor(0x5D));
    runtime.pendingCommand = 0x1C;
}

// 0x08016C88
EC void SECTION(".text.game_state_08016C88") GameScript_CreateSpecialActorParticles(GameStateScript & script)
{
    GameStateRuntime & runtime = *script.runtime;
    CreateSideEntityParticleSprites(runtime.scene->GetActor(0x5D));
    runtime.pendingCommand = 0x1B;
}

// 0x0801221C
EC void SECTION(".text.game_state_0801221C") GameScript_ClearActorMap(GameStateScript & script, u32 actorId)
{
    AActorEntity * entity = script.runtime->scene->GetActor(actorId);
    if (entity != nullptr)
        entity->SetMap(0x234);
}

// 0x080120A4
EC i32 SECTION(".text.game_state_080120A4") GameScript_GetActorX(GameStateScript & script, u32 actorId)
{
    AActorEntity * entity = script.runtime->scene->GetActor(actorId);
    i32 x = 0;
    if (entity != nullptr)
        x = entity->x_q16;
    return x >> 16;
}

// 0x080120C4
EC i32 SECTION(".text.game_state_080120C4") GameScript_GetActorY(GameStateScript & script, u32 actorId)
{
    AActorEntity * entity = script.runtime->scene->GetActor(actorId);
    i32 y = 0;
    if (entity != nullptr)
        y = entity->y_q16;
    return y >> 16;
}

// 0x08012114
EC u32 SECTION(".text.game_state_08012114") GameScript_GetActorFacing(GameStateScript & script, u32 actorId)
{
    AActorEntity * entity = script.runtime->scene->GetActor(actorId);
    u32 facing;
    if (entity != nullptr)
        facing = entity->facing;
    else
        facing = 0;
    return facing;
}

// 0x08012134
EC u32 SECTION(".text.game_state_08012134") GameScript_GetActorMap(GameStateScript & script, u32 actorId)
{
    AActorEntity * entity = script.runtime->scene->GetActor(actorId);
    u32 map = 0x234;
    if (entity != nullptr)
        map = entity->location_map;
    return map;
}

// 0x08012154
EC void SECTION(".text.game_state_08012154") GameScript_SetActorStateByte(GameStateScript & script, u32 actorId, u32 value)
{
    AActorEntity * entity = script.runtime->scene->GetActor(actorId);
    if (entity != nullptr)
        entity->unk_21 = value;
}

// 0x08012174
EC void SECTION(".text.game_state_08012174") GameScript_MoveActorX(GameStateScript & script, u32 actorId, u32 target, i32 speed)
{
    AActorEntity * entity = script.runtime->scene->GetActor(actorId);
    if (entity != nullptr)
        func_08032308(*entity, target, speed);
}

// 0x0801219C
EC void SECTION(".text.game_state_0801219C") GameScript_MoveActorY(GameStateScript & script, u32 actorId, u32 target, i32 speed)
{
    AActorEntity * entity = script.runtime->scene->GetActor(actorId);
    if (entity != nullptr)
        func_0803233C(*entity, target, speed);
}

// 0x080122BC
EC void SECTION(".text.game_state_080122BC") GameScript_SetActorMovementValue(GameStateScript & script, u32 actorId, u32 value)
{
    AActorEntity * entity = script.runtime->scene->GetActor(actorId);
    if (entity != nullptr)
        func_080323E0(*entity, value);
}

// 0x080141C4
EC void SECTION(".text.game_state_080141C4") GameScript_BeginPlayerAction4C(GameStateScript & script)
{
    GameStateRuntime & runtime = *script.runtime;
    runtime.scene->GetActor(0)->vfunc_4C();
    runtime.pendingCommand = 0x19;
}

// 0x080141EC
EC void SECTION(".text.game_state_080141EC") GameScript_BeginPlayerAction50(GameStateScript & script)
{
    GameStateRuntime & runtime = *script.runtime;
    runtime.scene->GetActor(0)->vfunc_50();
    runtime.pendingCommand = 0x19;
}

// 0x08014C0C
EC void SECTION(".text.game_state_08014C0C") GameScript_ChangePlayerStaminaAndFatigue(GameStateScript & script, i32 staminaDelta, i32 fatigueDelta)
{
    script.runtime->scene->GetActor(0)->ChangeStaminaAndFatigue(staminaDelta, fatigueDelta);
}

// 0x080158F8
EC void SECTION(".text.game_state_080158F8") GameScript_BeginPlayerAction7C(GameStateScript & script)
{
    GameStateRuntime & runtime = *script.runtime;
    runtime.scene->GetActor(0)->vfunc_7C();
    runtime.pendingCommand = 0x19;
}

// 0x08016E9C
EC void SECTION(".text.game_state_08016E9C") GameScript_BeginPlayerAction70(GameStateScript & script)
{
    GameStateRuntime & runtime = *script.runtime;
    runtime.scene->GetActor(0)->vfunc_70();
    runtime.pendingCommand = 0x19;
}

// 0x0801238C
EC void SECTION(".text.game_state_0801238C") GameScript_InvokeSceneAction24(GameStateScript & script, u32 value_1, u32 value_2, u32 value_3)
{
    script.runtime->scene->vfunc_24(value_1, value_2, value_3);
}

// 0x08012B04
EC void SECTION(".text.game_state_08012B04") GameScript_LoadScript(GameStateScript & script, int scriptId, int argument)
{
    GameStateRuntime & runtime = *script.runtime;
    gActiveGameScene->engine.LoadById(scriptId, argument);
    func_080D7F3C(runtime);
}

// 0x08012AA4
EC void SECTION(".text.game_state_08012AA4") GameScript_SetIntegerTextVariable(GameStateScript & script, u32 variableIndex, i32 value)
{
    GameStateRuntime & runtime = *script.runtime;
    char formattedNumber[50];
    FormatMessageInteger(value, formattedNumber, 0);
    SetGameScriptTextVariable(*runtime.textVariables, variableIndex, formattedNumber);
}

// 0x08012ADC
EC void SECTION(".text.game_state_08012ADC") GameScript_SetPaddedIntegerTextVariable(GameStateScript & script, u32 variableIndex, i32 value, u32 minimumDigits)
{
    GameStateRuntime & runtime = *script.runtime;
    char formattedNumber[50];
    FormatMessageInteger(value, formattedNumber, minimumDigits);
    SetGameScriptTextVariable(*runtime.textVariables, variableIndex, formattedNumber);
}

// 0x08016F0C
EC void SECTION(".text.game_state_08016F0C") GameScript_InvokePlayerAction9C(GameStateScript & script, u8 value)
{
    script.runtime->scene->GetActor(0)->vfunc_9C(value);
}

// 0x08014290
EC void SECTION(".text.game_state_08014290") GameScript_ResetActorAction38(GameStateScript & script, u32 actorId)
{
    AActorEntity * entity = script.runtime->scene->GetActor(actorId);
    if (entity != nullptr)
        entity->vfunc_38(0);
}

// 0x080121C4
EC void SECTION(".text.game_state_080121C4") GameScript_WaitForActor(GameStateScript & script, u32 actorId)
{
    GameStateRuntime & runtime = *script.runtime;
    runtime.waitActor = runtime.scene->GetActor(actorId);
    if (runtime.waitActor != nullptr)
        runtime.pendingCommand = 0x16;
}

// 0x080123A4
EC void SECTION(".text.game_state_080123A4") GameScript_WaitForScene(GameStateScript & script)
{
    GameStateRuntime & runtime = *script.runtime;
    if (!runtime.scene->vfunc_28())
        runtime.pendingCommand = 0x17;
}

// 0x080126BC
EC void SECTION(".text.game_state_080126BC") GameScript_StartDialogueWithDefaultSpeed(GameStateScript & script, char const * text)
{
    GameStateRuntime & runtime = *script.runtime;
    if (runtime.dialogue.Get() != nullptr)
    {
        SetMessageWindowTextOptions(runtime.dialogue.Get(), text, 0x40, runtime.textVariables);
        runtime.pendingCommand = 0x11;
    }
}

// 0x08014198
EC bool SECTION(".text.game_state_08014198") GameScript_BeginPlayerAction60(GameStateScript & script)
{
    GameStateRuntime & runtime = *script.runtime;
    runtime.scene->GetActor(0)->vfunc_60();
    runtime.pendingCommand = 0x19;
    return true;
}

// 0x080158CC
EC void SECTION(".text.game_state_080158CC") GameScript_BeginPlayerAction80(GameStateScript & script)
{
    GameStateRuntime & runtime = *script.runtime;
    runtime.scene->GetActor(0)->vfunc_80();
    runtime.pendingCommand = 0x19;
}

// 0x08016F34
EC void SECTION(".text.game_state_08016F34") GameScript_BeginPlayerAction74(GameStateScript & script, u32 value)
{
    GameStateRuntime & runtime = *script.runtime;
    runtime.scene->GetActor(0)->vfunc_74(value);
    runtime.pendingCommand = 0x19;
}

// 0x080121EC
EC void SECTION(".text.game_state_080121EC") GameScript_SetActorAnimation(GameStateScript & script, u32 actorId, u32 animationId)
{
    AActorEntity * entity = script.runtime->scene->GetActor(actorId);
    if (entity != nullptr && entity->anim_id != animationId)
        entity->SetAnim(animationId);
}

// 0x08012274
EC void SECTION(".text.game_state_08012274") GameScript_SetActorMovementOption(GameStateScript & script, u32 actorId, u32 value, u32 enabled)
{
    AActorEntity * entity = script.runtime->scene->GetActor(actorId);
    if (entity != nullptr)
        func_08032384(*entity, value, enabled != 0);
}

// 0x08014264
EC void SECTION(".text.game_state_08014264") GameScript_InvokeActorAction38(GameStateScript & script, u32 actorId, u32 value)
{
    AActorEntity * entity = script.runtime->scene->GetActor(actorId);
    if (entity != nullptr)
        entity->vfunc_38(value);
}

// 0x080120E4
EC void SECTION(".text.game_state_080120E4") GameScript_SetActorFacing(GameStateScript & script, u32 actorId, u32 facing)
{
    AActorEntity * entity = script.runtime->scene->GetActor(actorId);
    if (entity != nullptr && entity->facing != facing)
        entity->SetAnimFacing(facing);
}

// 0x08012658
EC void SECTION(".text.game_state_08012658") GameScript_ResetDialogue(GameStateScript & script)
{
    GameStateRuntime & runtime = *script.runtime;
    if (runtime.dialogue.Get() != nullptr)
    {
        CloseMessageWindow(runtime.dialogue.Get());
        func_080D7F88(runtime);
        func_080D7F74(runtime);
        func_080D7F60(runtime);
        runtime.pendingCommand = 0xF;
    }
}

// 0x0801268C
EC void SECTION(".text.game_state_0801268C") GameScript_StartDialogue(GameStateScript & script, char const * text, u32 speed)
{
    GameStateRuntime & runtime = *script.runtime;
    if (runtime.dialogue.Get() != nullptr)
    {
        SetMessageWindowTextOptions(runtime.dialogue.Get(), text, (u16) speed, runtime.textVariables);
        runtime.pendingCommand = 0x10;
    }
}

// 0x0801589C
EC void SECTION(".text.game_state_0801589C") GameScript_BeginPlayerAction68(GameStateScript & script, u16 value)
{
    GameStateRuntime & runtime = *script.runtime;
    runtime.scene->GetActor(0)->vfunc_68(value);
    runtime.pendingCommand = 0x19;
}

// 0x08014164
EC bool SECTION(".text.game_state_08014164") GameScript_BeginPlayerAction5C(GameStateScript & script, u32 value, u8 enabled)
{
    GameStateRuntime & runtime = *script.runtime;
    runtime.scene->GetActor(0)->vfunc_5C(value, enabled);
    runtime.pendingCommand = 0x19;
    return true;
}

// 0x08015920
EC u32 SECTION(".text.game_state_08015920") GameScript_GetFarmActorProperty(GameStateScript & script, u32 actorId)
{
    GameStateRuntime & runtime = *script.runtime;
    if (actorId - 0x24 <= 6)
    {
        AActorEntity * entity = runtime.scene->GetActor(actorId);
        if (entity != nullptr)
            return IsSpriteWorkerOutOfTasks(*entity);
    }
    return 0;
}

// 0x08016EC4
EC void SECTION(".text.game_state_08016EC4") GameScript_InvokeSceneAction160(GameStateScript & script, u32 value_1, u32 value_2, u32 value_3, u32 value_4, u16 value_5)
{
    script.runtime->scene->vfunc_160(value_1, value_2, value_3, value_4, value_5);
}

// 0x08014D30
EC void SECTION(".text.game_state_08014D30") GameScript_RemoveHorse(GameStateScript & script, u32 value)
{
    GameStateRuntime & runtime = *script.runtime;
    if (value == 0)
    {
        runtime.scene->RemoveActor(0x2C);
        reinterpret_cast<Farm *>(runtime.saveData + 0x14)->RemoveHorse();
    }
}

// 0x080146CC
EC void SECTION(".text.game_state_080146CC") GameScript_BeginEggIncubation(GameStateScript & script, u32 index)
{
    GameStateRuntime & runtime = *script.runtime;
    reinterpret_cast<Coop *>(runtime.saveData + 0x410)->BeginIncubation(index);
    runtime.scene->vfunc_AC(index);
}

// 0x080115A8
EC u32 SECTION(".text.game_state_080115A8") SaveData_GetSize()
{
    return 0x34FC;
}

// 0x08011464
EC u32 SECTION(".text.game_state_08011464") SaveProgress_RaiseWordCounter(GameStateWordHeader & header, u32 value)
{
    if (value > 99)
        value = 99;
    u32 result;
    if (header.counter >= value)
        result = 0;
    else
    {
        header.counter = value;
        result = 1;
    }
    return result;
}

// 0x080114C8
EC u32 SECTION(".text.game_state_080114C8") SaveProgress_RaiseByteCounter(GameStateHeader & header, u32 value)
{
    if (value > 99)
        value = 99;
    u32 result;
    if (header.counter >= value)
        result = 0;
    else
    {
        header.counter = value;
        result = 1;
    }
    return result;
}

// 0x08012720
EC void SECTION(".text.game_state_08012720") GameScript_SetDialogueSpeakerName(GameStateScript & script, char const * speakerName)
{
    GameStateRuntime & runtime = *script.runtime;
    if (runtime.dialogue.Get() != nullptr && (i32(u32(runtime.saveData[0x2210]) << 28) < 0))
        SetMessageWindowSpeakerName(runtime.dialogue.Get(), speakerName);
}

// 0x08012760
EC void SECTION(".text.game_state_08012760") GameScript_SetDialoguePortrait(GameStateScript & script, u32 portraitId)
{
    GameStateRuntime & runtime = *script.runtime;
    if (runtime.dialogue.Get() != nullptr && (i32(u32(runtime.saveData[0x2210]) << 29) < 0))
        SetMessageWindowPortrait(runtime.dialogue.Get(), portraitId);
}

// 0x080126E4
EC void SECTION(".text.game_state_080126E4") GameScript_SetDialogueCharacterName(GameStateScript & script, u32 characterId)
{
    GameStateRuntime & runtime = *script.runtime;
    void * window = runtime.dialogue.Get();
    if (window != nullptr && (i32(u32(runtime.saveData[0x2210]) << 28) < 0))
        SetMessageWindowSpeakerName(window, (char const *) GetRosterNpcName(runtime.saveData + 0x1CD4, characterId));
}

// 0x0801223C
EC void SECTION(".text.game_state_0801223C") GameScript_OffsetActorPosition(GameStateScript & script, u32 actorId, i32 deltaX, i32 deltaY)
{
    AActorEntity * entity = script.runtime->scene->GetActor(actorId);
    if (entity != nullptr)
    {
        i32 currentX = reinterpret_cast<i16 const *>(&entity->x_q16)[1];
        i32 currentY = reinterpret_cast<i16 const *>(&entity->y_q16)[1];
        currentX += deltaX;
        currentY += deltaY;
        ShowSpriteWorkerEffect(*entity, reinterpret_cast<u8 *>(entity)[0x30], currentX, currentY);
    }
}

// 0x08016D48
EC void SECTION(".text.game_state_08016D48") GameScript_SaveReturnLocation(GameStateScript & script)
{
    GameStateRuntime & runtime = *script.runtime;
    AActorEntity * entity = runtime.scene->GetActor(0);
    GameStateGlobalStatus & status = gActiveGameScene->status;
    u16 map = entity->location_map;
    u8 * state = runtime.saveData;
    status.hasReturnLocation = 1;
    status.mapId = map;
    status.savedTime = *reinterpret_cast<u16 *>(state + 0x12);
}

// 0x08016F60
EC void SECTION(".text.game_state_08016F60") GameScript_UpdateActiveActors(GameStateScript & script)
{
    GameStateRuntime & runtime = *script.runtime;
    u32 actorId = 0x2E;
    GameStateObject * & object = runtime.scene;
    for (; actorId <= 0x45; actorId++)
    {
        GameStateActiveEntity * entity = reinterpret_cast<GameStateActiveEntity *>(object->GetActor(actorId));
        if (entity != nullptr && entity->vfunc_5C())
            entity->vfunc_7C();
    }
}

// 0x08011FE8
EC SECTION(".text.game_state_08011FE8") void GameScript_Destroy(GameStateScript & script, u32 flags)
{
    script.vtable = reinterpret_cast<u32>(vtable_unk_080E5E64);
    gActiveGameScene->engine.ClearUnk();
    delete script.runtime;
    Scene_DestroyBase(script, flags);
}

// 0x08012064
EC SECTION(".text.game_state_08012064") void GameScript_StartRuntimeOperation(GameStateScript & script, i32 id, u32 value_2, u32 value_3, u32 value_4)
{
    GameStateRuntime & runtime = *script.runtime;
    u32 mapId = runtime.scene->GetMapId();
    func_080D7F9C(&runtime, id, mapId, value_2, value_3, value_4);
}

// 0x08016CEC
EC SECTION(".text.game_state_08016CEC") void GameScript_ActivateActor(GameStateScript & script, u32 actorId)
{
    GameStateObject * & object = script.runtime->scene;
    object->CreateActor(actorId);
    AActorEntity * entity = object->GetActor(actorId);
    if (entity != nullptr && !entity->vfunc_28())
        entity->vfunc_20();
}

// 0x080167DC
EC SECTION(".text.game_state_080167DC") void GameScript_RefreshActor23(GameStateScript & script)
{
    GameStateRuntime & runtime = *script.runtime;
    ActivateRosterNamedNpc(runtime.saveData + 0x1CD4, runtime.saveData + 0x11);
    GameStateObject * & object = runtime.scene;
    object->CreateActor(0x23);
    AActorEntity * entity = object->GetActor(0x23);
    if (entity != nullptr && !entity->vfunc_28())
        entity->vfunc_20();
}

// 0x08012464
EC SECTION(".text.game_state_08012464") void GameScript_PlaySound(GameStateScript & script, i32 mode, u32 songId)
{
    GameStateAudioList & players = script.runtime->soundPlayers;
    void ** cursor = players.begin;
    void ** end = players.end;
    void * player;
    if (cursor != end)
    {
        do
        {
            if (!(u8) AudioPlayer_IsPlaying(*cursor))
            {
                player = *cursor;
                goto play;
            }
            cursor++;
        } while (cursor != end);
    }
    player = end[-1];
play:
    u16 song = songId;
    switch (mode)
    {
    case 0:
        AudioPlayer_StartSong(player, song);
        break;
    case 1:
        AudioPlayer_StartSongIfStoppedOrChanged(player, song);
        break;
    case 2:
        AudioPlayer_StartOrResumeSong(player, song);
        break;
    }
}

// 0x08016758
EC SECTION(".text.game_state_08016758") void GameScript_PlayCurrentSceneMusic(GameStateScript & script)
{
    GameStateRuntime & runtime = *script.runtime;
    u8 * player = runtime.musicPlayer;
    AudioPlayer_StartSongIfStoppedOrChanged(player, runtime.scene->GetMusicTrack());
}

extern u8 const vtable_unk_080E5D34[];

template <u8 const * Methods>
struct GameStateSavedSceneBooleanFactory
{
    GameStateSavedSceneBooleanFactory(GameStateSavedSceneFactoryOwner owner, u8 * const & saveData, u32 enabled)
    {
        bool state = enabled != 0;
        asm("" : : "l"(state) : "r1");
        u8 * data = saveData;
        vtable = Methods;
        factory = owner.Move();
        this->saveData = data;
        this->enabled = state;
    }

    void const * vtable;
    GameStateSceneFactory * factory;
    u8 * saveData;
    bool enabled;
};

// 0x08014410
EC SECTION(".text.game_state_08014410") void GameScript_QueueSceneVariant25(GameStateScript & script, u32 enabled)
{
    GameStateRuntime & runtime = *script.runtime;
    GameScriptSceneSpec spec;
    spec.variant = 0x25;
    GameStateSavedSceneFactoryOwner factory(reinterpret_cast<GameStateSceneFactory *>(new GameScriptSceneFactory(runtime.GetSaveData(), spec)));
    runtime.pendingSceneFactory = reinterpret_cast<GameStateSceneFactory *>(
        new GameStateSavedSceneBooleanFactory<vtable_unk_080E5D34>(factory, runtime.saveData, enabled));
    runtime.pendingCommand = 0x18;
}


// Owning scene pointer; the private copy constructor makes it return through memory.
struct GameStateSceneHandle
{
    struct MoveSource
    {
        MoveSource(GameStateObject ** source, GameStateObject * pointer) : source(source), pointer(pointer) {}

        GameStateObject ** source;
        GameStateObject * pointer;
    };

    explicit GameStateSceneHandle(GameStateObject * pointer) : pointer(pointer) {}
    ~GameStateSceneHandle() { delete pointer; }

    GameStateObject * Release()
    {
        GameStateObject * owned = pointer;
        MoveSource move(&pointer, owned);
        pointer = nullptr;
        return owned;
    }

private:
    GameStateSceneHandle(GameStateSceneHandle &);
    GameStateObject * pointer;
};

struct GameStateSavedHour
{
    u16 hour : 5;
    u16 minute : 6;
};

static inline void ReplaceScene(GameStateObject * & scene, GameStateObject * next)
{
    if (next != scene)
        delete scene;
    scene = next;
}

EC void SaveData_RunDayUpdate(u8 * saveData);
EC GameStateSceneHandle GameStateCreateMapObject(u8 * saveData, GameStateScript * script, bool restoreEvents);

// 0x08014AF8
EC void SECTION(".text.game_state_08014AF8") GameScript_RebuildMapScene(GameStateScript & script)
{
    GameStateRuntime & runtime = *script.runtime;
    ReplaceScene(runtime.scene, nullptr);
    SaveData_RunDayUpdate(runtime.saveData);
    GameStateObject * & scene = runtime.scene;
    ReplaceScene(scene, GameStateCreateMapObject(runtime.saveData, runtime.script, false).Release());
    runtime.scene->vfunc_138();
    GameStateActorEntity * player = runtime.scene->GetActor(0);
    if (gActiveGameScene->status.hasReturnLocation)
    {
        u32 hour = (u32) (gActiveGameScene->status.savedTime << 27) >> 27;
        u32 hoursSlept = (hour <= 5 ? 6 : 30) - hour;
        player->ChangeStaminaAndFatigue(hoursSlept * 7, -(hoursSlept * 2));
    }
}

EC u32 func_0800F344(HeldItem const * self);
EC u32 GetLivestockStatus(Livestock const * livestock) asm("method_0809B514__C9Livestock");

enum
{
    GAME_STATE_CHICKEN_ACTOR_BASE = 0x2E,
    GAME_STATE_BARN_ANIMAL_ACTOR_BASE = 0x36,
};

static inline Coop & SaveCoop(u8 * saveData) { return *reinterpret_cast<Coop *>(saveData + 0x410); }
static inline Barn & SaveBarn(u8 * saveData) { return *reinterpret_cast<Barn *>(saveData + 0x5F0); }
static inline HeldItem & SaveHeldItem(u8 * saveData) { return *reinterpret_cast<HeldItem *>(saveData + 0x1C2C); }

// Reading the scene through its slot pointer keeps &runtime.scene hoisted like the original.
static inline GameStateObject * LoadScene(GameStateObject * const * slot) { return *slot; }

static inline void RemoveChickensInStatus(GameStateRuntime & runtime, u32 status)
{
    u32 chickenCount = SaveCoop(runtime.saveData).GetCapacity();
    for (u32 index = 0; index < chickenCount; index++)
    {
        Chicken * chicken = SaveCoop(runtime.saveData).GetChicken(index);
        if (chicken != nullptr && GetLivestockStatus(chicken) == status)
        {
            LoadScene(&runtime.scene)->RemoveActor(index + GAME_STATE_CHICKEN_ACTOR_BASE);
            SaveCoop(runtime.saveData).RemoveAndRememberUnk(index);
        }
    }
}

static inline void DropHeldChickenIfRemoved(GameStateRuntime & runtime)
{
    HeldItem * heldItem = &SaveHeldItem(runtime.saveData);
    if (!func_0800F190(heldItem) && func_0800F204(heldItem) == HeldItem::KIND_3
        && SaveCoop(runtime.saveData).GetChicken(func_0800F344(heldItem)) == nullptr)
        func_0800F390(&SaveHeldItem(runtime.saveData));
}

static inline void RemoveBarnAnimalsInStatus(GameStateRuntime & runtime, u32 status)
{
    u32 barnAnimalCount = SaveBarn(runtime.saveData).GetCapacity();
    for (u32 index = 0; index < barnAnimalCount; index++)
    {
        BarnAnimal * animal = SaveBarn(runtime.saveData).GetBarnAnimal(index);
        if (animal != nullptr && GetLivestockStatus(animal) == status)
        {
            LoadScene(&runtime.scene)->RemoveActor(index + GAME_STATE_BARN_ANIMAL_ACTOR_BASE);
            SaveBarn(runtime.saveData).RemoveAndRememberUnk(index);
        }
    }
}

// 0x08015210
EC void SECTION(".text.game_state_08015210") GameScript_RemoveLivestockInState2(GameStateScript & script)
{
    GameStateRuntime & runtime = *script.runtime;
    RemoveChickensInStatus(runtime, 2);
    DropHeldChickenIfRemoved(runtime);
    RemoveBarnAnimalsInStatus(runtime, 2);
}

// 0x08015790
EC void SECTION(".text.game_state_08015790") GameScript_RemoveLivestockInState1(GameStateScript & script)
{
    GameStateRuntime & runtime = *script.runtime;
    RemoveChickensInStatus(runtime, 1);
    DropHeldChickenIfRemoved(runtime);
    RemoveBarnAnimalsInStatus(runtime, 1);
}

struct GameStateMapTilePatch
{
    u8 width;
    u8 height;
    u8 reserved[2];
    u32 pad[3];
    u32 const * tiles;
    u8 const * indices;
};

// 0x08017180
EC void SECTION(".text.game_state_08017180") GameStateMap_BlitIndexedTerrainPatch(
    u32 * tilesArg, u32 strideArg, GameStateMapTilePatch const * patchArg, u32 x, u32 y)
{
    register u32 * tiles asm("r5") = tilesArg;
    register u32 stride asm("r6") = strideArg;
    register GameStateMapTilePatch const * patch asm("r4") = patchArg;
    if (tiles == nullptr || stride == 0)
        return;
    register u8 const * indices asm("r2") = patch->indices;
    if (indices == nullptr)
        return;
    register u32 const * palette asm("r8") = patch->tiles;
    if (palette == nullptr)
        return;
    u32 w = patch->width;
    if (x + w > stride)
        return;
    register u32 * row0 asm("r1") = tiles + x;
    register u32 yOff asm("r0") = y * stride;
    asm("" : "+l"(yOff));
    tiles = row0 + yOff;
    register u32 h asm("r12") = patch->height;
    u32 row = 0;
    if (row >= h)
        return;
    register u32 byteStride asm("r9") = stride * 4;
    u8 * tp = reinterpret_cast<u8 *>(tiles);
    do
    {
        register u32 col asm("r1") = 0;
        register u32 nextRow asm("r6") = row + 1;
        if (col < w)
        {
            u32 const * pal = palette;
            u32 * dst = reinterpret_cast<u32 *>(tp);
            do
            {
                *dst++ = pal[*indices];
                indices++;
                col++;
            } while (col < w);
        }
        asm("" : "+h"(byteStride));
        tp += byteStride;
        row = nextRow;
    } while (row < h);
}

// 0x080171F8
#if defined(NONMATCHING) && NONMATCHING != 0

EC GameStateMapTilePatch const gUnk_0810692C;
EC GameStateMapTilePatch const gUnk_08106944;
EC GameStateMapTilePatch const gUnk_0810695C;
EC GameStateMapTilePatch const gUnk_08106974;
EC GameStateMapTilePatch const gUnk_0810698C;
EC GameStateMapTilePatch const gUnk_081069A4;
EC GameStateMapTilePatch const gUnk_081069BC;
EC GameStateMapTilePatch const gUnk_081069D4;
EC GameStateMapTilePatch const gUnk_081069EC;
EC GameStateMapTilePatch const gUnk_08106A04;
EC GameStateMapTilePatch const gUnk_08106A1C;
EC GameStateMapTilePatch const gUnk_08106A34;
EC GameStateMapTilePatch const gUnk_08106A4C;
EC GameStateMapTilePatch const gUnk_08106A64;

EC void SECTION(".text.game_state_080171F8") GameStateMap_BuildFarmTerrain(
    u32 * tiles, Farm * farm, u8 useAlternateMap)
{
    u32 flagCopy = useAlternateMap;
    MapData const * map = GetMapData(useAlternateMap != 0);
    u32 width = map->width;
    u32 count = width * map->height;
    u32 const * indexTable = reinterpret_cast<u32 const *>(map->terrain_info);
    u8 const * data = reinterpret_cast<u8 const *>(map->terrain_map);
    for (u32 i = 0; i < count; i++)
        tiles[i] = indexTable[data[i]];

    for (u32 row = 0; row <= 0x18; row++)
    {
        u32 top = row * 2 + 0x16;
        u32 base = 0x22;
        FieldPlot * plot = &farm->field.plots[row * Farm::FIELD_WIDTH];
        for (u32 x = 0; x <= 0x2A; x++)
        {
            u32 pos = base + top * width;
            u32 watered = plot->method_0800A07C() & 1;
            u8 * a = reinterpret_cast<u8 *>(tiles + pos);
            u8 * b = reinterpret_cast<u8 *>(tiles + pos + width);
            b[4] = (b[4] & ~1) | watered;
            b[0] = (b[0] & ~1) | watered;
            a[4] = (a[4] & ~1) | watered;
            a[0] = (a[0] & ~1) | watered;
            base += 2;
            plot++;
        }
    }

    switch (farm->farm_house.GetUpgradeLevel())
    {
    case 0:
        GameStateMap_BlitIndexedTerrainPatch(
            tiles, width, flagCopy != 0 ? &gUnk_08106944 : &gUnk_0810692C, 0x1A, 3);
        break;
    case 1:
        GameStateMap_BlitIndexedTerrainPatch(
            tiles, width, flagCopy != 0 ? &gUnk_08106974 : &gUnk_0810695C, 0x12, 3);
        break;
    case 2:
        GameStateMap_BlitIndexedTerrainPatch(
            tiles, width, flagCopy != 0 ? &gUnk_081069A4 : &gUnk_0810698C, 0x0A, 2);
        break;
    }

    switch (farm->barn.GetUpgradeLevel())
    {
    case 0:
        GameStateMap_BlitIndexedTerrainPatch(
            tiles, width, flagCopy != 0 ? &gUnk_081069D4 : &gUnk_081069BC, 0x3A, 2);
        break;
    case 1:
        GameStateMap_BlitIndexedTerrainPatch(
            tiles, width, flagCopy != 0 ? &gUnk_08106A04 : &gUnk_081069EC, 0x3A, 2);
        break;
    }

    switch (farm->coop.GetUpgradeLevel())
    {
    case 0:
        GameStateMap_BlitIndexedTerrainPatch(
            tiles, width, flagCopy != 0 ? &gUnk_08106A34 : &gUnk_08106A1C, 0x0E, 0x34);
        break;
    case 1:
        GameStateMap_BlitIndexedTerrainPatch(
            tiles, width, flagCopy != 0 ? &gUnk_08106A64 : &gUnk_08106A4C, 0x0E, 0x34);
        break;
    }
}

#else

EC void NAKED SECTION(".text.game_state_080171F8") GameStateMap_BuildFarmTerrain(
    u32 * tiles, Farm * farm, u8 useAlternateMap)
{
    asm_unified("\
        push {r4, r5, r6, r7, lr}\n\
        mov r7, sl\n\
        mov r6, sb\n\
        mov r5, r8\n\
        push {r5, r6, r7}\n\
        sub sp, #0x18\n\
        str r0, [sp, #4]\n\
        str r1, [sp, #8]\n\
        lsls r2, r2, #0x18\n\
        lsrs r2, r2, #0x18\n\
        str r2, [sp, #0xc]\n\
        rsbs r0, r2, #0\n\
        orrs r0, r2\n\
        lsrs r0, r0, #0x1f\n\
        bl GetMapData\n\
        adds r3, r0, #0\n\
        ldrh r0, [r3, #0x20]\n\
        mov sb, r0\n\
        ldrh r0, [r3, #0x22]\n\
        movs r2, #0\n\
        mov r4, sb\n\
        muls r4, r0, r4\n\
        cmp r2, r4\n\
        bhs .L08017242\n\
        ldr r5, [sp, #4]\n\
        .L0801722C:\n\
        ldr r0, [r3, #0x1c]\n\
        adds r0, r0, r2\n\
        ldrb r0, [r0]\n\
        ldr r1, [r3, #0x18]\n\
        lsls r0, r0, #2\n\
        adds r0, r0, r1\n\
        ldr r0, [r0]\n\
        stm r5!, {r0}\n\
        adds r2, #1\n\
        cmp r2, r4\n\
        blo .L0801722C\n\
        .L08017242:\n\
        movs r1, #0\n\
        ldr r0, .L080172D8 @ =0x000009C8\n\
        ldr r2, [sp, #8]\n\
        adds r0, r2, r0\n\
        str r0, [sp, #0x10]\n\
        movs r2, #2\n\
        rsbs r2, r2, #0\n\
        mov r8, r2\n\
        .L08017252:\n\
        lsls r0, r1, #1\n\
        adds r0, #0x16\n\
        mov sl, r0\n\
        movs r7, #0\n\
        adds r0, r1, #1\n\
        str r0, [sp, #0x14]\n\
        movs r6, #0x22\n\
        movs r0, #0xac\n\
        muls r0, r1, r0\n\
        ldr r1, [sp, #0x10]\n\
        adds r5, r0, r1\n\
        .L08017268:\n\
        mov r2, sb\n\
        mov r4, sl\n\
        muls r4, r2, r4\n\
        adds r4, r6, r4\n\
        adds r0, r5, #0\n\
        bl method_0800A07C__C9FieldPlot\n\
        lsls r3, r4, #2\n\
        ldr r1, [sp, #4]\n\
        adds r3, r3, r1\n\
        add r4, sb\n\
        lsls r4, r4, #2\n\
        adds r4, r4, r1\n\
        movs r2, #1\n\
        ands r2, r0\n\
        ldrb r1, [r4, #4]\n\
        mov r0, r8\n\
        ands r0, r1\n\
        orrs r0, r2\n\
        strb r0, [r4, #4]\n\
        ldrb r1, [r4]\n\
        mov r0, r8\n\
        ands r0, r1\n\
        orrs r0, r2\n\
        strb r0, [r4]\n\
        ldrb r1, [r3, #4]\n\
        mov r0, r8\n\
        ands r0, r1\n\
        orrs r0, r2\n\
        strb r0, [r3, #4]\n\
        ldrb r1, [r3]\n\
        mov r0, r8\n\
        ands r0, r1\n\
        orrs r0, r2\n\
        strb r0, [r3]\n\
        adds r6, #2\n\
        adds r5, #4\n\
        adds r7, #1\n\
        cmp r7, #0x2a\n\
        bls .L08017268\n\
        ldr r1, [sp, #0x14]\n\
        cmp r1, #0x18\n\
        bls .L08017252\n\
        ldr r2, [sp, #8]\n\
        movs r1, #0xf0\n\
        lsls r1, r1, #1\n\
        adds r0, r2, r1\n\
        bl GetUpgradeLevel__C9FarmHouse\n\
        cmp r0, #1\n\
        beq .L08017300\n\
        cmp r0, #1\n\
        blo .L080172DC\n\
        cmp r0, #2\n\
        beq .L08017324\n\
        b .L0801733A\n\
        .align 2, 0\n\
        .L080172D8: .4byte 0x000009C8\n\
        .L080172DC:\n\
        ldr r2, .L080172F8 @ =gUnk_0810692C\n\
        ldr r0, [sp, #0xc]\n\
        cmp r0, #0\n\
        beq .L080172E6\n\
        ldr r2, .L080172FC @ =gUnk_08106944\n\
        .L080172E6:\n\
        movs r0, #3\n\
        str r0, [sp]\n\
        ldr r0, [sp, #4]\n\
        mov r1, sb\n\
        movs r3, #0x1a\n\
        bl GameStateMap_BlitIndexedTerrainPatch\n\
        b .L0801733A\n\
        .align 2, 0\n\
        .L080172F8: .4byte gUnk_0810692C\n\
        .L080172FC: .4byte gUnk_08106944\n\
        .L08017300:\n\
        ldr r2, .L0801731C @ =gUnk_0810695C\n\
        ldr r1, [sp, #0xc]\n\
        cmp r1, #0\n\
        beq .L0801730A\n\
        ldr r2, .L08017320 @ =gUnk_08106974\n\
        .L0801730A:\n\
        movs r0, #3\n\
        str r0, [sp]\n\
        ldr r0, [sp, #4]\n\
        mov r1, sb\n\
        movs r3, #0x12\n\
        bl GameStateMap_BlitIndexedTerrainPatch\n\
        b .L0801733A\n\
        .align 2, 0\n\
        .L0801731C: .4byte gUnk_0810695C\n\
        .L08017320: .4byte gUnk_08106974\n\
        .L08017324:\n\
        ldr r2, .L08017350 @ =gUnk_0810698C\n\
        ldr r1, [sp, #0xc]\n\
        cmp r1, #0\n\
        beq .L0801732E\n\
        ldr r2, .L08017354 @ =gUnk_081069A4\n\
        .L0801732E:\n\
        str r0, [sp]\n\
        ldr r0, [sp, #4]\n\
        mov r1, sb\n\
        movs r3, #0xa\n\
        bl GameStateMap_BlitIndexedTerrainPatch\n\
        .L0801733A:\n\
        ldr r2, [sp, #8]\n\
        ldr r1, .L08017358 @ =0x000005DC\n\
        adds r0, r2, r1\n\
        bl GetUpgradeLevel__C4Barn\n\
        cmp r0, #0\n\
        beq .L0801735C\n\
        cmp r0, #1\n\
        beq .L08017380\n\
        b .L08017398\n\
        .align 2, 0\n\
        .L08017350: .4byte gUnk_0810698C\n\
        .L08017354: .4byte gUnk_081069A4\n\
        .L08017358: .4byte 0x000005DC\n\
        .L0801735C:\n\
        ldr r2, .L08017378 @ =gUnk_081069BC\n\
        ldr r0, [sp, #0xc]\n\
        cmp r0, #0\n\
        beq .L08017366\n\
        ldr r2, .L0801737C @ =gUnk_081069D4\n\
        .L08017366:\n\
        movs r0, #2\n\
        str r0, [sp]\n\
        ldr r0, [sp, #4]\n\
        mov r1, sb\n\
        movs r3, #0x3a\n\
        bl GameStateMap_BlitIndexedTerrainPatch\n\
        b .L08017398\n\
        .align 2, 0\n\
        .L08017378: .4byte gUnk_081069BC\n\
        .L0801737C: .4byte gUnk_081069D4\n\
        .L08017380:\n\
        ldr r2, .L080173B0 @ =gUnk_081069EC\n\
        ldr r1, [sp, #0xc]\n\
        cmp r1, #0\n\
        beq .L0801738A\n\
        ldr r2, .L080173B4 @ =gUnk_08106A04\n\
        .L0801738A:\n\
        movs r0, #2\n\
        str r0, [sp]\n\
        ldr r0, [sp, #4]\n\
        mov r1, sb\n\
        movs r3, #0x3a\n\
        bl GameStateMap_BlitIndexedTerrainPatch\n\
        .L08017398:\n\
        ldr r2, [sp, #8]\n\
        movs r1, #0xff\n\
        lsls r1, r1, #2\n\
        adds r0, r2, r1\n\
        bl GetUpgradeLevel__C4Coop\n\
        cmp r0, #0\n\
        beq .L080173B8\n\
        cmp r0, #1\n\
        beq .L080173DC\n\
        b .L080173F4\n\
        .align 2, 0\n\
        .L080173B0: .4byte gUnk_081069EC\n\
        .L080173B4: .4byte gUnk_08106A04\n\
        .L080173B8:\n\
        ldr r2, .L080173D4 @ =gUnk_08106A1C\n\
        ldr r0, [sp, #0xc]\n\
        cmp r0, #0\n\
        beq .L080173C2\n\
        ldr r2, .L080173D8 @ =gUnk_08106A34\n\
        .L080173C2:\n\
        movs r0, #0x34\n\
        str r0, [sp]\n\
        ldr r0, [sp, #4]\n\
        mov r1, sb\n\
        movs r3, #0xe\n\
        bl GameStateMap_BlitIndexedTerrainPatch\n\
        b .L080173F4\n\
        .align 2, 0\n\
        .L080173D4: .4byte gUnk_08106A1C\n\
        .L080173D8: .4byte gUnk_08106A34\n\
        .L080173DC:\n\
        ldr r2, .L08017404 @ =gUnk_08106A4C\n\
        ldr r1, [sp, #0xc]\n\
        cmp r1, #0\n\
        beq .L080173E6\n\
        ldr r2, .L08017408 @ =gUnk_08106A64\n\
        .L080173E6:\n\
        movs r0, #0x34\n\
        str r0, [sp]\n\
        ldr r0, [sp, #4]\n\
        mov r1, sb\n\
        movs r3, #0xe\n\
        bl GameStateMap_BlitIndexedTerrainPatch\n\
        .L080173F4:\n\
        add sp, #0x18\n\
        pop {r3, r4, r5}\n\
        mov r8, r3\n\
        mov sb, r4\n\
        mov sl, r5\n\
        pop {r4, r5, r6, r7}\n\
        pop {r0}\n\
        bx r0\n\
        .align 2, 0\n\
        .L08017404: .4byte gUnk_08106A4C\n\
        .L08017408: .4byte gUnk_08106A64");
}

#endif

// 0x0801297C
EC void SECTION(".text.game_state_0801297C") GameScript_StartDisplayFade(
    GameStateScript & script, u32 fadeKind, i32 speed, u8 direction, bool activateScene)
{
    u8 activateFlag = activateScene;
    GameStateRuntime & runtime = *script.runtime;
    u32 blendMode;
    u32 mosaic;
    switch (fadeKind)
    {
    case 0:
        blendMode = 2;
        mosaic = 0;
        break;
    case 1:
        blendMode = 1;
        mosaic = 0;
        break;
    case 2:
        blendMode = 2;
        mosaic = 1;
        break;
    case 3:
        blendMode = 1;
        mosaic = 1;
        break;
    case 4:
        blendMode = 0;
        mosaic = 1;
        break;
    default:
        return;
    }
    i16 step;
    switch (speed)
    {
    case 0:
        step = 0x1112;
        break;
    case 1:
        step = 0x889;
        break;
    case 2:
        step = 0x444;
        break;
    default:
        return;
    }
    if (direction != 0)
    {
        DisplayFade_StartOut(runtime.displayFade, step, blendMode, mosaic);
        runtime.pendingCommand = 0x12;
        runtime.fadeState = 0;
        runtime.fadeTarget = blendMode == 2 ? 1 : 0;
        return;
    }
    if (activateFlag != 0)
        runtime.scene->vfunc_B8();
    DisplayFade_StartIn(runtime.displayFade, step, blendMode, mosaic);
    runtime.pendingCommand = 0x13;
    runtime.fadeState = direction;
    runtime.fadeTarget = blendMode == 2 ? 1 : 0;
    register u16 ctrl asm("r0") = runtime.displayControl;
    register u32 newCtrl asm("r0") = ctrl | 0xE00;
    runtime.displayControl = newCtrl;
    u16 * reg;
    register u16 value asm("r1");
    register u32 bits asm("r2");
    if (blendMode == 1)
    {
        reg = &runtime.displayRegisters[0x27];
        value = *reg;
        bits = 0x80;
    }
    else
    {
        reg = &runtime.displayRegisters[0x27];
        value = *reg;
        bits = 0xC0;
    }
    *reg = value | bits;
}

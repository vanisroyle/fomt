#include "actor.hh"
#include "dma_queue.hh"
#include "key_repeat.hh"
#include "scene.hh"
#include "script_engine.hh"
#include <stdlib.h>

#if defined(NONMATCHING) && NONMATCHING != 0

struct G1NpcSchedule;
struct Farmer;

struct ScriptActor;

struct ScriptActorMethods
{
    void * unused[8];
    void (*refresh)(ScriptActor *);
};

struct ScriptActor
{
    STRUCT_PAD(0x00, 0x14);
    ScriptActorMethods const * methods;
};

struct ScriptActorCollection;

struct ScriptActorCollectionMethods
{
    void * unused[16];
    ScriptActor * (*findActor)(ScriptActorCollection *, i32);
};

struct ScriptActorCollection
{
    ScriptActorCollectionMethods const * methods;
};

struct ScriptActorRuntime
{
    STRUCT_PAD(0x00, 0x8C);
    u8 * saveData;
    STRUCT_PAD(0x90, 0xA8);
    ScriptActorCollection * actors;
};

EC void SetActorLocation(ScriptActor *, ActorLocation const &) asm("SetLocation__12AActorEntityRC13ActorLocation");
EC void SetEntityLocation(ScriptActor *, u32, i32, i32) asm("SetLocation__7AEntityUiii");
EC void AdvanceNpcScheduleDailyCounter(G1NpcSchedule *);
EC bool RecordHighestMineFloor(Farmer &, u32) asm("func_0800EECC");

EC void MoveScriptActorAndUpdateFarmState(ScriptActorRuntime *, i32, u32, i32, i32, u8)
    asm("func_080D7F9C") SECTION(".text.linkonce.before_npc_wrappers.080D7F9C");

EC void MoveScriptActorAndUpdateFarmState(ScriptActorRuntime * runtime, i32 actorId, u32 map, i32 x, i32 y, u8 facing)
{
    ScriptActor * actor = runtime->actors->methods->findActor(runtime->actors, actorId);
    if (actor)
    {
        Location location(map, x, y);
        if (actorId <= 0x49)
            SetActorLocation(actor, ActorLocation(location, facing));
        else
            SetEntityLocation(actor, location.GetMap(), location.GetX(), location.GetY());
        actor->methods->refresh(actor);
    }

    if (actorId != 0)
        return;
    if (map == 0x19)
        AdvanceNpcScheduleDailyCounter(reinterpret_cast<G1NpcSchedule *>(runtime->saveData + 0x1CD4));
    u32 mineFloor = 0;
    if (map - 0x35 <= 0xFE)
        mineFloor = map - 0x34;
    else if (map - 0x135 <= 0xFE)
        mineFloor = map - 0x134;
    if (mineFloor != 0)
        RecordHighestMineFloor(*reinterpret_cast<Farmer *>(runtime->saveData + 0x1BD8), mineFloor);
}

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

struct ScriptEntrySceneSpec
{
    u32 variant;
    u32 location;
    u32 extraArguments;
};

EC void * __builtin_new(size_t);
EC AScene * GameScript_InitializeWithSceneSpec(void *, u8 *, ScriptEntrySceneSpec const *);

inline void * operator new(size_t, SmartPtr<AScene> * address) { return address; }

EC SmartPtr<AScene> * CreateScriptSceneFromEntryMode(SmartPtr<AScene> *, ScriptEntrySceneFactory const *)
    asm("func_080DB238") SECTION(".text.linkonce.before_npc_wrappers.080DB238");

EC SmartPtr<AScene> * CreateScriptSceneFromEntryMode(SmartPtr<AScene> * result, ScriptEntrySceneFactory const * factory)
{
    ScriptEntrySceneSpec spec;
    spec.variant = 42;
    spec.location = 0;
    spec.extraArguments = 0;
    switch (factory->mode)
    {
    case ScriptEntrySceneFactory::LoadSavedScene:
        spec.variant = 1;
        break;
    case ScriptEntrySceneFactory::LoadAlternateScene:
        spec.variant = 5;
        break;
    case ScriptEntrySceneFactory::LoadPackedLocation:
        spec.location = factory->map;
        if (factory->map != 0)
        {
            spec.location |= (factory->packedPosition & 0x3FF) << 8;
            u32 lowArguments = (factory->packedPosition >> 10) | ((factory->packedArguments & 0x3FF) << 6);
            spec.extraArguments = lowArguments | (u32(u16(factory->packedArguments >> 10)) << 16);
        }
        break;
    }
    SmartPtr<AScene> scene(GameScript_InitializeWithSceneSpec(__builtin_new(8), factory->saveData, &spec));
    new (result) SmartPtr<AScene>(scene);
    return result;
}

struct HardwareContext;
struct DisplayFade;
struct AudioPlayer;
struct MessageWindow;
struct MapSceneRuntime;

struct ScriptSceneDrawContext
{
    DmaTransferQueue * dma;
    u16 * display;
    void * sprites;
    void * frameTasks;
};

struct MapSceneRuntimeMethods
{
    void * reserved[2];
    void (*destroy)(MapSceneRuntime *, u32);
    void (*update)(MapSceneRuntime *, void * const *);
    void (*draw)(MapSceneRuntime *, ScriptSceneDrawContext const *);
    void * itemsBeforeReady[5];
    bool (*finished)(MapSceneRuntime *);
    void * itemsBeforeFindActor[5];
    ScriptActor * (*findActor)(MapSceneRuntime *, i32);
};

struct MapSceneRuntime
{
    MapSceneRuntimeMethods const * methods;
};

struct ScriptSceneAudioQueue
{
    AudioPlayer ** begin;
    AudioPlayer ** end;
    u32 allocationState;
    AudioPlayer ** capacityEnd;
};

struct ScriptSceneFrameState
{
    enum Wait
    {
        RunScript, ExitFade, OpenMessage, CloseMessage, FinishMessage, HideScene,
        FinishFade, ChooseMessage, Delay, ActorMotion, MapSceneFinish, ActorAnimation
    };

    void const * methods;
    u32 hardware[2];
    u32 scriptStorage[sizeof(AScriptEngine) / sizeof(u32)];
    AUnk_0800080C * nextScene;
    u32 scriptSlot;
    Wait wait;
    MapSceneRuntime * mapScene;
    MessageWindow * message;
    DisplayFade * fade;
    AudioPlayer * musicPlayerStorage;
    AudioPlayer * soundPlayerStorage[4];
    ScriptSceneAudioQueue soundPlayers;
    u16 delay;
    u16 reserved39A;
    ScriptActor * movingActor;
    u8 fillBackdrop;
    u8 useBlackBackdrop;

    AScriptEngine & Script() { return *reinterpret_cast<AScriptEngine *>(scriptStorage); }
    AudioPlayer * SoundPlayer(u32 index) { return reinterpret_cast<AudioPlayer *>(&soundPlayerStorage[index]); }
};

typedef char ScriptSceneFrameLayout[offsetof(ScriptSceneFrameState, wait) == 0x364 ? 1 : -1];
typedef char ScriptSceneAudioLayout[offsetof(ScriptSceneFrameState, soundPlayers) == 0x388 ? 1 : -1];

EC u16 const gScriptSceneScriptIds[];
EC void const * const gEventScripts[] asm("gUnk_080F89D4");
EC void HardwareContext_ForceBlank(HardwareContext *);
EC u16 * HardwareContext_GetDisplayRegisters(HardwareContext *);
EC DmaTransferQueue * HardwareContext_GetDmaQueue(HardwareContext *);
EC void * HardwareContext_GetOamBuffer(HardwareContext *);
EC void * HardwareContext_GetFrameTasks(HardwareContext *);
EC void * HardwareContext_GetVBlankTasks(HardwareContext *);
EC KeyRepeatState * HardwareContext_GetState(HardwareContext *);
EC void HardwareContext_UpdateKeys(HardwareContext *);
EC void HardwareContext_CommitFrame(HardwareContext *);
EC KeyRepeatState * KeyRepeat_InitializeWithHeldKeys(KeyRepeatState *, u32);
EC void InitializeMapSceneOwner(MapSceneRuntime **);
EC DisplayFade * DisplayFade_Initialize(void *, u16 *);
EC void DisplayFade_Destroy(DisplayFade *, u32);
EC void DisplayFade_StartOut(DisplayFade *, i16, u32, u32);
EC i16 DisplayFade_GetSpeed(DisplayFade *);
EC bool DisplayFade_Update(DisplayFade *);
EC i32 GetMessageWindowPhase(MessageWindow *);
EC u32 GetMessageWindowSelection(MessageWindow *);
EC void DestroyMessageWindow(MessageWindow *, u32);
EC u32 UpdateMessageWindow(MessageWindow *, u32, u32, u32, u32, u32, u32);
EC bool HasScriptActorFinishedMoving(ScriptActor *) asm("func_08032370");
EC DmaCommand * DmaCommand_InitializeFill(DmaCommand *, u32, void *, u32);
EC void * RetryAllocationWithFailureHandler(size_t);

static inline void * AllocateScriptSceneList(size_t bytes)
{
    void * memory = malloc(bytes);
    return memory ? memory : RetryAllocationWithFailureHandler(bytes);
}

static inline void RegisterSoundPlayer(ScriptSceneAudioQueue & list, AudioPlayer * player)
{
    if (list.end == list.capacityEnd)
    {
        size_t used = list.end - list.begin;
        size_t capacity = used ? used * 2 : 1;
        AudioPlayer ** replacement = static_cast<AudioPlayer **>(AllocateScriptSceneList(capacity * sizeof(AudioPlayer *)));
        if (used)
            memmove(replacement, list.begin, used * sizeof(AudioPlayer *));
        free(list.begin);
        list.begin = replacement;
        list.end = replacement + used;
        list.capacityEnd = replacement + capacity;
    }
    *list.end++ = player;
}

static inline void QueueScriptSceneBackground(DmaTransferQueue & queue, bool black)
{
    if (queue.end == queue.capacity_end)
    {
        size_t used = queue.end - queue.begin;
        size_t capacity = used ? used * 2 : 1;
        DmaCommand * replacement = static_cast<DmaCommand *>(AllocateScriptSceneList(capacity * sizeof(DmaCommand)));
        if (used)
            memmove(replacement, queue.begin, used * sizeof(DmaCommand));
        free(queue.begin);
        queue.begin = replacement;
        queue.end = replacement + used;
        queue.capacity_end = replacement + capacity;
    }
    DmaCommand_InitializeFill(queue.end++, black ? 0 : 0xFFFF, reinterpret_cast<void *>(0x05000000), 2);
}

EC AUnk_0800080C ** RunMapScriptScene(AUnk_0800080C **, ScriptSceneFrameState *)
    asm("func_080E0094") SECTION(".text.linkonce.after_npc_wrappers.080E0094");

EC AUnk_0800080C ** RunMapScriptScene(AUnk_0800080C ** result, ScriptSceneFrameState * scene)
{
    HardwareContext * hardware = reinterpret_cast<HardwareContext *>(scene->hardware);
    HardwareContext_ForceBlank(hardware);
    u16 * display = HardwareContext_GetDisplayRegisters(hardware);
    display[0] = 0x1040;
    display[0x50 / 2] = 0x3F;
    for (u32 index = 0; index < ARRAY_COUNT(scene->soundPlayerStorage); ++index)
        RegisterSoundPlayer(scene->soundPlayers, scene->SoundPlayer(index));
    scene->Script().Load(gEventScripts[gScriptSceneScriptIds[scene->scriptSlot]]);
    scene->wait = ScriptSceneFrameState::RunScript;

    MapSceneRuntime * mapScene;
    InitializeMapSceneOwner(&mapScene);
    if (scene->mapScene && scene->mapScene != mapScene)
        scene->mapScene->methods->destroy(scene->mapScene, 3);
    scene->mapScene = mapScene;

    DisplayFade * fade = DisplayFade_Initialize(__builtin_new(4), display);
    if (scene->fade && scene->fade != fade)
        DisplayFade_Destroy(scene->fade, 3);
    scene->fade = fade;

    enum MessagePhase { Hidden = 0, Opening, Closing, Idle, Choosing = 6 };
    enum { StartButton = 8 };
    for (;;)
    {
        HardwareContext_UpdateKeys(hardware);
        fade = scene->fade;
        KeyRepeatState * keys = HardwareContext_GetState(hardware);
        if (scene->wait != ScriptSceneFrameState::ExitFade && (keys->repeated_keys & StartButton) && DisplayFade_GetSpeed(fade) == 0)
        {
            i32 phase = scene->message ? GetMessageWindowPhase(scene->message) : Hidden;
            if (phase != Opening && phase != Closing)
            {
                DisplayFade_StartOut(fade, 0x889, 1, 1);
                scene->wait = ScriptSceneFrameState::ExitFade;
            }
        }
        if (scene->message)
        {
            KeyRepeatState messageKeys;
            KeyRepeat_InitializeWithHeldKeys(&messageKeys, keys->repeated_keys & ~StartButton);
            void * sprites = HardwareContext_GetOamBuffer(hardware);
            void * frameTasks = HardwareContext_GetFrameTasks(hardware);
            void * vblankTasks = HardwareContext_GetVBlankTasks(hardware);
            UpdateMessageWindow(scene->message, reinterpret_cast<u32>(&messageKeys),
                reinterpret_cast<u32>(sprites), reinterpret_cast<u32>(display),
                reinterpret_cast<u32>(frameTasks), reinterpret_cast<u32>(vblankTasks),
                reinterpret_cast<u32>(scene->SoundPlayer(2)));
        }

        bool finish = false;
        bool updateMap = true;
        switch (scene->wait)
        {
        case ScriptSceneFrameState::RunScript:
            updateMap = false;
            finish = scene->Script().method_0803EFD8() == 0;
            break;
        case ScriptSceneFrameState::ExitFade:
            updateMap = false;
            finish = DisplayFade_GetSpeed(fade) == 0;
            break;
        case ScriptSceneFrameState::OpenMessage:
        case ScriptSceneFrameState::FinishMessage:
            updateMap = false;
            if (GetMessageWindowPhase(scene->message) == Idle)
                scene->wait = ScriptSceneFrameState::RunScript;
            break;
        case ScriptSceneFrameState::CloseMessage:
            updateMap = false;
            if (GetMessageWindowPhase(scene->message) == Hidden)
            {
                DestroyMessageWindow(scene->message, 3);
                scene->message = nullptr;
                scene->wait = ScriptSceneFrameState::RunScript;
            }
            break;
        case ScriptSceneFrameState::ChooseMessage:
            updateMap = false;
            if (GetMessageWindowPhase(scene->message) != Choosing)
            {
                scene->Script().stack.Push(GetMessageWindowSelection(scene->message));
                scene->wait = ScriptSceneFrameState::RunScript;
            }
            break;
        case ScriptSceneFrameState::HideScene:
            if (DisplayFade_GetSpeed(fade) == 0)
            {
                scene->fillBackdrop = 1;
                display[0] &= 0xF0FF;
                display[0x50 / 2] &= 0xFF3F;
                display[0x4C / 2] = 0;
                scene->wait = ScriptSceneFrameState::RunScript;
            }
            break;
        case ScriptSceneFrameState::FinishFade:
            if (DisplayFade_GetSpeed(fade) == 0)
                scene->wait = ScriptSceneFrameState::RunScript;
            break;
        case ScriptSceneFrameState::Delay:
            if (--scene->delay == 0)
                scene->wait = ScriptSceneFrameState::RunScript;
            break;
        case ScriptSceneFrameState::ActorMotion:
            if (HasScriptActorFinishedMoving(scene->movingActor))
            {
                scene->movingActor = nullptr;
                scene->wait = ScriptSceneFrameState::RunScript;
            }
            break;
        case ScriptSceneFrameState::MapSceneFinish:
            if (mapScene->methods->finished(mapScene))
                scene->wait = ScriptSceneFrameState::RunScript;
            break;
        case ScriptSceneFrameState::ActorAnimation:
        {
            ScriptActor * actor = mapScene->methods->findActor(mapScene, 0x5E);
            typedef bool (*IsPlaying)(ScriptActor *);
            IsPlaying const * methods = reinterpret_cast<IsPlaying const *>(actor->methods);
            if (!methods[0x3C / sizeof(IsPlaying)](actor))
                scene->wait = ScriptSceneFrameState::RunScript;
            break;
        }
        default:
            break;
        }

        if (finish)
        {
            *result = scene->nextScene;
            scene->nextScene = nullptr;
            return result;
        }
        mapScene = scene->mapScene;
        if (updateMap)
        {
            void * frameInput = keys;
            mapScene->methods->update(mapScene, &frameInput);
        }
        DmaTransferQueue * dma = HardwareContext_GetDmaQueue(hardware);
        if (scene->fillBackdrop)
            QueueScriptSceneBackground(*dma, scene->useBlackBackdrop);
        else
        {
            ScriptSceneDrawContext draw;
            draw.dma = dma;
            draw.display = display;
            draw.sprites = HardwareContext_GetOamBuffer(hardware);
            draw.frameTasks = HardwareContext_GetFrameTasks(hardware);
            mapScene->methods->draw(mapScene, &draw);
        }
        DisplayFade_Update(scene->fade);
        HardwareContext_CommitFrame(hardware);
    }
}

#endif

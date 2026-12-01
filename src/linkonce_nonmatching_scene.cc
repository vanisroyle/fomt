#include "actor.hh"
#include "dma_queue.hh"
#include "entity_actor.hh"
#include "farmer.hh"
#include "field.hh"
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
    void * beforeIconMethods[6];
    bool (*isIconAnimationPlaying)(ScriptActor *);
    void (*setIconEffect)(ScriptActor *, u32);
    void (*showIcon)(ScriptActor *, u16, bool);
    void (*startIconAnimation)(ScriptActor *);
    void (*finishIconAnimation)(ScriptActor *);
};

typedef char ScriptActorIconSlot[offsetof(ScriptActorMethods, showIcon) == 0x44 ? 1 : -1];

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
struct MusicPlayer;
struct AudioPlayer
{
    MusicPlayer * player;
};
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
    u32 (*getMapId)(MapSceneRuntime const *);
    void * itemsBeforePanCamera[3];
    void (*panCamera)(MapSceneRuntime *, i32, i32, u32);
    bool (*cameraIdle)(MapSceneRuntime *);
    void * itemsBeforeFindActor[5];
    ScriptActor * (*findActor)(MapSceneRuntime *, i32);
    void * itemsBeforeTileAnimation[15];
    void (*startTileAnimationDelay)(MapSceneRuntime *);
    void * itemsBeforeMapPatches[6];
    void (*applyTilePatch)(MapSceneRuntime *, u32);
    void (*applyColumnPatch)(MapSceneRuntime *, u32);
    void * fixedMapPatches[2];
    void (*applyDoorPatch)(MapSceneRuntime *, u32);
    void (*reloadAtLocation)(MapSceneRuntime *, Location const *);
    void (*setFieldPlot)(MapSceneRuntime *, i32, i32, FieldPlot const &);
    void (*queueTileEffect)(MapSceneRuntime *, i32, i32, u32);
};

typedef char MapSceneCameraSlot[offsetof(MapSceneRuntimeMethods, panCamera) == 0x24 ? 1 : -1];
typedef char MapSceneActorSlot[offsetof(MapSceneRuntimeMethods, findActor) == 0x40 ? 1 : -1];
typedef char MapSceneTileEffectSlot[offsetof(MapSceneRuntimeMethods, queueTileEffect) == 0xB8 ? 1 : -1];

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
        FinishFade, ChooseMessage, Delay, ActorMotion, CameraMotion, ActorAnimation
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
    AudioPlayer music;
    AudioPlayer soundChannels[4];
    ScriptSceneAudioQueue soundPlayers;
    u16 delay;
    u16 reserved39A;
    ScriptActor * movingActor;
    u8 fillBackdrop;
    u8 useBlackBackdrop;

    AScriptEngine & Script() { return *reinterpret_cast<AScriptEngine *>(scriptStorage); }
    AudioPlayer * SoundPlayer(u32 index) { return &soundChannels[index]; }
};

typedef char ScriptSceneFrameLayout[offsetof(ScriptSceneFrameState, wait) == 0x364 ? 1 : -1];
typedef char ScriptSceneAudioLayout[offsetof(ScriptSceneFrameState, soundPlayers) == 0x388 ? 1 : -1];
typedef char ScriptSceneEngineLayout[offsetof(ScriptSceneFrameState, scriptStorage) == 0xC ? 1 : -1];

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
EC void DisplayFade_StartIn(DisplayFade *, i16, u32, u32);
EC i16 DisplayFade_GetSpeed(DisplayFade *);
EC bool DisplayFade_Update(DisplayFade *);
EC i32 GetMessageWindowPhase(MessageWindow *);
EC u32 GetMessageWindowSelection(MessageWindow *);
EC void DestroyMessageWindow(MessageWindow *, u32);
EC u32 UpdateMessageWindow(MessageWindow *, u32, u32, u32, u32, u32, u32);
EC bool HasScriptActorFinishedMoving(ScriptActor *) asm("func_08032370");
EC DmaCommand * DmaCommand_InitializeFill(DmaCommand *, u32, void *, u32);
EC void * RetryAllocationWithFailureHandler(size_t);

struct TilePool { void * state; };
struct ResourcePool { void * state; };
EC void TilePool_Initialize(TilePool *);
EC void TilePool_Destroy(TilePool *, u32);
EC ResourcePool * ResourcePool_Initialize(ResourcePool *);
EC void ResourcePool_Destroy(ResourcePool *, u32);
EC MessageWindow * CreateMessageWindow(MessageWindow *, u32, u32, u32, u32, void *, void *);
EC void OpenMessageWindow(MessageWindow *);
EC void CloseMessageWindow(MessageWindow *);
EC void SetMessageWindowTextSpeed(MessageWindow *, char const *, u16);
EC void ConfigureMessageWindowChoices(MessageWindow *, char const *, char const *, char const *,
    char const *, char const *, char const *, void const *);
EC void ConfigureMessageWindowPromptChoices(MessageWindow *, char const *, char const *,
    char const *, char const *, char const *, void const *);
EC void AudioPlayer_StartSong(AudioPlayer *, u16);
EC void AudioPlayer_StartSongIfStoppedOrChanged(AudioPlayer *, u16);
EC void AudioPlayer_StartOrResumeSong(AudioPlayer *, u16);
EC bool AudioPlayer_IsPlaying(AudioPlayer *);
EC void AudioPlayer_Stop(AudioPlayer *);
EC void Audio_StopAllPlayers();

EC void MoveActorHorizontally(AActorEntity &, u32, i32) asm("func_08032308");
EC void MoveActorVertically(AActorEntity &, u32, i32) asm("func_0803233C");
EC void ShowActorOverlay(AActorEntity &, u32, bool) asm("func_08032384");
EC void HideActorOverlay(AActorEntity &) asm("func_080323C8");
EC void SetActorOverlayOffset(AActorEntity &, u32) asm("func_080323E0");
EC void SetActorOverlayMode(AActorEntity &, u32) asm("func_080323F0");
EC char const gScriptSceneInvalidString[] asm("gUnk_080F19A0");

static inline AActorEntity * FindSceneActor(MapSceneRuntime * map, i32 id)
{
    return reinterpret_cast<AActorEntity *>(map->methods->findActor(map, id));
}

static inline i32 PopSceneArgument(ScriptStack & stack)
{
    i32 value = stack.top ? stack.Top() : 0;
    stack.Pop();
    return value;
}

static inline char const * PopSceneString(AScriptEngine & script)
{
    u32 id = PopSceneArgument(script.stack);
    return id <= script.string_count ? script.string_pool + script.string_offset_table[id] : gScriptSceneInvalidString;
}

static inline bool WaitForScenePhase(ScriptSceneFrameState & scene, ScriptSceneFrameState::Wait phase)
{
    scene.wait = phase;
    return true;
}

static inline void PlaySceneSong(AudioPlayer * player, u32 mode, u16 song)
{
    if (mode == 0)
        AudioPlayer_StartSong(player, song);
    else if (mode == 1)
        AudioPlayer_StartSongIfStoppedOrChanged(player, song);
    else if (mode == 2)
        AudioPlayer_StartOrResumeSong(player, song);
}

EC int DispatchMapScriptSceneCommand(AScriptEngine *, i32)
    asm("func_080DE298") SECTION(".text.linkonce.after_npc_wrappers.080DE298");

EC int DispatchMapScriptSceneCommand(AScriptEngine * script, i32 command)
{
    typedef ScriptSceneFrameState Scene;
    Scene & scene = *reinterpret_cast<Scene *>(reinterpret_cast<u8 *>(script) - offsetof(Scene, scriptStorage));
    ScriptStack & arguments = script->stack;
    MapSceneRuntime * map = scene.mapScene;
    enum Command
    {
        PlaceActor = 2,
        ReadActorX = 3,
        ReadActorY = 4,
        SetActorFacing = 5,
        ReadActorFacing = 6,
        MoveActorX = 8,
        MoveActorXFixed = 9,
        MoveActorY = 10,
        MoveActorYFixed = 11,
        WaitForActor = 12,
        SetActorAnimation = 13,
        DiscardArgument = 14,
        RemoveActor = 15,
        ShowOverlay = 17,
        HideOverlay = 18,
        ReloadSceneAtLocation = 22,
        PanSceneCamera = 23,
        WaitForCamera = 24,
        PlayMusic = 25,
        StopMusic = 26,
        PlaySound = 27,
        StopAudio = 28,
        OpenDialogue = 31,
        CloseDialogue = 32,
        PrintNormal = 33,
        PrintFast = 34,
        PrintInstant = 35,
        PromptWithTwo = 36,
        PromptWithThree = 37,
        PromptWithFour = 38,
        ChooseTwo = 39,
        ChooseThree = 40,
        ChooseFour = 41,
        ChooseFive = 42,
        ChooseSix = 43,
        FadeOut = 51,
        FadeIn = 52,
        WaitFrames = 54,
        LoadScript = 55,
        FinishIconAnimation = 69,
        ShowFoodIcon = 71,
        ShowArticleIcon = 72,
        StartIconAnimation = 77,
        SetIconEffect = 90,
        ApplyColumnPatch = 184,
        ApplyDoorPatch = 185,
        ApplyTilePatch = 191,
        StartTileAnimationDelay = 192,
        SetFieldPlot = 318,
        QueueTileEffect = 319,
        PlaceExtraActor = 320,
        RemoveExtraActor = 321,
        ShowRawIcon = 322,
        SetOverlayProperties = 323
    };
    enum { IconActorId = 0x5E, ExtraActorIdBase = 0x62 };

    switch (command)
    {
    case PlaceActor:
    {
        u32 facing = PopSceneArgument(arguments);
        i32 y = PopSceneArgument(arguments);
        i32 x = PopSceneArgument(arguments);
        AActorEntity * actor = FindSceneActor(map, PopSceneArgument(arguments));
        if (actor)
        {
            u32 mapId = map->methods->getMapId(map);
            actor->SetLocation(ActorLocation(Location(mapId, x, y), facing));
            actor->vfunc_20();
        }
        return false;
    }
    case ReadActorX:
    case ReadActorY:
    case ReadActorFacing:
    {
        AActorEntity * actor = FindSceneActor(map, PopSceneArgument(arguments));
        i32 value = 0;
        if (actor)
        {
            if (command == ReadActorX)
                value = actor->GetQ16X() >> 16;
            else if (command == ReadActorY)
                value = actor->GetQ16Y() >> 16;
            else
                value = actor->facing;
        }
        arguments.Push(value);
        return false;
    }
    case SetActorFacing:
    case SetActorAnimation:
    {
        u32 value = PopSceneArgument(arguments);
        AActorEntity * actor = FindSceneActor(map, PopSceneArgument(arguments));
        if (actor)
        {
            if (command == SetActorFacing && actor->facing != value)
                actor->SetAnimFacing(value);
            if (command == SetActorAnimation && actor->anim_id != value)
                actor->SetAnim(value);
        }
        return false;
    }
    case MoveActorX:
    case MoveActorXFixed:
    case MoveActorY:
    case MoveActorYFixed:
    {
        i32 speed = PopSceneArgument(arguments);
        u32 target = PopSceneArgument(arguments);
        AActorEntity * actor = FindSceneActor(map, PopSceneArgument(arguments));
        if (actor)
        {
            if (command == MoveActorX || command == MoveActorY)
                speed = i32(u32(speed) << 16);
            if (command == MoveActorX || command == MoveActorXFixed)
                MoveActorHorizontally(*actor, target, speed);
            else
                MoveActorVertically(*actor, target, speed);
        }
        return false;
    }
    case WaitForActor:
        scene.movingActor = reinterpret_cast<ScriptActor *>(FindSceneActor(map, PopSceneArgument(arguments)));
        if (scene.movingActor)
            scene.wait = Scene::ActorMotion;
        return true;
    case DiscardArgument:
        arguments.Pop();
        return false;
    case RemoveActor:
    case HideOverlay:
    {
        AActorEntity * actor = FindSceneActor(map, PopSceneArgument(arguments));
        if (actor)
        {
            if (command == RemoveActor)
                actor->SetMap(MAP_NONE);
            else
                HideActorOverlay(*actor);
        }
        return false;
    }
    case ShowOverlay:
    case SetOverlayProperties:
    {
        u32 mode = PopSceneArgument(arguments);
        u32 overlay = PopSceneArgument(arguments);
        AActorEntity * actor = FindSceneActor(map, PopSceneArgument(arguments));
        if (actor && command == ShowOverlay)
            ShowActorOverlay(*actor, overlay, mode != 0);
        else if (actor)
        {
            SetActorOverlayOffset(*actor, overlay);
            SetActorOverlayMode(*actor, mode);
        }
        return false;
    }
    case ReloadSceneAtLocation:
    {
        i32 y = PopSceneArgument(arguments);
        i32 x = PopSceneArgument(arguments);
        u32 mapId = PopSceneArgument(arguments);
        Location location(mapId, x, y);
        map->methods->reloadAtLocation(map, &location);
        return false;
    }
    case PanSceneCamera:
    {
        u32 pixelsPerStep = PopSceneArgument(arguments);
        i32 y = PopSceneArgument(arguments);
        i32 x = PopSceneArgument(arguments);
        map->methods->panCamera(map, x, y, pixelsPerStep);
        return false;
    }
    case QueueTileEffect:
    {
        u32 effectId = PopSceneArgument(arguments);
        i32 tileY = PopSceneArgument(arguments);
        i32 tileX = PopSceneArgument(arguments);
        map->methods->queueTileEffect(map, tileX, tileY, effectId);
        return false;
    }
    case WaitForCamera:
        if (!map->methods->cameraIdle(map))
            scene.wait = Scene::CameraMotion;
        return true;
    case PlayMusic:
    case PlaySound:
    {
        u16 song = PopSceneArgument(arguments);
        u32 mode = PopSceneArgument(arguments);
        AudioPlayer * player = &scene.music;
        if (command == PlaySound)
        {
            AudioPlayer ** channel = scene.soundPlayers.begin;
            AudioPlayer ** end = scene.soundPlayers.end;
            if (channel == end)
                return false;
            while (channel != end && AudioPlayer_IsPlaying(*channel))
                ++channel;
            player = channel != end ? *channel : end[-1];
        }
        PlaySceneSong(player, mode, song);
        return false;
    }
    case StopMusic:
        AudioPlayer_Stop(&scene.music);
        return false;
    case StopAudio:
        Audio_StopAllPlayers();
        return false;
    case OpenDialogue:
        if (!scene.message)
        {
            TilePool tiles;
            ResourcePool resources;
            TilePool_Initialize(&tiles);
            ResourcePool_Initialize(&resources);
            scene.message = CreateMessageWindow(static_cast<MessageWindow *>(__builtin_new(4)),
                0, 31, 0, !scene.fillBackdrop, &tiles, &resources);
            ResourcePool_Destroy(&resources, 2);
            TilePool_Destroy(&tiles, 2);
        }
        if (GetMessageWindowPhase(scene.message) != 3)
        {
            OpenMessageWindow(scene.message);
            scene.wait = Scene::OpenMessage;
        }
        return true;
    case CloseDialogue:
        if (scene.message)
        {
            CloseMessageWindow(scene.message);
            scene.wait = Scene::CloseMessage;
        }
        return true;
    case PrintNormal:
    case PrintFast:
    case PrintInstant:
    {
        char const * text = PopSceneString(*script);
        if (scene.message)
        {
            u16 speed = command == PrintNormal ? 256 : command == PrintFast ? 64 : 0;
            SetMessageWindowTextSpeed(scene.message, text, speed);
            scene.wait = Scene::FinishMessage;
        }
        return true;
    }
    case PromptWithTwo:
    case PromptWithThree:
    case PromptWithFour:
    case ChooseTwo:
    case ChooseThree:
    case ChooseFour:
    case ChooseFive:
    case ChooseSix:
    {
        bool hasPrompt = command <= PromptWithFour;
        u32 count = command - (hasPrompt ? PromptWithTwo : ChooseTwo) + 2;
        char const * choices[6];
        for (u32 index = 6; index > count; --index)
            choices[index - 1] = nullptr;
        for (u32 index = count; index != 0; --index)
            choices[index - 1] = PopSceneString(*script);
        char const * prompt = hasPrompt ? PopSceneString(*script) : nullptr;
        for (u32 index = 2; index < count; ++index)
            if (!choices[index - 1])
                choices[index] = nullptr;
        if (scene.message && choices[0] && choices[1])
        {
            if (hasPrompt)
                ConfigureMessageWindowPromptChoices(scene.message, prompt, choices[0], choices[1],
                    choices[2], choices[3], nullptr);
            else
                ConfigureMessageWindowChoices(scene.message, choices[0], choices[1], choices[2],
                    choices[3], choices[4], choices[5], nullptr);
            scene.wait = Scene::ChooseMessage;
        }
        return true;
    }
    case FadeOut:
    case FadeIn:
    {
        u32 speed = PopSceneArgument(arguments);
        u32 effect = PopSceneArgument(arguments);
        if (speed > 2 || effect > 4)
            return true;
        i16 step = speed == 0 ? 0x1112 : speed == 1 ? 0x889 : 0x444;
        u32 blend = effect == 4 ? 0 : 2 - (effect & 1);
        bool mosaic = effect >= 2;
        scene.fillBackdrop = 0;
        scene.useBlackBackdrop = blend == 2;
        if (command == FadeOut)
        {
            DisplayFade_StartOut(scene.fade, step, blend, mosaic);
            scene.wait = Scene::HideScene;
        }
        else
        {
            DisplayFade_StartIn(scene.fade, step, blend, mosaic);
            scene.wait = Scene::FinishFade;
            u16 * display = HardwareContext_GetDisplayRegisters(reinterpret_cast<HardwareContext *>(scene.hardware));
            display[0] |= 0xE00;
            display[0x50 / 2] |= blend == 1 ? 0x80 : 0xC0;
        }
        return true;
    }
    case WaitFrames:
        scene.delay = PopSceneArgument(arguments);
        return WaitForScenePhase(scene, Scene::Delay);
    case LoadScript:
        script->Load(gEventScripts[PopSceneArgument(arguments)]);
        return false;
    case FinishIconAnimation:
    case StartIconAnimation:
    case ShowFoodIcon:
    case ShowArticleIcon:
    case ShowRawIcon:
    case SetIconEffect:
    {
        ScriptActor * icon = map->methods->findActor(map, IconActorId);
        if (command == FinishIconAnimation)
            icon->methods->finishIconAnimation(icon);
        else if (command == StartIconAnimation)
            icon->methods->startIconAnimation(icon);
        else
        {
            u32 value = PopSceneArgument(arguments);
            if (command == SetIconEffect)
                icon->methods->setIconEffect(icon, value);
            else
            {
                u16 iconId = value;
                if (command == ShowFoodIcon)
                    iconId = Food(value).GetIconId();
                else if (command == ShowArticleIcon)
                    iconId = Article(value).GetIconId();
                icon->methods->showIcon(icon, iconId, command == ShowRawIcon);
            }
        }
        return WaitForScenePhase(scene, Scene::ActorAnimation);
    }
    case ApplyColumnPatch:
        map->methods->applyColumnPatch(map, PopSceneArgument(arguments));
        return false;
    case ApplyDoorPatch:
        map->methods->applyDoorPatch(map, PopSceneArgument(arguments));
        return false;
    case ApplyTilePatch:
        map->methods->applyTilePatch(map, PopSceneArgument(arguments));
        return false;
    case StartTileAnimationDelay:
        map->methods->startTileAnimationDelay(map);
        return false;
    case SetFieldPlot:
    {
        u32 third = PopSceneArgument(arguments);
        u32 second = PopSceneArgument(arguments);
        u32 first = PopSceneArgument(arguments);
        i32 y = PopSceneArgument(arguments);
        i32 x = PopSceneArgument(arguments);
        map->methods->setFieldPlot(map, x, y, FieldPlot(first, second, third));
        return false;
    }
    case PlaceExtraActor:
    {
        i32 id = PopSceneArgument(arguments);
        i32 y = PopSceneArgument(arguments);
        i32 x = PopSceneArgument(arguments);
        AActorEntity * actor = FindSceneActor(map, ExtraActorIdBase + id);
        if (actor)
            actor->AEntity::SetLocation(map->methods->getMapId(map), x, y);
        return false;
    }
    case RemoveExtraActor:
    {
        AActorEntity * actor = FindSceneActor(map, ExtraActorIdBase + PopSceneArgument(arguments));
        if (actor)
            actor->AEntity::SetLocation(MAP_NONE, 0, 0);
        return false;
    }
    default:
        return false;
    }
}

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

static inline void QueuePaletteFill(DmaTransferQueue & queue, u16 color, u32 paletteOffset)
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
    DmaCommand_InitializeFill(queue.end++, color, reinterpret_cast<void *>(0x05000000 + paletteOffset), 2);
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
    for (u32 index = 0; index < ARRAY_COUNT(scene->soundChannels); ++index)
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
        case ScriptSceneFrameState::CameraMotion:
            if (mapScene->methods->cameraIdle(mapScene))
                scene->wait = ScriptSceneFrameState::RunScript;
            break;
        case ScriptSceneFrameState::ActorAnimation:
        {
            ScriptActor * actor = mapScene->methods->findActor(mapScene, 0x5E);
            if (!actor->methods->isIconAnimationPlaying(actor))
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
            QueuePaletteFill(*dma, scene->useBlackBackdrop ? 0 : 0xFFFF, 0);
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

struct GameStateRuntime;
struct OamBuffer;
struct RuntimeOamStorage
{
    u32 counts;
    u16 sprites[128][4];
};

struct RuntimeWindow;
struct RuntimeWindowMethods
{
    void * reserved[2];
    void (*destroy)(RuntimeWindow *, u32);
    void (*open)(RuntimeWindow *);
    void (*showImmediately)(RuntimeWindow *);
    void (*close)(RuntimeWindow *);
    void * otherMethods[5];
    void (*draw)(RuntimeWindow *, OamBuffer *, u16 *, void *, void *);
};

struct RuntimeWindow
{
    u32 layers;
    RuntimeWindowMethods const * methods;
};

struct RuntimeSceneSpec
{
    u32 variant;
    u32 firstArgument;
    u32 secondArgument;
};

struct GameFrameRuntime
{
    enum Phase
    {
        Explore, PauseMenu, RunEvent, FadeToPauseMenu, FadeToModeSelection,
        FadeToJournal, ChooseLinkMode, HideClockForMenu, ClosePauseMenu,
        FadeToMenuScene, CloseLinkChoices, FadeToLinkScene, OpenLinkChoices,
        HideMenuForLink, OpenDialogue, CloseDialogue, FinishDialogue, ReadDialogueKey,
        HideMap, ShowMap, ChooseDialogue, Delay, ActorMotion, CameraMotion,
        ReturnScene, PlayerAnimation, AdvanceBackgroundColor, SideParticles,
        SideTransition, WaitForMusic
    };

    DmaTransferQueue dma;
    u16 display[0x2B];
    u32 dispatcher;
    STRUCT_PAD(0x6C, 0x88);
    void * script;
    u8 * saveData;
    RuntimeSceneSpec sceneSpec;
    Phase phase;
    DisplayFade * fade;
    SmartPtr<AUnk_0800080C> nextScene;
    MapSceneRuntime * map;
    MessageWindow * message;
    void * textVariables;
    RuntimeWindow * clock;
    RuntimeWindow * pauseMenu;
    AudioPlayer music;
    AudioPlayer sounds[4];
    ScriptSceneAudioQueue soundPlayers;
    u16 delay;
    u16 paddingE2;
    ScriptActor * movingActor;
    bool fillBackdrop;
    bool blackBackdrop;
    bool animateBackgroundColor;
    u16 backgroundColor;
    u8 backgroundStep;
    u8 backgroundFrame;
    char * temporaryText;

    void * Dispatcher() { return &dispatcher; }
    void * FrameTasks() { return reinterpret_cast<u8 *>(this) + 0x6C; }
};

typedef char GameFrameRuntimePhaseOffset[offsetof(GameFrameRuntime, phase) == 0x9C ? 1 : -1];
typedef char GameFrameRuntimeAudioOffset[offsetof(GameFrameRuntime, soundPlayers) == 0xD0 ? 1 : -1];
typedef char GameFrameRuntimeColorOffset[offsetof(GameFrameRuntime, backgroundColor) == 0xEC ? 1 : -1];
typedef char GameFrameRuntimeTextOffset[offsetof(GameFrameRuntime, temporaryText) == 0xF0 ? 1 : -1];

struct QueuedRuntimeEvent
{
    i32 id;
    i32 argument;
};

template <unsigned Capacity> struct RuntimeEventQueue
{
    u32 count;
    QueuedRuntimeEvent entries[Capacity];

    bool Take(QueuedRuntimeEvent & event)
    {
        if (!count)
            return false;
        event = entries[0];
        --count;
        memmove(entries, entries + 1, count * sizeof(event));
        return true;
    }
};

struct RuntimeEvents
{
    STRUCT_PAD(0x000, 0x008);
    u32 scriptStorage[sizeof(ScriptEngine) / sizeof(u32)];
    STRUCT_PAD(0x364, 0x36C);
    u8 hasReturnLocation;
    u32 returnMap;
    u16 returnTime;
    RuntimeEventQueue<2> first;
    RuntimeEventQueue<40> second;
    RuntimeEventQueue<1> third;

    ScriptEngine & Script() { return *reinterpret_cast<ScriptEngine *>(scriptStorage); }
    bool HasPending() const { return first.count || second.count || third.count; }
    bool Take(QueuedRuntimeEvent & event)
    {
        return first.Take(event) || second.Take(event) || third.Take(event);
    }
};

typedef char RuntimeEventQueueOffset[offsetof(RuntimeEvents, first) == 0x378 ? 1 : -1];

EC RuntimeEvents * gActiveGameScene;
EC KeyRepeatState * KeyRepeat_Initialize(KeyRepeatState *, u16, u16);
EC u32 KeyRepeat_Poll(KeyRepeatState *);
EC OamBuffer * OamBuffer_Initialize(OamBuffer *, u8, u8);
EC void * VBlankDispatcher_GetTasks(void *);
EC void GameState_RunVBlankFrameTasks(GameStateRuntime &, void *);
EC MapSceneRuntime ** GameStateCreateMapObject(MapSceneRuntime **, u8 *, void *, bool);
EC void * InitializeGameScriptTextVariables(void *, u8 *);
EC void LoadGameScriptSceneById(GameFrameRuntime *, i32, i32);
EC void LoadGameScriptSceneAtPosition(GameFrameRuntime *, u32, u32, u32);
EC void RefreshScriptSceneSelectionFromContext(GameFrameRuntime *, u32, i16, i16, u32);
EC void RefreshGameScriptScene(GameFrameRuntime *);
EC RuntimeWindow * InitializeClockHud(void *, i32, i32, i32, i32);
EC RuntimeWindow * InitializePauseMenuWindow(void *, i32, i32, i32, i32, i32);
EC u32 GetRuntimeWindowPhase(RuntimeWindow *) asm("func_0803BE9C");
EC u8 GetPauseMenuSelection(RuntimeWindow *);
EC i32 UpdatePauseMenuWindowWithAudio(RuntimeWindow *, KeyRepeatState const *, OamBuffer *,
    u16 *, void *, void *, AudioPlayer *);
EC void DisablePauseMenuSelection(RuntimeWindow *);
EC void FinishOpeningMessageWindow(MessageWindow *);
EC void SetClockDateAndTimeTiles(void *, void const *, u32);
EC void SetClockWeatherIcon(void *, u32);
EC void SetClockColonVisible(void *, bool);
EC void SetClockToolIcon(void *, i32);
EC void HideClockToolIcon(void *);
EC u8 IsSideSpriteLaunched(ScriptActor *);
EC u32 HasSideEntityParticles(ScriptActor *);
EC u32 IsSideEntityTransitionComplete(ScriptActor *);
EC AUnk_0800080C * InitializeScriptSceneFactory(void *, AUnk_0800080C **, u32);
EC char const gLinkChoiceOne[] asm("gUnk_080F05B8");
EC char const gLinkChoiceTwo[] asm("gUnk_080F05C0");
EC char const gLinkChoiceThree[] asm("gUnk_080F05C8");
EC char const gLinkChoiceCancel[] asm("gUnk_080F05D4");
EC u8 const gBackgroundFadeSteps[] asm("gUnk_080F05D9");

extern u8 const vtable_unk_080E5C14[], vtable_unk_080E5C24[], vtable_unk_080E5CF4[];
extern u8 const vtable_unk_080E5D54[], vtable_unk_080E5E74[], vtable_unk_080E5E54[];
extern u8 const vtable_unk_080E5E94[], vtable_unk_080E5EA4[], vtable_unk_080E5EB4[];

template <typename Method> static inline Method RuntimeMapMethod(MapSceneRuntime * map, u32 offset)
{
    return reinterpret_cast<Method const *>(map->methods)[offset / sizeof(Method)];
}

static inline void NotifyRuntimeMapReady(MapSceneRuntime * map)
{
    typedef void (*Notify)(MapSceneRuntime *);
    RuntimeMapMethod<Notify>(map, 0x128)(map);
}

static inline bool RuntimeActorFlag(ScriptActor * actor, u32 offset)
{
    typedef bool (*Flag)(ScriptActor *);
    return actor && reinterpret_cast<Flag const *>(actor->methods)[offset / sizeof(Flag)](actor);
}

static inline void ReplaceRuntimeWindow(RuntimeWindow * & slot, RuntimeWindow * window)
{
    if (slot && slot != window)
        slot->methods->destroy(slot, 3);
    slot = window;
}

static inline void ReplaceRuntimeMessage(GameFrameRuntime & frame, MessageWindow * message)
{
    if (frame.message && frame.message != message)
        DestroyMessageWindow(frame.message, 3);
    frame.message = message;
}

static inline void OpenRuntimePauseMenu(GameFrameRuntime & frame, u32 tab)
{
    ReplaceRuntimeWindow(frame.pauseMenu, InitializePauseMenuWindow(__builtin_new(0x10), 0, 31, 0, 1, tab));
    frame.pauseMenu->methods->open(frame.pauseMenu);
    frame.phase = GameFrameRuntime::PauseMenu;
}

static inline void ConfigureLinkChoices(MessageWindow * message)
{
    ConfigureMessageWindowChoices(message, gLinkChoiceOne, gLinkChoiceTwo, gLinkChoiceThree,
        gLinkChoiceCancel, nullptr, nullptr, nullptr);
}

static inline void CreateLinkMessage(GameFrameRuntime & frame)
{
    TilePool tiles;
    ResourcePool resources;
    TilePool_Initialize(&tiles);
    ResourcePool_Initialize(&resources);
    ReplaceRuntimeMessage(frame, CreateMessageWindow(static_cast<MessageWindow *>(__builtin_new(4)),
        0, 31, 0, 1, &tiles, &resources));
    ResourcePool_Destroy(&resources, 2);
    TilePool_Destroy(&tiles, 2);
}

static inline void HideRuntimeMap(GameFrameRuntime & frame)
{
    frame.fillBackdrop = true;
    frame.display[0] &= 0xF0FF;
    frame.display[0x50 / 2] &= 0xFF3F;
    frame.display[0x4C / 2] = 0;
}

static inline bool ShowRuntimeClock(GameFrameRuntime const & frame)
{
    return (frame.saveData[0x2210] & 2) && frame.saveData[0x34C4] == 0;
}

static inline u32 RuntimeWeather(GameFrameRuntime const & frame)
{
    return *reinterpret_cast<u32 const *>(frame.saveData + 8);
}

static inline void RestoreRuntimeClock(GameFrameRuntime & frame, bool immediate)
{
    if (!frame.clock)
        frame.clock = InitializeClockHud(__builtin_new(0xC), 0, 31, 0, 1);
    if (ShowRuntimeClock(frame))
    {
        if (immediate)
            frame.clock->methods->showImmediately(frame.clock);
        else
            frame.clock->methods->open(frame.clock);
    }
    typedef bool (*ClockFlag)(MapSceneRuntime *);
    bool colonVisible = RuntimeMapMethod<ClockFlag>(frame.map, 0xB0)(frame.map)
        || (frame.saveData[0x12] & 0x20);
    SetClockDateAndTimeTiles(frame.clock + 1, frame.saveData + 0x10, colonVisible);
    SetClockWeatherIcon(frame.clock + 1, RuntimeWeather(frame));
}

struct RuntimeReturnFactory
{
    void const * methods;
    u8 * saveData;
    RuntimeSceneSpec spec;
};

static inline AUnk_0800080C * CreateRuntimeReturnFactory(u8 * saveData, u32 variant)
{
    RuntimeReturnFactory * factory = new RuntimeReturnFactory;
    factory->methods = vtable_unk_080E5E74;
    factory->saveData = saveData;
    factory->spec.variant = variant;
    factory->spec.firstArgument = 0;
    factory->spec.secondArgument = 0;
    return reinterpret_cast<AUnk_0800080C *>(factory);
}

struct RuntimeSavedScene
{
    void const * methods;
    u8 * saveData;
    AUnk_0800080C * returnScene;
};

struct RuntimeNestedScene
{
    void const * methods;
    AUnk_0800080C * returnScene;
    u8 * saveData;
};

struct RuntimeNestedSceneWithArgument : RuntimeNestedScene
{
    u32 argument;
};

struct RuntimeModeAction
{
    void const * methods;
    bool active;
    Location location;
    u8 * saveData;
    u32 mode;
};

struct RuntimeModeScene
{
    void const * methods;
    u8 * saveData;
    RuntimeModeAction * action;
    u32 mode;
};

static inline AUnk_0800080C * CreateRuntimeModeScene(u8 * saveData, u32 mode)
{
    RuntimeModeAction * action = new RuntimeModeAction;
    action->methods = vtable_unk_080E5C24;
    action->active = false;
    action->location = Location(MAP_NONE, 0, 0);
    action->saveData = saveData;
    action->mode = mode;
    RuntimeModeScene * scene = new RuntimeModeScene;
    scene->methods = vtable_unk_080E5C14;
    scene->saveData = saveData;
    scene->action = action;
    scene->mode = mode;
    return reinterpret_cast<AUnk_0800080C *>(scene);
}

static inline AUnk_0800080C * CreateRuntimeSavedScene(u8 * saveData, void const * methods, u32 returnVariant)
{
    RuntimeSavedScene * scene = new RuntimeSavedScene;
    scene->methods = methods;
    scene->saveData = saveData;
    scene->returnScene = CreateRuntimeReturnFactory(saveData, returnVariant);
    return reinterpret_cast<AUnk_0800080C *>(scene);
}

static inline AUnk_0800080C * CreateRuntimeNestedScene(u8 * saveData, void const * methods, u32 returnVariant)
{
    RuntimeNestedScene * scene = new RuntimeNestedScene;
    scene->methods = methods;
    scene->returnScene = CreateRuntimeReturnFactory(saveData, returnVariant);
    scene->saveData = saveData;
    return reinterpret_cast<AUnk_0800080C *>(scene);
}

static inline AUnk_0800080C * CreateRuntimeNestedScene(u8 * saveData, void const * methods, u32 returnVariant, u32 argument)
{
    RuntimeNestedSceneWithArgument * scene = new RuntimeNestedSceneWithArgument;
    scene->methods = methods;
    scene->returnScene = CreateRuntimeReturnFactory(saveData, returnVariant);
    scene->saveData = saveData;
    scene->argument = argument;
    return reinterpret_cast<AUnk_0800080C *>(scene);
}

static inline void StartRuntimeFrameLoop(GameFrameRuntime & frame, OamBuffer * sprites)
{
    frame.display[0] |= 0x80;
    GameState_RunVBlankFrameTasks(reinterpret_cast<GameStateRuntime &>(frame), sprites);
    frame.display[0] = 0x1E40;
    frame.display[0x50 / 2] = 0x3F;
    for (u32 index = 0; index < ARRAY_COUNT(frame.sounds); ++index)
        RegisterSoundPlayer(frame.soundPlayers, frame.sounds + index);
    DisplayFade * fade = DisplayFade_Initialize(__builtin_new(4), frame.display);
    if (frame.fade && frame.fade != fade)
        DisplayFade_Destroy(frame.fade, 3);
    frame.fade = fade;
    void * textVariables = InitializeGameScriptTextVariables(__builtin_new(0x68), frame.saveData);
    if (frame.textVariables && frame.textVariables != textVariables)
    {
        typedef void (*Destroy)(void *, u32);
        (*reinterpret_cast<Destroy const **>(frame.textVariables))[2](frame.textVariables, 3);
    }
    frame.textVariables = textVariables;
    u32 variant = frame.sceneSpec.variant;
    u32 mapId = (frame.sceneSpec.firstArgument >> 8) & 0xFFFF;
    bool loadAtPosition = variant == 0x2A && u8(frame.sceneSpec.firstArgument);
    MapSceneRuntime * map;
    GameStateCreateMapObject(&map, frame.saveData, frame.script, !loadAtPosition);
    if (frame.map && frame.map != map)
        frame.map->methods->destroy(frame.map, 3);
    frame.map = map;
    if (loadAtPosition)
    {
        i16 x = frame.sceneSpec.secondArgument;
        i16 y = frame.sceneSpec.secondArgument >> 16;
        LoadGameScriptSceneAtPosition(&frame, mapId, x, y);
        RefreshScriptSceneSelectionFromContext(&frame, 0, x, y, 0);
    }

    frame.phase = GameFrameRuntime::Explore;
    switch (variant)
    {
    case 0:
        LoadGameScriptSceneById(&frame, 0x363, 0);
        gActiveGameScene->hasReturnLocation = 1;
        gActiveGameScene->returnMap = 0x1D;
        gActiveGameScene->returnTime = 6;
        break;
    case 1:
        NotifyRuntimeMapReady(map);
        RestoreRuntimeClock(frame, false);
        DisplayFade_StartIn(fade, 0x889, 1, 1);
        break;
    case 3:
        NotifyRuntimeMapReady(map);
        OpenRuntimePauseMenu(frame, 0);
        break;
    case 4: case 5: case 6: case 7: case 8:
        OpenRuntimePauseMenu(frame, variant - 3);
        DisplayFade_StartIn(fade, 0x889, 1, 1);
        break;
    case 9:
        CreateLinkMessage(frame);
        FinishOpeningMessageWindow(frame.message);
        ConfigureLinkChoices(frame.message);
        frame.phase = GameFrameRuntime::ChooseLinkMode;
        DisplayFade_StartIn(fade, 0x889, 1, 1);
        break;
    case 41:
        gActiveGameScene->hasReturnLocation = 1;
        gActiveGameScene->returnMap = 0x1D;
        gActiveGameScene->returnTime = 6;
        // Fall through to the scripted entry shared by cutscenes.
    default:
        if (variant >= 10 && variant <= 47)
        {
            HideRuntimeMap(frame);
            frame.blackBackdrop = false;
            if ((variant >= 32 && variant <= 36) || variant == 45)
                gActiveGameScene->Script().Push(u8(frame.sceneSpec.firstArgument));
            else if (variant == 37)
            {
                u8 flags = frame.saveData[0x2C4A];
                i32 result = flags & 0x40 ? -1 :
                    (frame.saveData[0x2C48] & 3) != 3 ? 0 : flags & 0x80 ? 1 : 2;
                gActiveGameScene->Script().Push(result);
            }
            else if (variant == 39)
                gActiveGameScene->Script().Push(frame.saveData[0x2C4C] == 0);
            RefreshGameScriptScene(&frame);
        }
        break;
    }
}

static inline void UpdateRuntimeWindows(GameFrameRuntime & frame, KeyRepeatState & keys, OamBuffer * sprites)
{
    typedef GameFrameRuntime Runtime;
    Runtime::Phase phase = frame.phase;
    void * transfers = VBlankDispatcher_GetTasks(frame.Dispatcher());
    if (phase == Runtime::PauseMenu || phase == Runtime::ClosePauseMenu ||
        phase == Runtime::FadeToMenuScene || phase == Runtime::HideMenuForLink)
    {
        if (frame.pauseMenu)
            UpdatePauseMenuWindowWithAudio(frame.pauseMenu, &keys, sprites, frame.display,
                frame.FrameTasks(), transfers, frame.sounds + 2);
        return;
    }
    if (frame.message &&
        (phase == Runtime::RunEvent || phase == Runtime::ChooseLinkMode || phase == Runtime::CloseLinkChoices ||
         phase == Runtime::FadeToLinkScene || phase == Runtime::OpenLinkChoices ||
         (phase >= Runtime::OpenDialogue && phase <= Runtime::ReadDialogueKey) || phase == Runtime::ChooseDialogue))
    {
        KeyRepeatState filteredKeys;
        KeyRepeatState * messageKeys = &keys;
        if (phase == Runtime::ReadDialogueKey)
        {
            KeyRepeat_InitializeWithHeldKeys(&filteredKeys, keys.repeated_keys & ~0xF2);
            messageKeys = &filteredKeys;
        }
        UpdateMessageWindow(frame.message, reinterpret_cast<u32>(messageKeys), reinterpret_cast<u32>(sprites),
            reinterpret_cast<u32>(frame.display), reinterpret_cast<u32>(frame.FrameTasks()),
            reinterpret_cast<u32>(transfers), reinterpret_cast<u32>(frame.sounds + 2));
    }
    bool updateClock = phase == Runtime::Explore ||
        (phase >= Runtime::FadeToPauseMenu && phase <= Runtime::FadeToJournal) ||
        phase == Runtime::HideClockForMenu ||
        (!frame.fillBackdrop && (phase == Runtime::RunEvent || phase == Runtime::ShowMap ||
            phase >= Runtime::Delay || (phase == Runtime::HideMap && DisplayFade_GetSpeed(frame.fade))));
    if (frame.clock && updateClock)
        frame.clock->methods->draw(frame.clock, sprites, frame.display, frame.FrameTasks(), transfers);
}

static inline bool RuntimeMapShouldUpdate(GameFrameRuntime & frame)
{
    typedef GameFrameRuntime Runtime;
    return frame.phase == Runtime::Explore ? DisplayFade_GetSpeed(frame.fade) == 0 :
        frame.phase == Runtime::HideMap || frame.phase == Runtime::ShowMap ||
        (frame.phase >= Runtime::Delay && frame.phase != Runtime::ReturnScene);
}

static inline void UpdateRuntimeClock(GameFrameRuntime & frame, u32 oldCalendar)
{
    if (!frame.clock)
        return;
    void * clock = frame.clock + 1;
    u32 calendar = *reinterpret_cast<u32 const *>(frame.saveData + 0x10);
    u32 minute = calendar >> 21 & 63;
    if (minute != (oldCalendar >> 21 & 63) && minute % 10 == 0)
        SetClockDateAndTimeTiles(clock, frame.saveData + 0x10, minute & 1);
    SetClockColonVisible(clock, minute & 1);
    SetClockWeatherIcon(clock, RuntimeWeather(frame));
    ToolStack const & tools = *reinterpret_cast<ToolStack const *>(frame.saveData + 0x1C34);
    if (tools.IsEmpty())
        HideClockToolIcon(clock);
    else
    {
        Farmer const & farmer = *reinterpret_cast<Farmer const *>(frame.saveData + 0x1BD8);
        SetClockToolIcon(clock, func_0800E550(farmer, tools.GetTool()).GetIconId());
    }
}

EC SmartPtr<AUnk_0800080C> RunGameStateFrames(GameStateRuntime &)
    asm("sub_080D8178") SECTION(".text.linkonce.before_npc_wrappers.080D8178");

EC SmartPtr<AUnk_0800080C> RunGameStateFrames(GameStateRuntime & runtime)
{
    typedef GameFrameRuntime Runtime;
    enum Button { Confirm = 1, Cancel = 2, Select = 4, Start = 8, Right = 16, Left = 32, Up = 64, Down = 128, L = 0x200 };
    enum WindowPhase { Hidden = 0, Idle = 3, Text = 4, WaitingForTextInput = 5, Choosing = 6 };
    Runtime & frame = reinterpret_cast<Runtime &>(runtime);
    KeyRepeatState keys;
    KeyRepeat_Initialize(&keys, 30, 4);
    RuntimeOamStorage oam;
    OamBuffer * sprites = reinterpret_cast<OamBuffer *>(&oam);
    OamBuffer_Initialize(sprites, 0, 32);
    StartRuntimeFrameLoop(frame, sprites);

    for (;;)
    {
        KeyRepeat_Poll(&keys);
        rand();
        bool updateMap = RuntimeMapShouldUpdate(frame);
        UpdateRuntimeWindows(frame, keys, sprites);
        bool fadeFinished = DisplayFade_GetSpeed(frame.fade) == 0;
        u32 oldCalendar = *reinterpret_cast<u32 const *>(frame.saveData + 0x10);
        switch (frame.phase)
        {
        case Runtime::Explore:
            if ((keys.pressed_keys & (Select | Start)) && !gActiveGameScene->HasPending())
            {
                u32 clockPhase = frame.clock ? GetRuntimeWindowPhase(frame.clock) : Hidden;
                ScriptActor * launchedSprite = frame.map->methods->findActor(frame.map, 0x4B);
                ScriptActor * player = frame.map->methods->findActor(frame.map, 0);
                if ((clockPhase == Idle || clockPhase == Hidden) &&
                    (!launchedSprite || !IsSideSpriteLaunched(launchedSprite)) && RuntimeActorFlag(player, 0x94))
                {
                    if (keys.held_keys & L)
                        frame.phase = keys.pressed_keys & Start ? Runtime::FadeToModeSelection : Runtime::FadeToJournal;
                    else if ((keys.pressed_keys & Start) && frame.saveData[0x34C4] == 0 && frame.clock)
                    {
                        frame.clock->methods->close(frame.clock);
                        frame.phase = Runtime::HideClockForMenu;
                    }
                    else if (keys.pressed_keys & Select)
                        frame.phase = Runtime::FadeToPauseMenu;
                    if (frame.phase >= Runtime::FadeToPauseMenu && frame.phase <= Runtime::FadeToJournal)
                        DisplayFade_StartOut(frame.fade, 0x889, 1, 1);
                }
            }
            break;
        case Runtime::PauseMenu:
            if (GetRuntimeWindowPhase(frame.pauseMenu) == Idle)
            {
                if (keys.pressed_keys & Confirm)
                {
                    u32 selection = GetPauseMenuSelection(frame.pauseMenu);
                    switch (selection)
                    {
                    case 0: frame.nextScene = CreateRuntimeSavedScene(frame.saveData, vtable_unk_080E5E54, 3); break;
                    case 1: frame.nextScene = CreateRuntimeNestedScene(frame.saveData, vtable_unk_080E5CF4, 4); break;
                    case 2: frame.nextScene = CreateRuntimeModeScene(frame.saveData, 1); break;
                    case 3: frame.nextScene = CreateRuntimeSavedScene(frame.saveData, vtable_unk_080E5E94, 6); break;
                    case 4: frame.nextScene = CreateRuntimeNestedScene(frame.saveData, vtable_unk_080E5EB4, 7, 0); break;
                    case 5: frame.nextScene = CreateRuntimeNestedScene(frame.saveData, vtable_unk_080E5EA4, 8); break;
                    case 6:
                        frame.pauseMenu->methods->close(frame.pauseMenu);
                        frame.phase = Runtime::HideMenuForLink;
                        break;
                    }
                    if (selection < 6)
                    {
                        DisablePauseMenuSelection(frame.pauseMenu);
                        DisplayFade_StartOut(frame.fade, 0x889, 1, 1);
                        frame.phase = Runtime::FadeToMenuScene;
                    }
                }
                else if (keys.pressed_keys & (Start | Cancel))
                {
                    frame.pauseMenu->methods->close(frame.pauseMenu);
                    frame.phase = Runtime::ClosePauseMenu;
                }
            }
            break;
        case Runtime::RunEvent:
            if (!gActiveGameScene->Script().method_0803EFD8())
            {
                QueuedRuntimeEvent event;
                if (gActiveGameScene->Take(event))
                    gActiveGameScene->Script().LoadById(event.id, event.argument);
                else
                {
                    ReplaceRuntimeMessage(frame, nullptr);
                    delete frame.temporaryText;
                    frame.temporaryText = nullptr;
                    NotifyRuntimeMapReady(frame.map);
                    RestoreRuntimeClock(frame, true);
                    frame.phase = Runtime::Explore;
                }
            }
            break;
        case Runtime::FadeToPauseMenu:
            if (fadeFinished)
                return SmartPtr<AUnk_0800080C>(CreateRuntimeNestedScene(frame.saveData, vtable_unk_080E5EB4, 1, 1));
            break;
        case Runtime::FadeToModeSelection:
            if (fadeFinished)
                return SmartPtr<AUnk_0800080C>(CreateRuntimeModeScene(frame.saveData, 0));
            break;
        case Runtime::FadeToJournal:
            if (fadeFinished)
                return SmartPtr<AUnk_0800080C>(CreateRuntimeSavedScene(frame.saveData, vtable_unk_080E5E94, 1));
            break;
        case Runtime::ChooseLinkMode:
        {
            if (!fadeFinished)
                break;
            int selection = GetMessageWindowPhase(frame.message) == Choosing
                ? (keys.pressed_keys & Cancel ? 4 : 0) : GetMessageWindowSelection(frame.message);
            if (selection == 4)
            {
                CloseMessageWindow(frame.message);
                frame.phase = Runtime::CloseLinkChoices;
            }
            else if (selection >= 1 && selection <= 3)
            {
                if (selection == 3)
                    frame.nextScene = CreateRuntimeNestedScene(frame.saveData, vtable_unk_080E5D54, 9, 0x88);
                else
                {
                    AUnk_0800080C * returnScene = CreateRuntimeReturnFactory(frame.saveData, 9);
                    frame.nextScene = InitializeScriptSceneFactory(__builtin_new(0xC), &returnScene, selection - 1);
                }
                DisplayFade_StartOut(frame.fade, 0x889, 1, 1);
                frame.phase = Runtime::FadeToLinkScene;
            }
            break;
        }
        case Runtime::HideClockForMenu:
            if (!frame.clock || GetRuntimeWindowPhase(frame.clock) == Hidden)
            {
                ReplaceRuntimeWindow(frame.clock, nullptr);
                OpenRuntimePauseMenu(frame, 0);
            }
            break;
        case Runtime::ClosePauseMenu:
            if (GetRuntimeWindowPhase(frame.pauseMenu) == Hidden)
            {
                ReplaceRuntimeWindow(frame.pauseMenu, nullptr);
                RestoreRuntimeClock(frame, false);
                frame.phase = Runtime::Explore;
            }
            break;
        case Runtime::FadeToMenuScene:
        case Runtime::FadeToLinkScene:
            if (fadeFinished)
                return SmartPtr<AUnk_0800080C>(frame.nextScene.Move());
            break;
        case Runtime::CloseLinkChoices:
            if (GetMessageWindowPhase(frame.message) == Hidden)
            {
                ReplaceRuntimeMessage(frame, nullptr);
                OpenRuntimePauseMenu(frame, 6);
            }
            break;
        case Runtime::OpenLinkChoices:
            if (GetMessageWindowPhase(frame.message) == Idle)
            {
                ConfigureLinkChoices(frame.message);
                frame.phase = Runtime::ChooseLinkMode;
            }
            break;
        case Runtime::HideMenuForLink:
            if (GetRuntimeWindowPhase(frame.pauseMenu) == Hidden)
            {
                ReplaceRuntimeWindow(frame.pauseMenu, nullptr);
                CreateLinkMessage(frame);
                OpenMessageWindow(frame.message);
                frame.phase = Runtime::OpenLinkChoices;
            }
            break;
        case Runtime::OpenDialogue:
        case Runtime::FinishDialogue:
            if (GetMessageWindowPhase(frame.message) == Idle)
                frame.phase = Runtime::RunEvent;
            break;
        case Runtime::CloseDialogue:
            if (GetMessageWindowPhase(frame.message) == Hidden)
            {
                ReplaceRuntimeMessage(frame, nullptr);
                frame.phase = Runtime::RunEvent;
            }
            break;
        case Runtime::ReadDialogueKey:
        {
            i32 phase = GetMessageWindowPhase(frame.message);
            i32 value = phase != Text && phase != WaitingForTextInput ? 4 :
                keys.repeated_keys & Cancel ? 5 : keys.repeated_keys & Up ? 0 :
                keys.repeated_keys & Down ? 1 : keys.repeated_keys & Left ? 2 :
                keys.repeated_keys & Right ? 3 : -1;
            if (value >= 0)
            {
                gActiveGameScene->Script().Push(value);
                frame.phase = Runtime::RunEvent;
            }
            break;
        }
        case Runtime::HideMap:
            if (fadeFinished)
            {
                HideRuntimeMap(frame);
                frame.phase = Runtime::RunEvent;
            }
            break;
        case Runtime::ShowMap:
            if (fadeFinished)
                frame.phase = Runtime::RunEvent;
            break;
        case Runtime::ChooseDialogue:
            if (GetMessageWindowPhase(frame.message) != Choosing)
            {
                gActiveGameScene->Script().Push(u8(GetMessageWindowSelection(frame.message)));
                frame.phase = Runtime::RunEvent;
            }
            break;
        case Runtime::Delay:
            if (--frame.delay == 0)
                frame.phase = Runtime::RunEvent;
            break;
        case Runtime::ActorMotion:
            if (HasScriptActorFinishedMoving(frame.movingActor))
            {
                frame.movingActor = nullptr;
                frame.phase = Runtime::RunEvent;
            }
            break;
        case Runtime::CameraMotion:
            if (frame.map->methods->cameraIdle(frame.map))
                frame.phase = Runtime::RunEvent;
            break;
        case Runtime::ReturnScene:
            return SmartPtr<AUnk_0800080C>(frame.nextScene.Move());
        case Runtime::PlayerAnimation:
            if (!RuntimeActorFlag(frame.map->methods->findActor(frame.map, 0), 0x3C))
                frame.phase = Runtime::RunEvent;
            break;
        case Runtime::AdvanceBackgroundColor:
            if (frame.backgroundFrame == 120)
            {
                frame.animateBackgroundColor = false;
                frame.display[0] &= 0xFEFF;
                frame.display[0x50 / 2] = 0x3F;
                frame.display[0x52 / 2] = 0;
                frame.phase = Runtime::RunEvent;
            }
            else
            {
                QueuePaletteFill(frame.dma, frame.backgroundColor, 2);
                frame.backgroundStep = gBackgroundFadeSteps[frame.backgroundFrame++];
                frame.display[0x52 / 2] = 0x1000 + frame.backgroundStep;
            }
            break;
        case Runtime::SideParticles:
            if (!HasSideEntityParticles(frame.map->methods->findActor(frame.map, 0x5D)))
                frame.phase = Runtime::RunEvent;
            break;
        case Runtime::SideTransition:
            if (IsSideEntityTransitionComplete(frame.map->methods->findActor(frame.map, 0x5D)))
                frame.phase = Runtime::RunEvent;
            break;
        case Runtime::WaitForMusic:
            if (!AudioPlayer_IsPlaying(&frame.music))
                frame.phase = Runtime::RunEvent;
            break;
        }

        if (updateMap)
        {
            void * frameInput = &keys;
            frame.map->methods->update(frame.map, &frameInput);
        }
        if (frame.fillBackdrop)
            QueuePaletteFill(frame.dma, frame.blackBackdrop ? 0 : 0xFFFF, 0);
        else
        {
            ScriptSceneDrawContext draw = { &frame.dma, frame.display, sprites, frame.FrameTasks() };
            frame.map->methods->draw(frame.map, &draw);
        }
        UpdateRuntimeClock(frame, oldCalendar);
        if (!frame.animateBackgroundColor)
            DisplayFade_Update(frame.fade);
        if (frame.phase == Runtime::Explore && gActiveGameScene->HasPending() &&
            DisplayFade_GetSpeed(frame.fade) == 0 &&
            !RuntimeActorFlag(frame.map->methods->findActor(frame.map, 0), 0x98))
        {
            QueuedRuntimeEvent event;
            if (gActiveGameScene->Take(event))
                LoadGameScriptSceneById(&frame, event.id, event.argument);
        }
        GameState_RunVBlankFrameTasks(runtime, sprites);
    }
}

#endif

#include "prelude.h"
#include "actor.hh"
#include "g5_irq.hh"
#include "g5_graphics.hh"
#include <stdlib.h>

struct MessageWindow;
EC void SetMessageWindowTextOptions(MessageWindow *, char const *, u16, void const *);
EC void SetMessageWindowText(MessageWindow *, char const *);
EC void SetMessageWindowPortrait(MessageWindow *, u32);
EC void DestroyMessageWindow(MessageWindow *, u32);
EC void HardwareContext_Destroy(void *, u32);
EC u8 const gBaseTextSubstitutionsVTable[] asm("vtable_unk_080E76F8");
struct JoybusDialogue
{
    STRUCT_PAD(0x00, 0x1C8);
    u32 windowStorage;
    STRUCT_PAD(0x1CC, 0x1D4);
    u32 nextStep;
    STRUCT_PAD(0x1D8, 0x3D8);
    u32 transferWord;
    u32 expectedWord;
};

struct JoybusSceneStatus;
struct JoybusSceneStatusVtable
{
    STRUCT_PAD(0x00, 0x4C);
    u32 (*isBusy)(JoybusSceneStatus *);
};
struct JoybusTransferStatus
{
    u32 prefix;
    u32 receivedWord;
};
struct JoybusSceneStatus
{
    JoybusSceneStatusVtable const * vtable;
    STRUCT_PAD(0x04, 0x14);
    JoybusTransferStatus * transfer;
    u32 expectedWord;
    STRUCT_PAD(0x1C, 0x1B8);
    u8 useTransferFlags;
    u8 firstFlag;
    u8 secondFlag;
    u8 thirdFlag;
};
struct HardwareContext;
EC u32 ReadPressedKeysWithoutNarrowing(HardwareContext *) asm("HardwareContext_GetPressedKeys");

struct VBlankCallbackTask;
struct VBlankCallbackMethods
{
    u32 prefix[2];
    void (*run)(VBlankCallbackTask *);
};
struct VBlankCallbackTask
{
    u32 prefix[2];
    VBlankCallbackMethods const * methods;
};
EC void DispatchVBlankTaskListInterrupt();
EC void DispatchMenuScanlineInterrupt();
EC u16 Irq_Disable(u16);
EC u16 Irq_Enable(u16);
EC u16 Irq_AcknowledgeAndEnable(u16);
struct ScanlineIrqRegistration
{
    VBlankCallbackTask * rootTask;
    u16 previousMask;
    ScanlineIrqRegistration * previous;
    void const * activeVtable;
    G5IrqHandler previousCallback;
    void const * subscriptionVtable;
};
EC ScanlineIrqRegistration * gVBlankRegistration asm("gUnk_03000410");
EC ScanlineIrqRegistration * gMenuRegistration asm("gUnk_03000414");
EC u8 const gVBlankSubscriptionBaseVtable[] asm("vtable_unk_080E5B3C");
EC u8 const gVBlankRegistrationVtable[] asm("vtable_unk_080E5B48");
EC u8 const gVBlankRegistrationBaseVtable[] asm("vtable_unk_080E5B54");
EC u8 const gMenuSubscriptionBaseVtable[] asm("vtable_unk_080E857C");
EC u8 const gMenuRegistrationVtable[] asm("vtable_unk_080E8588");
EC u8 const gMenuRegistrationBaseVtable[] asm("vtable_unk_080E8594");
EC void DestroyVBlankIrqRegistration(ScanlineIrqRegistration *, u32);
EC u8 const gVBlankIrqSubscriptionVtable[];
EC u8 const gVBlankRootTaskListVtable[];
struct VBlankTaskListOwner
{
    STRUCT_PAD(0x00, 0x08);
    void const * vtable;
    STRUCT_PAD(0x0C, 0x1C);
    ScanlineIrqRegistration subscription;
};
EC void IrqTaskList_Destroy(void *, u32);

struct ClockUploadTask
{
    STRUCT_PAD(0x00, 0x0C);
    void const * source;
    void * destination;
    u32 byteCount;
};
EC void Dma3_Copy(void const *, void *, u32);

struct MapSpriteResource;
EC void DestroyMapSpriteResource(MapSpriteResource *, u32);
EC u8 const gBaseReactionSpriteVTable[] asm("vtable_unk_080E65E0");
struct LayeredReactionSprite
{
    u32 link;
    void const * vtable;
    STRUCT_PAD(0x08, 0x48);
    STRUCT_PAD(0x48, 0x8C);
};
struct ActivityWanderController;
struct ActivityWanderState;
struct ActivityDrawSprite;
struct ActivityDrawCamera;
struct LinkonceActivityState
{
    STRUCT_PAD(0x00, 0x04);
    u16 animation;
    STRUCT_PAD(0x06, 0x30);
    u8 animator[0x14];
    u8 refreshFrame;
    u8 frameFlags;
    u8 animationFinished;
    u8 holdAnimation;
    STRUCT_PAD(0x48, 0x50);
    u32 direction;
    i16 x;
    i16 y;
    STRUCT_PAD(0x58, 0x78);
    u8 savedMode;
    u8 savedPhase;
    STRUCT_PAD(0x7A, 0x84);
    i8 elevation;
};
struct ActivityVariantSave
{
    u8 kind : 4;
    u8 flags : 4;
    u32 direction;
    i16 x;
    i16 y;
    u8 mode : 4;
    u8 phase : 4;
};
EC u32 UpdateActivityNpcWandering(ActivityWanderController *, ActivityWanderState *, i32);
EC void SetSpriteAnimatorClip(void *, u32);
EC u32 AdvanceSpriteAnimator(void *);
EC void DrawActivityNpcSprite(ActivityDrawSprite *, ActivityDrawCamera *, void *, void *, i32, i32, i32, u32);

struct ScriptSceneMethods;
struct ScriptActorMethods;
struct ScriptActor
{
    STRUCT_PAD(0x00, 0x14);
    ScriptActorMethods const * methods;
};
struct ScriptActorMethods
{
    STRUCT_PAD(0x00, 0x3C);
    void (*reset)(ScriptActor *, u32);
};
struct GameScriptSceneState
{
    ScriptSceneMethods const * methods;
};
struct ScriptSceneMethods
{
    STRUCT_PAD(0x00, 0x40);
    ScriptActor * (*getActor)(GameScriptSceneState *, u32);
    STRUCT_PAD(0x44, 0x124);
    void (*refresh)(GameScriptSceneState *);
};
struct GameScriptRuntimeView
{
    STRUCT_PAD(0x00, 0x9C);
    u32 pendingCommand;
    STRUCT_PAD(0xA0, 0xA8);
    GameScriptSceneState * scene;
};
struct ScriptEngine;
EC void LoadSceneScriptById(ScriptEngine *, i32, i32) asm("LoadById__12ScriptEngineii");
EC u8 * gActiveGameScene;
EC void RefreshGameScriptScene(GameScriptRuntimeView *);
struct ChildhoodMemoryPanel
{
    STRUCT_PAD(0x00, 0x10);
    MessageWindow * messageWindow;
    STRUCT_PAD(0x14, 0x6428);
    void const * textSubstitutionsVtable;
};
struct ReportBufferOwner
{
    void * buffer;
    STRUCT_PAD(0x04, 0x10);
    void * secondBuffer;
    STRUCT_PAD(0x14, 0x20);
    void * thirdBuffer;
};
struct IndexNode
{
    u32 color;
    IndexNode * parent;
    IndexNode * left;
    IndexNode * right;
};
EC char const gJoybusFirstPromptText[] asm("gUnk_081004E0");
EC char const gJoybusSecondPromptText[] asm("gUnk_08100524");
EC char const gJoybusThirdPromptText[] asm("gUnk_08100540");
EC char const gJoybusTransferPromptText[] asm("gUnk_08100558");
EC char const gAlternateJoybusFirstPromptText[] asm("gUnk_08100594");
EC char const gAlternateJoybusSecondPromptText[] asm("gUnk_081005D8");
EC char const gAlternateJoybusTransferPromptText[] asm("gUnk_081005EC");

EC void (*gAllocationFailureHandler)() asm("gUnk_03000CD4");
EC void * __builtin_new(u32);
struct LayeredActorGraphics;
EC LayeredActorGraphics * InitializeSideActorSpriteLayers(LayeredActorGraphics *, void *, u32, u32, u32, u32, u32, bool);
struct OwnedSceneMember;
struct OwnedSceneMemberVtable
{
    u32 prefix[2];
    void (*destroy)(OwnedSceneMember *, u32);
};
struct OwnedSceneMember
{
    OwnedSceneMemberVtable const * vtable;
};
struct OwnedSceneResource
{
    void * context;
    OwnedSceneMemberVtable const * vtable;
};
struct LayeredSceneOwner
{
    void * vtable;
    OwnedSceneResource * resource;
    OwnedSceneMember * scene;
};
EC void Scene_DestroyBase(void *, u32);

#define LINKONCE_END(section) asm(".pushsection " section ",\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.before_animal_assignment.080D3BC0") void* RetryAllocationWithFailureHandler(u32 size)
{
    void * storage;
    do
    {
        void (*handler)() = gAllocationFailureHandler;
        if (!handler)
            for (;;) {}
        handler();
        storage = malloc(size);
    }
    while (!storage);
    return storage;
}
LINKONCE_END(".text.linkonce.before_animal_assignment.080D3BC0")

EC SECTION(".text.linkonce.after_animal_assignment.080D78E0") void DispatchVBlankTaskListInterrupt()
{
    register VBlankCallbackTask * task asm("r0") = gVBlankRegistration->rootTask;
    asm("" : "+l"(task));
    register void (*run)(VBlankCallbackTask *) asm("r1") = task->methods->run;
    asm("" : "+l"(run));
    run(task);
}
LINKONCE_END(".text.linkonce.after_animal_assignment.080D78E0")

EC SECTION(".text.linkonce.after_animal_assignment.080D78F8") ScanlineIrqRegistration* InitializeVBlankIrqRegistration(ScanlineIrqRegistration * registration, VBlankCallbackTask ** task)
{
    registration->subscriptionVtable = gVBlankSubscriptionBaseVtable;
    registration->rootTask = *task;
    register u16 enabledMask asm("r4") = 1;
    asm("" : "+l"(enabledMask));
    enabledMask &= Irq_Disable(1);
    asm("" : "+l"(enabledMask));
    registration->previousMask = enabledMask;
    ScanlineIrqRegistration * previous = gVBlankRegistration;
    gVBlankRegistration = registration;
    registration->previous = previous;
    registration->activeVtable = gVBlankRegistrationVtable;
    registration->previousCallback = Irq_SetHandler(0, DispatchVBlankTaskListInterrupt);
    Irq_AcknowledgeAndEnable(1);
    return registration;
}
LINKONCE_END(".text.linkonce.after_animal_assignment.080D78F8")

EC SECTION(".text.linkonce.after_animal_assignment.080D7944") void DestroyVBlankIrqRegistration(ScanlineIrqRegistration * registration, u32 flags)
{
    registration->subscriptionVtable = gVBlankSubscriptionBaseVtable;
    Irq_Disable(1);
    Irq_SetHandler(0, registration->previousCallback);
    registration->activeVtable = gVBlankRegistrationBaseVtable;
    gVBlankRegistration = registration->previous;
    if (registration->previousMask)
        Irq_Enable(registration->previousMask);
    flags &= 1;
    asm("" : "+l"(flags));
    if (flags)
        delete reinterpret_cast<u8 *>(registration);
}
LINKONCE_END(".text.linkonce.after_animal_assignment.080D7944")

EC SECTION(".text.linkonce.after_animal_assignment.080D79CC") void DestroyVBlankTaskListOwnerFromRegistration(u8 * registration, u32 flags)
{
    VBlankTaskListOwner * owner = reinterpret_cast<VBlankTaskListOwner *>(registration - 0x1C);
    owner->subscription.subscriptionVtable = gVBlankIrqSubscriptionVtable;
    owner->vtable = gVBlankRootTaskListVtable;
    DestroyVBlankIrqRegistration(reinterpret_cast<ScanlineIrqRegistration *>(registration), 0);
    IrqTaskList_Destroy(owner, flags);
}
LINKONCE_END(".text.linkonce.after_animal_assignment.080D79CC")

EC SECTION(".text.linkonce.after_animal_assignment.080D7AD4") void DestroyVBlankTaskListOwner(VBlankTaskListOwner * owner, u32 flags)
{
    owner->subscription.subscriptionVtable = gVBlankIrqSubscriptionVtable;
    owner->vtable = gVBlankRootTaskListVtable;
    DestroyVBlankIrqRegistration(&owner->subscription, 0);
    IrqTaskList_Destroy(owner, flags);
}
LINKONCE_END(".text.linkonce.after_animal_assignment.080D7AD4")

EC SECTION(".text.linkonce.before_npc_wrappers.080D7F08") void ResetGameScriptSceneActors(GameScriptRuntimeView * runtime)
{
    register u32 id asm("r4") = 1;
    asm("" : "+l"(id));
    GameScriptSceneState * volatile * sceneSlot = &runtime->scene;
    asm("" : "+l"(sceneSlot));
    do
    {
        GameScriptSceneState * scene = *sceneSlot;
        ScriptActor * actor = scene->methods->getActor(scene, id);
        if (actor)
            actor->methods->reset(actor, 3);
        ++id;
    }
    while (id <= 35);
}
LINKONCE_END(".text.linkonce.before_npc_wrappers.080D7F08")

EC SECTION(".text.linkonce.before_npc_wrappers.080D7F3C") void RefreshGameScriptScene(GameScriptRuntimeView * runtime)
{
    GameScriptSceneState * scene = runtime->scene;
    scene->methods->refresh(scene);
    runtime->pendingCommand = 2;
}
LINKONCE_END(".text.linkonce.before_npc_wrappers.080D7F3C")

EC SECTION(".text.linkonce.before_npc_wrappers.080DC294") void LoadGameScriptSceneById(GameScriptRuntimeView * runtime, i32 eventId, i32 scriptId)
{
    LoadSceneScriptById(reinterpret_cast<ScriptEngine *>(gActiveGameScene + 8), eventId, scriptId);
    RefreshGameScriptScene(runtime);
}
LINKONCE_END(".text.linkonce.before_npc_wrappers.080DC294")

EC SECTION(".text.linkonce.before_npc_wrappers.080DC2B4")
void LoadGameScriptSceneAtPosition(GameScriptRuntimeView * runtime, u32 map, u32 x, u32 y)
{
    typedef void (*LoadScene)(GameScriptSceneState *, Location const *, u32);
    GameScriptSceneState * scene = runtime->scene;
    LoadScene const * entry = reinterpret_cast<LoadScene const *>(scene->methods) + 0xB4 / sizeof(LoadScene);
    Location location(map, x, y);
    (*entry)(scene, &location, 1);
    ResetGameScriptSceneActors(runtime);
}
LINKONCE_END(".text.linkonce.before_npc_wrappers.080DC2B4")

EC SECTION(".text.linkonce.before_npc_wrappers.080DC724") void DestroyLayeredReactionSprite(LayeredReactionSprite * sprite, u32 flags)
{
    u8 * data = reinterpret_cast<u8 *>(sprite);
    DestroyMapSpriteResource(reinterpret_cast<MapSpriteResource *>(data + 0x8C), 2);
    DestroyMapSpriteResource(reinterpret_cast<MapSpriteResource *>(data + 0x48), 2);
    DestroyMapSpriteResource(reinterpret_cast<MapSpriteResource *>(data + 0x08), 2);
    sprite->vtable = gBaseReactionSpriteVTable;
    if (flags & 1)
        delete data;
}
LINKONCE_END(".text.linkonce.before_npc_wrappers.080DC724")

EC SECTION(".text.linkonce.after_npc_wrappers.080DD3D4") void UpdatePairedActivityAnimation(LinkonceActivityState * sprite)
{
    if (!sprite->holdAnimation)
    {
        if (i32(AdvanceSpriteAnimator(sprite->animator) << 30) < 0)
            sprite->refreshFrame = 1;
    }
    else
        sprite->holdAnimation = 0;
}
LINKONCE_END(".text.linkonce.after_npc_wrappers.080DD3D4")

#define UPDATE_ACTIVITY_WANDERING(section, name, speed, animationBase) \
    EC SECTION(section) void name(LinkonceActivityState * sprite) \
    { \
        if (UpdateActivityNpcWandering(reinterpret_cast<ActivityWanderController *>(sprite), \
                                       reinterpret_cast<ActivityWanderState *>(&sprite->direction), speed)) \
        { \
            u32 animation = sprite->direction + animationBase; \
            if (sprite->animation != animation) \
            { \
                SetSpriteAnimatorClip(sprite->animator, animation); \
                sprite->refreshFrame = 1; \
                sprite->animationFinished = 0; \
                sprite->holdAnimation = 1; \
                sprite->animation = animation; \
            } \
        } \
    } \
    LINKONCE_END(section)

UPDATE_ACTIVITY_WANDERING(".text.linkonce.after_npc_wrappers.080DD540", UpdateActivitySpriteWanderingVariant10, 65536, 2473)
UPDATE_ACTIVITY_WANDERING(".text.linkonce.after_npc_wrappers.080DDEC4", UpdateActivitySpriteWanderingVariant4, 8192, 2054)
UPDATE_ACTIVITY_WANDERING(".text.linkonce.after_npc_wrappers.080DDF68", UpdateActivitySpriteWanderingVariant3, 16384, 987)
UPDATE_ACTIVITY_WANDERING(".text.linkonce.after_npc_wrappers.080DE00C", UpdateActivitySpriteWanderingVariant2, 32768, 16)

#undef UPDATE_ACTIVITY_WANDERING

EC SECTION(".text.linkonce.after_npc_wrappers.080DD944") void SaveActivitySpriteVariant6(LinkonceActivityState * sprite, ActivityVariantSave * saved)
{
    saved->kind = 6;
    saved->direction = sprite->direction;
    saved->x = sprite->x;
    saved->y = sprite->y;
    saved->mode = sprite->savedMode;
    saved->phase = sprite->savedPhase;
}
LINKONCE_END(".text.linkonce.after_npc_wrappers.080DD944")

EC SECTION(".text.linkonce.after_npc_wrappers.080DD994") void DrawActivitySpriteVariant6(LinkonceActivityState * sprite, ActivityDrawCamera * camera, void * sprites, void * tiles)
{
    DrawActivityNpcSprite(reinterpret_cast<ActivityDrawSprite *>(sprite), camera, sprites, tiles, sprite->x, sprite->y, sprite->elevation, 1);
}
LINKONCE_END(".text.linkonce.after_npc_wrappers.080DD994")

EC SECTION(".text.linkonce.after_npc_wrappers.080E0D50") bool RunClockUploadTask(ClockUploadTask * task)
{
    register void const * source asm("r3") = task->source;
    asm("" : "+l"(source));
    Dma3_Copy(source, task->destination, task->byteCount);
    return false;
}
LINKONCE_END(".text.linkonce.after_npc_wrappers.080E0D50")

EC SECTION(".text.linkonce.after_childhood_memory.080E19F8") void DestroyChildhoodMemoryDialogue(ChildhoodMemoryPanel * panel, u32 flags)
{
    panel->textSubstitutionsVtable = gBaseTextSubstitutionsVTable;
    if (panel->messageWindow)
        DestroyMessageWindow(panel->messageWindow, 3);
    HardwareContext_Destroy(panel, flags);
}
LINKONCE_END(".text.linkonce.after_childhood_memory.080E19F8")

EC SECTION(".text.linkonce.after_farm_report.080E20C0") void DestroyFarmReportBuffers(ReportBufferOwner * owner, u32 flags)
{
    if (owner->thirdBuffer)
        free(owner->thirdBuffer);
    if (owner->secondBuffer)
        free(owner->secondBuffer);
    if (owner->buffer)
        free(owner->buffer);
    if (flags & 1)
        delete reinterpret_cast<u8 *>(owner);
}
LINKONCE_END(".text.linkonce.after_farm_report.080E20C0")

EC SECTION(".text.linkonce.after_farm_report.080E2170") void RotateFarmReportIndexLeft(IndexNode * node, IndexNode * & root)
{
    IndexNode * child = node->right;
    node->right = child->left;
    if (child->left)
        child->left->parent = node;
    child->parent = node->parent;
    if (node == root)
        root = child;
    else if (node == node->parent->left)
        node->parent->left = child;
    else
        node->parent->right = child;
    child->left = node;
        node->parent = child;
}
LINKONCE_END(".text.linkonce.after_farm_report.080E2170")

EC SECTION(".text.linkonce.after_farm_report.080E21A8") void RotateFarmReportIndexRight(IndexNode * node, IndexNode * & root)
{
    IndexNode * child = node->left;
    node->left = child->right;
    if (child->right)
        child->right->parent = node;
    child->parent = node->parent;
    if (node == root)
        root = child;
    else if (node == node->parent->right)
        node->parent->right = child;
    else
        node->parent->left = child;
    child->right = node;
        node->parent = child;
}
LINKONCE_END(".text.linkonce.after_farm_report.080E21A8")

EC SECTION(".text.linkonce.after_farm_report.080E2B28") IndexNode* AdvanceMenuResourceIndex(IndexNode * node)
{
    if (node->right)
    {
        node = node->right;
        while (node->left)
            node = node->left;
    }
    else
    {
        IndexNode * parent = node->parent;
        while (node == parent->right)
        {
            node = parent;
            parent = parent->parent;
        }
        if (node->right != parent)
            node = parent;
    }
    return node;
}
LINKONCE_END(".text.linkonce.after_farm_report.080E2B28")

#define SHOW_JOYBUS_PROMPT(section, name, text, portrait) \
    EC SECTION(section) void name(JoybusDialogue * dialogue) \
    { \
        MessageWindow * window = reinterpret_cast<MessageWindow *>(&dialogue->windowStorage); \
        SetMessageWindowTextOptions(window, text, 0, 0); \
        SetMessageWindowPortrait(window, portrait); \
    } \
    LINKONCE_END(section)

SHOW_JOYBUS_PROMPT(".text.linkonce.after_farm_report.080E35E8", ShowJoybusFirstPrompt, gJoybusFirstPromptText, 57)
SHOW_JOYBUS_PROMPT(".text.linkonce.after_farm_report.080E3628", ShowJoybusSecondPrompt, gJoybusSecondPromptText, 56)
SHOW_JOYBUS_PROMPT(".text.linkonce.after_farm_report.080E3650", ShowJoybusThirdPrompt, gJoybusThirdPromptText, 56)
SHOW_JOYBUS_PROMPT(".text.linkonce.after_farm_report.080E3734", ShowAlternateJoybusFirstPrompt, gAlternateJoybusFirstPromptText, 56)

#undef SHOW_JOYBUS_PROMPT

#define DEFINE_JOYBUS_CANCEL_CHECK(section, name) \
    EC SECTION(section) bool name(u8 * interface) \
    { \
        u32 pressed = ReadPressedKeysWithoutNarrowing(reinterpret_cast<HardwareContext *>(interface - 8)); \
        register u32 cancel asm("r0") = static_cast<u8>(pressed & 2); \
        asm("" : "+l"(cancel)); \
        return static_cast<u32>(-static_cast<i32>(cancel)) >> 31; \
    } \
    LINKONCE_END(section)

DEFINE_JOYBUS_CANCEL_CHECK(".text.linkonce.after_farm_report.080E3610", WasJoybusSceneCancelPressed)
DEFINE_JOYBUS_CANCEL_CHECK(".text.linkonce.after_farm_report.080E375C", WasAlternateJoybusSceneCancelPressed)

#undef DEFINE_JOYBUS_CANCEL_CHECK

EC SECTION(".text.linkonce.after_farm_report.080E3678") void ShowJoybusTransferPrompt(JoybusDialogue * dialogue)
{
    dialogue->transferWord = 0;
    dialogue->expectedWord = 0;
    MessageWindow * window = reinterpret_cast<MessageWindow *>(&dialogue->windowStorage);
    SetMessageWindowTextOptions(window, gJoybusTransferPromptText, 0, 0);
    SetMessageWindowPortrait(window, 58);
}
LINKONCE_END(".text.linkonce.after_farm_report.080E3678")

EC SECTION(".text.linkonce.after_farm_report.080E3774") void ShowAlternateJoybusSecondPrompt(JoybusDialogue * dialogue)
{
    MessageWindow * window = reinterpret_cast<MessageWindow *>(&dialogue->windowStorage);
    SetMessageWindowText(window, gAlternateJoybusSecondPromptText);
    SetMessageWindowPortrait(window, 56);
}
LINKONCE_END(".text.linkonce.after_farm_report.080E3774")

EC SECTION(".text.linkonce.after_farm_report.080E379C") void ShowAlternateJoybusTransferPrompt(JoybusDialogue * dialogue)
{
    dialogue->transferWord = 0;
    dialogue->expectedWord = 0;
    MessageWindow * window = reinterpret_cast<MessageWindow *>(&dialogue->windowStorage);
    SetMessageWindowText(window, gAlternateJoybusTransferPromptText);
    SetMessageWindowPortrait(window, 58);
    dialogue->nextStep = 4;
}
LINKONCE_END(".text.linkonce.after_farm_report.080E379C")

EC SECTION(".text.linkonce.after_farm_report.080E38B0") u32 JoybusSceneHasUnexpectedTransferWord(JoybusSceneStatus * scene)
{
    if (scene->useTransferFlags)
        return scene->secondFlag;
    u32 word = scene->transfer->receivedWord;
    if (word != 0 && word != scene->expectedWord)
        return 1;
    return 0;
}
LINKONCE_END(".text.linkonce.after_farm_report.080E38B0")

EC SECTION(".text.linkonce.after_farm_report.080E38E0") u32 JoybusSceneTransferIsReady(JoybusSceneStatus * scene)
{
    if (scene->useTransferFlags)
        return scene->firstFlag;
    if (scene->vtable->isBusy(scene) == 0)
        return 1;
    return 0;
}
LINKONCE_END(".text.linkonce.after_farm_report.080E38E0")

EC SECTION(".text.linkonce.after_farm_report.080E3A9C") void SetJoybusExchangeDisplayMode(JoybusSceneStatus * scene, u32 mode)
{
    register u8 * display asm("r3") = reinterpret_cast<u8 *>(scene);
    register u32 offset asm("r4");
    register u8 value asm("r2");
    register u8 * lastSlot asm("r0");
    switch (mode)
    {
    case 0:
        {
            register u32 field asm("r0") = offsetof(JoybusSceneStatus, useTransferFlags);
            register u8 * slot asm("r1") = display + field;
            *slot = 0;
            return;
        }
    case 1:
        {
            register u32 field asm("r1") = offsetof(JoybusSceneStatus, useTransferFlags);
            register u8 * slot asm("r0") = display + field;
            value = 0;
            register u8 visible asm("r1") = 1;
            *slot = visible;
            offset = offsetof(JoybusSceneStatus, firstFlag);
            goto finishDisplay;
        }

    case 2:
        {
            register u32 field asm("r1") = offsetof(JoybusSceneStatus, useTransferFlags);
            register u8 * slot asm("r0") = display + field;
            value = 0;
            register u8 visible asm("r1") = 1;
            *slot = visible;
            offset = offsetof(JoybusSceneStatus, firstFlag);
            slot = display + offset;
            *slot = visible;
            ++offset;
            slot = display + offset;
            *slot = visible;
            field = offsetof(JoybusSceneStatus, thirdFlag);
            slot = display + field;
            lastSlot = slot;
            goto storeHidden;
        }

    case 3:
        {
            register u32 field asm("r2") = offsetof(JoybusSceneStatus, useTransferFlags);
            asm("" : "+l"(field));
            register u8 * slot asm("r0") = display + field;
            value = 0;
            register u8 visible asm("r1") = 1;
            *slot = visible;
            offset = offsetof(JoybusSceneStatus, firstFlag);
            slot = display + offset;
            *slot = visible;
            ++offset;
            slot = display + offset;
            *slot = value;
            field = offsetof(JoybusSceneStatus, thirdFlag);
            asm("" : "+l"(field));
            slot = display + field;
            *slot = visible;
            return;
        }

    case 4:
        {
            offset = offsetof(JoybusSceneStatus, useTransferFlags);
            register u8 * slot asm("r0") = display + offset;
            value = 0;
            register u8 visible asm("r1") = 1;
            *slot = visible;
            ++offset;
            slot = display + offset;
            *slot = visible;
            register u32 field asm("r1") = offsetof(JoybusSceneStatus, secondFlag);
            slot = display + field;
            *slot = value;
            offset += 2;
        }
    finishDisplay:
        lastSlot = display + offset;
    storeHidden:
        *lastSlot = value;
        break;

    default:
        break;
    }
}
LINKONCE_END(".text.linkonce.after_farm_report.080E3A9C")

EC SECTION(".text.linkonce.after_farm_report.080E41B0") void DestroySceneWithOwnedSceneAndResource(LayeredSceneOwner * owner, u32 flags)
{
    OwnedSceneMember * scene = owner->scene;
    if (scene)
        scene->vtable->destroy(scene, 3);
    OwnedSceneResource * resource = owner->resource;
    if (resource)
        resource->vtable->destroy(reinterpret_cast<OwnedSceneMember *>(resource), 3);
    Scene_DestroyBase(owner, flags);
}
LINKONCE_END(".text.linkonce.after_farm_report.080E41B0")

EC SECTION(".text.linkonce.after_farm_report.080E44E4") LayeredActorGraphics* CreateMapSceneActorGraphics(void * actor)
{
    return InitializeSideActorSpriteLayers(reinterpret_cast<LayeredActorGraphics *>(__builtin_new(0x8C)), actor, 5, 27, 1, 0, 0, false);
}
LINKONCE_END(".text.linkonce.after_farm_report.080E44E4")

EC SECTION(".text.linkonce.after_farm_report.080E542C") ScanlineIrqRegistration* InitializeMenuIrqRegistration(ScanlineIrqRegistration * registration, VBlankCallbackTask ** task)
{
    registration->subscriptionVtable = gMenuSubscriptionBaseVtable;
    registration->rootTask = *task;
    register u16 enabledMask asm("r4") = 4;
    asm("" : "+l"(enabledMask));
    enabledMask &= Irq_Disable(4);
    asm("" : "+l"(enabledMask));
    registration->previousMask = enabledMask;
    ScanlineIrqRegistration * previous = gMenuRegistration;
    gMenuRegistration = registration;
    registration->previous = previous;
    registration->activeVtable = gMenuRegistrationVtable;
    registration->previousCallback = Irq_SetHandler(2, DispatchMenuScanlineInterrupt);
    Irq_AcknowledgeAndEnable(4);
    return registration;
}
LINKONCE_END(".text.linkonce.after_farm_report.080E542C")

EC SECTION(".text.linkonce.after_farm_report.080E5478") void DestroyMenuIrqRegistration(ScanlineIrqRegistration * registration, u32 flags)
{
    registration->subscriptionVtable = gMenuSubscriptionBaseVtable;
    Irq_Disable(4);
    Irq_SetHandler(2, registration->previousCallback);
    registration->activeVtable = gMenuRegistrationBaseVtable;
    gMenuRegistration = registration->previous;
    if (registration->previousMask)
        Irq_Enable(registration->previousMask);
    if (flags & 1)
        delete reinterpret_cast<u8 *>(registration);
}
LINKONCE_END(".text.linkonce.after_farm_report.080E5478")

EC SECTION(".text.linkonce.after_farm_report.080E586C") void ClearDrawCommandListNodes(CommandList * list)
{
    CommandNode * node = list->sentinel->next;
    while (node != list->sentinel)
    {
        CommandNode * current = node;
        node = node->next;
        if (current)
            free(current);
    }
    CommandNode * sentinel = list->sentinel;
    sentinel->next = sentinel;
    sentinel->previous = sentinel;
}
LINKONCE_END(".text.linkonce.after_farm_report.080E586C")

#undef LINKONCE_END

EC void * func_080D3BC0(u32) ALIAS(RetryAllocationWithFailureHandler);
EC ScanlineIrqRegistration * func_080D78F8(ScanlineIrqRegistration *, VBlankCallbackTask **) ALIAS(InitializeVBlankIrqRegistration);
EC void func_080D7944(ScanlineIrqRegistration *, u32) ALIAS(DestroyVBlankIrqRegistration);
EC void func_080D7F08(GameScriptRuntimeView *) ALIAS(ResetGameScriptSceneActors);
EC void func_080D7F3C(GameScriptRuntimeView *) ALIAS(RefreshGameScriptScene);
EC IndexNode * func_080E2B28(IndexNode *) ALIAS(AdvanceMenuResourceIndex);
EC ScanlineIrqRegistration * func_080E542C(ScanlineIrqRegistration *, VBlankCallbackTask **) ALIAS(InitializeMenuIrqRegistration);
EC void func_080E5478(ScanlineIrqRegistration *, u32) ALIAS(DestroyMenuIrqRegistration);
EC void func_080E586C(CommandList *) ALIAS(ClearDrawCommandListNodes);

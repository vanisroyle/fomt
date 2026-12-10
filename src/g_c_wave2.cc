// Harvest Sprite watering minigame scene loop (0x080C0000-0x080C7F58).
#include "prelude.h"

struct SpriteWateringRunFade
{
    u32 active;
    u8 unknown_04[8];
    u8 fade[1];
};

struct SpriteWateringRunTasks;

struct SpriteWateringRunTaskMethods
{
    u8 unknown_00[0x10];
    void (* enqueue)(SpriteWateringRunTasks *, SpriteWateringRunFade *);
};

struct SpriteWateringRunTasks
{
    u8 unknown_00[8];
    SpriteWateringRunTaskMethods const * methods;
};

struct SpriteWateringRunResult
{
    void (** methods)(SpriteWateringRunResult *, u32);
};

struct SpriteWateringRunTransfer
{
    SpriteWateringRunResult ** source;
    SpriteWateringRunResult * value;
};

EC void BlankSpriteWateringDisplay(void *);
EC void * HardwareContext_GetDisplayRegisters(void *);
EC void * HardwareContext_GetState(void *);
EC void * HardwareContext_GetOamBuffer(void *);
EC void * HardwareContext_GetFrameTasks(void *);
EC void * HardwareContext_GetVBlankTasks(void *);
EC void HardwareContext_CommitFrame(void *);
EC void DisplayFade_StartIn(void *, i16, u32, u32);
EC void DisplayFade_StartOut(void *, i16, u32, u32);
EC void AudioPlayer_StartSong(void *, u32);
EC u32 UpdateMessageWindow(void *, void *, void *, void *, void *, void *, void *);
EC void ConfigureSpriteWateringRound(void *);
EC void InitializeSpriteWateringState(void *);
EC void LoadSpriteWateringBackground(void *);
EC void RunSpriteWateringTargetMessage(void *);
EC void RunSpriteWateringRoundIntro(void *);
EC void func_080C16D4(void *);
EC void func_080C2D54(void *);
EC void func_080C3D04(void *);
EC void func_080C5378(void *);
EC void func_080C5710(void *);
EC void func_080C5A6C(void *);
EC void func_080C608C(void *);

EC SECTION(".text.g4_080C12C4") SpriteWateringRunResult ** RunSpriteWateringScene(
    SpriteWateringRunResult ** result, u8 * inputScene) // 0x080C12C4
{
    enum
    {
        FadeTaskOffset = 0x544,
        FadeStep = 0x889,
        MusicPlayerOffset = 0x810,
        PhaseOffset = 0x89c,
        MessageOffset = 0x51c,
        MessageAudioOffset = 0x814,
        WateringSong = 0x22,
        FinishedPhase = 7
    };
    struct Frame
    {
        u16 displayMask;
        SpriteWateringRunResult * temporaryResult;
        SpriteWateringRunTransfer resultTransfer;
        SpriteWateringRunResult ** result;
        void ** message;
        SpriteWateringRunResult ** temporary;
        SpriteWateringRunTransfer * transfer;
    };
    volatile Frame frame;
    frame.result = result;
    register u8 * scene;
    asm ("mov %0, %1" : "=&l" (scene) : "l" (inputScene) : "r0", "r2", "r3", "r4", "r5", "r6");
    BlankSpriteWateringDisplay(scene);
    register u8 * display asm("r0") = static_cast<u8 *>(HardwareContext_GetDisplayRegisters(scene));
    asm ("" : "+l" (display));
    register volatile u16 * displayMask asm("r1") = &frame.displayMask;
    asm ("" : "+l" (displayMask));
    register unsigned visibleLayers asm("r2") = 0x3F;
    asm ("" : "+l" (visibleLayers));
    *displayMask = visibleLayers;
    display += 0x50;
    asm ("" : "+l" (display));
    *reinterpret_cast<u16 *>(display) = visibleLayers;
    register unsigned fadeOffset asm("r0") = FadeTaskOffset;
    asm ("" : "+l" (fadeOffset));
    register SpriteWateringRunFade ** fade asm("r4") = reinterpret_cast<SpriteWateringRunFade **>(
        scene + fadeOffset);
    asm ("" : "+l" (fade));
    register SpriteWateringRunFade * fadeTask asm("r0") = *fade;
    asm ("" : "+l" (fadeTask));
    register u32 fadeStep asm("r1") = FadeStep;
    asm ("" : : "l" (fadeStep));
    DisplayFade_StartIn(fadeTask->fade, FadeStep, 1, 1);
    register SpriteWateringRunTasks * tasks asm("r0") =
        static_cast<SpriteWateringRunTasks *>(HardwareContext_GetFrameTasks(scene));
    asm ("" : "+l" (tasks));
    register SpriteWateringRunTaskMethods const * taskMethods asm("r2") = tasks->methods;
    asm ("" : "+l" (taskMethods));
    register SpriteWateringRunFade * task asm("r1") = *fade;
    asm ("" : "+l" (task));
    taskMethods->enqueue(tasks, task);
    ConfigureSpriteWateringRound(scene);
    InitializeSpriteWateringState(scene);
    LoadSpriteWateringBackground(scene);
    func_080C16D4(scene);
    register unsigned musicOffset asm("r1") = MusicPlayerOffset;
    asm ("" : "+l" (musicOffset));
    AudioPlayer_StartSong(scene + musicOffset, WateringSong);

    register unsigned phaseOffset asm("r1") = PhaseOffset;
    asm ("" : "+l" (phaseOffset));
    register unsigned phase asm("r0");
    asm ("add %0, %1, %2\n\tldr %0, [%0]" : "=&l" (phase) : "l" (scene), "l" (phaseOffset) : "cc", "memory");
    asm ("" : "+l" (phase));
    register SpriteWateringRunResult ** temporary asm("r1");
    asm ("mov %0, sp\n\tadd %0, #16" : "=l" (temporary) : "m" (frame.temporaryResult) : "cc");
    frame.temporary = temporary;
    register SpriteWateringRunTransfer * transfer asm("r1") =
        reinterpret_cast<SpriteWateringRunTransfer *>(temporary + 1);
    asm ("" : "+l" (transfer));
    frame.transfer = transfer;
    if (phase != FinishedPhase)
    {
        do
        {
            HardwareContext_CommitFrame(scene);
            phaseOffset = PhaseOffset;
            asm ("" : "+l" (phaseOffset));
            asm ("add %0, %1, %2\n\tldr %0, [%0]" : "=&l" (phase) : "l" (scene), "l" (phaseOffset) : "cc", "memory");
            asm ("" : "+l" (phase));
            switch (phase)
            {
            case 0:
                func_080C3D04(scene);
                break;
            case 1:
                RunSpriteWateringTargetMessage(scene);
                break;
            case 2:
                func_080C5378(scene);
                break;
            case 3:
                RunSpriteWateringRoundIntro(scene);
                break;
            case 4:
                func_080C5710(scene);
                break;
            case 5:
                func_080C5A6C(scene);
                break;
            case 6:
                func_080C608C(scene);
                break;
            }
            phaseOffset = PhaseOffset;
            asm ("" : "+l" (phaseOffset));
            asm ("add %0, %1, %2\n\tldr %0, [%0]" : "=&l" (phase) : "l" (scene), "l" (phaseOffset) : "cc", "memory");
            asm ("" : "+l" (phase));
        } while (phase != FinishedPhase);
    }

    fadeOffset = FadeTaskOffset;
    asm ("" : "+l" (fadeOffset));
    fade = reinterpret_cast<SpriteWateringRunFade **>(scene + fadeOffset);
    asm ("" : "+l" (fade));
    register SpriteWateringRunFade * outgoingFade asm("r2") = *fade;
    asm ("" : "+l" (outgoingFade));
    register u32 previousLink asm("r1") = outgoingFade->active;
    asm ("" : "+l" (previousLink));
    register i32 linkSign asm("r0") = (0u - previousLink) | previousLink;
    asm ("" : "+l" (linkSign));
    if (linkSign >= 0)
    {
        fadeStep = FadeStep;
        asm ("" : : "l" (fadeStep));
        register SpriteWateringRunFade * outgoingTask asm("r0") = outgoingFade;
        asm ("" : "+l" (outgoingTask));
        DisplayFade_StartOut(outgoingTask->fade, FadeStep, 1, 1);
        tasks = static_cast<SpriteWateringRunTasks *>(HardwareContext_GetFrameTasks(scene));
        asm ("" : "+l" (tasks));
        taskMethods = tasks->methods;
        asm ("" : "+l" (taskMethods));
        task = *fade;
        asm ("" : "+l" (task));
        taskMethods->enqueue(tasks, task);
    }

    fadeTask = *fade;
    asm ("" : "+l" (fadeTask));
    register u32 currentLink asm("r0") = fadeTask->active;
    asm ("" : "+l" (currentLink));
    register i32 currentLinkSign asm("r2") = static_cast<i32>((0u - currentLink) | currentLink);
    asm ("" : "+l" (currentLinkSign));
    if (currentLinkSign < 0)
    {
        register unsigned messageOffset asm("r1") = MessageOffset;
        asm ("" : "+l" (messageOffset));
        frame.message = reinterpret_cast<void **>(scene + messageOffset);
        register unsigned audioOffset asm("r0") = MessageAudioOffset;
        asm ("" : "+l" (audioOffset));
        register void * audio asm("sl") = audioOffset + scene;
        asm ("" : "+h" (audio));
        do
        {
            HardwareContext_CommitFrame(scene);
            register void ** messageSlot asm("r1") = frame.message;
            asm ("" : "+l" (messageSlot));
            register void * currentMessage asm("r1") = *messageSlot;
            asm ("" : "+l" (currentMessage));
            register void * message asm("sb") = currentMessage;
            asm ("" : "+h" (message));
            register void * state asm("r8") = HardwareContext_GetState(scene);
            asm ("" : "+h" (state));
            register void * oam asm("r6") = HardwareContext_GetOamBuffer(scene);
            asm ("" : "+l" (oam));
            register void * registers asm("r5") = HardwareContext_GetDisplayRegisters(scene);
            asm ("" : "+l" (registers));
            register void * frameTasks asm("r4") = HardwareContext_GetFrameTasks(scene);
            asm ("" : "+l" (frameTasks));
            register void * vblankTasks asm("r0") = HardwareContext_GetVBlankTasks(scene);
            asm ("" : "+l" (vblankTasks));
            UpdateMessageWindow(message, state, oam, registers, frameTasks, vblankTasks, ({
                register void * audioArgument asm("r0") = audio;
                asm ("" : "+l" (audioArgument));
                audioArgument;
            }));
            func_080C2D54(scene);
            register unsigned currentFadeOffset asm("r1") = FadeTaskOffset;
            asm ("" : "+l" (currentFadeOffset));
            asm ("add %0, %1, %2\n\tldr %0, [%0]" : "=&l" (fadeTask) : "l" (scene), "l" (currentFadeOffset) : "cc", "memory");
            asm ("" : "+l" (fadeTask));
            currentLink = fadeTask->active;
            asm ("" : "+l" (currentLink));
            currentLinkSign = static_cast<i32>((0u - currentLink) | currentLink);
            asm ("" : "+l" (currentLinkSign));
        } while (currentLinkSign < 0);
    }

    register SpriteWateringRunResult * empty asm("r0") = 0;
    asm ("" : "+l" (empty));
    frame.temporaryResult = empty;
    frame.resultTransfer.source = frame.temporary;
    frame.transfer->value = empty;
    *frame.temporary = empty;
    *frame.result = empty;
    register SpriteWateringRunResult * remaining asm("r1") = frame.temporaryResult;
    asm ("" : "+l" (remaining));
    unsigned remainingAddress;
    asm ("" : "=l" (remainingAddress) : "0" (remaining));
    if (remainingAddress)
    {
        SpriteWateringRunResult * pending = reinterpret_cast<SpriteWateringRunResult *>(remainingAddress);
        pending->methods[2](pending, 3);
    }
    return frame.result;
}

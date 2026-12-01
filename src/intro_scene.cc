#include "intro_scene.hh"
#include "sprite_rendering.hh"

extern char gIntroSceneVtable[] __asm__("vtable_unk_080E5A18");

EC void * __builtin_new(size_t size);
EC IntroSceneTask * IntroScene_InitializeTask(void * storage);
EC void Scene_DestroyBase(void * self, int destructorFlags);

EC IntroSceneOwner * IntroScene_Initialize(IntroSceneOwner * self) SECTION(".text.func_080036F8");
EC IntroSceneOwner * IntroScene_Initialize(IntroSceneOwner * self)
{
    self->vtable = gIntroSceneVtable;
    self->task = IntroScene_InitializeTask(__builtin_new(0x6D34));
    return self;
}

EC void IntroScene_Destroy(IntroSceneOwner * self, int destructorFlags) SECTION(".text.func_0800371C");
EC void IntroScene_Destroy(IntroSceneOwner * self, int destructorFlags)
{
    self->vtable = gIntroSceneVtable;
    delete self->task;
    Scene_DestroyBase(self, destructorFlags);
}

EC IntroSceneOwner * func_080036F8(IntroSceneOwner * self) ALIAS(IntroScene_Initialize);

EC AUnk_0800080C ** IntroScene_RunTask(AUnk_0800080C **, IntroSceneTask *);
EC SECTION(".text.func_0800374C") AUnk_0800080C ** IntroScene_Run(AUnk_0800080C ** result, IntroSceneOwner * self)
{
    struct {
        AUnk_0800080C * next;
        AUnk_0800080C ** volatile transferSource;
        AUnk_0800080C * volatile transferValue;
    } work;
    IntroScene_RunTask(&work.next, self->task);
    register AUnk_0800080C * next asm("r2") = work.next;
    asm("" : "+l"(next));
    register AUnk_0800080C ** source asm("r0") = &work.next;
    asm("" : "+l"(source));
    work.transferSource = source;
    work.transferValue = next;
    register AUnk_0800080C ** owner asm("r1") = source;
    asm("" : "+l"(owner));
    *owner = nullptr;
    *result = next;
    delete work.next;
    return result;
}

EC void Dma3_Fill(u32, void *, u32);
EC void Dma3_Copy(void const *, void *, u32);
EC void Unpack(void const *, void *);
EC void * HardwareContext_GetDisplayRegisters(void *);
extern u8 const gIntroTitleTiles[] asm("gUnk_0874E648");
extern u8 const gIntroTitlePalette[] asm("gUnk_0874EB40");
extern u8 const gIntroTitleTilemap[] asm("gUnk_0874EB60");

#define KEEP_INTRO_REGISTER(v) asm("" : "+l"(v))
#define PIN_INTRO_REGISTER(T,v,r,x) register T v asm(r) = x; KEEP_INTRO_REGISTER(v)

EC SECTION(".text.func_08000F5C") void IntroScene_LoadTitleBackground(IntroSceneTask * task)
{
    u16 volatile displayValue;
    PIN_INTRO_REGISTER(IntroSceneTask *, intro, "r5", task);
    Dma3_Fill(0, reinterpret_cast<void *>(0x06007FE0), 0x20);
    PIN_INTRO_REGISTER(u32, allBits, "r0", 1); allBits = -allBits; KEEP_INTRO_REGISTER(allBits);
    PIN_INTRO_REGISTER(void *, tilemap, "r4", reinterpret_cast<void *>(0x0600F800));
    PIN_INTRO_REGISTER(u32, tilemapBytes, "r2", 0x80); tilemapBytes <<= 4; KEEP_INTRO_REGISTER(tilemapBytes);
    Dma3_Fill(allBits, tilemap, tilemapBytes);
    PIN_INTRO_REGISTER(u8 const *, tiles, "r0", gIntroTitleTiles);
    PIN_INTRO_REGISTER(u32, tilesAddress, "r1", 0xc0); tilesAddress <<= 19; KEEP_INTRO_REGISTER(tilesAddress);
    Unpack(tiles, reinterpret_cast<void *>(tilesAddress));
    PIN_INTRO_REGISTER(u8 const *, palette, "r0", gIntroTitlePalette);
    PIN_INTRO_REGISTER(u32, paletteAddress, "r1", 0xa0); paletteAddress <<= 19; KEEP_INTRO_REGISTER(paletteAddress);
    Dma3_Copy(palette, reinterpret_cast<void *>(paletteAddress), 0x20);
    Unpack(gIntroTitleTilemap, tilemap);
    PIN_INTRO_REGISTER(u16 *, display, "r0", static_cast<u16 *>(HardwareContext_GetDisplayRegisters(intro)));
    PIN_INTRO_REGISTER(u16 volatile *, displayValueAddress, "r1", &displayValue);
    PIN_INTRO_REGISTER(u32, controlBits, "r3", 0x84); controlBits <<= 4; KEEP_INTRO_REGISTER(controlBits);
    PIN_INTRO_REGISTER(u32, control, "r2", controlBits);
    *displayValueAddress = control;
    PIN_INTRO_REGISTER(u32, zero, "r4", 0);
    display[0] = control;
    PIN_INTRO_REGISTER(u16 *, menuBackground, "r0", static_cast<u16 *>(HardwareContext_GetDisplayRegisters(intro)));
    PIN_INTRO_REGISTER(u16 volatile *, backgroundValueAddress, "r2", &displayValue);
    PIN_INTRO_REGISTER(u32, backgroundBits, "r3", 0x1f43);
    PIN_INTRO_REGISTER(u32, background, "r1", backgroundBits);
    *backgroundValueAddress = background;
    menuBackground[7] = background;
    PIN_INTRO_REGISTER(u16 *, scrollX, "r0", static_cast<u16 *>(HardwareContext_GetDisplayRegisters(intro)));
    PIN_INTRO_REGISTER(u16 volatile *, xValue, "r1", &displayValue);
    *xValue = zero;
    scrollX[14] = zero;
    PIN_INTRO_REGISTER(u16 *, scrollY, "r0", static_cast<u16 *>(HardwareContext_GetDisplayRegisters(intro)));
    PIN_INTRO_REGISTER(u16 volatile *, yValue, "r1", &displayValue);
    *yValue = zero;
    scrollY[15] = zero;
}

#undef KEEP_INTRO_REGISTER
#undef PIN_INTRO_REGISTER

EC void IntroScene_ShowTitle(IntroSceneTask *);
EC int IntroScene_RunAnimation(IntroSceneTask *);
extern char const gTitleToMenuVtable[] asm("vtable_unk_080E59FC");
extern char const gTitleToNewGameVtable[] asm("vtable_unk_080E59EC");

#define PIN_INTRO_TASK_REGISTER(T, n, r, v) register T n asm(r) = v; asm("" : "+l"(n))

EC SECTION(".text.func_08000D64") AUnk_0800080C ** IntroScene_RunTask(AUnk_0800080C ** output, IntroSceneTask * task)
{
    struct {
        AUnk_0800080C * next;
        AUnk_0800080C ** volatile menuSource;
        AUnk_0800080C * volatile menuValue;
        AUnk_0800080C ** volatile setupSource;
        AUnk_0800080C * volatile setupValue;
    } transfer;
    PIN_INTRO_TASK_REGISTER(AUnk_0800080C **, result, "r6", output);
    PIN_INTRO_TASK_REGISTER(IntroSceneTask *, intro, "r5", task);
    u32 repeat;
    register u32 a asm("r0"), b asm("r1"), c asm("r2"), d asm("r3"), e asm("r4");
    asm("" : "=l"(a), "=l"(b), "=l"(c), "=l"(d), "=l"(e));
    // Clear the loop flag in the only available low register.
    asm volatile("mov %0, #0" : "=&l"(repeat) : "l"(a), "l"(b), "l"(c), "l"(d), "l"(e), "l"(intro), "l"(result));
    PIN_INTRO_TASK_REGISTER(u32, phaseOffset, "r0", 0x6d28);
    PIN_INTRO_TASK_REGISTER(u32 *, phase, "r4", reinterpret_cast<u32 *>(reinterpret_cast<u8 *>(intro) + phaseOffset));
    do {
        register u32 nextPhase asm("r0");
        PIN_INTRO_TASK_REGISTER(u32, currentPhase, "r0", *phase);
        if (currentPhase == 0) goto title;
        if (currentPhase == 1) goto animation;
        goto repeatPhase;

    title:
        IntroScene_ShowTitle(intro);
        nextPhase = 1;
        asm("" : "+l"(nextPhase));
        goto storePhase;
    animation:
        if (IntroScene_RunAnimation(intro) == 1) break;
        nextPhase = 0;
        asm("" : "+l"(nextPhase));
    storePhase:
        *phase = nextPhase;
    repeatPhase:
        ;
    } while (repeat == 0);
    PIN_INTRO_TASK_REGISTER(u32, choiceOffset, "r1", 0x6c6e);
    PIN_INTRO_TASK_REGISTER(signed char *, choice, "r0", reinterpret_cast<signed char *>(reinterpret_cast<u8 *>(intro) + choiceOffset));
    PIN_INTRO_TASK_REGISTER(u32, start, "r4", 0);
    // Read the signed transition flag with the cleared register as index.
    asm("ldsb %0, [%1, %0]" : "+l"(start) : "l"(choice));
    if (!start) {
        PIN_INTRO_TASK_REGISTER(AUnk_0800080C *, menuTransition, "r0", static_cast<AUnk_0800080C *>(__builtin_new(4)));
        PIN_INTRO_TASK_REGISTER(char const *, vtable, "r1", gTitleToMenuVtable);
        *reinterpret_cast<char const **>(menuTransition) = vtable;
        transfer.next = menuTransition;
        PIN_INTRO_TASK_REGISTER(AUnk_0800080C **, source, "r1", &transfer.next);
        transfer.menuSource = source;
        transfer.menuValue = menuTransition;
        *source = reinterpret_cast<AUnk_0800080C *>(start);
        *result = menuTransition;
        register AUnk_0800080C * abandoned asm("r1") = transfer.next;
        // Destroy any untransferred transition and skip the intervening constants.
        asm volatile("cmp r1, #0\n\tbeq .LIntroRunTaskDone\n\tldr r0, [r1]\n\tldr r2, [r0, #8]\n\tadd r0, r1, #0\n\tmov r1, #3\n\tbl _call_via_r2"
            : "+l"(abandoned) : : "r0", "r2", "r3", "lr", "memory", "cc");
    } else {
        PIN_INTRO_TASK_REGISTER(AUnk_0800080C *, setupTransition, "r0", static_cast<AUnk_0800080C *>(__builtin_new(4)));
        PIN_INTRO_TASK_REGISTER(char const *, vtable, "r1", gTitleToNewGameVtable);
        *reinterpret_cast<char const **>(setupTransition) = vtable;
        transfer.next = setupTransition;
        PIN_INTRO_TASK_REGISTER(AUnk_0800080C **, source, "r1", &transfer.next);
        transfer.setupSource = source;
        transfer.setupValue = setupTransition;
        PIN_INTRO_TASK_REGISTER(AUnk_0800080C **, owner, "r2", source);
        PIN_INTRO_TASK_REGISTER(u32, null, "r1", 0);
        *owner = reinterpret_cast<AUnk_0800080C *>(null);
        *result = setupTransition;
        delete transfer.next;
    }
    asm volatile(".LIntroRunTaskDone:");
    return result;
}

#undef PIN_INTRO_TASK_REGISTER

struct IntroFadeTask;
struct IntroFrameTasks;
struct IntroFadeVtable {
    u32 slots[3];
    void (*destroy)(IntroFadeTask *, u32);
    void (*append)(IntroFrameTasks *, IntroFadeTask *);
};
struct IntroFrameTasks { u32 links[2]; IntroFadeVtable * vtable; };
struct IntroFadeTask { u32 previousLink, next; IntroFadeVtable * vtable; void * state; };

extern IntroFadeVtable gIntroFadeVtable asm("gDisplayFadeTaskVtable");
EC void HardwareContext_ForceBlank(void *);
EC IntroFrameTasks * HardwareContext_GetFrameTasks(void *);
EC void HardwareContext_CommitFrame(void *);
EC void HardwareContext_UpdateKeys(void *);
EC u32 HardwareContext_GetPressedKeys(void *);
EC void DisplayFade_Initialize(void **, void *);
EC void StartIntroFadeIn(void **, u32, u32, u32) asm("DisplayFade_StartIn");
EC void StartIntroFadeOut(void **, u32, u32, u32) asm("DisplayFade_StartOut");
EC void AudioPlayer_StartSong(void *, u32);

#define PIN_TITLE_REGISTER(T, n, r, v) register T n asm(r) = v; asm("" : "+l"(n))
// Read the owned fade task from its fixed stack slot.
#define LOAD_TITLE_FADE(n, r) register IntroFadeTask * n asm(r); asm volatile("ldr %0, [sp, #4]" : "=l"(n) : : "memory")

EC SECTION(".text.func_08000E1C") void IntroScene_ShowTitle(IntroSceneTask * task)
{
    struct { u16 volatile blend; IntroFadeTask * volatile fade; } work;
    IntroSceneTask * intro;
    register u32 a asm("r0") = reinterpret_cast<u32>(task);
    register u32 e asm("r4"), f asm("r5"), g asm("r6");
    asm("" : "=l"(e), "=l"(f), "=l"(g));
    // Preserve the intro task pointer across the force-blank call.
    asm volatile("add %0, %1, #0\n\tbl HardwareContext_ForceBlank"
        : "=&l"(intro), "+l"(a) : "l"(e), "l"(f), "l"(g) : "r1", "r2", "r3", "lr", "cc", "memory");
    IntroScene_LoadTitleBackground(intro);
    PIN_TITLE_REGISTER(u8 *, registers, "r0", static_cast<u8 *>(HardwareContext_GetDisplayRegisters(intro)));
    PIN_TITLE_REGISTER(u16 volatile *, blend, "r1", &work.blend);
    PIN_TITLE_REGISTER(u32, layers, "r2", 0x3f);
    *blend = layers;
    registers += 0x50; asm("" : "+l"(registers));
    *reinterpret_cast<u16 *>(registers) = layers;
    PIN_TITLE_REGISTER(IntroFadeTask *, fade, "r4", static_cast<IntroFadeTask *>(__builtin_new(0x10)));
    PIN_TITLE_REGISTER(void *, fadeRegisters, "r1", HardwareContext_GetDisplayRegisters(intro));
    PIN_TITLE_REGISTER(u32, finished, "r6", 0);
    fade->previousLink = finished;
    fade->next = finished;
    PIN_TITLE_REGISTER(IntroFadeVtable *, fadeVtable, "r0", &gIntroFadeVtable);
    fade->vtable = fadeVtable;
    PIN_TITLE_REGISTER(void **, state, "r5", &fade->state);
    DisplayFade_Initialize(state, fadeRegisters);
    work.fade = fade;
    PIN_TITLE_REGISTER(u32, blendMode, "r1", 0x889);
    StartIntroFadeIn(state, blendMode, 1, 0);
    PIN_TITLE_REGISTER(IntroFrameTasks *, frames, "r0", HardwareContext_GetFrameTasks(intro));
    PIN_TITLE_REGISTER(IntroFadeVtable *, frameVtable, "r2", frames->vtable);
    LOAD_TITLE_FADE(titleFade, "r1");
    frameVtable->append(frames, titleFade);
    PIN_TITLE_REGISTER(u32, startPhaseOffset, "r1", 0x6d32);
    PIN_TITLE_REGISTER(i16 *, startPhase, "r0", reinterpret_cast<i16 *>(reinterpret_cast<u8 *>(intro) + startPhaseOffset));
    *startPhase = finished;
    PIN_TITLE_REGISTER(u32 *, audio, "r0", reinterpret_cast<u32 *>(reinterpret_cast<u8 *>(intro) + 8));
    AudioPlayer_StartSong(audio, 0);
    PIN_TITLE_REGISTER(u32, phaseOffset, "r0", 0x6d32);
    PIN_TITLE_REGISTER(i16 *, phase, "r5", reinterpret_cast<i16 *>(reinterpret_cast<u8 *>(intro) + phaseOffset));
    do {
        HardwareContext_CommitFrame(intro);
        HardwareContext_UpdateKeys(intro);
        int current;
        register u32 index asm("r1");
        // Read the signed title phase.
        asm volatile("mov %1, #0\n\tldsh %0, [%2, %1]" : "=l"(current), "=&l"(index) : "l"(phase) : "cc", "memory");
        if (current == 1) goto waitTitle;
        if (current > 1) goto checkFadeOut;
        if (current == 0) goto checkFadeIn;
        goto endFrame;
    checkFadeOut:
        if (current == 2) goto finishFadeOut;
        goto endFrame;
    checkFadeIn: {
            LOAD_TITLE_FADE(fadeIn, "r0");
            PIN_TITLE_REGISTER(u32, links, "r1", fadeIn->previousLink);
            register int linked asm("r0");
            // Convert the fade task link to a signed busy flag.
            asm volatile("neg %0, %1\n\torr %0, %1" : "=l"(linked) : "l"(links) : "cc");
            if (linked < 0) goto endFrame;
            PIN_TITLE_REGISTER(u32, timerOffset, "r1", 0x6d2c);
            PIN_TITLE_REGISTER(int *, timer, "r0", reinterpret_cast<int *>(reinterpret_cast<u8 *>(intro) + timerOffset));
            PIN_TITLE_REGISTER(u32, duration, "r1", 120);
            *reinterpret_cast<int volatile *>(timer) = duration;
            PIN_TITLE_REGISTER(u32, wait, "r0", 1);
            *reinterpret_cast<i16 volatile *>(phase) = wait;
            goto endFrame;
        }
    waitTitle: {
            PIN_TITLE_REGISTER(u32, timerOffset, "r0", 0x6d2c);
            PIN_TITLE_REGISTER(int *, timer, "r4", reinterpret_cast<int *>(reinterpret_cast<u8 *>(intro) + timerOffset));
            PIN_TITLE_REGISTER(int, remaining, "r0", *timer); --remaining; asm("" : "+l"(remaining));
            *timer = remaining;
            PIN_TITLE_REGISTER(u32, pressed, "r0", HardwareContext_GetPressedKeys(intro));
            register u32 start asm("r1");
            // Check START and expire the title timer if it is pressed.
            asm volatile("mov %1, #8\n\tand %0, %1" : "+l"(pressed), "=l"(start) : : "cc");
            // Clear the countdown only when START is pressed.
            asm volatile("cmp %0, #0\n\tbeq 1f\n\tmov %0, #0\n\tstr %0, [%1]\n1:"
                : "+l"(pressed) : "l"(timer) : "cc", "memory");
            if (*reinterpret_cast<int volatile *>(timer) > 0) goto endFrame;
            LOAD_TITLE_FADE(fadeOut, "r0");
            PIN_TITLE_REGISTER(void **, state, "r0", &fadeOut->state);
            PIN_TITLE_REGISTER(u32, blendMode, "r1", 0x889);
            StartIntroFadeOut(state, blendMode, 1, 0);
            PIN_TITLE_REGISTER(IntroFrameTasks *, frames, "r0", HardwareContext_GetFrameTasks(intro));
            PIN_TITLE_REGISTER(IntroFadeVtable *, frameVtable, "r2", frames->vtable);
            LOAD_TITLE_FADE(titleFade, "r1");
            frameVtable->append(frames, titleFade);
            PIN_TITLE_REGISTER(u32, fading, "r0", 2);
            *phase = fading;
            goto endFrame;
        }
    finishFadeOut: {
            LOAD_TITLE_FADE(fadeOut, "r0");
            PIN_TITLE_REGISTER(u32, links, "r1", fadeOut->previousLink);
            PIN_TITLE_REGISTER(int, linked, "r0", -links); linked |= links; asm("" : "+l"(linked));
            if (linked < 0) goto endFrame;
            finished = 1; asm("" : "+l"(finished));
        }
    endFrame:
        ;
    } while (!finished);
    LOAD_TITLE_FADE(completeFade, "r1");
    // Destroy the fade task if the scene still owns it.
    asm volatile("cmp r1, #0\n\tbeq 1f\n\tldr r0, [r1, #8]\n\tldr r2, [r0, #12]\n\tadd r0, r1, #0\n\tmov r1, #3\n\tbl _call_via_r2\n1:"
        : "+l"(completeFade) : : "r0", "r2", "r3", "lr", "memory", "cc");
}

#undef PIN_TITLE_REGISTER
#undef LOAD_TITLE_FADE

EC void LoadIntroAnimationGraphics(void *) asm("func_080019D8");
EC void DrawIntroAnimationFrame(void *) asm("func_080024E0");
EC void SetIntroActorClip(void *, u32) asm("SetSpriteAnimatorClip");
EC void AudioPlayer_StartSongIfStoppedOrChanged(void *, u32);
EC void SramProxy_Initialize(void *);
EC u32 SaveHeader_GetUsedSlots(void *);
EC int rand();

#define PIN_INTRO_ANIMATION_REGISTER(T, n, r, v) register T n asm(r) = v; asm("" : "+l"(n))
#define PIN_INTRO_ANIMATION_FIELD(T, n, offReg, ptrReg, off) \
    PIN_INTRO_ANIMATION_REGISTER(u32, n##Offset, offReg, off); \
    PIN_INTRO_ANIMATION_REGISTER(T *, n, ptrReg, reinterpret_cast<T *>(intro + n##Offset))

// Poll the second button only when the first was not pressed.
#define POLL_INTRO_BUTTON_PAIR(result, task, first, second) \
    register i32 result asm("r4"); \
    asm volatile( \
        "mov %0, #0\n\tadd r0, %1, #0\n\tbl HardwareContext_GetPressedKeys\n\t" \
        "mov r1, %2\n\tand r0, r1\n\tcmp r0, #0\n\tbne 1f\n\t" \
        "add r0, %1, #0\n\tbl HardwareContext_GetPressedKeys\n\t" \
        "mov r1, %3\n\tand r0, r1\n\tcmp r0, #0\n\tbeq 2f\n" \
        "1: mov %0, #1\n2:" \
        : "=&l"(result) : "l"(task), "I"(first), "I"(second) : "r0", "r1", "r2", "r3", "lr", "memory", "cc")

struct IntroAnimationState
{
    u8 padding0[27316];
    u8 leadActorFlags;
    u8 leadActorPadding[3];
    i32 leadActorX;
    u8 padding6abc[24];
    u8 secondActorFlags;
    u8 secondActorPadding[3];
    i32 secondActorX;
    u8 padding6adc[60];
    i32 leftActorX;
    u8 padding6b1c[28];
    i32 rightActorX;
    u8 padding6b3c[28];
    i32 firstEntranceX;
    i32 firstEntranceY;
    u8 padding6b60[24];
    i32 secondEntranceX;
    i32 secondEntranceY;
    u8 padding6b80[60];
    i32 menuBackdropY;
    u8 padding6bc0[56];
    i32 startOptionX;
    u8 padding6bfc[28];
    i32 continueOptionX;
    u8 padding6c1c[60];
    i32 indicatorXPosition;
    u8 padding6c5c[8];
    i16 affineScaleX;
    i16 affineShearX;
    i16 affineShearY;
    i16 affineScaleY;
    signed char entrancePhase;
    signed char menuMode;
    signed char menuSelection;
    u8 padding6c6f[189];
    i32 phaseTimer;
    i16 backgroundOffset;
    i16 animationPhase;
};


EC SECTION(".text.func_08000FF8") int IntroScene_RunAnimation(IntroSceneTask * task)
{
    struct {
        u16 volatile backgroundValue;
        IntroFadeTask * volatile fade;
        u32 saveProxy[2];
        int volatile skipDisabled;
        int volatile resetLeadClip;
        int volatile confirmed;
        int volatile finished;
    } work;
    u8 * heldTask;
    register void * input asm("r0") = task;
    register u32 low4 asm("r4"), low5 asm("r5"), low6 asm("r6");
    asm("" : "=l"(low4), "=l"(low5), "=l"(low6));
    // Keep the task pointer across the hardware blanking call.
    asm volatile("add %0, %1, #0\n\tbl HardwareContext_ForceBlank"
        : "=&l"(heldTask), "+l"(input) : "l"(low4), "l"(low5), "l"(low6)
        : "r1", "r2", "r3", "lr", "cc", "memory");
    register u8 * intro asm("r7") = heldTask;
    asm("" : "+l"(intro));
    IntroAnimationState * state = reinterpret_cast<IntroAnimationState *>(intro);
    i16 * nextPhase, * fadePhase;
    i16 phaseIndex;
    register i32 secondaryCue asm("r6");
    register i32 rightActorCue asm("r8");
    register i32 leftActorCue asm("r10");
    register u32 entranceDelay asm("r9");
    signed char * entrancePhaseAddress;
    signed char entranceIndex;
    int nextEntrancePhase;
    u32 entranceHoldFrames;
    IntroFrameTasks * openingFrameTasks, * closingFrameTasks;
    IntroFadeTask * openingFade;
    void ** fadeState;

    i16 * backgroundAddress;

    LoadIntroAnimationGraphics(intro);
    {
        PIN_INTRO_ANIMATION_REGISTER(u8 *, display, "r0", static_cast<u8 *>(HardwareContext_GetDisplayRegisters(intro)));
        PIN_INTRO_ANIMATION_REGISTER(u16 volatile *, blend, "r1", &work.backgroundValue);
        PIN_INTRO_ANIMATION_REGISTER(u32, layers, "r2", 0x3f);
        *blend = layers;
        display += 0x50; asm("" : "+l"(display));
        *reinterpret_cast<u16 *>(display) = layers;
    }
    openingFade = static_cast<IntroFadeTask *>(__builtin_new(sizeof(IntroFadeTask)));
    void * fadeRegisters = HardwareContext_GetDisplayRegisters(intro);
    secondaryCue = 0;
    asm("" : "+l"(secondaryCue));
    openingFade->previousLink = secondaryCue;
    openingFade->next = secondaryCue;
    openingFade->vtable = &gIntroFadeVtable;
    fadeState = &openingFade->state;
    DisplayFade_Initialize(fadeState, fadeRegisters);
    work.fade = openingFade;
    StartIntroFadeIn(fadeState, 0x889, 1, 0);
    openingFrameTasks = HardwareContext_GetFrameTasks(intro);
    openingFrameTasks->vtable->append(openingFrameTasks, work.fade);
    AudioPlayer_StartSong(intro + 8, 0x23);
    {
        PIN_INTRO_ANIMATION_REGISTER(u32, scaleXOffset, "r1", 0x6c64);
        PIN_INTRO_ANIMATION_REGISTER(u8 *, scaleX, "r0", intro + scaleXOffset);
        PIN_INTRO_ANIMATION_REGISTER(u32, cleared, "r2", 0);
        PIN_INTRO_ANIMATION_REGISTER(u32, scale, "r1", 0x80);
        scale <<= 3; asm("" : "+l"(scale));
        *reinterpret_cast<i16 *>(scaleX) = scale;
        PIN_INTRO_ANIMATION_REGISTER(u32, shearXOffset, "r3", 0x6c66);
        PIN_INTRO_ANIMATION_REGISTER(u8 *, shearX, "r0", intro + shearXOffset);
        *reinterpret_cast<i16 *>(shearX) = secondaryCue;
        PIN_INTRO_ANIMATION_REGISTER(u32, shearYOffset, "r4", 0x6c68);
        PIN_INTRO_ANIMATION_REGISTER(u8 *, shearY, "r0", intro + shearYOffset);
        *reinterpret_cast<i16 *>(shearY) = secondaryCue;
        shearXOffset += 4; asm("" : "+l"(shearXOffset));
        PIN_INTRO_ANIMATION_REGISTER(u8 *, scaleY, "r0", intro + shearXOffset);
        *reinterpret_cast<i16 *>(scaleY) = scale;
        shearYOffset += 0xca; asm("" : "+l"(shearYOffset));
        PIN_INTRO_ANIMATION_REGISTER(u8 *, phase, "r1", intro + shearYOffset);
        PIN_INTRO_ANIMATION_REGISTER(u32, initialPhase, "r0", 3);
        *reinterpret_cast<i16 *>(phase) = initialPhase;
        PIN_INTRO_ANIMATION_REGISTER(u32, backgroundOffsetField, "r0", 0x6d30);
        PIN_INTRO_ANIMATION_REGISTER(u8 *, background, "r1", intro + backgroundOffsetField);
        PIN_INTRO_ANIMATION_REGISTER(u32, initialBackground, "r0", 0xe0);
        *reinterpret_cast<i16 *>(background) = initialBackground;
        PIN_INTRO_ANIMATION_REGISTER(u32, menuModeOffset, "r1", 0x6c6d);
        PIN_INTRO_ANIMATION_REGISTER(u8 *, mode, "r0", intro + menuModeOffset);
        *mode = cleared;
        shearXOffset += 2; asm("" : "+l"(shearXOffset));
        PIN_INTRO_ANIMATION_REGISTER(u8 *, entrance, "r0", intro + shearXOffset);
        *entrance = cleared;
        PIN_INTRO_ANIMATION_REGISTER(u32, clearCues, "r4", 0);
        entranceDelay = clearCues;
        leftActorCue = clearCues;
        rightActorCue = clearCues;
        asm("" : "+h"(entranceDelay), "+h"(leftActorCue), "+h"(rightActorCue));
        PIN_INTRO_ANIMATION_REGISTER(u32, disableSkip, "r0", 0);
        work.skipDisabled = disableSkip;
        PIN_INTRO_ANIMATION_REGISTER(u32, resetLead, "r1", 0);
        work.resetLeadClip = resetLead;
        PIN_INTRO_ANIMATION_REGISTER(u32, selectionConfirmed, "r2", 0);
        work.confirmed = selectionConfirmed;
        PIN_INTRO_ANIMATION_REGISTER(u32, animationFinished, "r3", 0);
        work.finished = animationFinished;
    }
frameLoop:
    rand();
    HardwareContext_CommitFrame(intro);
    HardwareContext_UpdateKeys(intro);
    {
        PIN_INTRO_ANIMATION_REGISTER(int, skipDisabled, "r4", work.skipDisabled);
        if (skipDisabled != 0) goto dispatchAnimation;
        register int skipPressed asm("r4");
        // Poll A, B, then START; stop as soon as one is pressed.
        asm volatile(
            "mov %0, #0\n\t"
            "add r0, %1, #0\n\tbl HardwareContext_GetPressedKeys\n\t"
            "mov r1, #1\n\tand r0, r1\n\tcmp r0, #0\n\tbne 1f\n\t"
            "add r0, %1, #0\n\tbl HardwareContext_GetPressedKeys\n\t"
            "mov r1, #2\n\tand r0, r1\n\tcmp r0, #0\n\tbne 1f\n\t"
            "add r0, %1, #0\n\tbl HardwareContext_GetPressedKeys\n\t"
            "mov r1, #8\n\tand r0, r1\n\tcmp r0, #0\n\tbeq 2f\n"
            "1: mov %0, #1\n2:"
            : "=&l"(skipPressed) : "l"(intro) : "r0", "r1", "r2", "r3", "lr", "memory", "cc");
        if (skipPressed != 0) {
            state->animationPhase = 0xBU;
        }
    }
dispatchAnimation:
    phaseIndex = state->animationPhase - 3;
    switch ((u32) phaseIndex) {
    case 0: {
        i32 fadeInLinks = work.fade->previousLink;
        if ((i32) ((0 - fadeInLinks) | fadeInLinks) < 0) {

        } else {
            PIN_INTRO_ANIMATION_FIELD(i16, phase, "r2", "r1", 0x6d32);
            PIN_INTRO_ANIMATION_REGISTER(u32, next, "r0", 4);
            *phase = next;
        }
        break;
    }
    case 1: {
        PIN_INTRO_ANIMATION_REGISTER(u32, scrollOffset, "r4", 0x6d30);
        PIN_INTRO_ANIMATION_REGISTER(volatile i16 *, scroll, "r3", reinterpret_cast<volatile i16 *>(intro + scrollOffset));
        PIN_INTRO_ANIMATION_REGISTER(u32, nextScroll, "r0", *reinterpret_cast<volatile u16 *>(scroll) - 1);
        PIN_INTRO_ANIMATION_REGISTER(u32, zero, "r1", 0);
        *scroll = nextScroll;
        if (static_cast<i16>(nextScroll) < 0) *scroll = zero;
        PIN_INTRO_ANIMATION_REGISTER(u32, actorXOffset, "r0", 0x6ab8);
        PIN_INTRO_ANIMATION_REGISTER(volatile i32 *, actorX, "r2", reinterpret_cast<volatile i32 *>(intro + actorXOffset));
        PIN_INTRO_ANIMATION_REGISTER(i32, x, "r1", *actorX);
        PIN_INTRO_ANIMATION_REGISTER(i32, velocity, "r4", -0xb000);
        x += velocity; asm("" : "+l"(x));
        *actorX = x;
        PIN_INTRO_ANIMATION_REGISTER(i32, clampThreshold, "r0", 0x6fffff);
        if (x <= clampThreshold) {
            ++clampThreshold; asm("" : "+l"(clampThreshold));
            *actorX = clampThreshold;
        }
        PIN_INTRO_ANIMATION_REGISTER(u32, scrollIndex, "r1", 0);
        register i32 scrollValue asm("r0");
        // Load the signed scroll distance with a zero halfword index.
        asm("ldrsh %0, [%1, %2]" : "=l"(scrollValue) : "l"(scroll), "l"(scrollIndex), "m"(*scroll));
        i32 currentScroll = scrollValue; asm("" : "+l"(currentScroll));
        if (currentScroll == 0) {
            PIN_INTRO_ANIMATION_REGISTER(i32, currentX, "r1", *actorX);
            PIN_INTRO_ANIMATION_REGISTER(i32, stopX, "r0", 0xe0);
            stopX <<= 15; asm("" : "+l"(stopX));
            if (currentX == stopX) {
                PIN_INTRO_ANIMATION_REGISTER(u32, actorOffset, "r2", 0x6aa0);
                PIN_INTRO_ANIMATION_REGISTER(u8 *, actor, "r0", intro + actorOffset);
                PIN_INTRO_ANIMATION_REGISTER(u32, clip, "r1", 0xca);
                clip <<= 1; asm("" : "+l"(clip));
                SetIntroActorClip(actor, clip);
                PIN_INTRO_ANIMATION_REGISTER(u32, timerOffset, "r3", 0x6d2c);
                PIN_INTRO_ANIMATION_REGISTER(i32 *, timer, "r1", reinterpret_cast<i32 *>(intro + timerOffset));
                PIN_INTRO_ANIMATION_REGISTER(i32, holdFrames, "r0", 90);
                *timer = holdFrames;
                PIN_INTRO_ANIMATION_REGISTER(u32, phaseOffset, "r4", 0x6d32);
                PIN_INTRO_ANIMATION_REGISTER(i16 *, phase, "r1", reinterpret_cast<i16 *>(intro + phaseOffset));
                PIN_INTRO_ANIMATION_REGISTER(i16, nextState, "r0", 5);
                *phase = nextState;
            }
        }
        break;
    }
    case 2: {
        PIN_INTRO_ANIMATION_REGISTER(u32, timerOffset, "r0", 0x6d2c);
        PIN_INTRO_ANIMATION_REGISTER(i32 *, timer, "r1", reinterpret_cast<i32 *>(intro + timerOffset));
        PIN_INTRO_ANIMATION_REGISTER(i32, remaining, "r0", *timer - 1);
        *timer = remaining;
        if (remaining != 30) {
            if (remaining == 60) {
            PIN_INTRO_ANIMATION_REGISTER(u32, actorOffset, "r1", 0x6aa0);
            PIN_INTRO_ANIMATION_REGISTER(u8 *, actor, "r0", intro + actorOffset);
            PIN_INTRO_ANIMATION_REGISTER(u32, clip, "r1", 0xc9);
            clip <<= 1; asm("" : "+l"(clip));
            SetIntroActorClip(actor, clip);
            }
        } else {
            PIN_INTRO_ANIMATION_REGISTER(u32, actorOffset, "r2", 0x6aa0);
            PIN_INTRO_ANIMATION_REGISTER(u8 *, actor, "r0", intro + actorOffset);
            SetIntroActorClip(actor, 0x195);
        }
        {
            PIN_INTRO_ANIMATION_REGISTER(u32, timerOffset, "r3", 0x6d2c);
            PIN_INTRO_ANIMATION_REGISTER(i32 *, timer, "r0", reinterpret_cast<i32 *>(intro + timerOffset));
            PIN_INTRO_ANIMATION_REGISTER(i32, remaining, "r0", *timer);
            if (remaining <= 0) {
                PIN_INTRO_ANIMATION_REGISTER(u32, actorOffset, "r4", 0x6aa0);
                PIN_INTRO_ANIMATION_REGISTER(u8 *, actor, "r0", intro + actorOffset);
                SetIntroActorClip(actor, 0x1fd);
                AudioPlayer_StartSong(intro + 0xc, 0x67);
                PIN_INTRO_ANIMATION_REGISTER(u32, phaseOffset, "r0", 0x6d32);
                PIN_INTRO_ANIMATION_REGISTER(i16 *, phase, "r1", reinterpret_cast<i16 *>(intro + phaseOffset));
                PIN_INTRO_ANIMATION_REGISTER(i16, nextPhase, "r0", 6);
                *phase = nextPhase;
            }
        }
        break;
    }
    case 3: {
        PIN_INTRO_ANIMATION_REGISTER(u32, flagsOffset, "r1", 0x6ab4);
        PIN_INTRO_ANIMATION_REGISTER(u8 *, flags, "r0", intro + flagsOffset);
        if (static_cast<i32>(static_cast<u32>(*flags) << 29) < 0) {
            PIN_INTRO_ANIMATION_REGISTER(u32, actorOffset, "r2", 0x6aa0);
            PIN_INTRO_ANIMATION_REGISTER(u8 *, actor, "r0", intro + actorOffset);
            SetIntroActorClip(actor, 0x195);
            PIN_INTRO_ANIMATION_REGISTER(u32, cue, "r3", 1);
            leftActorCue = cue;
            rightActorCue = cue;
            asm("" : "+h"(leftActorCue), "+h"(rightActorCue));
            PIN_INTRO_ANIMATION_REGISTER(u32, phaseOffset, "r4", 0x6d32);
            PIN_INTRO_ANIMATION_REGISTER(i16 *, phase, "r1", reinterpret_cast<i16 *>(intro + phaseOffset));
            PIN_INTRO_ANIMATION_REGISTER(i16, nextState, "r0", 7);
            *phase = nextState;
        }
        break;
    }
    case 4: {
        PIN_INTRO_ANIMATION_REGISTER(u32, positionOffset, "r0", 0x6ad8);
        PIN_INTRO_ANIMATION_REGISTER(i32 *, position, "r4", reinterpret_cast<i32 *>(intro + positionOffset));
        PIN_INTRO_ANIMATION_REGISTER(i32, x, "r0", *position);
        PIN_INTRO_ANIMATION_REGISTER(i32, speed, "r1", -0x14000);
        x += speed; asm("" : "+l"(x));
        *position = x;
        PIN_INTRO_ANIMATION_REGISTER(u32, stop, "r5", 0x80);
        stop <<= 16; asm("" : "+l"(stop));
        if (x <= static_cast<i32>(stop)) {
            PIN_INTRO_ANIMATION_REGISTER(u32, timerOffset, "r2", 0x6d2c);
            PIN_INTRO_ANIMATION_REGISTER(i32 *, timer, "r1", reinterpret_cast<i32 *>(intro + timerOffset));
            PIN_INTRO_ANIMATION_REGISTER(u32, holdFrames, "r0", 60);
            *timer = holdFrames;
            PIN_INTRO_ANIMATION_REGISTER(u32, actorOffset, "r3", 0x6aa0);
            PIN_INTRO_ANIMATION_REGISTER(u8 *, actor, "r0", intro + actorOffset);
            PIN_INTRO_ANIMATION_REGISTER(u32, clip, "r1", 0xe1);
            clip <<= 1; asm("" : "+l"(clip));
            SetIntroActorClip(actor, clip);
            secondaryCue = 1; asm("" : "+l"(secondaryCue));
            *position = stop;
            PIN_INTRO_ANIMATION_REGISTER(u32, phaseOffset, "r4", 0x6d32);
            PIN_INTRO_ANIMATION_REGISTER(i16 *, phase, "r1", reinterpret_cast<i16 *>(intro + phaseOffset));
            PIN_INTRO_ANIMATION_REGISTER(u32, next, "r0", 8);
            *phase = next;
        }
        break;
    }
    case 5: {
        PIN_INTRO_ANIMATION_REGISTER(u32, timerOffset, "r0", 0x6d2c);
        PIN_INTRO_ANIMATION_REGISTER(i32 *, timer, "r1", reinterpret_cast<i32 *>(intro + timerOffset));
        PIN_INTRO_ANIMATION_REGISTER(i32, remaining, "r0", *timer - 1);
        *timer = remaining;
        if (remaining <= 0) {
            PIN_INTRO_ANIMATION_REGISTER(u32, phaseOffset, "r2", 0x6d32);
            PIN_INTRO_ANIMATION_REGISTER(i16 *, phase, "r1", reinterpret_cast<i16 *>(intro + phaseOffset));
            PIN_INTRO_ANIMATION_REGISTER(i16, nextState, "r0", 9);
            *phase = nextState;
        }
        break;
    }
    case 6: {
        PIN_INTRO_ANIMATION_REGISTER(u32, backdropOffset, "r3", 0x6bbc);
        PIN_INTRO_ANIMATION_REGISTER(i32 *, backdrop, "r1", reinterpret_cast<i32 *>(intro + backdropOffset));
        PIN_INTRO_ANIMATION_REGISTER(i32, y, "r0", *backdrop);
        PIN_INTRO_ANIMATION_REGISTER(i32, velocity, "r4", 0xc0);
        velocity <<= 9; asm("" : "+l"(velocity));
        y += velocity; asm("" : "+l"(y));
        *backdrop = y;
        if (y >= 0) {
            PIN_INTRO_ANIMATION_REGISTER(u32, cleared, "r0", 0);
            *backdrop = cleared;
            PIN_INTRO_ANIMATION_REGISTER(u32, entranceOffset, "r0", 0x6c6c);
            PIN_INTRO_ANIMATION_REGISTER(i8 *, entrance, "r1", reinterpret_cast<i8 *>(intro + entranceOffset));
            PIN_INTRO_ANIMATION_REGISTER(u32, nextEntrance, "r0", 1);
            *entrance = nextEntrance;
            PIN_INTRO_ANIMATION_REGISTER(u32, reset, "r1", 1);
            work.resetLeadClip = reset;
            secondaryCue = 3; asm("" : "+l"(secondaryCue));
            PIN_INTRO_ANIMATION_REGISTER(u32, phaseOffset, "r2", 0x6d32);
            PIN_INTRO_ANIMATION_REGISTER(i16 *, phase, "r1", reinterpret_cast<i16 *>(intro + phaseOffset));
            PIN_INTRO_ANIMATION_REGISTER(i16, nextState, "r0", 10);
            *phase = nextState;
        }
        break;
    }
    case 7: {
        PIN_INTRO_ANIMATION_REGISTER(u32, scaleXOffset, "r3", 0x6c64);
        PIN_INTRO_ANIMATION_REGISTER(i16 *, scaleX, "r2", reinterpret_cast<i16 *>(intro + scaleXOffset));
        PIN_INTRO_ANIMATION_REGISTER(u32, nextScaleX, "r0", static_cast<u16>(*scaleX) - 16);
        *scaleX = nextScaleX;
        PIN_INTRO_ANIMATION_REGISTER(u32, scaleYOffset, "r4", 0x6c6a);
        PIN_INTRO_ANIMATION_REGISTER(i16 *, scaleY, "r1", reinterpret_cast<i16 *>(intro + scaleYOffset));
        PIN_INTRO_ANIMATION_REGISTER(u32, nextScaleY, "r0", static_cast<u16>(*scaleY) - 16);
        *scaleY = nextScaleY;
        PIN_INTRO_ANIMATION_REGISTER(u32, zero, "r0", 0);
        register i32 current asm("r1");
        // Load the signed X scale without folding the earlier halfword write.
        asm("ldrsh %0, [%1, %2]" : "=l"(current) : "l"(scaleX), "l"(zero), "m"(*scaleX));
        i32 currentScale = current; asm("" : "+l"(currentScale));
        PIN_INTRO_ANIMATION_REGISTER(i32, unscaled, "r0", 0x80);
        unscaled <<= 1; asm("" : "+l"(unscaled));
        if (currentScale == unscaled) {
            PIN_INTRO_ANIMATION_REGISTER(u32, disableSkip, "r1", 1);
            work.skipDisabled = disableSkip;
            PIN_INTRO_ANIMATION_REGISTER(u32, phaseOffset, "r2", 0x6d32);
            nextPhase = reinterpret_cast<i16 *>(intro + phaseOffset);
            goto startMenuSetup;
        }
        break;
    }
    case 8: {
        PIN_INTRO_ANIMATION_REGISTER(u32, scrollOffset, "r3", 0x6d30);
        PIN_INTRO_ANIMATION_REGISTER(i16 *, scroll, "r1", reinterpret_cast<i16 *>(intro + scrollOffset));
        PIN_INTRO_ANIMATION_REGISTER(u32, clearScroll, "r0", 0);
        *scroll = clearScroll;
        PIN_INTRO_ANIMATION_REGISTER(u32, leadXOffset, "r4", 0x6ab8);
        PIN_INTRO_ANIMATION_REGISTER(i32 *, leadX, "r1", reinterpret_cast<i32 *>(intro + leadXOffset));
        PIN_INTRO_ANIMATION_REGISTER(i32, leadStop, "r0", 0xe0);
        leadStop <<= 15; asm("" : "+l"(leadStop));
        *leadX = leadStop;
        PIN_INTRO_ANIMATION_REGISTER(u32, leadOffset, "r1", 0x6aa0);
        PIN_INTRO_ANIMATION_REGISTER(u8 *, lead, "r0", intro + leadOffset);
        PIN_INTRO_ANIMATION_REGISTER(u32, leadClip, "r1", 0xc9);
        leadClip <<= 1; asm("" : "+l"(leadClip));
        SetIntroActorClip(lead, leadClip);
        PIN_INTRO_ANIMATION_REGISTER(u32, followerOffset, "r2", 0x6ac0);
        PIN_INTRO_ANIMATION_REGISTER(u8 *, follower, "r0", intro + followerOffset);
        PIN_INTRO_ANIMATION_REGISTER(u32, followerClip, "r1", 0xce);
        followerClip <<= 2; asm("" : "+l"(followerClip));
        SetIntroActorClip(follower, followerClip);
        PIN_INTRO_ANIMATION_REGISTER(u32, followerXOffset, "r3", 0x6ad8);
        PIN_INTRO_ANIMATION_REGISTER(i32 *, followerX, "r1", reinterpret_cast<i32 *>(intro + followerXOffset));
        PIN_INTRO_ANIMATION_REGISTER(i32, followerStop, "r0", 0x80);
        followerStop <<= 16; asm("" : "+l"(followerStop));
        *followerX = followerStop;
        PIN_INTRO_ANIMATION_REGISTER(u32, clearReset, "r4", 0);
        work.resetLeadClip = clearReset;
        secondaryCue = 0; asm("" : "+l"(secondaryCue));
        PIN_INTRO_ANIMATION_REGISTER(i32, actorCue, "r0", 2);
        leftActorCue = actorCue;
        rightActorCue = actorCue;
        asm("" : "+h"(leftActorCue), "+h"(rightActorCue));
        PIN_INTRO_ANIMATION_REGISTER(u32, entranceOffset, "r2", 0x6c6c);
        PIN_INTRO_ANIMATION_REGISTER(i8 *, entrance, "r1", reinterpret_cast<i8 *>(intro + entranceOffset));
        PIN_INTRO_ANIMATION_REGISTER(u32, entranceState, "r0", 9);
        *entrance = entranceState;
        followerXOffset += 0xe4; asm("" : "+l"(followerXOffset));
        PIN_INTRO_ANIMATION_REGISTER(i32 *, backdrop, "r0", reinterpret_cast<i32 *>(intro + followerXOffset));
        *backdrop = secondaryCue;
        PIN_INTRO_ANIMATION_REGISTER(u32, scaleXOffset, "r4", 0x6c64);
        PIN_INTRO_ANIMATION_REGISTER(i16 *, scaleX, "r0", reinterpret_cast<i16 *>(intro + scaleXOffset));
        PIN_INTRO_ANIMATION_REGISTER(i16, scale, "r1", 0x80);
        scale <<= 1; asm("" : "+l"(scale));
        *scaleX = scale;
        entranceOffset -= 2; asm("" : "+l"(entranceOffset));
        PIN_INTRO_ANIMATION_REGISTER(i16 *, scaleY, "r0", reinterpret_cast<i16 *>(intro + entranceOffset));
        *scaleY = scale;
        PIN_INTRO_ANIMATION_REGISTER(u32, disableSkip, "r3", 1);
        work.skipDisabled = disableSkip;
        scaleXOffset += 0xce; asm("" : "+l"(scaleXOffset));
        nextPhase = reinterpret_cast<i16 *>(intro + scaleXOffset);
    }
startMenuSetup:
        *nextPhase = 0xC;
        break;
    case 9: {
        PIN_INTRO_ANIMATION_REGISTER(u32 *, proxy, "r4", work.saveProxy);
        SramProxy_Initialize(proxy);
        PIN_INTRO_ANIMATION_REGISTER(u32, usedSlots, "r2", SaveHeader_GetUsedSlots(proxy));
        i32 * indicatorPosition;
        i32 initialIndicatorX;
        if (usedSlots == 0) {
            PIN_INTRO_ANIMATION_REGISTER(u32, modeOffset, "r0", 0x6c6d);
            PIN_INTRO_ANIMATION_REGISTER(i8 *, mode, "r1", reinterpret_cast<i8 *>(intro + modeOffset));
            PIN_INTRO_ANIMATION_REGISTER(i8, singleOption, "r0", 1);
            *mode = singleOption;
            PIN_INTRO_ANIMATION_REGISTER(u32, selectionOffset, "r1", 0x6c6e);
            PIN_INTRO_ANIMATION_REGISTER(i8 *, selection, "r0", reinterpret_cast<i8 *>(intro + selectionOffset));
            *selection = usedSlots;
            PIN_INTRO_ANIMATION_REGISTER(u32, optionOffset, "r2", 0x6bf8);
            PIN_INTRO_ANIMATION_REGISTER(i32 *, option, "r0", reinterpret_cast<i32 *>(intro + optionOffset));
            PIN_INTRO_ANIMATION_REGISTER(i32, initialX, "r4", 0xa0);
            initialX <<= 15; asm("" : "+l"(initialX));
            *option = initialX;
            PIN_INTRO_ANIMATION_REGISTER(u32, actorOffset, "r3", 0x6be0);
            PIN_INTRO_ANIMATION_REGISTER(u8 *, actor, "r0", intro + actorOffset);
            PIN_INTRO_ANIMATION_REGISTER(u32, startSelected, "r1", 2);
            SetIntroActorClip(actor, startSelected);
            PIN_INTRO_ANIMATION_REGISTER(u32, indicatorOffset, "r1", 0x6c58);
            indicatorPosition = reinterpret_cast<i32 *>(intro + indicatorOffset);
            initialIndicatorX = initialX;
        } else {
            PIN_INTRO_ANIMATION_REGISTER(u32, modeOffset, "r2", 0x6c6d);
            PIN_INTRO_ANIMATION_REGISTER(i8 *, mode, "r1", reinterpret_cast<i8 *>(intro + modeOffset));
            PIN_INTRO_ANIMATION_REGISTER(i8, twoOptions, "r0", 2);
            *mode = twoOptions;
            PIN_INTRO_ANIMATION_REGISTER(u32, selectionOffset, "r3", 0x6c6e);
            PIN_INTRO_ANIMATION_REGISTER(i8 *, selection, "r1", reinterpret_cast<i8 *>(intro + selectionOffset));
            PIN_INTRO_ANIMATION_REGISTER(i8, selectContinue, "r0", 1);
            *selection = selectContinue;
            PIN_INTRO_ANIMATION_REGISTER(u32, startOffset, "r4", 0x6bf8);
            PIN_INTRO_ANIMATION_REGISTER(i32 *, start, "r1", reinterpret_cast<i32 *>(intro + startOffset));
            PIN_INTRO_ANIMATION_REGISTER(i32, startX, "r0", 0xc0);
            startX <<= 13; asm("" : "+l"(startX));
            *start = startX;
            PIN_INTRO_ANIMATION_REGISTER(u32, optionOffset, "r1", 0x6c18);
            PIN_INTRO_ANIMATION_REGISTER(i32 *, option, "r0", reinterpret_cast<i32 *>(intro + optionOffset));
            PIN_INTRO_ANIMATION_REGISTER(i32, initialX, "r4", 0x88);
            initialX <<= 16; asm("" : "+l"(initialX));
            *option = initialX;
            modeOffset -= 0x6d; asm("" : "+l"(modeOffset));
            PIN_INTRO_ANIMATION_REGISTER(u8 *, actor, "r0", intro + modeOffset);
            PIN_INTRO_ANIMATION_REGISTER(u32, continueSelected, "r1", 5);
            SetIntroActorClip(actor, continueSelected);
            PIN_INTRO_ANIMATION_REGISTER(u32, indicatorOffset, "r3", 0x6c58);
            indicatorPosition = reinterpret_cast<i32 *>(intro + indicatorOffset);
            initialIndicatorX = initialX;
        }
        PIN_INTRO_ANIMATION_REGISTER(i32 *, indicator, "r0", indicatorPosition);
        PIN_INTRO_ANIMATION_REGISTER(i32, initialX, "r4", initialIndicatorX);
        *indicator = initialX;
        PIN_INTRO_ANIMATION_REGISTER(u32, timerOffset, "r4", 0x6d2c);
        PIN_INTRO_ANIMATION_REGISTER(i32 *, timer, "r1", reinterpret_cast<i32 *>(intro + timerOffset));
        PIN_INTRO_ANIMATION_REGISTER(u32, demoDelay, "r0", 0x924);
        *timer = demoDelay;
        PIN_INTRO_ANIMATION_REGISTER(u32, phaseOffset, "r0", 0x6d32);
        PIN_INTRO_ANIMATION_REGISTER(i16 *, phase, "r1", reinterpret_cast<i16 *>(intro + phaseOffset));
        PIN_INTRO_ANIMATION_REGISTER(u32, nextState, "r0", 13);
        *phase = nextState;
        break;
    }
    case 10: {
        PIN_INTRO_ANIMATION_REGISTER(u32, modeOffset, "r1", 0x6c6d);
        PIN_INTRO_ANIMATION_REGISTER(i8 *, mode, "r0", reinterpret_cast<i8 *>(intro + modeOffset));
        if (*mode == 2) {
            // Poll left, then right if left was not pressed.
            POLL_INTRO_BUTTON_PAIR(directionPressed, intro, 0x20, 0x10);
            if (directionPressed != 0) {
                PIN_INTRO_ANIMATION_REGISTER(u32, selectionOffset, "r3", 0x6c6e);
                PIN_INTRO_ANIMATION_REGISTER(u8 *, selection, "r2", intro + selectionOffset);
                PIN_INTRO_ANIMATION_REGISTER(u32, selected, "r1", *selection);
                PIN_INTRO_ANIMATION_REGISTER(u32, toggle, "r0", 1);
                selected ^= toggle;
                asm("" : "+l"(selected));
                *selection = selected;
                u32 currentSelection = selected;
                asm("" : "+l"(currentSelection));
                i32 * indicatorX;
                i32 indicatorXValue;
                if (currentSelection == 0) {
                    PIN_INTRO_ANIMATION_REGISTER(u32, startOffset, "r4", 0x6be0);
                    PIN_INTRO_ANIMATION_REGISTER(u8 *, start, "r0", intro + startOffset);
                    SetIntroActorClip(start, 2);
                    PIN_INTRO_ANIMATION_REGISTER(u32, continueOffset, "r1", 0xd8);
                    continueOffset <<= 7; asm("" : "+l"(continueOffset));
                    PIN_INTRO_ANIMATION_REGISTER(u8 *, next, "r0", intro + continueOffset);
                    SetIntroActorClip(next, 4);
                    PIN_INTRO_ANIMATION_REGISTER(u32, indicatorOffset, "r2", 0x6c58);
                    PIN_INTRO_ANIMATION_REGISTER(i32 *, indicator, "r1", reinterpret_cast<i32 *>(intro + indicatorOffset));
                    PIN_INTRO_ANIMATION_REGISTER(i32, x, "r0", 0xc0);
                    x <<= 13; asm("" : "+l"(x));
                    indicatorX = indicator;
                    indicatorXValue = x;
                } else {
                    PIN_INTRO_ANIMATION_REGISTER(u32, startOffset, "r3", 0x6be0);
                    PIN_INTRO_ANIMATION_REGISTER(u8 *, start, "r0", intro + startOffset);
                    SetIntroActorClip(start, 1);
                    PIN_INTRO_ANIMATION_REGISTER(u32, continueOffset, "r4", 0xd8);
                    continueOffset <<= 7; asm("" : "+l"(continueOffset));
                    PIN_INTRO_ANIMATION_REGISTER(u8 *, next, "r0", intro + continueOffset);
                    SetIntroActorClip(next, 5);
                    PIN_INTRO_ANIMATION_REGISTER(u32, indicatorOffset, "r0", 0x6c58);
                    PIN_INTRO_ANIMATION_REGISTER(i32 *, indicator, "r1", reinterpret_cast<i32 *>(intro + indicatorOffset));
                    PIN_INTRO_ANIMATION_REGISTER(i32, x, "r0", 0x88);
                    x <<= 16; asm("" : "+l"(x));
                    indicatorX = indicator;
                    indicatorXValue = x;
                }
                PIN_INTRO_ANIMATION_REGISTER(i32 *, indicator, "r1", indicatorX);
                PIN_INTRO_ANIMATION_REGISTER(i32, indicatorPosition, "r0", indicatorXValue);
                *indicator = indicatorPosition;
                PIN_INTRO_ANIMATION_REGISTER(u32, timerOffset, "r1", 0x6d2c);
                PIN_INTRO_ANIMATION_REGISTER(i32 *, timer, "r0", reinterpret_cast<i32 *>(intro + timerOffset));
                PIN_INTRO_ANIMATION_REGISTER(i32, demoDelay, "r1", 0xe1);
                demoDelay <<= 3; asm("" : "+l"(demoDelay));
                *timer = demoDelay;
                AudioPlayer_StartSong(intro + 0xC, 0xCB);
            }
        }
        // Poll A, then START if A was not pressed.
        POLL_INTRO_BUTTON_PAIR(confirmPressed, intro, 1, 8);
        if (confirmPressed != 0) {
            {
                PIN_INTRO_ANIMATION_REGISTER(u32, selectionOffset, "r2", 0x6c6e);
                PIN_INTRO_ANIMATION_REGISTER(i8 *, selection, "r0", reinterpret_cast<i8 *>(intro + selectionOffset));
                if (*selection == 0) {
                    PIN_INTRO_ANIMATION_REGISTER(u32, startOffset, "r3", 0x6be0);
                    PIN_INTRO_ANIMATION_REGISTER(u8 *, start, "r0", intro + startOffset);
                    SetIntroActorClip(start, 3);
                } else {
                    PIN_INTRO_ANIMATION_REGISTER(u32, continueOffset, "r4", 0xd8);
                    continueOffset <<= 7; asm("" : "+l"(continueOffset));
                    PIN_INTRO_ANIMATION_REGISTER(u8 *, next, "r0", intro + continueOffset);
                    SetIntroActorClip(next, 6);
                }
            }
            PIN_INTRO_ANIMATION_REGISTER(u32, timerOffset, "r0", 0x6d2c);
            PIN_INTRO_ANIMATION_REGISTER(i32 *, timer, "r1", reinterpret_cast<i32 *>(intro + timerOffset));
            PIN_INTRO_ANIMATION_REGISTER(i32, holdFrames, "r0", 60);
            *timer = holdFrames;
            AudioPlayer_StartSong(intro + 0xC, 0xC5);
            PIN_INTRO_ANIMATION_REGISTER(u32, phaseOffset, "r2", 0x6d32);
            PIN_INTRO_ANIMATION_REGISTER(i16 *, phase, "r1", reinterpret_cast<i16 *>(intro + phaseOffset));
            PIN_INTRO_ANIMATION_REGISTER(u32, nextState, "r0", 14);
            *phase = nextState;
        } else {
            PIN_INTRO_ANIMATION_REGISTER(u32, timerOffset, "r3", 0x6d2c);
            PIN_INTRO_ANIMATION_REGISTER(i32 *, timer, "r1", reinterpret_cast<i32 *>(intro + timerOffset));
            PIN_INTRO_ANIMATION_REGISTER(i32, remaining, "r0", *timer - 1);
            *timer = remaining;
            if (remaining <= 0) {
                PIN_INTRO_ANIMATION_REGISTER(u32, phaseOffset, "r4", 0x6d32);
                fadePhase = reinterpret_cast<i16 *>(intro + phaseOffset);
                goto beginClosingFade;
            }
        }
        break;
    }
    case 11: {
        {
            PIN_INTRO_ANIMATION_REGISTER(u32, timerOffset, "r0", 0x6d2c);
            PIN_INTRO_ANIMATION_REGISTER(i32 *, timer, "r1", reinterpret_cast<i32 *>(intro + timerOffset));
            PIN_INTRO_ANIMATION_REGISTER(i32, remaining, "r0", *timer - 1);
            *timer = remaining;
            if (remaining > 0) {
                break;
            }
            PIN_INTRO_ANIMATION_REGISTER(u32, confirmed, "r1", 1);
            work.confirmed = confirmed;
            PIN_INTRO_ANIMATION_REGISTER(u32, nextPhaseOffset, "r2", 0x6d32);
            fadePhase = reinterpret_cast<i16 *>(intro + nextPhaseOffset);
        }
beginClosingFade:
        *fadePhase = 0xF;
        break;
    }
    case 12: {
        PIN_INTRO_ANIMATION_REGISTER(u8 *, fadeTask, "r0", reinterpret_cast<u8 *>(work.fade));
        PIN_INTRO_ANIMATION_REGISTER(u32, fadeControl, "r1", 0x889);
        fadeTask += 12; asm("" : "+l"(fadeTask));
        StartIntroFadeOut(reinterpret_cast<void **>(fadeTask), fadeControl, 1, 0);
        closingFrameTasks = HardwareContext_GetFrameTasks(intro);
        closingFrameTasks->vtable->append(closingFrameTasks, work.fade);
        PIN_INTRO_ANIMATION_FIELD(i16, phase, "r3", "r1", 0x6d32);
        PIN_INTRO_ANIMATION_REGISTER(u32, faded, "r0", 16);
        *phase = faded;
        break;
    }
    case 13: {
        i32 fadeOutLinks = work.fade->previousLink;
        if ((i32) ((0 - fadeOutLinks) | fadeOutLinks) >= 0) {
            PIN_INTRO_ANIMATION_REGISTER(u32, finished, "r4", 1);
            work.finished = finished;
        }
        break;
    }
    }
    if (work.resetLeadClip != 0) {
        PIN_INTRO_ANIMATION_REGISTER(u32, flagsOffset, "r1", 0x6ab4);
        PIN_INTRO_ANIMATION_REGISTER(u8 *, flags, "r0", intro + flagsOffset);
        if (static_cast<i32>(static_cast<u32>(*flags) << 29) < 0) {
            PIN_INTRO_ANIMATION_REGISTER(u32, actorOffset, "r2", 0x6aa0);
            PIN_INTRO_ANIMATION_REGISTER(u8 *, actor, "r0", intro + actorOffset);
            PIN_INTRO_ANIMATION_REGISTER(u32, clip, "r1", 0xc9);
            clip <<= 1; asm("" : "+l"(clip));
            SetIntroActorClip(actor, clip);
            PIN_INTRO_ANIMATION_REGISTER(u32, clear, "r3", 0);
            work.resetLeadClip = clear;
        }
    }
    {
    PIN_INTRO_ANIMATION_REGISTER(i32, secondaryState, "r0", secondaryCue);
    switch (secondaryState) {
    case 1: {
        PIN_INTRO_ANIMATION_REGISTER(u32, actorOffset, "r4", 0x6ac0);
        PIN_INTRO_ANIMATION_REGISTER(u8 *, actor, "r0", intro + actorOffset);
        PIN_INTRO_ANIMATION_REGISTER(u32, clip, "r1", 0xdc);
        clip <<= 2; asm("" : "+l"(clip));
        SetIntroActorClip(actor, clip);
        AudioPlayer_StartSong(intro + 0xC, 0xA9);
        secondaryCue = 2;
        break;
    }
    case 2: {
        PIN_INTRO_ANIMATION_REGISTER(u32, flagsOffset, "r1", 0x6ad4);
        PIN_INTRO_ANIMATION_REGISTER(u8 *, flags, "r0", intro + flagsOffset);
        if (static_cast<i32>(static_cast<u32>(*flags) << 29) < 0) {
            AudioPlayer_StartSongIfStoppedOrChanged(intro + 0xC, 0xA9);
        }
        break;
    }
    case 3: {
        PIN_INTRO_ANIMATION_REGISTER(u32, flagsOffset, "r2", 0x6ad4);
        PIN_INTRO_ANIMATION_REGISTER(u8 *, flags, "r0", intro + flagsOffset);
        if (static_cast<i32>(static_cast<u32>(*flags) << 29) < 0) {
            PIN_INTRO_ANIMATION_REGISTER(u32, actorOffset, "r3", 0x6ac0);
            PIN_INTRO_ANIMATION_REGISTER(u8 *, actor, "r0", intro + actorOffset);
            PIN_INTRO_ANIMATION_REGISTER(u32, clip, "r1", 0xce);
            clip <<= 2; asm("" : "+l"(clip));
            SetIntroActorClip(actor, clip);
            secondaryCue = 0;
        }
        break;
    }
    }
    }
    {
    PIN_INTRO_ANIMATION_REGISTER(i32, leftState, "r0", leftActorCue);
    switch (leftState) {
    case 1: {
        PIN_INTRO_ANIMATION_FIELD(i32, position, "r4", "r2", 0x6b18);
        i32 leftX = *position;
        if (leftX > 0xBC0000) {
            *position = (i32) (leftX + 0xFFFFA000);
            break;
        }
    }
    case 2: {
        PIN_INTRO_ANIMATION_REGISTER(u32, actorOffset, "r4", 0xd6);
        actorOffset <<= 7; asm("" : "+l"(actorOffset));
        PIN_INTRO_ANIMATION_REGISTER(u8 *, actor, "r0", intro + actorOffset);
        SetIntroActorClip(actor, 0x2b6);
        PIN_INTRO_ANIMATION_FIELD(i32, position, "r0", "r1", 0x6b18);
        PIN_INTRO_ANIMATION_REGISTER(i32, arrived, "r0", 0xbc);
        arrived <<= 16; asm("" : "+l"(arrived));
        *position = arrived;
        PIN_INTRO_ANIMATION_REGISTER(u32, clear, "r1", 0);
        leftActorCue = clear; asm("" : "+h"(leftActorCue));
        break;
    }
    }
    }
    {
    PIN_INTRO_ANIMATION_REGISTER(i32, rightState, "r0", rightActorCue);
    switch (rightState) {
    case 1: {
        PIN_INTRO_ANIMATION_FIELD(i32, position, "r3", "r2", 0x6b38);
        i32 rightX = *position;
        if (rightX <= 0x3FFFFF) {
            PIN_INTRO_ANIMATION_REGISTER(i32, velocity, "r4", 0x80);
            velocity <<= 8; asm("" : "+l"(velocity));
            PIN_INTRO_ANIMATION_REGISTER(i32, nextX, "r0", rightX + velocity);
            *position = nextX;
            break;
        }
    }
    case 2: {
            SetIntroActorClip(intro + 0x6B20, 0x928);
            PIN_INTRO_ANIMATION_FIELD(i32, position, "r2", "r1", 0x6b38);
            PIN_INTRO_ANIMATION_REGISTER(i32, arrived, "r0", 0x80);
            arrived <<= 15; asm("" : "+l"(arrived));
            *position = arrived;
            PIN_INTRO_ANIMATION_REGISTER(u32, clear, "r3", 0);
            rightActorCue = clear; asm("" : "+h"(rightActorCue));
        break;
    }
    }
    }
    PIN_INTRO_ANIMATION_FIELD(i8, entrance, "r4", "r0", 0x6c6c);
    entranceIndex = *entrance - 1;
    switch ((u32) entranceIndex) {
    case 0: {
        PIN_INTRO_ANIMATION_FIELD(i32, firstY, "r0", "r2", 0x6b5c);
        PIN_INTRO_ANIMATION_REGISTER(i32, y, "r1", *firstY);
        PIN_INTRO_ANIMATION_REGISTER(i32, velocity, "r3", 0x80);
        velocity <<= 9; asm("" : "+l"(velocity));
        y += velocity; asm("" : "+l"(y));
        *firstY = y;
        PIN_INTRO_ANIMATION_FIELD(i32, secondY, "r4", "r0", 0x6b7c);
        *secondY = y;
        PIN_INTRO_ANIMATION_FIELD(i32, firstX, "r0", "r1", 0x6b58);
        PIN_INTRO_ANIMATION_REGISTER(i32, x, "r0", *firstX);
        PIN_INTRO_ANIMATION_REGISTER(i32, leftward, "r4", -0x10000);
        x += leftward; asm("" : "+l"(x));
        *firstX = x;
        state->secondEntranceX += velocity;
        if (*firstY > 0x5FFFFF) {
            PIN_INTRO_ANIMATION_REGISTER(u32, phaseOffset, "r2", 0x6c6c);
            entrancePhaseAddress = reinterpret_cast<i8 *>(intro + phaseOffset);
            PIN_INTRO_ANIMATION_REGISTER(int, next, "r0", 2);
            nextEntrancePhase = next;
            goto writeEntrancePhase;
        }
        break;
    }
    case 1:
        {
            PIN_INTRO_ANIMATION_FIELD(i32, firstY, "r4", "r3", 0x6b5c);
            PIN_INTRO_ANIMATION_REGISTER(i32, y, "r1", *firstY);
            PIN_INTRO_ANIMATION_REGISTER(i32, velocity, "r2", 0x80);
            velocity <<= 9; asm("" : "+l"(velocity));
            y += velocity; asm("" : "+l"(y));
            *firstY = y;
            firstYOffset += 0x20; asm("" : "+l"(firstYOffset));
            PIN_INTRO_ANIMATION_REGISTER(i32 *, secondY, "r0", reinterpret_cast<i32 *>(intro + firstYOffset));
            *secondY = y;
            PIN_INTRO_ANIMATION_FIELD(i32, firstX, "r0", "r1", 0x6b58);
            PIN_INTRO_ANIMATION_REGISTER(i32, advancedX, "r0", *firstX);
            advancedX += velocity; asm("" : "+l"(advancedX));
            *firstX = advancedX;
            PIN_INTRO_ANIMATION_FIELD(i32, secondX, "r2", "r1", 0x6b78);
            PIN_INTRO_ANIMATION_REGISTER(i32, x, "r0", *secondX);
            PIN_INTRO_ANIMATION_REGISTER(i32, leftward, "r4", -0x10000);
            x += leftward; asm("" : "+l"(x));
            *secondX = x;
            PIN_INTRO_ANIMATION_REGISTER(i32, yAfterMove, "r1", *firstY);
            PIN_INTRO_ANIMATION_REGISTER(i32, lastMovingY, "r0", 0x93ffff);
            // Keep rendering the entrance movement until the actors reach their final height.
            asm volatile("cmp %0, %1\n\tble .Lintro_render_frame" : : "l"(yAfterMove), "l"(lastMovingY) : "cc");
            PIN_INTRO_ANIMATION_FIELD(i8, phase, "r0", "r1", 0x6c6c);
            PIN_INTRO_ANIMATION_REGISTER(i8, next, "r0", 3);
            *phase = next;
        }
    case 2:
    case 8:
        {
            {
                PIN_INTRO_ANIMATION_FIELD(i32, firstX, "r2", "r1", 0x6b58);
                PIN_INTRO_ANIMATION_REGISTER(i32, x, "r0", 0xe0);
                x <<= 13; asm("" : "+l"(x));
                *firstX = x;
            }
            {
                PIN_INTRO_ANIMATION_FIELD(i32, secondX, "r3", "r1", 0x6b78);
                PIN_INTRO_ANIMATION_REGISTER(i32, x, "r0", 0xd4);
                x <<= 16; asm("" : "+l"(x));
                *secondX = x;
            }
            {
                PIN_INTRO_ANIMATION_FIELD(i32, secondY, "r4", "r2", 0x6b7c);
                PIN_INTRO_ANIMATION_FIELD(i32, firstY, "r0", "r1", 0x6b5c);
                PIN_INTRO_ANIMATION_REGISTER(i32, y, "r0", 0x94);
                y <<= 16; asm("" : "+l"(y));
                *firstY = y;
                *secondY = y;
            }
            PIN_INTRO_ANIMATION_FIELD(i8, phase, "r1", "r0", 0x6c6c);
            if (*phase == 3) {
                PIN_INTRO_ANIMATION_REGISTER(u32, hold, "r2", 30);
                entranceHoldFrames = hold;
            } else {
                PIN_INTRO_ANIMATION_FIELD(u8, first, "r3", "r0", 0x6b40);
                PIN_INTRO_ANIMATION_REGISTER(u32, clip, "r4", 0x71c);
                SetIntroActorClip(first, clip);
                PIN_INTRO_ANIMATION_FIELD(u8, second, "r1", "r0", 0x6b60);
                SetIntroActorClip(second, clip);
                PIN_INTRO_ANIMATION_REGISTER(u32, immediate, "r2", 0);
                entranceHoldFrames = immediate;
            }
            entranceDelay = entranceHoldFrames;
            asm("" : "+h"(entranceDelay));
            PIN_INTRO_ANIMATION_FIELD(i8, nextPhase, "r3", "r1", 0x6c6c);
            PIN_INTRO_ANIMATION_REGISTER(i8, waiting, "r0", 4);
            *nextPhase = waiting;
        }
    case 3: {
        PIN_INTRO_ANIMATION_REGISTER(u32, delay, "r4", entranceDelay);
        PIN_INTRO_ANIMATION_REGISTER(u32, scaled, "r0", delay << 24);
        PIN_INTRO_ANIMATION_REGISTER(u32, unit, "r1", 0xff);
        unit <<= 24; asm("" : "+l"(unit));
        scaled += unit; asm("" : "+l"(scaled));
        PIN_INTRO_ANIMATION_REGISTER(u32, frames, "r2", scaled >> 24);
        entranceDelay = frames; asm("" : "+h"(entranceDelay));
        if (static_cast<i32>(scaled) < 0) {
            PIN_INTRO_ANIMATION_FIELD(u8, first, "r3", "r0", 0x6b40);
            PIN_INTRO_ANIMATION_REGISTER(u32, clip, "r4", 0x71c);
            SetIntroActorClip(first, clip);
            PIN_INTRO_ANIMATION_FIELD(u8, second, "r1", "r0", 0x6b60);
            SetIntroActorClip(second, clip);
            PIN_INTRO_ANIMATION_REGISTER(u32, phaseOffset, "r2", 0x6c6c);
            entrancePhaseAddress = reinterpret_cast<i8 *>(intro + phaseOffset);
            PIN_INTRO_ANIMATION_REGISTER(int, next, "r0", 5);
            nextEntrancePhase = next;
            goto writeEntrancePhase;
        }
        break;
    }
    }
    goto renderFrame;
writeEntrancePhase:
    {
        PIN_INTRO_ANIMATION_REGISTER(i8 *, phase, "r1", entrancePhaseAddress);
        PIN_INTRO_ANIMATION_REGISTER(int, next, "r0", nextEntrancePhase);
        *phase = next;
    }
renderFrame:
    asm volatile(".Lintro_render_frame:");
    {
        PIN_INTRO_ANIMATION_REGISTER(u16 *, display, "r0", static_cast<u16 *>(HardwareContext_GetDisplayRegisters(intro)));
        PIN_INTRO_ANIMATION_REGISTER(u16 volatile *, shadow, "r2", &work.backgroundValue);
        PIN_INTRO_ANIMATION_REGISTER(u32, backgroundField, "r3", 0x6d30);
        PIN_INTRO_ANIMATION_REGISTER(i16 *, offset, "r4", reinterpret_cast<i16 *>(intro + backgroundField));
        PIN_INTRO_ANIMATION_REGISTER(u16, y, "r1", *offset);
        *shadow = y;
        display[8] = y;
        backgroundAddress = offset;
    }
    {
        PIN_INTRO_ANIMATION_REGISTER(u16 *, display, "r0", static_cast<u16 *>(HardwareContext_GetDisplayRegisters(intro)));
        PIN_INTRO_ANIMATION_REGISTER(u16 volatile *, shadow, "r2", &work.backgroundValue);
        PIN_INTRO_ANIMATION_REGISTER(u16, y, "r1", *backgroundAddress);
        *shadow = y;
        display[10] = y;
    }
    {
        PIN_INTRO_ANIMATION_REGISTER(u16 *, display, "r0", static_cast<u16 *>(HardwareContext_GetDisplayRegisters(intro)));
        PIN_INTRO_ANIMATION_REGISTER(u16 volatile *, shadow, "r2", &work.backgroundValue);
        PIN_INTRO_ANIMATION_REGISTER(u16, y, "r1", *backgroundAddress);
        *shadow = y;
        display[12] = y;
    }
    {
        PIN_INTRO_ANIMATION_REGISTER(u16 *, display, "r0", static_cast<u16 *>(HardwareContext_GetDisplayRegisters(intro)));
        PIN_INTRO_ANIMATION_REGISTER(u16 volatile *, shadow, "r2", &work.backgroundValue);
        PIN_INTRO_ANIMATION_REGISTER(u16, y, "r1", *backgroundAddress);
        *shadow = y;
        display[14] = y;
    }
    DrawIntroAnimationFrame(intro);
    {
        PIN_INTRO_ANIMATION_REGISTER(int, finished, "r4", work.finished);
        if (!finished) goto frameLoop;
        PIN_INTRO_ANIMATION_REGISTER(IntroFadeTask *, fade, "r1", work.fade);
        // Destroy an allocated fade task through its deleting destructor.
        asm volatile(
            "cmp %0, #0\n\tbeq 1f\n\tldr r0, [%0, #8]\n\tldr r2, [r0, #12]\n\t"
            "add r0, %0, #0\n\tmov r1, #3\n\tbl _call_via_r2\n1:"
            : "+l"(fade) : : "r0", "r2", "r3", "lr", "memory", "cc");
    }
    return work.confirmed;
}

#undef POLL_INTRO_BUTTON_PAIR
#undef PIN_INTRO_ANIMATION_FIELD
#undef PIN_INTRO_ANIMATION_REGISTER

struct IntroSpriteFrame {
    SpriteAttributes const * objects;
    u16 count;
    u16 padding;
    u32 data[6];
};
struct IntroAnimationData;
struct IntroAnimationVtable {
    u32 slots[4];
    void (*getFrame)(IntroSpriteFrame *, IntroAnimationData *, u32);
};
struct IntroAnimationData { IntroAnimationVtable * vtable; };
struct IntroAnimator { IntroAnimationData * data; u32 reserved[2]; u16 frame; };
struct IntroGraphicsHandle { void * owner; u32 handle; };

EC void SetSpriteAnimatorClip(IntroAnimator *, u32);
EC u32 TileHandle_GetTileIndex(IntroGraphicsHandle *, u32);
EC u32 ResourceHandle_GetIndex(IntroGraphicsHandle *, u32);
EC SpriteOamBuffer * HardwareContext_GetOamBuffer(void *);
EC void * CopyIntroFrame(void *, void const *, u32) asm("memcpy");
#define PIN_INTRO_SPRITE_REGISTER(T, n, r, v) register T n asm(r) = v; asm("" : "+l"(n))

EC SECTION(".text.func_080035C0") void IntroScene_DrawAnimatedSymbol(IntroSceneTask * task, i32 x, i32 y, i32 symbol)
{
    struct {
        SpriteFrameDrawOptions options;
        IntroSpriteFrame frame;
        IntroSpriteFrame readback;
    } work;
    PIN_INTRO_SPRITE_REGISTER(u8 *, intro, "r5", reinterpret_cast<u8 *>(task));
    PIN_INTRO_SPRITE_REGISTER(i32, screenX, "r6", x);
    i32 screenY;
    register i32 inputY asm("r2") = y;
    register i32 selected asm("r3") = symbol;
    register IntroSpriteFrame * frame asm("r2");
    register u32 reserved asm("r4");
    asm("" : "=l"(reserved));
    // Initialize the placement and four optional sprite frame records.
    asm volatile("add %2, %0, #0\n\tmov r1, sp\n\tmov r2, #0\n\tmov r0, #0\n\t"
        "strh r0, [r1]\n\tstrh r0, [r1, #2]\n\tstrh r0, [r1, #4]\n\tstrh r0, [r1, #6]\n\tstrh r0, [r1, #8]\n\t"
        "str r0, [sp, #12]\n\tstrb r2, [r1, #16]\n\tstrb r2, [r1, #17]\n\tstr r0, [sp, #20]\n\tstrb r2, [r1, #24]\n\t"
        "add r2, sp, #28\n\tstr r0, [sp, #28]\n\tstrh r0, [r2, #4]\n\t"
        "add r1, sp, #36\n\tstr r0, [sp, #36]\n\tstrh r0, [r1, #4]\n\t"
        "add r1, sp, #44\n\tstr r0, [sp, #44]\n\tstrh r0, [r1, #4]\n\t"
        "add r1, sp, #52\n\tstr r0, [sp, #52]\n\tstrh r0, [r1, #4]"
        : "=l"(frame), "+l"(selected), "=&l"(screenY)
        : "0"(inputY), "l"(intro), "l"(screenX), "l"(reserved) : "r0", "r1", "cc", "memory");
    register IntroSpriteFrame * currentFrame asm("r8") = frame;
    asm("" : "+h"(currentFrame));
    u32 offset;
    register IntroGraphicsHandle * handle asm("r0");
    if (selected == 1) goto second;
    if (selected > 1) goto checkThird;
    if (selected == 0) goto first;
    goto draw;
checkThird:
    if (selected == 2) goto third;
    goto draw;
first:
    {
        PIN_INTRO_SPRITE_REGISTER(u32, animatorOffset, "r1", 0xd7); animatorOffset <<= 7; asm("" : "+l"(animatorOffset));
        PIN_INTRO_SPRITE_REGISTER(IntroAnimator *, animator, "r0", reinterpret_cast<IntroAnimator *>(intro + animatorOffset));
        SetSpriteAnimatorClip(animator, 0x91a);
        PIN_INTRO_SPRITE_REGISTER(u32, handleOffset, "r2", 0x6cd0);
        offset = handleOffset;
        goto addHandleOffset;
    }
second: {
        PIN_INTRO_SPRITE_REGISTER(u32, animatorOffset, "r3", 0xd7); animatorOffset <<= 7; asm("" : "+l"(animatorOffset));
        PIN_INTRO_SPRITE_REGISTER(IntroAnimator *, animator, "r0", reinterpret_cast<IntroAnimator *>(intro + animatorOffset));
        SetSpriteAnimatorClip(animator, 0x91b);
        PIN_INTRO_SPRITE_REGISTER(u32, handleOffset, "r4", 0x6cd8);
        handle = reinterpret_cast<IntroGraphicsHandle *>(intro + handleOffset);
        goto readTile;
    }
third: {
        PIN_INTRO_SPRITE_REGISTER(u32, animatorOffset, "r1", 0xd7); animatorOffset <<= 7; asm("" : "+l"(animatorOffset));
        PIN_INTRO_SPRITE_REGISTER(IntroAnimator *, animator, "r0", reinterpret_cast<IntroAnimator *>(intro + animatorOffset));
        SetSpriteAnimatorClip(animator, 0x91c);
        PIN_INTRO_SPRITE_REGISTER(u32, handleOffset, "r2", 0x6ce0);
        offset = handleOffset;
    }
addHandleOffset: {
        handle = reinterpret_cast<IntroGraphicsHandle *>(intro + offset);
        asm("" : "+l"(handle));
readTile:
        PIN_INTRO_SPRITE_REGISTER(u32, tile, "r0", TileHandle_GetTileIndex(handle, handle->handle));
        PIN_INTRO_SPRITE_REGISTER(SpriteFrameDrawOptions *, options, "r1", &work.options);
        options->tile_base = tile;
    }
draw:
    PIN_INTRO_SPRITE_REGISTER(u32, animatorOffset, "r3", 0xd7); animatorOffset <<= 7; asm("" : "+l"(animatorOffset));
    PIN_INTRO_SPRITE_REGISTER(IntroAnimator *, animator, "r0", reinterpret_cast<IntroAnimator *>(intro + animatorOffset));
    PIN_INTRO_SPRITE_REGISTER(IntroAnimationData *, animation, "r1", animator->data);
    PIN_INTRO_SPRITE_REGISTER(IntroAnimationVtable *, vtable, "r3", animation->vtable);
    PIN_INTRO_SPRITE_REGISTER(u32, frameIndex, "r2", animator->frame);
    register u32 savedIndex asm("r2") = frameIndex;
    asm("" : : "l"(savedIndex));
    PIN_INTRO_SPRITE_REGISTER(u32, frameTableOffset, "r4", 0x6b84);
    PIN_INTRO_SPRITE_REGISTER(u32 const **, frameTable, "r0", reinterpret_cast<u32 const **>(intro + frameTableOffset));
    frameIndex <<= 2; asm("" : "+l"(frameIndex) : "l"(frameTable));
    PIN_INTRO_SPRITE_REGISTER(u8 const *, frameEntry, "r0", reinterpret_cast<u8 const *>(*frameTable) + frameIndex);
    PIN_INTRO_SPRITE_REGISTER(u32, animationFrame, "r2", *reinterpret_cast<u16 const *>(frameEntry));
    register IntroSpriteFrame * readback asm("r0");
    register void (*readFrame)(IntroSpriteFrame *, IntroAnimationData *, u32) asm("r3");
    // Resolve the frame through the animation data's virtual reader.
    asm volatile("add %0, sp, #60\n\tldr %1, [%1, #16]"
        : "=l"(readback), "=l"(readFrame) : "1"(vtable) : "memory");
    readFrame(readback, animation, animationFrame);
    register IntroSpriteFrame * source asm("r4");
    // Reuse the readback slot as the source of the descriptor copy.
    asm volatile("add %0, sp, #60" : "=l"(source));
    CopyIntroFrame(source, source, sizeof(*source));
    register IntroSpriteFrame * destination asm("r0") = currentFrame;
    // Copy the frame descriptor in the original three word groups.
    asm volatile("ldmia %0!, {r1, r2, r3}\n\tstmia %1!, {r1, r2, r3}\n\t"
        "ldmia %0!, {r1, r2, r3}\n\tstmia %1!, {r1, r2, r3}\n\tldmia %0!, {r1, r2}\n\tstmia %1!, {r1, r2}"
        : "+l"(source), "+l"(destination) : : "r1", "r2", "r3", "memory");
    PIN_INTRO_SPRITE_REGISTER(SpriteFrameDrawOptions *, placement, "r0", &work.options);
    PIN_INTRO_SPRITE_REGISTER(u32, priority, "r1", 0);
    placement->offset_x = screenX;
    placement->offset_y = screenY;
    placement->priority = priority;
    PIN_INTRO_SPRITE_REGISTER(u32, paletteOffset, "r3", 0x6ce8);
    PIN_INTRO_SPRITE_REGISTER(IntroGraphicsHandle *, paletteHandle, "r0", reinterpret_cast<IntroGraphicsHandle *>(intro + paletteOffset));
    PIN_INTRO_SPRITE_REGISTER(u32, palette, "r0", ResourceHandle_GetIndex(paletteHandle, paletteHandle->handle));
    PIN_INTRO_SPRITE_REGISTER(SpriteFrameDrawOptions *, drawOptions, "r1", &work.options);
    drawOptions->palette_base = palette;
    PIN_INTRO_SPRITE_REGISTER(u32, mosaic, "r0", 1);
    drawOptions->mosaic = mosaic;
    PIN_INTRO_SPRITE_REGISTER(SpriteOamBuffer *, oam, "r3", HardwareContext_GetOamBuffer(intro));
    PIN_INTRO_SPRITE_REGISTER(SpriteAttributes const *, rawObjects, "r0", work.frame.objects);
    PIN_INTRO_SPRITE_REGISTER(SpriteAttributes const *, objects, "r1", rawObjects);
    PIN_INTRO_SPRITE_REGISTER(u32, count, "r2", 0);
    if (objects) {
        register IntroSpriteFrame * frameForCount asm("r4") = currentFrame;
        asm("" : "+l"(frameForCount) : "l"(objects), "l"(oam));
        count = frameForCount->count;
        asm("" : "+l"(count) : "l"(frameForCount));
    }
    DrawSpriteFrameObjects(oam, objects, count, &work.options);
}

#undef PIN_INTRO_SPRITE_REGISTER

EC void HardwareContext_Initialize(void *);
EC void AudioPlayer_Initialize(void *, u32);
EC void InitSpriteAnimationData(void *, void const *);
EC void InitializeSpriteAnimator(void *, void *, u32, u32) asm("InitSpriteAnimator");
EC void TileHeapOwner_Initialize(void *);
EC void ReserveIntroTiles(void *, u32, u32) asm("func_08007A28");
EC void ResourceHandles_Initialize(void *);
EC void ResourceHandles_ReserveRange(void *, u32, u32);
EC u32 TileHandle_Allocate(void *, u32);
EC u32 ResourceHandle_Allocate(void *);
struct IntroAnimatorSlot { u32 animator[6], frameData, frameCount; };
#define PIN_INTRO_INIT_REGISTER(T,n,r,v) register T n asm(r) = v; asm("" : "+l"(n))
#define SHIFT_INTRO_INIT_IMMEDIATE(n,r,value,shift) PIN_INTRO_INIT_REGISTER(u32,n,r,value); n <<= shift; asm("" : "+l"(n))
#define KEEP_INTRO_INIT_ASSET(n,r,value) register void * n asm(r) = value; asm("" : "+h"(n))
// Load the intro assets and structure offsets from the trailing literal pool.
#define LOAD_INTRO_INIT_LITERAL(T,n,r,i) register T n asm(r); asm("ldr %0, .LIntroInitLiteral" #i : "=l"(n))
EC SECTION(".text.func_08000914") IntroSceneTask * IntroScene_InitializeTask(void * storage)
{
    u8 * task;
    register void * incoming asm("r0") = storage;
    register u32 a asm("r4");
    asm("" : "=l"(a));
    // Keep the intro task pointer across hardware initialization.
    asm volatile("add %0, %1, #0\n\tbl HardwareContext_Initialize" : "=&l"(task), "+l"(incoming) : "l"(a) : "r1","r2","r3","lr","memory","cc");
    LOAD_INTRO_INIT_LITERAL(char *, vtable, "r0", Vtable);
    *reinterpret_cast<char **>(task + 4) = vtable;
    PIN_INTRO_INIT_REGISTER(u8 *, music, "r0", task); music += 8; asm("" : "+l"(music));
    AudioPlayer_Initialize(music, 0);
    PIN_INTRO_INIT_REGISTER(u8 *, effects, "r0", task); effects += 12; asm("" : "+l"(effects));
    AudioPlayer_Initialize(effects, 1);
    PIN_INTRO_INIT_REGISTER(u8 *, unpacked, "r4", task); unpacked += 0x10; asm("" : "+l"(unpacked));
    LOAD_INTRO_INIT_LITERAL(u8 const *, compressedSprites, "r0", 0);
    Unpack(compressedSprites, unpacked);
    LOAD_INTRO_INIT_LITERAL(u32, unpackedOffset, "r0", 1);
    register u8 * unpackedData asm("r0");
    // Form the animation source address from its offset in the intro task.
    asm("add %0, %1, %2" : "=l"(unpackedData) : "l"(unpackedOffset), "l"(task));
    KEEP_INTRO_INIT_ASSET(unpackedAnimations, "r9", unpackedData);
    InitSpriteAnimationData(unpackedData, unpacked);
    LOAD_INTRO_INIT_LITERAL(u32, titleOffset, "r1", 2);
    register u8 * titleData asm("r1");
    // Form the animation source address from its offset in the intro task.
    asm("add %0, %1, %2" : "=l"(titleData) : "l"(titleOffset), "l"(task));
    KEEP_INTRO_INIT_ASSET(titleAnimations, "r10", titleData);
    LOAD_INTRO_INIT_LITERAL(u8 const *, titleAsset, "r1", 3);
    InitSpriteAnimationData(titleAnimations, titleAsset);
    LOAD_INTRO_INIT_LITERAL(u32, spriteOffset, "r0", 4);
    register u8 * spriteData asm("r0");
    // Form the animation source address from its offset in the intro task.
    asm("add %0, %1, %2" : "=l"(spriteData) : "l"(spriteOffset), "l"(task));
    KEEP_INTRO_INIT_ASSET(spriteAnimations, "r8", spriteData);
    LOAD_INTRO_INIT_LITERAL(u8 const *, spriteAsset, "r1", 5);
    InitSpriteAnimationData(spriteData, spriteAsset);
    register u32 zero asm("r6");
    {
        LOAD_INTRO_INIT_LITERAL(u32, offset, "r1", 6);
        PIN_INTRO_INIT_REGISTER(IntroAnimatorSlot *, animator, "r4", reinterpret_cast<IntroAnimatorSlot *>(task + offset));
        PIN_INTRO_INIT_REGISTER(IntroAnimatorSlot *, output, "r0", animator);
        PIN_INTRO_INIT_REGISTER(void *, data, "r1", spriteAnimations);
        SHIFT_INTRO_INIT_IMMEDIATE(clip, "r2", 176, 1);
        SHIFT_INTRO_INIT_IMMEDIATE(speed, "r3", 0x80, 1);
        InitializeSpriteAnimator(output, data, clip, speed);
        zero = 0; asm("" : "+l"(zero));
        animator->frameData = zero;
        animator->frameCount = zero;
    }
    {
        LOAD_INTRO_INIT_LITERAL(u32, offset, "r0", 7);
        PIN_INTRO_INIT_REGISTER(IntroAnimatorSlot *, animator, "r4", reinterpret_cast<IntroAnimatorSlot *>(task + offset));
        PIN_INTRO_INIT_REGISTER(IntroAnimatorSlot *, output, "r0", animator);
        PIN_INTRO_INIT_REGISTER(void *, data, "r1", spriteAnimations);
        LOAD_INTRO_INIT_LITERAL(u32, clip, "r2", 8);
        SHIFT_INTRO_INIT_IMMEDIATE(speed, "r3", 0x80, 1);
        InitializeSpriteAnimator(output, data, clip, speed);
        animator->frameData = zero;
        animator->frameCount = zero;
    }
    {
        LOAD_INTRO_INIT_LITERAL(u32, offset, "r1", 9);
        PIN_INTRO_INIT_REGISTER(IntroAnimatorSlot *, animator, "r4", reinterpret_cast<IntroAnimatorSlot *>(task + offset));
        PIN_INTRO_INIT_REGISTER(IntroAnimatorSlot *, output, "r0", animator);
        PIN_INTRO_INIT_REGISTER(void *, data, "r1", spriteAnimations);
        SHIFT_INTRO_INIT_IMMEDIATE(clip, "r2", 241, 3);
        SHIFT_INTRO_INIT_IMMEDIATE(speed, "r3", 0x80, 1);
        InitializeSpriteAnimator(output, data, clip, speed);
        animator->frameData = zero;
        animator->frameCount = zero;
    }
    {
        SHIFT_INTRO_INIT_IMMEDIATE(offset, "r0", 214, 7);
        PIN_INTRO_INIT_REGISTER(IntroAnimatorSlot *, animator, "r4", reinterpret_cast<IntroAnimatorSlot *>(task + offset));
        PIN_INTRO_INIT_REGISTER(IntroAnimatorSlot *, output, "r0", animator);
        PIN_INTRO_INIT_REGISTER(void *, data, "r1", spriteAnimations);
        LOAD_INTRO_INIT_LITERAL(u32, clip, "r2", 10);
        SHIFT_INTRO_INIT_IMMEDIATE(speed, "r3", 0x80, 1);
        InitializeSpriteAnimator(output, data, clip, speed);
        animator->frameData = zero;
        animator->frameCount = zero;
    }
    {
        LOAD_INTRO_INIT_LITERAL(u32, offset, "r1", 11);
        PIN_INTRO_INIT_REGISTER(IntroAnimatorSlot *, animator, "r4", reinterpret_cast<IntroAnimatorSlot *>(task + offset));
        PIN_INTRO_INIT_REGISTER(IntroAnimatorSlot *, output, "r0", animator);
        PIN_INTRO_INIT_REGISTER(void *, data, "r1", spriteAnimations);
        LOAD_INTRO_INIT_LITERAL(u32, clip, "r2", 12);
        SHIFT_INTRO_INIT_IMMEDIATE(speed, "r3", 0x80, 1);
        InitializeSpriteAnimator(output, data, clip, speed);
        animator->frameData = zero;
        animator->frameCount = zero;
    }
    {
        LOAD_INTRO_INIT_LITERAL(u32, offset, "r0", 13);
        PIN_INTRO_INIT_REGISTER(IntroAnimatorSlot *, animator, "r4", reinterpret_cast<IntroAnimatorSlot *>(task + offset));
        PIN_INTRO_INIT_REGISTER(IntroAnimatorSlot *, output, "r0", animator);
        PIN_INTRO_INIT_REGISTER(void *, data, "r1", spriteAnimations);
        SHIFT_INTRO_INIT_IMMEDIATE(clip, "r2", 230, 3);
        SHIFT_INTRO_INIT_IMMEDIATE(speed, "r3", 0x80, 1);
        InitializeSpriteAnimator(output, data, clip, speed);
        animator->frameData = zero;
        animator->frameCount = zero;
    }
    {
        LOAD_INTRO_INIT_LITERAL(u32, offset, "r1", 14);
        PIN_INTRO_INIT_REGISTER(IntroAnimatorSlot *, animator, "r4", reinterpret_cast<IntroAnimatorSlot *>(task + offset));
        PIN_INTRO_INIT_REGISTER(IntroAnimatorSlot *, output, "r0", animator);
        PIN_INTRO_INIT_REGISTER(void *, data, "r1", spriteAnimations);
        SHIFT_INTRO_INIT_IMMEDIATE(clip, "r2", 230, 3);
        SHIFT_INTRO_INIT_IMMEDIATE(speed, "r3", 0x80, 1);
        InitializeSpriteAnimator(output, data, clip, speed);
        animator->frameData = zero;
        animator->frameCount = zero;
    }
    {
        SHIFT_INTRO_INIT_IMMEDIATE(offset, "r0", 215, 7);
        PIN_INTRO_INIT_REGISTER(IntroAnimatorSlot *, animator, "r4", reinterpret_cast<IntroAnimatorSlot *>(task + offset));
        PIN_INTRO_INIT_REGISTER(IntroAnimatorSlot *, output, "r0", animator);
        PIN_INTRO_INIT_REGISTER(void *, data, "r1", spriteAnimations);
        LOAD_INTRO_INIT_LITERAL(u32, clip, "r2", 15);
        SHIFT_INTRO_INIT_IMMEDIATE(speed, "r3", 0x80, 1);
        InitializeSpriteAnimator(output, data, clip, speed);
        animator->frameData = zero;
        animator->frameCount = zero;
    }
    {
        LOAD_INTRO_INIT_LITERAL(u32, offset, "r1", 16);
        PIN_INTRO_INIT_REGISTER(IntroAnimatorSlot *, animator, "r4", reinterpret_cast<IntroAnimatorSlot *>(task + offset));
        PIN_INTRO_INIT_REGISTER(IntroAnimatorSlot *, output, "r0", animator);
        PIN_INTRO_INIT_REGISTER(void *, data, "r1", unpackedAnimations);
        PIN_INTRO_INIT_REGISTER(u32, clip, "r2", 0);
        SHIFT_INTRO_INIT_IMMEDIATE(speed, "r3", 0x80, 1);
        InitializeSpriteAnimator(output, data, clip, speed);
        animator->frameData = zero;
        animator->frameCount = zero;
    }
    {
        LOAD_INTRO_INIT_LITERAL(u32, offset, "r0", 17);
        PIN_INTRO_INIT_REGISTER(IntroAnimatorSlot *, animator, "r4", reinterpret_cast<IntroAnimatorSlot *>(task + offset));
        PIN_INTRO_INIT_REGISTER(IntroAnimatorSlot *, output, "r0", animator);
        PIN_INTRO_INIT_REGISTER(void *, data, "r1", unpackedAnimations);
        PIN_INTRO_INIT_REGISTER(u32, clip, "r2", 0);
        SHIFT_INTRO_INIT_IMMEDIATE(speed, "r3", 0x80, 1);
        InitializeSpriteAnimator(output, data, clip, speed);
        animator->frameData = zero;
        animator->frameCount = zero;
    }
    {
        LOAD_INTRO_INIT_LITERAL(u32, offset, "r1", 18);
        PIN_INTRO_INIT_REGISTER(IntroAnimatorSlot *, animator, "r4", reinterpret_cast<IntroAnimatorSlot *>(task + offset));
        PIN_INTRO_INIT_REGISTER(IntroAnimatorSlot *, output, "r0", animator);
        PIN_INTRO_INIT_REGISTER(void *, data, "r1", unpackedAnimations);
        PIN_INTRO_INIT_REGISTER(u32, clip, "r2", 1);
        SHIFT_INTRO_INIT_IMMEDIATE(speed, "r3", 0x80, 1);
        InitializeSpriteAnimator(output, data, clip, speed);
        animator->frameData = zero;
        animator->frameCount = zero;
    }
    {
        SHIFT_INTRO_INIT_IMMEDIATE(offset, "r0", 216, 7);
        PIN_INTRO_INIT_REGISTER(IntroAnimatorSlot *, animator, "r4", reinterpret_cast<IntroAnimatorSlot *>(task + offset));
        PIN_INTRO_INIT_REGISTER(IntroAnimatorSlot *, output, "r0", animator);
        PIN_INTRO_INIT_REGISTER(void *, data, "r1", unpackedAnimations);
        PIN_INTRO_INIT_REGISTER(u32, clip, "r2", 4);
        SHIFT_INTRO_INIT_IMMEDIATE(speed, "r3", 0x80, 1);
        InitializeSpriteAnimator(output, data, clip, speed);
        animator->frameData = zero;
        animator->frameCount = zero;
    }
    {
        LOAD_INTRO_INIT_LITERAL(u32, offset, "r1", 19);
        PIN_INTRO_INIT_REGISTER(IntroAnimatorSlot *, animator, "r4", reinterpret_cast<IntroAnimatorSlot *>(task + offset));
        PIN_INTRO_INIT_REGISTER(IntroAnimatorSlot *, output, "r0", animator);
        PIN_INTRO_INIT_REGISTER(void *, data, "r1", unpackedAnimations);
        PIN_INTRO_INIT_REGISTER(u32, clip, "r2", 7);
        SHIFT_INTRO_INIT_IMMEDIATE(speed, "r3", 0x80, 1);
        InitializeSpriteAnimator(output, data, clip, speed);
        animator->frameData = zero;
        animator->frameCount = zero;
    }
    {
        LOAD_INTRO_INIT_LITERAL(u32, offset, "r0", 20);
        PIN_INTRO_INIT_REGISTER(IntroAnimatorSlot *, animator, "r4", reinterpret_cast<IntroAnimatorSlot *>(task + offset));
        PIN_INTRO_INIT_REGISTER(IntroAnimatorSlot *, output, "r0", animator);
        PIN_INTRO_INIT_REGISTER(void *, data, "r1", titleAnimations);
        PIN_INTRO_INIT_REGISTER(u32, clip, "r2", 0);
        SHIFT_INTRO_INIT_IMMEDIATE(speed, "r3", 0x80, 1);
        InitializeSpriteAnimator(output, data, clip, speed);
        animator->frameData = zero;
        animator->frameCount = zero;
    }
    {
        LOAD_INTRO_INIT_LITERAL(u32, offset, "r1", 21);
        PIN_INTRO_INIT_REGISTER(IntroGraphicsHandle *, slot, "r4", reinterpret_cast<IntroGraphicsHandle *>(task + offset));
        TileHeapOwner_Initialize(slot);
        PIN_INTRO_INIT_REGISTER(IntroGraphicsHandle *, heap, "r0", slot);
        PIN_INTRO_INIT_REGISTER(u32, tileStart, "r1", 0);
        SHIFT_INTRO_INIT_IMMEDIATE(tileCount, "r2", 0xc0, 2);
        ReserveIntroTiles(heap, tileStart, tileCount);
    }
    {
        LOAD_INTRO_INIT_LITERAL(u32, offset, "r0", 22);
        PIN_INTRO_INIT_REGISTER(IntroGraphicsHandle *, slot, "r4", reinterpret_cast<IntroGraphicsHandle *>(task + offset));
        ResourceHandles_Initialize(slot);
        ResourceHandles_ReserveRange(slot, 9, 7);
    }
    {
        LOAD_INTRO_INIT_LITERAL(u32, offset, "r1", 23);
        PIN_INTRO_INIT_REGISTER(IntroGraphicsHandle *, slot, "r4", reinterpret_cast<IntroGraphicsHandle *>(task + offset));
        TileHeapOwner_Initialize(slot);
        slot->handle = TileHandle_Allocate(slot, 4);
    }
    {
        SHIFT_INTRO_INIT_IMMEDIATE(offset, "r0", 217, 7);
        PIN_INTRO_INIT_REGISTER(IntroGraphicsHandle *, slot, "r4", reinterpret_cast<IntroGraphicsHandle *>(task + offset));
        ResourceHandles_Initialize(slot);
        slot->handle = ResourceHandle_Allocate(slot);
    }
    {
        LOAD_INTRO_INIT_LITERAL(u32, offset, "r1", 24);
        PIN_INTRO_INIT_REGISTER(IntroGraphicsHandle *, slot, "r4", reinterpret_cast<IntroGraphicsHandle *>(task + offset));
        TileHeapOwner_Initialize(slot);
        slot->handle = TileHandle_Allocate(slot, 4);
    }
    {
        LOAD_INTRO_INIT_LITERAL(u32, offset, "r0", 25);
        PIN_INTRO_INIT_REGISTER(IntroGraphicsHandle *, slot, "r4", reinterpret_cast<IntroGraphicsHandle *>(task + offset));
        ResourceHandles_Initialize(slot);
        slot->handle = ResourceHandle_Allocate(slot);
    }
    {
        LOAD_INTRO_INIT_LITERAL(u32, offset, "r1", 26);
        PIN_INTRO_INIT_REGISTER(IntroGraphicsHandle *, slot, "r4", reinterpret_cast<IntroGraphicsHandle *>(task + offset));
        TileHeapOwner_Initialize(slot);
        slot->handle = TileHandle_Allocate(slot, 4);
    }
    {
        LOAD_INTRO_INIT_LITERAL(u32, offset, "r0", 27);
        PIN_INTRO_INIT_REGISTER(IntroGraphicsHandle *, slot, "r4", reinterpret_cast<IntroGraphicsHandle *>(task + offset));
        ResourceHandles_Initialize(slot);
        slot->handle = ResourceHandle_Allocate(slot);
    }
    {
        LOAD_INTRO_INIT_LITERAL(u32, offset, "r1", 28);
        PIN_INTRO_INIT_REGISTER(IntroGraphicsHandle *, slot, "r4", reinterpret_cast<IntroGraphicsHandle *>(task + offset));
        TileHeapOwner_Initialize(slot);
        slot->handle = TileHandle_Allocate(slot, 4);
    }
    {
        LOAD_INTRO_INIT_LITERAL(u32, offset, "r0", 29);
        PIN_INTRO_INIT_REGISTER(IntroGraphicsHandle *, slot, "r4", reinterpret_cast<IntroGraphicsHandle *>(task + offset));
        TileHeapOwner_Initialize(slot);
        slot->handle = TileHandle_Allocate(slot, 2);
    }
    {
        LOAD_INTRO_INIT_LITERAL(u32, offset, "r1", 30);
        PIN_INTRO_INIT_REGISTER(IntroGraphicsHandle *, slot, "r4", reinterpret_cast<IntroGraphicsHandle *>(task + offset));
        ResourceHandles_Initialize(slot);
        slot->handle = ResourceHandle_Allocate(slot);
    }
    {
        LOAD_INTRO_INIT_LITERAL(u32, offset, "r0", 31);
        PIN_INTRO_INIT_REGISTER(IntroGraphicsHandle *, slot, "r4", reinterpret_cast<IntroGraphicsHandle *>(task + offset));
        TileHeapOwner_Initialize(slot);
        slot->handle = TileHandle_Allocate(slot, 2);
    }
    {
        LOAD_INTRO_INIT_LITERAL(u32, offset, "r1", 32);
        PIN_INTRO_INIT_REGISTER(IntroGraphicsHandle *, slot, "r4", reinterpret_cast<IntroGraphicsHandle *>(task + offset));
        ResourceHandles_Initialize(slot);
        slot->handle = ResourceHandle_Allocate(slot);
    }
    {
        LOAD_INTRO_INIT_LITERAL(u32, offset, "r0", 33);
        PIN_INTRO_INIT_REGISTER(IntroGraphicsHandle *, slot, "r4", reinterpret_cast<IntroGraphicsHandle *>(task + offset));
        TileHeapOwner_Initialize(slot);
        slot->handle = TileHandle_Allocate(slot, 1);
    }
    {
        LOAD_INTRO_INIT_LITERAL(u32, offset, "r1", 34);
        PIN_INTRO_INIT_REGISTER(IntroGraphicsHandle *, slot, "r4", reinterpret_cast<IntroGraphicsHandle *>(task + offset));
        TileHeapOwner_Initialize(slot);
        slot->handle = TileHandle_Allocate(slot, 1);
    }
    {
        LOAD_INTRO_INIT_LITERAL(u32, offset, "r0", 35);
        PIN_INTRO_INIT_REGISTER(IntroGraphicsHandle *, slot, "r4", reinterpret_cast<IntroGraphicsHandle *>(task + offset));
        TileHeapOwner_Initialize(slot);
        slot->handle = TileHandle_Allocate(slot, 3);
    }
    {
        LOAD_INTRO_INIT_LITERAL(u32, offset, "r1", 36);
        PIN_INTRO_INIT_REGISTER(IntroGraphicsHandle *, slot, "r4", reinterpret_cast<IntroGraphicsHandle *>(task + offset));
        ResourceHandles_Initialize(slot);
        slot->handle = ResourceHandle_Allocate(slot);
    }
    {
        LOAD_INTRO_INIT_LITERAL(u32, offset, "r0", 37);
        PIN_INTRO_INIT_REGISTER(IntroGraphicsHandle *, slot, "r4", reinterpret_cast<IntroGraphicsHandle *>(task + offset));
        TileHeapOwner_Initialize(slot);
        slot->handle = TileHandle_Allocate(slot, 5);
    }
    {
        LOAD_INTRO_INIT_LITERAL(u32, offset, "r1", 38);
        PIN_INTRO_INIT_REGISTER(IntroGraphicsHandle *, slot, "r4", reinterpret_cast<IntroGraphicsHandle *>(task + offset));
        TileHeapOwner_Initialize(slot);
        slot->handle = TileHandle_Allocate(slot, 5);
    }
    {
        SHIFT_INTRO_INIT_IMMEDIATE(offset, "r0", 218, 7);
        PIN_INTRO_INIT_REGISTER(IntroGraphicsHandle *, slot, "r4", reinterpret_cast<IntroGraphicsHandle *>(task + offset));
        ResourceHandles_Initialize(slot);
        slot->handle = ResourceHandle_Allocate(slot);
    }
    {
        LOAD_INTRO_INIT_LITERAL(u32, offset, "r1", 39);
        PIN_INTRO_INIT_REGISTER(IntroGraphicsHandle *, slot, "r4", reinterpret_cast<IntroGraphicsHandle *>(task + offset));
        TileHeapOwner_Initialize(slot);
        slot->handle = TileHandle_Allocate(slot, 6);
    }
    {
        LOAD_INTRO_INIT_LITERAL(u32, offset, "r0", 40);
        PIN_INTRO_INIT_REGISTER(IntroGraphicsHandle *, slot, "r4", reinterpret_cast<IntroGraphicsHandle *>(task + offset));
        ResourceHandles_Initialize(slot);
        slot->handle = ResourceHandle_Allocate(slot);
    }
    {
        LOAD_INTRO_INIT_LITERAL(u32, offset, "r1", 41);
        PIN_INTRO_INIT_REGISTER(IntroGraphicsHandle *, slot, "r4", reinterpret_cast<IntroGraphicsHandle *>(task + offset));
        TileHeapOwner_Initialize(slot);
        slot->handle = TileHandle_Allocate(slot, 2);
    }
    {
        LOAD_INTRO_INIT_LITERAL(u32, offset, "r0", 42);
        PIN_INTRO_INIT_REGISTER(IntroGraphicsHandle *, slot, "r4", reinterpret_cast<IntroGraphicsHandle *>(task + offset));
        ResourceHandles_Initialize(slot);
        slot->handle = ResourceHandle_Allocate(slot);
    }
    LOAD_INTRO_INIT_LITERAL(u32, phaseOffset, "r1", 43);
    PIN_INTRO_INIT_REGISTER(u8 *, phase, "r0", task + phaseOffset);
    *reinterpret_cast<u32 *>(phase) = zero;
    phaseOffset += 4; asm("" : "+l"(phaseOffset));
    PIN_INTRO_INIT_REGISTER(u8 *, timer, "r0", task + phaseOffset);
    *reinterpret_cast<u32 *>(timer) = zero;
    phaseOffset -= 0xbf; asm("" : "+l"(phaseOffset));
    PIN_INTRO_INIT_REGISTER(u8 *, skipFlag, "r0", task + phaseOffset);
    *skipFlag = zero;
    phaseOffset += 1; asm("" : "+l"(phaseOffset));
    PIN_INTRO_INIT_REGISTER(u8 *, transitionFlag, "r0", task + phaseOffset);
    *transitionFlag = zero;
    return reinterpret_cast<IntroSceneTask *>(task);
}

asm("\n.section .text.func_08000914,\"ax\",%progbits\n.align 2, 0\n"
    ".LIntroInitLiteralVtable: .word vtable_unk_080E5A0C\n"
    ".LIntroInitLiteral0: .word gUnk_08747A74\n"
    ".LIntroInitLiteral1: .word 0x00006A10\n"
    ".LIntroInitLiteral2: .word 0x00006A40\n"
    ".LIntroInitLiteral3: .word gUnk_0874E530\n"
    ".LIntroInitLiteral4: .word 0x00006A70\n"
    ".LIntroInitLiteral5: .word gUnk_0858BA28\n"
    ".LIntroInitLiteral6: .word 0x00006AA0\n"
    ".LIntroInitLiteral7: .word 0x00006AC0\n"
    ".LIntroInitLiteral8: .word 0x00000342\n"
    ".LIntroInitLiteral9: .word 0x00006AE0\n"
    ".LIntroInitLiteral10: .word 0x000002B2\n"
    ".LIntroInitLiteral11: .word 0x00006B20\n"
    ".LIntroInitLiteral12: .word 0x00000924\n"
    ".LIntroInitLiteral13: .word 0x00006B40\n"
    ".LIntroInitLiteral14: .word 0x00006B60\n"
    ".LIntroInitLiteral15: .word 0x0000091A\n"
    ".LIntroInitLiteral16: .word 0x00006BA0\n"
    ".LIntroInitLiteral17: .word 0x00006BC0\n"
    ".LIntroInitLiteral18: .word 0x00006BE0\n"
    ".LIntroInitLiteral19: .word 0x00006C20\n"
    ".LIntroInitLiteral20: .word 0x00006C40\n"
    ".LIntroInitLiteral21: .word 0x00006C70\n"
    ".LIntroInitLiteral22: .word 0x00006C74\n"
    ".LIntroInitLiteral23: .word 0x00006C78\n"
    ".LIntroInitLiteral24: .word 0x00006C88\n"
    ".LIntroInitLiteral25: .word 0x00006C90\n"
    ".LIntroInitLiteral26: .word 0x00006C98\n"
    ".LIntroInitLiteral27: .word 0x00006CA0\n"
    ".LIntroInitLiteral28: .word 0x00006CA8\n"
    ".LIntroInitLiteral29: .word 0x00006CB0\n"
    ".LIntroInitLiteral30: .word 0x00006CB8\n"
    ".LIntroInitLiteral31: .word 0x00006CC0\n"
    ".LIntroInitLiteral32: .word 0x00006CC8\n"
    ".LIntroInitLiteral33: .word 0x00006CD0\n"
    ".LIntroInitLiteral34: .word 0x00006CD8\n"
    ".LIntroInitLiteral35: .word 0x00006CE0\n"
    ".LIntroInitLiteral36: .word 0x00006CE8\n"
    ".LIntroInitLiteral37: .word 0x00006CF0\n"
    ".LIntroInitLiteral38: .word 0x00006CF8\n"
    ".LIntroInitLiteral39: .word 0x00006D08\n"
    ".LIntroInitLiteral40: .word 0x00006D10\n"
    ".LIntroInitLiteral41: .word 0x00006D18\n"
    ".LIntroInitLiteral42: .word 0x00006D20\n"
    ".LIntroInitLiteral43: .word 0x00006D28\n"
    ".previous\n");

#undef PIN_INTRO_INIT_REGISTER
#undef SHIFT_INTRO_INIT_IMMEDIATE
#undef KEEP_INTRO_INIT_ASSET
#undef LOAD_INTRO_INIT_LITERAL

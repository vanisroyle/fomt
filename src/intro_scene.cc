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
EC int RunIntroAnimation(IntroSceneTask *) asm("func_08000FF8");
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
        if (RunIntroAnimation(intro) == 1) break;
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

// Harvest Sprite watering minigame resource and background setup.
#include "prelude.h"

EC void TileHandle_Release(void *, void *);
EC void * TileHandle_Allocate(void *, u32);
EC void Dma3_Fill(u32, void *, u32);
EC void Dma3_Copy(void const *, void *, u32);
EC void Unpack(void const *, void *);
EC void * HardwareContext_GetDisplayRegisters(void *);
EC const u8 gUnk_0873F3C8[];
EC const u8 gUnk_0873F5D4[];
EC const u8 gUnk_0873F6AC[];
EC const u8 gUnk_087400E4[];

struct SpriteWateringResource
{
    u32 unknown_00;
    void * allocation;
};

struct SpriteWateringResources
{
    u8 unknown_000[0x83c];
    SpriteWateringResource groups[12];
};

static inline void ResizeWateringResource(SpriteWateringResource & resource, u32 count)
{
    TileHandle_Release(&resource, resource.allocation);
    resource.allocation = TileHandle_Allocate(&resource, count);
}

EC SECTION(".text.g4_080C14C8") void AllocateSpriteWateringResources(SpriteWateringResources * state) // 0x080C14C8
{
    ResizeWateringResource(state->groups[0], 3);
    ResizeWateringResource(state->groups[1], 6);
    ResizeWateringResource(state->groups[2], 3);
    ResizeWateringResource(state->groups[3], 2);
    ResizeWateringResource(state->groups[4], 2);
    ResizeWateringResource(state->groups[5], 5);
    ResizeWateringResource(state->groups[6], 2);
    ResizeWateringResource(state->groups[8], 3);
    ResizeWateringResource(state->groups[9], 2);
    ResizeWateringResource(state->groups[7], 6);
    ResizeWateringResource(state->groups[10], 5);
    ResizeWateringResource(state->groups[11], 3);
}

struct SpriteWateringDisplayRegisters
{
    u16 displayControl;
    STRUCT_PAD(2, 0xa);
    u16 bg1Control;
    u16 bg2Control;
};

EC SECTION(".text.g4_080C160C") void LoadSpriteWateringBackground(void * scene) // 0x080C160C
{
    register void * state asm("sb") = scene;
    asm("" : "+h"(state));
    Dma3_Fill(0, reinterpret_cast<void *>(0x06007fe0), 0x20);

    register u32 emptyTile asm("r5") = ~0u;
    asm("" : "+l"(emptyTile));
    register void * bg1Map asm("r8") = reinterpret_cast<void *>(0x0600f000);
    asm("" : "+h"(bg1Map));
    register u32 mapBytes asm("r6") = 0x800;
    asm("" : "+l"(mapBytes));
    Dma3_Fill(emptyTile, bg1Map, mapBytes);
    register void * bg2Map asm("r4") = reinterpret_cast<void *>(0x0600f800);
    asm("" : "+l"(bg2Map));
    Dma3_Fill(emptyTile, bg2Map, mapBytes);

    Unpack(gUnk_0873F3C8, bg2Map);
    Unpack(gUnk_0873F5D4, bg1Map);
    Unpack(gUnk_0873F6AC, reinterpret_cast<void *>(0x06000000));
    Dma3_Copy(gUnk_087400E4, reinterpret_cast<void *>(0x05000020), 0x200);

    u16 control;
    register SpriteWateringDisplayRegisters * display asm("r0");
    register u16 * temporary asm("r2");
    register u32 setting asm("r3");
    register u32 bits asm("r1");

    display = static_cast<SpriteWateringDisplayRegisters *>(HardwareContext_GetDisplayRegisters(state));
    asm("" : "+l"(display));
    temporary = &control;
    asm("" : "+l"(temporary));
    setting = 0x1640;
    asm("" : "+l"(setting));
    bits = setting;
    asm("" : "+l"(bits));
    *temporary = bits;
    display->displayControl = bits;

    display = static_cast<SpriteWateringDisplayRegisters *>(HardwareContext_GetDisplayRegisters(state));
    asm("" : "+l"(display));
    temporary = &control;
    asm("" : "+l"(temporary));
    setting = 0x1e41;
    asm("" : "+l"(setting));
    bits = setting;
    asm("" : "+l"(bits));
    *temporary = bits;
    display->bg1Control = bits;

    display = static_cast<SpriteWateringDisplayRegisters *>(HardwareContext_GetDisplayRegisters(state));
    asm("" : "+l"(display));
    temporary = &control;
    asm("" : "+l"(temporary));
    setting = 0x1f42;
    asm("" : "+l"(setting));
    bits = setting;
    asm("" : "+l"(bits));
    *temporary = bits;
    display->bg2Control = bits;
}

EC const u32 gUnk_08108004[7];
EC const u8 gUnk_08107FE0[][4];

EC SECTION(".text.g4_080C3B18") void ConfigureSpriteWateringRound(u8 * state) // 0x080C3B18
{
    register u8 * stateCopy asm("r2") = state;
    struct WateringTable
    {
        u32 values[7];
    };
    WateringTable table = *reinterpret_cast<WateringTable const *>(gUnk_08108004);
    *reinterpret_cast<u32 *>(stateCopy + 0x984) = table.values[*reinterpret_cast<u32 *>(stateCopy + 0x980)];
    u32 variant = stateCopy[0x988];
    if (variant <= 2)
        *reinterpret_cast<u32 *>(stateCopy + 0x8b0) = 0;
    else if (static_cast<u8>(variant - 3) <= 2)
        *reinterpret_cast<u32 *>(stateCopy + 0x8b0) = 1;
    else if (static_cast<u8>(variant - 6) <= 2)
        *reinterpret_cast<u32 *>(stateCopy + 0x8b0) = 2;
    else if (static_cast<u8>(variant - 9) <= 1)
        *reinterpret_cast<u32 *>(stateCopy + 0x8b0) = 3;
    else if (static_cast<u8>(variant - 0xb) <= 2)
        *reinterpret_cast<u32 *>(stateCopy + 0x8b0) = 4;
    else if (static_cast<u8>(variant - 0xe) <= 2)
        *reinterpret_cast<u32 *>(stateCopy + 0x8b0) = 5;
    else if (static_cast<u8>(variant - 0x11) <= 2)
        *reinterpret_cast<u32 *>(stateCopy + 0x8b0) = 6;
    else
        *reinterpret_cast<u32 *>(stateCopy + 0x8b0) = 7;
    register const u8 * timingBase asm("r1") = reinterpret_cast<const u8 *>(gUnk_08107FE0);
    asm("" : "+l"(timingBase));
    const u8 * timing = reinterpret_cast<const u8 *>((*reinterpret_cast<u32 *>(stateCopy + 0x8b0) * 4) + reinterpret_cast<u32>(timingBase));
    register u32 timingByte asm("r1") = timing[1];
    asm("" : "+l"(timingByte));
    register u32 duration asm("r0") = timingByte * 3;
    asm("" : "+l"(duration));
    register u32 durationOffset asm("r3") = 0x97c;
    asm("" : "+l"(durationOffset));
    register u8 * durationTarget asm("r1") = stateCopy + durationOffset;
    asm("" : "+l"(durationTarget));
    *durationTarget = duration;
}

EC SECTION(".text.g4_080C3C18") void InitializeSpriteWateringState(u8 * state) // 0x080C3C18
{
    *reinterpret_cast<u32 *>(state + 0x8bc) = 2;
    register u32 flagOffset asm("r2") = 0x8c4;
    u8 * flag = state + flagOffset;
    register u32 zero asm("r2") = 0;
    register u32 one asm("r3") = 1;
    *flag = one;
    state[0x8c5] = zero;
    *reinterpret_cast<u32 *>(state + 0x89c) = zero;
    *reinterpret_cast<u32 *>(state + 0x8a4) = zero;
    *reinterpret_cast<u32 *>(state + 0x8a0) = zero;
    *reinterpret_cast<u32 *>(state + 0x8a8) = zero;
    *reinterpret_cast<u32 *>(state + 0x8ac) = zero;
    state[0x968] = one;
    state[0x969] = zero;
    state[0x96a] = zero;
    state[0x96b] = zero;
    state[0x96c] = one;
    state[0x96d] = zero;
    state[0x970] = zero;
    state[0x96f] = zero;
    state[0x96e] = zero;
    state[0x978] = zero;
    state[0x97a] = zero;
    state[0x979] = zero;
    state[0x8b4] = 0x78;
    state[0x8b5] = 0x98;
    state[0x8b7] = zero;
    state[0x8b6] = zero;
    state[0x8b9] = zero;
    state[0x8b8] = zero;
    state[0x97b] = 0x19;
    state[0x97e] = zero;
    state[0x97d] = zero;
    state[0x97f] = zero;
}

EC void DisplayFade_StartIn(void *, u32, u32, u32);
EC void * HardwareContext_GetFrameTasks(void *);
EC void HardwareContext_CommitFrame(void *);
EC void AudioPlayer_StartSong(void *, u32);
EC void func_080C2D54(void *);

struct WateringFadeTask;
struct WateringFadeTaskVtable
{
    u32 header[2];
    bool (*run)(WateringFadeTask *);
    void (*destroy)(WateringFadeTask *, u32);
    void (*append)(void *, WateringFadeTask *);
};
struct WateringFadeTask
{
    void * previous;
    void * next;
    WateringFadeTaskVtable * vtable;
    void * fade;
};

static inline void AppendWateringFade(void * tasks, WateringFadeTask * fade)
{
    WateringFadeTask * node = static_cast<WateringFadeTask *>(tasks);
    register WateringFadeTaskVtable * table asm("r2") = node->vtable;
    asm("" : "+l"(table));
    register WateringFadeTask * appended asm("r1") = fade;
    asm("" : "+l"(appended));
    register void (* append)(void *, WateringFadeTask *) asm("r2") = table->append;
    asm("" : "+l"(append));
    append(tasks, appended);
}

EC SECTION(".text.g4_080C5648") void RunSpriteWateringRoundIntro(u8 * state) // 0x080C5648
{
    u32 frames = 0;
    {
        register u32 zero asm("r2") = 0;
        u8 * pair = state + 0x904;
        for (i32 i = 0x18; i >= 0; --i)
        {
            pair[0] = zero;
            pair[1] = zero;
            pair += 4;
        }
    }
    u8 * xPosition = state + 0x8b4;
    register u32 resetZero asm("r2") = 0;
    *xPosition = 0x78;
    state[0x8b5] = 0x51;
    state[0x8b7] = 2;
    state[0x8b6] = 2;
    register u32 flagsOffset asm("r1") = 0x8b9;
    asm("" : "+l"(flagsOffset));
    state[flagsOffset] = resetZero;
    state[0x8b8] = resetZero;
    WateringFadeTask ** fadeOwner = reinterpret_cast<WateringFadeTask **>(state + 0x544);
    register WateringFadeTask * fade asm("r0") = *fadeOwner;
    asm("" : "+l"(fade));
    flagsOffset -= 0x30;
    asm("" : "+l"(flagsOffset));
    DisplayFade_StartIn(reinterpret_cast<u8 *>(fade) + 0xc, flagsOffset, 1, 1);
    AppendWateringFade(HardwareContext_GetFrameTasks(state), *fadeOwner);
    func_080C2D54(state);
    AudioPlayer_StartSong(state + 0x818, 0xbb);
    register u32 phaseOffset asm("r3") = 0x89c;
    asm("" : "+l"(phaseOffset));
    register u32 * phaseCheck asm("r0") = reinterpret_cast<u32 *>(state + phaseOffset);
    asm("" : "+l"(phaseCheck));
    if (*phaseCheck == 3)
    {
        register u32 * phase asm("r4") = reinterpret_cast<u32 *>(state + phaseOffset);
        asm("" : "+l"(phase));
        do
        {
            HardwareContext_CommitFrame(state);
            if (frames == 0x78)
                *phase = 4;
            frames++;
            func_080C2D54(state);
        } while (*phase == 3);
    }
}

union WateringCellPosition
{
    u32 packed;
    struct
    {
        u32 x : 8;
        u32 y : 8;
    } fields;
};

EC SECTION(".text.g4_080C7B7C") u32 * GetSpriteWateringCellPosition(u32 * output, void * state, u32 cell) // 0x080C7B7C
{
    WateringCellPosition position;
    asm("" : "=r"(position.packed));
    u32 cellByte = static_cast<u8>(cell);
    register u32 xmask asm("r4") = 0xffffff00;
    position.packed &= xmask;
    position.packed |= cellByte;
    register u32 ymask asm("r0") = 0xffff00ff;
    position.packed &= ymask;
    register u32 bits asm("r1") = position.packed;
    if (position.fields.x > 4)
    {
        register u32 loopXmask asm("r2") = xmask;
        do
        {
            register u32 x asm("r0") = bits - 5;
            x = static_cast<u8>(x);
            position.packed = (position.packed & loopXmask) | x;
            x = position.packed >> 8;
            x++;
            x = (x << 24) >> 16;
            register u32 loopYmask asm("r1") = 0xffff00ff;
            position.packed = (position.packed & loopYmask) | x;
            bits = position.packed;
            x = static_cast<u8>(position.packed);
        }
        while (position.fields.x > 4);
    }
    position.fields.x = position.fields.x * 16 + 80;
    register u32 y asm("r0") = position.packed >> 8;
    y <<= 28;
    y += 0xa0 << 22;
    y >>= 16;
    register u32 finalMask asm("r1") = 0xffff00ff;
    position.packed &= finalMask;
    position.packed |= y;
    *output = position.packed;
    return output;
}

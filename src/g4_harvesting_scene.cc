// Harvest Sprite harvesting minigame scene flow.
#include "prelude.h"

EC void * HardwareContext_GetDisplayRegisters(void *);
EC void Dma3_Fill(u32, void *, u32);
EC void Dma3_Copy(void const *, void *, u32);
EC void Unpack(void const *, void *);
EC const u8 gUnk_0873BE24[];
EC const u8 gUnk_0873BF48[];
EC const u8 gUnk_0873BFF0[];
EC const u8 gUnk_0873CBF4[];
EC const u32 gUnk_08107DBC[7];

struct SpriteHarvestingDisplayRegisters
{
    u16 displayControl;
    STRUCT_PAD(2, 0xa);
    u16 bg1Control;
    u16 bg2Control;
};

struct SpriteHarvestingScene
{
    u8 unknown_000[0x580];
    u8 effectsTrack[0x20];
    u32 phase;
};

EC void HardwareContext_CommitFrame(SpriteHarvestingScene &);
EC void AudioPlayer_StartSong(void *, u32);
EC void func_080BDF40(SpriteHarvestingScene &);

EC SECTION(".text.g4_080BCFAC") void LoadSpriteHarvestingBackground(void * scene) // 0x080BCFAC
{
    register void * state asm("sb") = scene;
    asm("" : "+h"(state));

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

    Unpack(gUnk_0873BE24, bg2Map);
    Unpack(gUnk_0873BF48, bg1Map);
    Unpack(gUnk_0873BFF0, reinterpret_cast<void *>(0x06000000));
    Dma3_Copy(gUnk_0873CBF4, reinterpret_cast<void *>(0x05000000), 0x200);

    u16 control;
    register SpriteHarvestingDisplayRegisters * display asm("r0");
    register u16 * temporary asm("r2");
    register u32 setting asm("r3");
    register u32 bits asm("r1");

    display = static_cast<SpriteHarvestingDisplayRegisters *>(HardwareContext_GetDisplayRegisters(state));
    asm("" : "+l"(display));
    temporary = &control;
    asm("" : "+l"(temporary));
    setting = 0x1640;
    asm("" : "+l"(setting));
    bits = setting;
    asm("" : "+l"(bits));
    *temporary = bits;
    display->displayControl = bits;

    display = static_cast<SpriteHarvestingDisplayRegisters *>(HardwareContext_GetDisplayRegisters(state));
    asm("" : "+l"(display));
    temporary = &control;
    asm("" : "+l"(temporary));
    setting = 0x1e41;
    asm("" : "+l"(setting));
    bits = setting;
    asm("" : "+l"(bits));
    *temporary = bits;
    display->bg1Control = bits;

    display = static_cast<SpriteHarvestingDisplayRegisters *>(HardwareContext_GetDisplayRegisters(state));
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

EC SECTION(".text.g4_080BE954") void ConfigureSpriteHarvestingRound(u8 * state) // 0x080BE954
{
    register u8 * stateCopy asm("r2") = state;
    struct HarvestingTable
    {
        u32 values[7];
    };
    HarvestingTable table = *reinterpret_cast<HarvestingTable const *>(gUnk_08107DBC);
    *reinterpret_cast<u32 *>(stateCopy + 0x618) = table.values[*reinterpret_cast<u32 *>(stateCopy + 0x614)];
    u32 variant = stateCopy[0x61c];
    register u8 * target asm("r1");
    register u32 category asm("r0");
    if (variant <= 2)
    {
        target = stateCopy + 0x600;
        category = 2;
    }
    else if (static_cast<u8>(variant - 3) <= 2)
    {
        target = stateCopy + 0x600;
        category = 3;
    }
    else if (static_cast<u8>(variant - 6) <= 2)
    {
        target = stateCopy + 0x600;
        category = 4;
    }
    else if (static_cast<u8>(variant - 9) <= 1)
    {
        target = stateCopy + 0x600;
        category = 5;
    }
    else if (static_cast<u8>(variant - 0xb) <= 2)
    {
        target = stateCopy + 0x600;
        category = 7;
    }
    else if (static_cast<u8>(variant - 0xe) <= 2)
    {
        target = stateCopy + 0x600;
        category = 9;
    }
    else if (static_cast<u8>(variant - 0x11) <= 2)
    {
        target = stateCopy + 0x600;
        category = 0xa;
    }
    else
    {
        target = stateCopy + 0x600;
        category = 0xb;
    }
    *target = category;
}

EC SECTION(".text.g4_080BEA34") void InitializeSpriteHarvestingState(u8 * state) // 0x080BEA34
{
    register u32 offset2 asm("r2") = 0xb4 << 3;
    u8 * target = state + offset2;
    register u32 zero asm("r2") = 0;
    *reinterpret_cast<u32 *>(target) = zero;
    register u32 offset3 asm("r3") = 0x5a4;
    *reinterpret_cast<u32 *>(state + offset3) = zero;
    register u32 offset4 asm("r4") = 0xb5 << 3;
    *reinterpret_cast<u32 *>(state + offset4) = zero;
    offset3 += 8;
    *reinterpret_cast<u32 *>(state + offset3) = zero;
    offset4 += 0x53;
    state[offset4] = zero;
    offset3 += 0x4e;
    state[offset3] = zero;
    offset4 -= 2;
    state[offset4] = zero;
    offset3 -= 2;
    target = state + offset3;
    *target = zero;
    offset4 += 4;
    state[offset4] = 0x3c;
    offset3 = 0x5fe;
    state[offset3] = zero;
    offset4 += 2;
    state[offset4] = zero;
    state[0x608] = 0x85;
    offset3 = 0x609;
    state[offset3] = zero;
    offset4 += 0xb;
    state[offset4] = zero;
    offset3 += 2;
    target = state + offset3;
    *target = zero;
    offset4 += 4;
    target = state + offset4;
    register u32 one asm("r3") = 1;
    *target = one;
    offset4 -= 2;
    state[offset4] = zero;
    offset4 += 1;
    state[offset4] = one;
    offset3 = 0x60f;
    state[offset3] = zero;
    offset4 += 3;
    state[offset4] = zero;
}

EC SECTION(".text.g4_080BF2EC") void RunSpriteHarvestingTransition(SpriteHarvestingScene & scene) // 0x080BF2EC
{
    register int frames asm("r6") = 0;
    asm("" : "+l"(frames));
    register SpriteHarvestingDisplayRegisters * display asm("r0") =
        static_cast<SpriteHarvestingDisplayRegisters *>(HardwareContext_GetDisplayRegisters(&scene));
    asm("" : "+l"(display));
    u16 control;
    register u16 * temporary asm("r2") = &control;
    asm("" : "+l"(temporary));
    register u32 setting asm("r3") = 0x1640;
    asm("" : "+l"(setting));
    register u32 bits asm("r1") = setting;
    asm("" : "+l"(bits));
    *temporary = bits;
    display->displayControl = bits;

    func_080BDF40(scene);
    AudioPlayer_StartSong(&scene.effectsTrack, 0xbb);
    register unsigned phaseOffset asm("r3") = offsetof(SpriteHarvestingScene, phase);
    asm("" : "+l"(phaseOffset));
    register u32 const * initialPhase asm("r0") =
        reinterpret_cast<u32 const *>(reinterpret_cast<u8 *>(&scene) + phaseOffset);
    asm("" : "+l"(initialPhase));
    if (*initialPhase == 2)
    {
        register u32 * phase asm("r5") =
            reinterpret_cast<u32 *>(reinterpret_cast<u8 *>(&scene) + phaseOffset);
        asm("" : "+l"(phase));
        u32 nextPhase = 3;
        asm("" : "+l"(nextPhase));
        do
        {
            HardwareContext_CommitFrame(scene);
            func_080BDF40(scene);
            if (++frames > 120)
                *phase = nextPhase;
        }
        while (*phase == 2);
    }
}

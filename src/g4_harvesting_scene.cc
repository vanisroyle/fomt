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

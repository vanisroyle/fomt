// Harvest Sprite harvesting minigame scene flow.
#include "prelude.h"

EC void * HardwareContext_GetDisplayRegisters(void *);

struct SpriteHarvestingDisplayRegisters
{
    u16 displayControl;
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

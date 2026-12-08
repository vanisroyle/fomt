// Harvest Sprite minigame input handlers.
#include "prelude.h"

EC u32 HardwareContext_GetPressedKeys(void *);
EC void AudioPlayer_StartSong(void *, u32);
EC void func_080C0B94(void *);
EC void func_080C0CA4(void *);

EC SECTION(".text.g4_080C0B70") void UpdateSpriteHarvestingInput(void * state) // 0x080C0B70
{
    u32 keys = HardwareContext_GetPressedKeys(state);
    func_080C0CA4(state);
    if ((keys & 8) == 0)
        func_080C0B94(state);
}

struct WateringSprite
{
    u8 unknown_00[0x10];
    i16 playbackRate;
};

EC SECTION(".text.g4_080C7D78") void ToggleSpriteWateringPause(u8 * state) // 0x080C7D78
{
    if ((HardwareContext_GetPressedKeys(state) & 8) == 0)
        return;

    AudioPlayer_StartSong(state + 0x81c, 0xb8);
    u32 * paused = reinterpret_cast<u32 *>(state + 0x8a4);
    switch (*paused)
    {
    case 0:
        *paused = 1;
        (*reinterpret_cast<WateringSprite **>(state + 0x5f0))->playbackRate = 0;
        (*reinterpret_cast<WateringSprite **>(state + 0x5a0))->playbackRate = 0;
        (*reinterpret_cast<WateringSprite **>(state + 0x728))->playbackRate = 0;
        break;
    case 1:
        *paused = 0;
        (*reinterpret_cast<WateringSprite **>(state + 0x5f0))->playbackRate = 0x100;
        (*reinterpret_cast<WateringSprite **>(state + 0x5a0))->playbackRate = 0x100;
        (*reinterpret_cast<WateringSprite **>(state + 0x728))->playbackRate = 0x100;
        break;
    }
}

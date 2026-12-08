// Harvest Sprite minigame input handlers.
#include "prelude.h"

EC u32 HardwareContext_GetPressedKeys(void *);
EC void AudioPlayer_StartSong(void *, u32);
EC void ToggleSpriteHarvestingPause(u8 *);
EC void UpdateSpriteHarvestingMashInput(u8 *);

struct MinigameSprite
{
    u8 unknown_00[0x10];
    i16 playbackRate;
};

EC SECTION(".text.g4_080C0910") void UpdateSpriteHarvestingPhase(u8 * state) // 0x080C0910
{
    if (state[0x5fa] == 0x13)
    {
        if (*reinterpret_cast<u32 *>(state + 0x5ac) == 3)
            state[0x60a] = 0;
        else
            state[0x60a] = 1;
    }
    else if (state[0x5fa] == 0x14)
    {
        state[0x5f9] = 0;
        state[0x5f8] = 0;
        state[0x5fa] = 0;
        state[0x609] = 0;
        if (state[0x60a] == 0)
        {
            state[0x5ff]++;
            AudioPlayer_StartSong(state + 0x580, 0xc7);
        }
        else
        {
            state[0x5fe]++;
            AudioPlayer_StartSong(state + 0x580, 0xbc);
        }
        register u32 scoreOffset asm("r2") = 0x5ac;
        asm("" : "+l"(scoreOffset));
        *reinterpret_cast<u32 *>(state + scoreOffset) = 0;
        register u8 * changed asm("r0") = state + 0x60e;
        asm("" : "+l"(changed));
        register u32 enabled asm("r1") = 1;
        asm("" : "+l"(enabled));
        *changed = enabled;
        scoreOffset -= 8;
        asm("" : "+l"(scoreOffset));
        register u32 * previous asm("r0") = reinterpret_cast<u32 *>(state + scoreOffset);
        asm("" : "+l"(previous));
        *previous = enabled;
    }
}

EC SECTION(".text.g4_080C0B70") void UpdateSpriteHarvestingInput(void * state) // 0x080C0B70
{
    u32 keys = HardwareContext_GetPressedKeys(state);
    ToggleSpriteHarvestingPause(static_cast<u8 *>(state));
    if ((keys & 8) == 0)
        UpdateSpriteHarvestingMashInput(static_cast<u8 *>(state));
}

EC SECTION(".text.g4_080C0B94") void UpdateSpriteHarvestingMashInput(u8 * state) // 0x080C0B94
{
    u32 keys = HardwareContext_GetPressedKeys(state) & 1;
    if (keys == 0)
    {
        if (state[0x609] != 0)
        {
            state[0x5fc]++;
            if (state[0x5fc] == 0x1e)
            {
                state[0x609] = 0;
                state[0x60e] = 1;
                state[0x5fc] = 0;
            }
        }
    }
    else
    {
        if (state[0x609] == 0)
            state[0x60e] = 1;
        register u32 zero asm("r2") = 0;
        asm("" : "+l"(zero));
        state[0x609] = 1;
        state[0x5fc] = zero;
        state[0x5fa]++;
        if (state[0x5fa] > 1)
        {
            if (state[0x5fa] <= 0x14)
            {
                if (state[0x5fb] <= 0xc)
                {
                    state[0x5f8]++;
                    state[0x5f9] = zero;
                    if (state[0x5f8] > 4)
                    {
                        state[0x5f8] = zero;
                        if (*reinterpret_cast<i32 *>(state + 0x5ac) <= 2)
                        {
                            ++*reinterpret_cast<i32 *>(state + 0x5ac);
                            state[0x60e] = 1;
                        }
                    }
                }
                else
                {
                    state[0x5f9]++;
                    state[0x5f8] = zero;
                    if (state[0x5f9] > 2)
                    {
                        state[0x5f9] = zero;
                        if (*reinterpret_cast<i32 *>(state + 0x5ac) > 0)
                        {
                            --*reinterpret_cast<i32 *>(state + 0x5ac);
                            state[0x60e] = 1;
                        }
                    }
                }
                state[0x5fb] = 0;
            }
        }
        UpdateSpriteHarvestingPhase(state);
    }
}

EC SECTION(".text.g4_080C0CA4") void ToggleSpriteHarvestingPause(u8 * state) // 0x080C0CA4
{
    if ((HardwareContext_GetPressedKeys(state) & 8) == 0)
        return;

    AudioPlayer_StartSong(state + 0x584, 0xb8);
    i32 * paused = reinterpret_cast<i32 *>(state + 0x5a4);
    i32 pauseState = *paused;
    switch (pauseState)
    {
    case 0:
        pauseState = 2;
        break;
    case 1:
        *paused = 3;
        (*reinterpret_cast<MinigameSprite **>(state + 0x4d8))->playbackRate = 0;
        return;
    case 3:
        *paused = 1;
        (*reinterpret_cast<MinigameSprite **>(state + 0x4d8))->playbackRate = 0x100;
        return;
    case 2:
        pauseState = 0;
        break;
    default:
        return;
    }
    *paused = pauseState;
}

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
        (*reinterpret_cast<MinigameSprite **>(state + 0x5f0))->playbackRate = 0;
        (*reinterpret_cast<MinigameSprite **>(state + 0x5a0))->playbackRate = 0;
        (*reinterpret_cast<MinigameSprite **>(state + 0x728))->playbackRate = 0;
        break;
    case 1:
        *paused = 0;
        (*reinterpret_cast<MinigameSprite **>(state + 0x5f0))->playbackRate = 0x100;
        (*reinterpret_cast<MinigameSprite **>(state + 0x5a0))->playbackRate = 0x100;
        (*reinterpret_cast<MinigameSprite **>(state + 0x728))->playbackRate = 0x100;
        break;
    }
}

EC u32 HardwareContext_GetHeldKeys(void *);

EC SECTION(".text.g4_080C7DF8") void UpdateSpriteWateringDirectionInput(u8 * state) // 0x080C7DF8
{
    u32 keys = HardwareContext_GetHeldKeys(state);
    if (*reinterpret_cast<i32 *>(state + 0x8bc) > 7)
        return;

    if ((keys & 0x20) &&
        *reinterpret_cast<i32 *>(state + 0x8bc) != 6 &&
        *reinterpret_cast<i32 *>(state + 0x8bc) != 7 &&
        *reinterpret_cast<i32 *>(state + 0x8bc) != 4)
    {
        *reinterpret_cast<i32 *>(state + 0x8bc) = 4;
        state[0x8c4] = 1;
    }
    else if ((keys & 0x10) &&
        *reinterpret_cast<i32 *>(state + 0x8bc) != 6 &&
        *reinterpret_cast<i32 *>(state + 0x8bc) != 7 &&
        *reinterpret_cast<i32 *>(state + 0x8bc) != 5)
    {
        *reinterpret_cast<i32 *>(state + 0x8bc) = 5;
        state[0x8c4] = 1;
    }
    else if ((keys & 0x40) &&
        *reinterpret_cast<i32 *>(state + 0x8bc) != 4 &&
        *reinterpret_cast<i32 *>(state + 0x8bc) != 5 &&
        *reinterpret_cast<i32 *>(state + 0x8bc) != 6)
    {
        *reinterpret_cast<i32 *>(state + 0x8bc) = 6;
        state[0x8c4] = 1;
    }
    else if ((keys & 0x80) &&
        *reinterpret_cast<i32 *>(state + 0x8bc) != 4 &&
        *reinterpret_cast<i32 *>(state + 0x8bc) != 5 &&
        *reinterpret_cast<i32 *>(state + 0x8bc) != 7)
    {
        *reinterpret_cast<i32 *>(state + 0x8bc) = 7;
        state[0x8c4] = 1;
    }
}

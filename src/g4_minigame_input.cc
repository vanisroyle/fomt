// Harvest Sprite minigame input handlers.
#include "prelude.h"

EC u32 HardwareContext_GetPressedKeys(void *);
EC u32 HardwareContext_GetHeldKeys(void *);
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

EC SECTION(".text.g4_080C7BF0") void UpdateSpriteWateringActionInput(u8 * state) // 0x080C7BF0
{
    if ((HardwareContext_GetHeldKeys(state) & 1) == 0)
        return;
    register u32 actionOffset asm("r1") = 0x8bc;
    asm("" : "+l"(actionOffset));
    register u8 * actionAddress asm("r0") = state + actionOffset;
    asm("" : "+l"(actionAddress));
    i32 action = *reinterpret_cast<i32 *>(actionAddress);
    if (action > 3)
        return;
    if (state[0x968] == 0)
        return;

    *reinterpret_cast<u32 *>(state + 0x8c0) = action;
    state[0x96f]++;
    register u32 target asm("sb") = state[0x8b6] + state[0x8b7] * 5;
    register i32 index asm("r8") = 0;
    register u32 hitOffset asm("r0") = 0x978;
    asm("" : "+l"(hitOffset));
    register u8 * hits asm("r2") = state + hitOffset;
    register u32 actionOffset2 asm("r1") = 0x8bc;
    asm("" : "+l"(actionOffset2));
    u32 * actionPtr = reinterpret_cast<u32 *>(state + actionOffset2);
    hitOffset -= 0xb4;
    asm("" : "+l"(hitOffset));
    register u8 * changed asm("ip") = state + hitOffset;
    register u32 one asm("r6") = 1;
    actionOffset2 += 0xd;
    asm("" : "+l"(actionOffset2));
    register u8 * marked asm("r5") = state + actionOffset2;
    register u32 cellOffset asm("r0") = 0x8c8;
    asm("" : "+l"(cellOffset));
    register u8 * cell asm("r1") = state + cellOffset;
    cellOffset += 0xa1;
    asm("" : "+l"(cellOffset));
    register u8 * mistake asm("r3") = state + cellOffset;

loop:
    {
        if (cell[0] != 0)
        {
            (*hits)++;
            *actionPtr = 9;
            register u8 * changedCopy asm("r1") = changed;
            asm("" : "+l"(changedCopy));
            *changedCopy = one;
            *mistake = one;
            register u32 audioOffset asm("r2") = 0x820;
            asm("" : "+l"(audioOffset));
            AudioPlayer_StartSong(state + audioOffset, 0xc7);
            goto done;
        }
        if (cell[2] == target)
        {
            if (cell[1] != 0)
            {
                *actionPtr = 9;
                *changed = one;
                (*hits)++;
                *mistake = one;
                register u32 audioOffset asm("r1") = 0x820;
                asm("" : "+l"(audioOffset));
                AudioPlayer_StartSong(state + audioOffset, 0xc7);
                goto done;
            }
            marked[0] = one;
            register u32 countOffset asm("r2") = 0x96f;
            asm("" : "+l"(countOffset));
            register u8 * count asm("r0") = state + countOffset;
            asm("" : "+l"(count));
            if (index == *count - 1 && *mistake == 0)
            {
                register u32 comboOffset asm("r0") = 0x970;
                asm("" : "+l"(comboOffset));
                register u8 * combo asm("r1") = state + comboOffset;
                asm("" : "+l"(combo));
                (*combo)++;
            }
            else
                *mistake = one;
            *actionPtr = 8;
            register u8 * changedCopy2 asm("r1") = changed;
            asm("" : "+l"(changedCopy2));
            *changedCopy2 = one;
            register u32 audioOffset2 asm("r2") = 0x820;
            asm("" : "+l"(audioOffset2));
            AudioPlayer_StartSong(state + audioOffset2, 0xbc);
            register u32 audioOffset3 asm("r1") = 0x818;
            asm("" : "+l"(audioOffset3));
            AudioPlayer_StartSong(state + audioOffset3, 0xbe);
            register u32 scoreOffset asm("r2") = 0x97f;
            asm("" : "+l"(scoreOffset));
            register u8 * score asm("r1") = state + scoreOffset;
            asm("" : "+l"(score));
            (*score)++;
            goto done;
        }
        marked += 4;
        cell += 4;
        index++;
    }
    if (index <= 14)
        goto loop;
done:
    if (index == 15)
    {
        state[0x978]++;
        *reinterpret_cast<u32 *>(state + 0x8bc) = 9;
        state[0x8c4] = 1;
        state[0x969] = 1;
        AudioPlayer_StartSong(state + 0x820, 0xc7);
    }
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

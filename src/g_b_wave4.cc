// Chicken festival and Harvest Sprite minigame routines (0x080B5000-0x080BFFFF).
#include "prelude.h"

EC int rand();
EC void AudioPlayer_StartSong(void *, u32);

struct FestivalRivalChicken
{
    u32 action;
    u32 previousAction;
    i32 facing;
    u32 previousFacing;
    u32 movementDecision;
    u32 reaction;
    i32 ringDistance;
    u8 actionFrames;
    u8 unknown_1D;
    u16 x;
    u16 y;
    u8 affection;
    u8 speed;
    u8 unknown_24;
    u8 unknown_25;
    u8 cheerCooldown;
    u8 turnFrames;
    u8 decisionFrames;
    u8 unknown_29;
    u16 displayY;
    u8 cheerRequested;
    u8 animationDirty;
    u8 unknown_2E;
    u8 movementBias;
    u8 canCheer;
    u8 unknown_31[15];
};

struct FestivalRivalAI
{
    u8 unknown_000[0x6c];
    FestivalRivalChicken chickens[2];
    u8 unknown_0EC[0x70c - 0xec];
    u8 audio[0xb5b - 0x70c];
    u8 turnInterval;
};

EC u8 GetFestivalRivalRelativeDirection(FestivalRivalAI * state, u8 chicken, u8 rival);
EC u8 IsFestivalRivalInCheerCone(void *, u16 x, u16 y, i32 facing, u16 rivalX, u16 rivalY, u8 radius, u16 halfAngle);

EC SECTION(".text.gb4_080B9B50") void UpdateFestivalRivalDecision(FestivalRivalAI * state, u8 chicken) // 0x080B9B50
{
    u8 rival = chicken + 1;
    if (rival > 1)
        rival -= 2;
    i32 percent;
    i32 facing = state->chickens[chicken].facing;
    i32 roll = (u32) (rand() & 0xffff) >> 8;
    if (state->chickens[chicken].turnFrames > state->turnInterval - 1)
    {
        state->chickens[chicken].turnFrames = 0;
        if (roll <= state->chickens[chicken].affection)
        {
            u32 range = 100;
            percent = (range * (rand() & 0xffff)) >> 16;
            switch (GetFestivalRivalRelativeDirection(state, chicken, rival))
            {
            case 0:
                if (percent >= 90 && percent < 95)
                    facing = state->chickens[chicken].facing + 3;
                else if (percent >= 95 && percent < 100)
                    facing = state->chickens[chicken].facing + 1;
                break;
            case 1:
                if (percent >= 95 && percent < 100)
                    facing = state->chickens[chicken].facing + 2;
                else if (percent < 90)
                    facing = state->chickens[chicken].facing + 1;
                break;
            case 2:
                if (percent >= 90 && percent < 95)
                    facing = state->chickens[chicken].facing + 3;
                else if (percent >= 95 && percent < 100)
                    facing = state->chickens[chicken].facing + 1;
                else
                    facing = state->chickens[chicken].facing + 2;
                break;
            case 3:
                if (percent >= 95 && percent < 100)
                    facing = state->chickens[chicken].facing + 2;
                else if (percent < 90)
                    facing = state->chickens[chicken].facing + 3;
                break;
            }
        }
        else
        {
            u32 range = 100;
            percent = (range * (rand() & 0xffff)) >> 16;
            switch (GetFestivalRivalRelativeDirection(state, chicken, rival))
            {
            case 0:
                if (percent >= 75 && percent < 80)
                    facing = state->chickens[chicken].facing + 2;
                else if (percent >= 80 && percent < 90)
                    facing = state->chickens[chicken].facing + 3;
                else if (percent >= 90 && percent < 100)
                    facing = state->chickens[chicken].facing + 1;
                break;
            case 1:
                if (percent >= 10 && percent < 20)
                    facing = state->chickens[chicken].facing + 2;
                else if (percent >= 20 && percent < 25)
                    facing = state->chickens[chicken].facing + 3;
                else if (percent >= 25 && percent < 100)
                    facing = state->chickens[chicken].facing + 1;
                break;
            case 2:
                if (percent >= 5 && percent < 80)
                    facing = state->chickens[chicken].facing + 2;
                else if (percent >= 80 && percent < 90)
                    facing = state->chickens[chicken].facing + 3;
                else if (percent >= 90 && percent < 100)
                    facing = state->chickens[chicken].facing + 1;
                break;
            case 3:
                if (percent >= 10 && percent < 20)
                    facing = state->chickens[chicken].facing + 2;
                else if (percent >= 20 && percent < 95)
                    facing = state->chickens[chicken].facing + 3;
                else if (percent >= 95 && percent < 100)
                    facing = state->chickens[chicken].facing + 1;
                break;
            }
        }
    }
    if (facing > 3)
        facing -= 4;
    state->chickens[chicken].facing = facing;
    if (state->chickens[chicken].decisionFrames > 1)
    {
        u32 zero = 0;
#ifndef NONMATCHING
        // Emits no instructions; keeps agbcc from allocating the zero to r5.
        asm ("" : : : "r5");
#endif
        state->chickens[chicken].decisionFrames = zero;
        if (IsFestivalRivalInCheerCone(state, state->chickens[chicken].x, state->chickens[chicken].y,
                state->chickens[chicken].facing, state->chickens[rival].x, state->chickens[rival].y, 16, 0x2000))
        {
            if (state->chickens[chicken].affection > 239 && ((u32) (rand() & 0xffff) >> 9) > 120)
            {
                if (chicken == 0)
                {
                    if (state->chickens[chicken].action <= 1)
                    {
                        state->chickens[chicken].canCheer = zero;
                        state->chickens[chicken].actionFrames = zero;
                        state->chickens[chicken].animationDirty = 1;
                        state->chickens[chicken].action = 5;
                        AudioPlayer_StartSong(state->audio, 0xcc);
                    }
                }
                else if (chicken == 1)
                {
                    if (state->chickens[chicken].action <= 1)
                    {
                        state->chickens[chicken].canCheer = zero;
                        state->chickens[chicken].actionFrames = zero;
                        state->chickens[chicken].animationDirty = 1;
                        state->chickens[chicken].action = 5;
                        AudioPlayer_StartSong(state->audio, 0xcc);
                    }
                }
            }
            else
            {
                state->chickens[chicken].action = zero;
            }
        }
        else
        {
            percent = state->chickens[chicken].ringDistance;
            if (percent == 0
                && (((u32) (rand() & 0xffff) >> 9) < state->chickens[chicken].affection
                    || ((u32) (rand() & 0xffff) >> 9) <= 110))
                state->chickens[chicken].action = percent;
            else
                state->chickens[chicken].action = 1;
        }
    }
    ++state->chickens[chicken].decisionFrames;
    ++state->chickens[chicken].turnFrames;
}

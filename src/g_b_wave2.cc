// Chicken festival and Harvest Sprite minigame helpers (0x080B5000-0x080BFFFF).
#include "prelude.h"

EC int rand();

struct FestivalChicken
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
    u8 unknown_24[0x1c];
};

struct ChickenFestivalCombat
{
    u8 unknown_000[0x6c];
    FestivalChicken chickens[2];
};

EC u8 GetFestivalRivalRelativeDirection(ChickenFestivalCombat * state, u8 chicken, u8 rival);

EC SECTION(".text.gb_080B9E1C") void TurnFestivalChickenTowardRival(ChickenFestivalCombat * state, u8 chicken) // 0x080B9E1C
{
    u8 rival = chicken + 1;
    if (rival > 1)
        rival = 0;
    i32 facing = state->chickens[chicken].facing;
    u32 range = 256;
    if (((range * (rand() & 0xffff)) >> 16) < state->chickens[chicken].affection)
    {
        u32 sides = 2;
        i32 coin = (sides * (rand() & 0xffff)) >> 16;
        switch (GetFestivalRivalRelativeDirection(state, chicken, rival))
        {
        case 0:
            facing = state->chickens[chicken].facing;
            break;
        case 4:
            if (coin <= 0)
                break;
        case 1:
            facing = state->chickens[chicken].facing + 1;
            break;
        case 5:
            if (coin > 0)
                facing = state->chickens[chicken].facing + 1;
            else
                facing = state->chickens[chicken].facing + 2;
            break;
        case 6:
            if (coin > 0)
                facing = state->chickens[chicken].facing + 3;
            else
                facing = state->chickens[chicken].facing + 2;
            break;
        case 2:
            facing = state->chickens[chicken].facing + 2;
            break;
        case 7:
            if (coin <= 0)
                break;
        case 3:
            facing = state->chickens[chicken].facing + 3;
            break;
        }
    }
    if (facing > 3)
        facing -= 4;
    state->chickens[chicken].facing = facing;
    state->chickens[chicken].action = 0;
}

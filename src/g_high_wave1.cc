// Festival and Harvest Sprite minigame helpers (0x080B5000-0x080C7F58).
#include "prelude.h"

EC int rand();
EC const u16 gUnk_08107FB0[];

static inline u16 const * SpriteHarvestingFrames()
{
    return gUnk_08107FB0;
}

struct SpriteHarvestingState
{
    u8 unknown_000[0x5a0];
    u32 mode;
    u32 pauseState;
    u32 unknown_5a8;
    i32 power;
    u8 unknown_5b0[0x609 - 0x5b0];
    u8 pressed;
    u8 missed;
    u8 unknown_60b[4];
    u8 resumed;
    u8 unknown_610;
    u8 swinging;
    u8 finished;
    u8 unknown_613;
    i32 character;

    u16 Animation(u16 const & frame) { return frame + character * 0x54; }
};

EC SECTION(".text.g4_080C09D8") u16 GetSpriteHarvestingAnimation(SpriteHarvestingState * state) // 0x080C09D8
{
    switch (state->mode)
    {
    case 0:
        if (state->finished != 0)
            return state->Animation(SpriteHarvestingFrames()[0]);
        if (state->swinging != 0)
            return state->Animation(SpriteHarvestingFrames()[2]);
        {
            u16 const * frames = gUnk_08107FB0;
            i32 row = state->pressed * 4;
            i32 column = state->power + 3;
            return state->Animation(frames[row + column]);
        }
    case 3:
        switch (state->pauseState)
        {
        case 0:
        {
            u16 const * frames = gUnk_08107FB0;
            i32 row = state->pressed * 4;
            i32 column = state->power + 3;
            return state->Animation(frames[row + column]);
        }
        case 1:
            if (state->resumed != 0)
            {
                state->resumed = 0;
                return state->Animation(SpriteHarvestingFrames()[3]);
            }
            if (state->missed != 0)
                return state->Animation(SpriteHarvestingFrames()[0]);
            {
                i32 choice = static_cast<u16>(rand()) >> 15;
                u16 const * frames = gUnk_08107FB0;
                i32 index = choice + 1;
                return state->Animation(frames[index]);
            }
        default:
            return state->Animation(SpriteHarvestingFrames()[3]);
        }
    default:
        return state->Animation(SpriteHarvestingFrames()[3]);
    }
}

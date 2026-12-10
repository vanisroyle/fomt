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

static inline u16 StoreDisplaySetting(u16 * slot, u16 const * stored, u16 const & value)
{
    *slot = value;
    return *stored;
}

struct FestivalDisplayRegisters
{
    u16 control;
    u8 unknown_02[6];
    u16 backgroundControl[4];
    u16 scroll[4][2];
};

EC FestivalDisplayRegisters * HardwareContext_GetDisplayRegisters(void *);
EC void * HardwareContext_GetState(void *);
EC void * HardwareContext_GetOamBuffer(void *);
EC void * HardwareContext_GetFrameTasks(void *);
EC void * HardwareContext_GetVBlankTasks(void *);
EC void HardwareContext_ForceBlank(void *);
EC void Dma3_Fill(u32, void *, u32);
EC void Dma3_Copy(void const *, void *, u32);
EC void Unpack(void const *, void *);
EC i32 UpdateMessageWindow(void *, void *, void *, void *, void *, void *, void *);
EC void ResetFestivalInstructionChickens(void *);
EC const u8 gUnk_086FD240[];
EC const u8 gUnk_086FB004[];
EC const u8 gUnk_086FD19C[];
EC const u8 gUnk_0872C5D0[];
EC const u8 gUnk_0872C73C[];
EC const u8 gUnk_0872C84C[];
EC const u8 gUnk_0872D5AC[];

EC SECTION(".text.g3_080B55D0") void LoadFestivalInstructionScreen(u8 * scene) // 0x080B55D0
{
    u8 tilemap[0x2000];

    HardwareContext_ForceBlank(scene);
    Unpack(gUnk_086FD240, tilemap);
    u16 setting;
    u16 const * stored = &setting;
    for (i32 row = 0; row < 32; row++)
        Dma3_Copy(&tilemap[0x88a + row * 0x78], reinterpret_cast<u8 *>(0x0600f000) + row * 0x40, 0x40);
    Unpack(gUnk_086FB004, reinterpret_cast<void *>(0x06000000));
    Unpack(gUnk_086FD19C, reinterpret_cast<void *>(0x05000000));
    Unpack(gUnk_0872C5D0, reinterpret_cast<void *>(0x0600e800));
    Unpack(gUnk_0872C73C, reinterpret_cast<void *>(0x0600f800));
    Unpack(gUnk_0872C84C, reinterpret_cast<void *>(0x06004000));
    Dma3_Copy(gUnk_0872D5AC, reinterpret_cast<void *>(0x050000e0), 0x200);
    FestivalDisplayRegisters * display = HardwareContext_GetDisplayRegisters(scene);
    u16 * slot = &setting;
    display->control = StoreDisplaySetting(slot, stored, 0x1f40);
    HardwareContext_GetDisplayRegisters(scene)->backgroundControl[1] = StoreDisplaySetting(slot, stored, 0x1f45);
    HardwareContext_GetDisplayRegisters(scene)->backgroundControl[2] = StoreDisplaySetting(slot, stored, 0x1e43);
    HardwareContext_GetDisplayRegisters(scene)->backgroundControl[3] = StoreDisplaySetting(slot, stored, 0x1d46);
    Dma3_Fill(0, reinterpret_cast<void *>(0x0600bfe0), 0x20);
    HardwareContext_GetDisplayRegisters(scene)->scroll[1][0] = StoreDisplaySetting(slot, stored, 0xb8);
    HardwareContext_GetDisplayRegisters(scene)->scroll[1][1] = StoreDisplaySetting(slot, stored, 0xe0);
    HardwareContext_GetDisplayRegisters(scene)->scroll[3][0] = StoreDisplaySetting(slot, stored, 0xb8);
    HardwareContext_GetDisplayRegisters(scene)->scroll[3][1] = StoreDisplaySetting(slot, stored, 0xe0);
    ResetFestivalInstructionChickens(scene);
    void * window = *reinterpret_cast<void **>(scene + 0x718);
    void * input = HardwareContext_GetState(scene);
    void * oam = HardwareContext_GetOamBuffer(scene);
    void * registers = HardwareContext_GetDisplayRegisters(scene);
    void * frameTasks = HardwareContext_GetFrameTasks(scene);
    void * vblankTasks = HardwareContext_GetVBlankTasks(scene);
    void * messageState = scene + 0x708;
    UpdateMessageWindow(window, input, oam, registers, frameTasks, vblankTasks, messageState);
}

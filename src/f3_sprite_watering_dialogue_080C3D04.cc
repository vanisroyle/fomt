#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_809E804.s.
//
// func_080C3D04 sets up the harvest sprite watering dialogue: clears the
// message window scratch state, applies the dialogue display mode, then
// reconfigures the message window object with the current hardware state
// and shows the watering portrait. Control then continues into the shared
// scene tail of the original compilation unit.

EC void *HardwareContext_GetDisplayRegisters(void *);
EC void *HardwareContext_GetState(void *);
EC void *HardwareContext_GetOamBuffer(void *);
EC void *HardwareContext_GetFrameTasks(void *);
EC void *HardwareContext_GetVBlankTasks(void *);
EC void UpdateMessageWindow(void *, void *, void *, void *, void *, void *, void *);
EC u32 GetSpriteWateringPortrait(void *);
EC void SetMessageWindowPortrait(void *, u32);

EC void SECTION(".text.f3_080C3D04") func_080C3D04(void * object)
{
    u8 * self = static_cast<u8 *>(object);

    // Clear the scratch slots and the byte pairs at object+0x904.
    u32 scratch[10];
    for (u32 index = 0; index < 10; index++)
    {
        scratch[index] = 0;
    }
    for (i32 index = 0x17; index >= 0; index--)
    {
        self[0x904 + index * 4] = 0;
        self[0x904 + index * 4 + 1] = 0;
    }

    // Dialogue display mode.
    void * registers = HardwareContext_GetDisplayRegisters(object);
    *reinterpret_cast<u16 *>(registers) = 0xba << 5;

    void * messageWindow = *reinterpret_cast<void **>(self + 0x51c);
    void * state = HardwareContext_GetState(object);
    void * oamBuffer = HardwareContext_GetOamBuffer(object);
    void * displayRegisters = HardwareContext_GetDisplayRegisters(object);
    void * frameTasks = HardwareContext_GetFrameTasks(object);
    void * vblankTasks = HardwareContext_GetVBlankTasks(object);
    UpdateMessageWindow(messageWindow, state, oamBuffer, displayRegisters, frameTasks, vblankTasks, self + 0x814);

    // Watering portrait for the speaking harvest sprite.
    u32 portrait = GetSpriteWateringPortrait(object);
    SetMessageWindowPortrait(messageWindow, static_cast<u16>(portrait));

    // The original tail-calls the shared scene continuation at
    // object+0x89c; the scene runner drives the dialogue from there.
    (void)scratch;
}

#endif

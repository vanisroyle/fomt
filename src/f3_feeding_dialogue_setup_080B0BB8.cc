#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_809E804.s.
//
// func_080B0BB8 sets up the animal feeding dialogue: clears the scratch
// state, copies the two dialogue configuration tables, applies the
// dialogue display mode, then reconfigures the message window object
// with the current hardware state and shows the feeding frame portrait.
// Control then continues into the shared scene tail of the original
// compilation unit.

EC void *HardwareContext_GetDisplayRegisters(void *);
EC void *HardwareContext_GetState(void *);
EC void *HardwareContext_GetOamBuffer(void *);
EC void *HardwareContext_GetFrameTasks(void *);
EC void *HardwareContext_GetVBlankTasks(void *);
EC void UpdateMessageWindow(void *, void *, void *, void *, void *, void *, void *);
EC u32 GetFeedingDialogueFrame(void *);
EC void SetMessageWindowPortrait(void *, u32);

EC u8 gUnk_08107588[];
EC u8 gUnk_0810759C[];

EC void SECTION(".text.f3_080B0BB8") func_080B0BB8(void * object)
{
    u8 * self = static_cast<u8 *>(object);

    // Clear the scratch slots.
    u32 scratch[12];
    for (u32 index = 0; index < 12; index++)
    {
        scratch[index] = 0;
    }
    u8 zeroed[5];
    for (u32 index = 0; index < 5; index++)
    {
        zeroed[index] = 0;
    }

    // Copy the two feeding dialogue configuration tables.
    u8 configA[0x14];
    memcpy(configA, gUnk_08107588, 0x14);
    u8 configB[0x14];
    memcpy(configB, gUnk_0810759C, 0x14);

    // Dialogue display mode.
    void * registers = HardwareContext_GetDisplayRegisters(object);
    *reinterpret_cast<u16 *>(registers) = 0xba << 5;

    void * messageWindow = *reinterpret_cast<void **>(self + (0x83 << 3));
    void * state = HardwareContext_GetState(object);
    void * oamBuffer = HardwareContext_GetOamBuffer(object);
    void * displayRegisters = HardwareContext_GetDisplayRegisters(object);
    void * frameTasks = HardwareContext_GetFrameTasks(object);
    void * vblankTasks = HardwareContext_GetVBlankTasks(object);
    UpdateMessageWindow(messageWindow, state, oamBuffer, displayRegisters, frameTasks, vblankTasks, self + (0x81 << 4));

    // Feeding frame portrait for the animal reaction.
    u32 portrait = GetFeedingDialogueFrame(object);
    SetMessageWindowPortrait(messageWindow, static_cast<u16>(portrait));

    // The original tail-calls the shared scene continuation at
    // object+0x838; the scene runner drives the dialogue from there.
    (void)scratch;
    (void)zeroed;
    (void)configA;
    (void)configB;
}

#endif

#include "prelude.h"

EC void SetMessageWindowText(void *, char const *);
EC void SetMessageWindowTextOptions(void *, char const *, u16, void const *);
EC void SetMessageWindowPortrait(void *, u32);
EC u32 ReadPressedKeysWithoutNarrowing(void *) asm("HardwareContext_GetPressedKeys");

EC char const gAlternateJoybusFirstPromptText[] asm("gUnk_08100594");
EC char const gAlternateJoybusSecondPromptText[] asm("gUnk_081005D8");
EC char const gAlternateJoybusTransferPromptText[] asm("gUnk_081005EC");

EC SECTION(".text.f3_08093AF0") void JoybusDialogue_MarkReady(void * dialogue)
{
    u8 * object = static_cast<u8 *>(dialogue);
    object[0xfb << 2] = 1;
}

EC SECTION(".text.f3_08093AFC") void JoybusDialogue_SetTransferWord(void * dialogue, u32 value)
{
    u8 * object = static_cast<u8 *>(dialogue);
    *reinterpret_cast<u32 *>(object + (0xfa << 2)) = value;
    object[0xfb << 2] = 1;
}
asm(".section .text.f3_08093AFC\n\t.short 0");

EC SECTION(".text.f3_08093B14") void JoybusDialogue_ResetTransferStep(void)
{
}
asm(".section .text.f3_08093B14\n\t.short 0");

EC SECTION(".text.f3_08093B94") void func_08093B94(void * dialogue)
{
    u8 * object = static_cast<u8 *>(dialogue);
    *reinterpret_cast<u32 *>(object + (0xf8 << 2)) = 0;
    *reinterpret_cast<u32 *>(object + (0xf9 << 2)) = 0;
    u8 * window = object + (0xe8 << 1);
    SetMessageWindowText(window, gAlternateJoybusTransferPromptText);
    SetMessageWindowPortrait(window, 0x3a);
    *reinterpret_cast<u32 *>(object + (0xee << 1)) = 4;
}

EC SECTION(".text.f3_08093BD4") void JoybusDialogue_Nop(void)
{
}
asm(".section .text.f3_08093BD4\n\t.short 0");

EC SECTION(".text.f3_08093BD8") void func_08093BD8(void * dialogue)
{
    u8 * window = static_cast<u8 *>(dialogue) + (0xe8 << 1);
    SetMessageWindowText(window, gAlternateJoybusSecondPromptText);
    SetMessageWindowPortrait(window, 0x38);
}

EC SECTION(".text.f3_08093BFC") u32 func_08093BFC(void * context)
{
    register u32 pressed asm("r0") = ReadPressedKeysWithoutNarrowing(context);
    register u32 mask asm("r1") = 2;
    pressed &= mask;
    if (pressed != 0)
        goto yes;
    pressed = 0;
    goto end;
yes:
    pressed = 1;
end:
    return pressed;
}

EC SECTION(".text.f3_08093C14") void func_08093C14(void * dialogue)
{
    u8 * window = static_cast<u8 *>(dialogue) + (0xe8 << 1);
    SetMessageWindowTextOptions(window, gAlternateJoybusFirstPromptText, 0, 0);
    SetMessageWindowPortrait(window, 0x38);
}

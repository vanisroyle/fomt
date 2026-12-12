#include "prelude.h"

EC void SetMessageWindowText(void *, char const *);
EC void SetMessageWindowTextOptions(void *, char const *, u16, void const *);
EC void SetMessageWindowPortrait(void *, u32);
EC u32 ReadPressedKeysWithoutNarrowing(void *) asm("HardwareContext_GetPressedKeys");
EC u32 ReadHeldKeysWithoutNarrowing(void *) asm("HardwareContext_GetHeldKeys");
EC i32 GetMessageWindowPhase(void *);
EC u32 GetMessageWindowSelection(void *);
EC void ConfigureMessageWindowChoices(void *, char const *, char const *, char const *, char const *, char const *, char const *, void const *);
EC void ConfigureMessageWindowPromptChoices(void *, char const *, char const *, char const *, char const *, char const *, void const *);

EC char const gUnk_08100588[];
EC char const gUnk_0810058C[];
EC char const gUnk_08100590[];
EC char const gJoybusFirstPromptText[] asm("gUnk_081004E0");
EC char const gJoybusSecondPromptText[] asm("gUnk_08100524");
EC char const gJoybusThirdPromptText[] asm("gUnk_08100540");
EC char const gJoybusTransferPromptText[] asm("gUnk_08100558");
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


struct F3JoybusDialogue
{
    STRUCT_PAD(0x00, 0x1D0);
    u32 windowStorage;
    STRUCT_PAD(0x1D4, 0x1DC);
    u32 nextStep;
    STRUCT_PAD(0x1E0, 0x3E0);
    u32 transferWord;
    u32 expectedWord;
};

EC SECTION(".text.f3_08093B18") u32 func_08093B18(F3JoybusDialogue * dialogue)
{
    u32 selection = 0;
    u32 * step = &dialogue->expectedWord;
    switch (*step)
    {
    case 0:
        if (dialogue->nextStep == 3)
        {
            *step = 1;
            ConfigureMessageWindowChoices(&dialogue->windowStorage, gUnk_0810058C, gUnk_08100590, 0, 0, 0, 0, 0);
        }
        break;
    case 1:
        if (dialogue->nextStep == 3)
            switch (GetMessageWindowSelection(&dialogue->windowStorage))
            {
            case 1: selection = 2; break;
            case 2: selection = 3; break;
            }
        break;
    }
    return selection;
}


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


EC SECTION(".text.f3_08093C40") u32 func_08093C40(F3JoybusDialogue * dialogue)
{
    register F3JoybusDialogue * dialogueBase asm("r1") = dialogue;
    register u32 selection asm("r6") = 0;
    asm("" : "+l"(selection));
    asm("" : "+l"(selection));
    asm("" : "+l"(dialogueBase));
    u32 * step = &dialogueBase->expectedWord;
    register u32 state asm("r0") = *step;
    asm("" : "+l"(state));
    switch (state)
    {
    case 0:
    {
        void * window = &dialogueBase->windowStorage;
        if (GetMessageWindowPhase(window) == 3)
        {
            *step = 1;
            ConfigureMessageWindowPromptChoices(window, gUnk_08100588, gUnk_0810058C, gUnk_08100590, reinterpret_cast<char const *>(selection), reinterpret_cast<char const *>(selection), reinterpret_cast<void const *>(selection));
        }
        break;
    }
    case 1:
    {
        void * window = &dialogueBase->windowStorage;
        if (GetMessageWindowPhase(window) == 3)
            switch (GetMessageWindowSelection(window))
            {
            case 1: selection = 2; break;
            case 2: selection = 3; break;
            }
        break;
    }
    }
    return selection;
}

EC SECTION(".text.f3_08093CC0") void func_08093CC0(void * dialogue)
{
    u8 * object = static_cast<u8 *>(dialogue);
    *reinterpret_cast<u32 *>(object + (0xf8 << 2)) = 0;
    *reinterpret_cast<u32 *>(object + (0xf9 << 2)) = 0;
    u8 * window = object + (0xe8 << 1);
    SetMessageWindowTextOptions(window, gJoybusTransferPromptText, 0, 0);
    SetMessageWindowPortrait(window, 0x3a);
}

EC SECTION(".text.f3_08093CFC") void func_08093CFC(void * dialogue)
{
    u8 * window = static_cast<u8 *>(dialogue) + (0xe8 << 1);
    SetMessageWindowTextOptions(window, gJoybusThirdPromptText, 0, 0);
    SetMessageWindowPortrait(window, 0x38);
}

EC SECTION(".text.f3_08093D24") void func_08093D24(void * dialogue)
{
    u8 * window = static_cast<u8 *>(dialogue) + (0xe8 << 1);
    SetMessageWindowTextOptions(window, gJoybusSecondPromptText, 0, 0);
    SetMessageWindowPortrait(window, 0x38);
}

EC SECTION(".text.f3_08093D4C") u32 func_08093D4C(void * context)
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

EC SECTION(".text.f3_08093D64") void func_08093D64(void * dialogue)
{
    u8 * window = static_cast<u8 *>(dialogue) + (0xe8 << 1);
    SetMessageWindowTextOptions(window, gJoybusFirstPromptText, 0, 0);
    SetMessageWindowPortrait(window, 0x39);
}

EC SECTION(".text.f3_08093D8C") u32 func_08093D8C(void * context)
{
    return ReadPressedKeysWithoutNarrowing(context);
}

EC SECTION(".text.f3_08093D98") u32 func_08093D98(void * context)
{
    return ReadHeldKeysWithoutNarrowing(context);
}

EC SECTION(".text.f3_08093DA4") u32 func_08093DA4(void * dialogue)
{
    return *reinterpret_cast<u32 *>(static_cast<u8 *>(dialogue) + (0xe2 << 1));
}
asm(".section .text.f3_08093DA4\n\t.short 0");

EC const u32 vtable_unk_080E812C[];
EC u32 gUnk_0810089C[];

EC SECTION(".text.f3_08093DB0") void func_08093DB0(void * self)
{
    u8 * object = static_cast<u8 *>(self);
    *reinterpret_cast<void **>(object) = const_cast<u32 *>(vtable_unk_080E812C);
    *reinterpret_cast<u32 *>(object + 4) = reinterpret_cast<u32>(gUnk_0810089C);
    *reinterpret_cast<u32 *>(object + 8) = 0;
    object[0xd] = 1;
}

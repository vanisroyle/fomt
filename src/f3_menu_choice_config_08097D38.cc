#include "prelude.h"

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_08097D38 drives the inventory-menu message-window choice flow. It only
// acts while the scene state at object+0x88 is 3, running a small protocol on
// the byte at object+0x33d2:
//   0 -> 3 (open), 5 -> 2 (close), 4 -> consume the selection, 3 -> configure
//   the window for the prompt index at object+0x33d4 (0-10).
// Selections 1/2/3 are mapped to 0/1/2 at object+0x33d3 for prompt indices
// 0-2 and 8-9.

EC u32 GetMessageWindowSelection(void *);
EC void ConfigureMessageWindowChoices(void *, void const *, void const *, void const *, u32, u32, u32, u32);
EC void ConfigureMessageWindowPromptChoices(void *, void const *, void const *, void const *, u32, u32, u32);
EC void SetMessageWindowButtonMask(void *, u32);
EC void ClearMessageWindowButtonMask(void *, u32);
EC void SetMessageWindowTextSubstitutions(void *, void const *, void *);
EC void SetMessageWindowTextOptions(void *, void const *, u32, u32);

EC u8 gUnk_08100E34[];
EC u8 gUnk_08100E48[];
EC u8 gUnk_08100E5C[];
EC u8 gUnk_08100E74[];
EC u8 gUnk_08100E90[];
EC u8 gUnk_08100EA4[];
EC u8 gUnk_08100EBC[];
EC u8 gUnk_08100ED8[];
EC u8 gUnk_08100EF0[];
EC u8 gUnk_08100F04[];
EC u8 gUnk_08100F30[];
EC u8 gUnk_08100F44[];
EC u8 gUnk_08100F78[];
EC u8 gUnk_08100F90[];
EC u8 gUnk_08100FA4[];
EC u8 gUnk_08100FBC[];
EC u8 gUnk_08100FCC[];
EC u8 gUnk_08100FE0[];

EC SECTION(".text.f3_08097D38") void func_08097D38(void * object)
{
    u8 * self = static_cast<u8 *>(object);
    if (*reinterpret_cast<u32 *>(self + 0x88) != 3)
        return;
    void * window = self + 0x80;
    u8 * protocol = self + 0x33d2;
    u16 * promptIndex = reinterpret_cast<u16 *>(self + 0x33d4);
    i32 phase = static_cast<i8>(*protocol);
    if (phase == 0)
    {
        *protocol = 3;
        return;
    }
    if (phase == 5)
    {
        *protocol = 2;
        return;
    }
    if (phase == 4)
    {
        u32 selection = GetMessageWindowSelection(window);
        *protocol = 3;
        u32 index = *promptIndex;
        bool selectable = index <= 2 || (index <= 9 && index >= 8);
        if (!selectable)
            return;
        if (selection == 1)
            self[0x33d3] = 0;
        else if (selection == 2)
            self[0x33d3] = 1;
        else if (selection == 3)
            self[0x33d3] = 2;
        *protocol = 5;
        return;
    }
    if (phase != 3)
        return;

    *protocol = 5;
    switch (*promptIndex)
    {
    case 0:
        ConfigureMessageWindowChoices(window, gUnk_08100E34, gUnk_08100E48, gUnk_08100E5C, 0, 0, 0, 0);
        *protocol = 4;
        break;
    case 1:
        ConfigureMessageWindowPromptChoices(window, gUnk_08100E74, gUnk_08100E90, gUnk_08100E5C, 0, 0, 0);
        *protocol = 4;
        break;
    case 2:
        ConfigureMessageWindowChoices(window, gUnk_08100EA4, gUnk_08100EBC, gUnk_08100ED8, 0, 0, 0, 0);
        *protocol = 4;
        break;
    case 3:
        SetMessageWindowButtonMask(window, 4);
        SetMessageWindowTextSubstitutions(window, gUnk_08100EF0, self + 0x33d8);
        break;
    case 4:
        SetMessageWindowButtonMask(window, 4);
        SetMessageWindowTextSubstitutions(window, gUnk_08100F04, self + 0x33d8);
        break;
    case 5:
        SetMessageWindowButtonMask(window, 4);
        SetMessageWindowTextSubstitutions(window, gUnk_08100F30, self + 0x33d8);
        break;
    case 6:
        SetMessageWindowButtonMask(window, 4);
        SetMessageWindowTextSubstitutions(window, gUnk_08100F30, self + 0x33d8);
        *protocol = 3;
        *promptIndex = 7;
        break;
    case 7:
        SetMessageWindowButtonMask(window, 4);
        SetMessageWindowTextSubstitutions(window, gUnk_08100F44, self + 0x33d8);
        break;
    case 8:
        ConfigureMessageWindowChoices(window, gUnk_08100F78, gUnk_08100F90, gUnk_08100FA4, 0, 0, 0, 0);
        *protocol = 4;
        break;
    case 9:
        ConfigureMessageWindowChoices(window, gUnk_08100FBC, gUnk_08100F90, gUnk_08100FCC, 0, 0, 0, 0);
        *protocol = 4;
        break;
    case 10:
        ClearMessageWindowButtonMask(window, 4);
        SetMessageWindowTextOptions(window, gUnk_08100FE0, 0, 0);
        break;
    }
}

#endif

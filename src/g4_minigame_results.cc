// Harvest Sprite minigame result accessors and display helpers.
#include "prelude.h"

EC const u16 gUnk_08107FC6[];
EC const u16 gUnk_08108268[];
EC const u16 gUnk_0810827C[];
EC void HardwareContext_ForceBlank(void *);
EC u32 GetSpriteHarvestingResult(u8 const * state);
EC u32 GetSpriteWateringResult(u8 const * state);

EC SECTION(".text.g4_080C0B58") u16 GetSpriteHarvestingPortrait(u8 const * state) // 0x080C0B58
{
    return gUnk_08107FC6[*reinterpret_cast<u32 const *>(state + 0x618)];
}

EC SECTION(".text.g4_080C0D74") u32 DidSpriteHarvestingSucceed(u8 ** wrapper) // 0x080C0D74
{
    return GetSpriteHarvestingResult(wrapper[1]);
}

EC SECTION(".text.g4_080C0D74") u32 GetSpriteHarvestingScore(u8 ** wrapper) // 0x080C0D80
{
    return *reinterpret_cast<u32 *>(wrapper[1] + 0x604);
}

EC SECTION(".text.g4_080C12B8") u32 GetSpriteWateringResult(u8 const * state) // 0x080C12B8
{
    return state[0x96a];
}

EC SECTION(".text.g4_080C14BC") void BlankSpriteWateringDisplay(void * display) // 0x080C14BC
{
    HardwareContext_ForceBlank(display);
}

EC SECTION(".text.g4_080C7B38") u16 GetSpriteWateringAnimatorClip(u8 const * state) // 0x080C7B38
{
    return gUnk_08108268[*reinterpret_cast<u32 const *>(state + 0x8bc)] +
        *reinterpret_cast<u32 const *>(state + 0x980) * 0x54;
}

EC SECTION(".text.g4_080C7B64") u16 GetSpriteWateringPortrait(u8 const * state) // 0x080C7B64
{
    return gUnk_0810827C[*reinterpret_cast<u32 const *>(state + 0x984)];
}

EC SECTION(".text.g4_080C7F00") u32 DidSpriteWateringSucceed(u8 ** wrapper) // 0x080C7F00
{
    return GetSpriteWateringResult(wrapper[1]);
}

EC SECTION(".text.g4_080C7F00") u32 GetSpriteWateringScore(u8 ** wrapper) // 0x080C7F0C
{
    return *reinterpret_cast<u32 *>(wrapper[1] + 0x974);
}

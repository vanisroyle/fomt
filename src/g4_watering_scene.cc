// Harvest Sprite watering minigame resource and background setup.
#include "prelude.h"

EC void TileHandle_Release(void *, void *);
EC void * TileHandle_Allocate(void *, u32);
EC void Dma3_Fill(u32, void *, u32);
EC void Dma3_Copy(void const *, void *, u32);
EC void Unpack(void const *, void *);
EC void * HardwareContext_GetDisplayRegisters(void *);
EC const u8 gUnk_0873F3C8[];
EC const u8 gUnk_0873F5D4[];
EC const u8 gUnk_0873F6AC[];
EC const u8 gUnk_087400E4[];

struct SpriteWateringResource
{
    u32 unknown_00;
    void * allocation;
};

struct SpriteWateringResources
{
    u8 unknown_000[0x83c];
    SpriteWateringResource groups[12];
};

static inline void ResizeWateringResource(SpriteWateringResource & resource, u32 count)
{
    TileHandle_Release(&resource, resource.allocation);
    resource.allocation = TileHandle_Allocate(&resource, count);
}

EC SECTION(".text.g4_080C14C8") void AllocateSpriteWateringResources(SpriteWateringResources * state) // 0x080C14C8
{
    ResizeWateringResource(state->groups[0], 3);
    ResizeWateringResource(state->groups[1], 6);
    ResizeWateringResource(state->groups[2], 3);
    ResizeWateringResource(state->groups[3], 2);
    ResizeWateringResource(state->groups[4], 2);
    ResizeWateringResource(state->groups[5], 5);
    ResizeWateringResource(state->groups[6], 2);
    ResizeWateringResource(state->groups[8], 3);
    ResizeWateringResource(state->groups[9], 2);
    ResizeWateringResource(state->groups[7], 6);
    ResizeWateringResource(state->groups[10], 5);
    ResizeWateringResource(state->groups[11], 3);
}

struct SpriteWateringDisplayRegisters
{
    u16 displayControl;
    STRUCT_PAD(2, 0xa);
    u16 bg1Control;
    u16 bg2Control;
};

EC SECTION(".text.g4_080C160C") void LoadSpriteWateringBackground(void * scene) // 0x080C160C
{
    register void * state asm("sb") = scene;
    asm("" : "+h"(state));
    Dma3_Fill(0, reinterpret_cast<void *>(0x06007fe0), 0x20);

    register u32 emptyTile asm("r5") = ~0u;
    asm("" : "+l"(emptyTile));
    register void * bg1Map asm("r8") = reinterpret_cast<void *>(0x0600f000);
    asm("" : "+h"(bg1Map));
    register u32 mapBytes asm("r6") = 0x800;
    asm("" : "+l"(mapBytes));
    Dma3_Fill(emptyTile, bg1Map, mapBytes);
    register void * bg2Map asm("r4") = reinterpret_cast<void *>(0x0600f800);
    asm("" : "+l"(bg2Map));
    Dma3_Fill(emptyTile, bg2Map, mapBytes);

    Unpack(gUnk_0873F3C8, bg2Map);
    Unpack(gUnk_0873F5D4, bg1Map);
    Unpack(gUnk_0873F6AC, reinterpret_cast<void *>(0x06000000));
    Dma3_Copy(gUnk_087400E4, reinterpret_cast<void *>(0x05000020), 0x200);

    u16 control;
    register SpriteWateringDisplayRegisters * display asm("r0");
    register u16 * temporary asm("r2");
    register u32 setting asm("r3");
    register u32 bits asm("r1");

    display = static_cast<SpriteWateringDisplayRegisters *>(HardwareContext_GetDisplayRegisters(state));
    asm("" : "+l"(display));
    temporary = &control;
    asm("" : "+l"(temporary));
    setting = 0x1640;
    asm("" : "+l"(setting));
    bits = setting;
    asm("" : "+l"(bits));
    *temporary = bits;
    display->displayControl = bits;

    display = static_cast<SpriteWateringDisplayRegisters *>(HardwareContext_GetDisplayRegisters(state));
    asm("" : "+l"(display));
    temporary = &control;
    asm("" : "+l"(temporary));
    setting = 0x1e41;
    asm("" : "+l"(setting));
    bits = setting;
    asm("" : "+l"(bits));
    *temporary = bits;
    display->bg1Control = bits;

    display = static_cast<SpriteWateringDisplayRegisters *>(HardwareContext_GetDisplayRegisters(state));
    asm("" : "+l"(display));
    temporary = &control;
    asm("" : "+l"(temporary));
    setting = 0x1f42;
    asm("" : "+l"(setting));
    bits = setting;
    asm("" : "+l"(bits));
    *temporary = bits;
    display->bg2Control = bits;
}

#include "prelude.h"
#include <string.h>
#include <stdlib.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_0806A1F4 is the animal memo/status screen.  The setup part draws the
// nine static column labels, then iterates the coop or the barn (depending on
// the mode byte at object+0x10: 0 = chickens, 1 = cows, 2 = sheep) drawing one
// row per animal: growth-stage icon, festival winner ribbon, affection hearts,
// name, sickness/unhappiness status icon and the age in years and days.  The
// function then falls through into the shared frame loop (sub_0806C492 in the
// original), transcribed here as the second half of the same function since
// the original passes control by falling through and shares its stack frame:
// a ten-state machine handling cursor navigation, the per-animal detail
// message windows (sick/pregnant/sheared status dialogs), prompt choices and
// the fade-out exit.
//
// Compression notes (documented per project practice):
// - gcc2 std::vector realloc noise (malloc/ldm-stm copy/free sequences) is
//   folded into direct queue pushes via PushDmaCommand.
// - The exact tilemap/VRAM byte addressing inside rows is structural; the
//   sibling renderers (f3_animal_memo_render_0808586C.cc) use the same
//   documented approximation.
// - State 9 of the frame loop is pure per-frame sprite/tile DMA refresh
//   machinery (1444 asm lines of OAM/tile-index noise); it is transcribed as
//   a condensed structural equivalent.

EC void *__builtin_new(u32);
EC void *HardwareContext_GetDmaQueue(void *);
EC void *HardwareContext_GetOamBuffer(void *);
EC void *HardwareContext_GetDisplayRegisters(void *);
EC void *HardwareContext_GetFrameTasks(void *);
EC void *HardwareContext_GetVBlankTasks(void *);
EC void *HardwareContext_GetState(void *);
EC void HardwareContext_CommitFrame(void *);
EC void HardwareContext_UpdateKeys(void *);
EC u32 HardwareContext_GetPressedKeys(void *);
EC u32 HardwareContext_GetRepeatedKeys(void *);
EC void Dma3_Fill(u32, u32, u32);
EC void Dma3_Copy(void const *, u32, u32);
EC void DmaCommand_InitializeCopy(void *, void const *, u32, u32);
EC void FillMessageTiles(void *, void const *, u32, u32);
EC void FillMessageTilemapRect(void *, u32, u32, u32, u32, u32);
EC void DrawMessageTileStringWithColors(u32, void *, u32, u32, void const *, u32, u32);
EC void DrawMessageGlyphWithColors(void *, u32, u32, u32);
EC void DrawTallMessageNumber(void *, u32, u32, u32, u32);
EC void func_08075B00(void *, u32, void *, void *, u32);
EC void func_08075C88(void *, u32);
EC void func_08075E24(void *, u32);
EC void func_08075DEC(void *, u32);
EC void func_080D3BC0(u32);
EC void func_0805E8F0(void *, u32, u32);
EC void func_0805E99C(void *, u32, u32, u32);
EC void DisplayFade_Initialize(void *, void *);
EC void DisplayFade_StartIn(void *, u32, u32, u32);
EC void DisplayFade_StartOut(void *, u32, u32, u32);
EC void AudioPlayer_StartSong(u32);
EC u32 UpdateMessageWindow(void *, void *, void *, void *, void *, void *, void *);
EC void OpenMessageWindow(void *, u32, u32);
EC void CloseMessageWindow(void *);
EC u32 GetMessageWindowSelection(void *);
EC void SetMessageWindowText(void *, void const *);
EC void ConfigureMessageWindowPromptChoices(void *, u32, u32, u32);
EC void InitializeMessageSpriteAttributes(void *, u32);
EC u32 ResourceHandle_GetIndex(void *);
EC u32 TileHandle_GetTileIndex(void *);
EC void _call_via_r2(void *, u32);
EC void _call_via_r3(void *, u32, u32, u32);
EC u32 GetCapacity__C4Coop(void const *);
EC u32 GetCapacity__C4Barn(void const *);
EC void *GetChicken__4CoopUi(void const *, u32);
EC void *GetCow__4BarnUi(void const *, u32);
EC void *GetSheep__4BarnUi(void const *, u32);
EC u8 const *GetName__C6Animal(void const *);
EC u32 GetAffection__C6Animal(void const *);
EC u32 GetAge__C6Animal(void const *);
EC u8 IsFestivalWinner__C6Animal(void const *);
EC u8 IsSick__C9Livestock(void const *);
EC u8 IsUnhappy__C9Livestock(void const *);
EC u8 IsPregnant__C10BarnAnimal(void const *);
EC u8 IsSheared__C5Sheep(void const *);
EC u32 GetGrowthStage__C7Chicken(void const *);
EC u32 GetGrowthStage__C3Cow(void const *);
EC u32 GetGrowthStage__C5Sheep(void const *);

EC u8 gUnk_080F9F70[];
EC u32 gUnk_080F9F74[];
EC u8 gUnk_080FB966[];
EC u8 gUnk_080FB97C[];
EC u8 gUnk_080FB988[];
EC u8 gUnk_080FB994[];
EC u8 gUnk_080FB9A0[];
EC u8 gUnk_080FB9A8[];
EC u8 gUnk_080FB9B0[];
EC u8 gUnk_080FB9B8[];
EC u8 gUnk_080FB9C0[];
EC u8 gUnk_080FB9C4[];
EC u8 gUnk_080FB9C8[];
EC u8 gUnk_080FB9DC[];
EC u8 gUnk_080FB9E0[];
EC u8 gUnk_080FB9E4[];
EC u8 gUnk_080FB9F4[];
EC u8 gUnk_080FBA08[];
EC u8 gUnk_080FBA3C[];
EC u8 gUnk_080FBA70[];
EC u8 gUnk_080FBAA8[];
EC u8 gUnk_080FBAE0[];
EC u8 gUnk_080FBB14[];
EC u8 gUnk_080FBB4C[];
EC u8 gUnk_080FBB80[];
EC u8 gUnk_080FBBB8[];
EC u8 gUnk_080FBBEC[];
EC u8 gUnk_080FBC18[];
EC u8 gUnk_080FBC48[];
EC u8 gUnk_080FBC70[];
EC u8 gUnk_080FBC9C[];
EC u8 gUnk_080FBCB8[];
EC u8 gUnk_080FBCE0[];
EC u8 gUnk_0875268C[];
EC u8 gUnk_0875270C[];
EC u8 gUnk_0875272C[];
EC u8 gUnk_087527AC[];
EC u8 gUnk_08751B4C[];
EC u8 gUnk_08751BCC[];
EC u8 gUnk_08751C8C[];
EC u8 gUnk_08751D0C[];
EC u8 gUnk_08751BEC[];
EC u8 gUnk_08751C6C[];
EC u8 gUnk_08751D2C[];
EC u8 gUnk_08751DAC[];
EC u8 gUnk_0875320C[];
EC u8 gUnk_0875328C[];
EC u8 gUnk_0875334C[];
EC u8 gUnk_087533CC[];
EC u8 gUnk_087532AC[];
EC u8 gUnk_0875332C[];
EC u32 gDisplayFadeTaskVtable[];

// Push one 0x10-byte dma command onto the hardware dma queue vector,
// compressing the gcc2 vector-realloc noise of the original.
static SECTION(".text.f3_0806A1F4") void PushDmaCommand(void * object, u8 const * command)
{
    u32 * queue = static_cast<u32 *>(HardwareContext_GetDmaQueue(object));
    if (queue[1] != queue[3])
    {
        if (queue[1] != 0)
        {
            memcpy(reinterpret_cast<void *>(queue[1]), command, 0x10);
        }
        queue[1] += 0x10;
    }
    else
    {
        u32 pending = (queue[1] - queue[0]) / 0x10;
        u32 capacity = pending + (pending < 1 ? 1 : pending);
        u8 * buffer = static_cast<u8 *>(malloc(capacity * 0x10));
        if (buffer == 0)
        {
            func_080D3BC0(capacity * 0x10);
        }
        u8 * out = buffer;
        u8 * in = reinterpret_cast<u8 *>(queue[0]);
        u8 * end = reinterpret_cast<u8 *>(queue[1]);
        while (in != end)
        {
            if (out != 0)
            {
                memcpy(out, in, 0x10);
            }
            out += 0x10;
            in += 0x10;
        }
        if (out != 0)
        {
            memcpy(out, command, 0x10);
            out += 0x10;
        }
        free(reinterpret_cast<void *>(queue[0]));
        queue[0] = reinterpret_cast<u32>(buffer);
        queue[1] = reinterpret_cast<u32>(out);
        queue[3] = reinterpret_cast<u32>(buffer + capacity * 0x10);
    }
}

// One static column label: draw the string into its tile buffer and queue
// the copy to VRAM (the original unrolls all nine blocks; shared here).
static SECTION(".text.f3_0806A1F4") void DrawColumnLabel(void * object, u8 * self,
                                                         u8 const * text, u32 x, u32 y,
                                                         u32 tileRow, u32 destOffset,
                                                         bool fillFirst)
{
    u8 * dest = self + destOffset;
    if (fillFirst)
    {
        FillMessageTiles(dest, text, 2, 2);
    }
    u32 packedPos = x | (y << 0x10);
    DrawMessageTileStringWithColors(packedPos, dest, 0, 0, text, 0, 1);

    u8 dmaCommand[0x10];
    DmaCommand_InitializeCopy(dmaCommand, dest,
                              0x06000000 + (tileRow << 5), 0x200);
    PushDmaCommand(object, dmaCommand);
}

// Species-parameterized animal row renderer, shared by the three loops of
// the original (chicken lines 2662-3127, cow 3128-3600, sheep 3600-4100 of
// the asm extraction, which differ only in the accessor set and icon tiles).
static SECTION(".text.f3_0806A1F4") void DrawAnimalRows(u8 * object, void const * animalList, u32 capacity,
                           void *(*getAnimal)(void const *, u32),
                           u32 (*getGrowthStage)(void const *),
                           u8 const * stageIconsA, u8 const * stageIconsA2,
                           u8 const * stageIconsB, u8 const * stageIconsB2,
                           u8 const * stageIconsC, u8 const * stageIconsC2,
                           bool isBarnSpecies, bool isSheep)
{
    u8 * tilemap = *reinterpret_cast<u8 **>(object + 0x1c);
    tilemap = *reinterpret_cast<u8 **>(tilemap + 0x18);
    u32 rowCounter = 0;
    for (u32 index = 0; index < capacity; index++)
    {
        void const * animal = getAnimal(animalList, index);
        if (animal == 0)
        {
            continue;
        }

        // Append the growth-stage icon pair to the icon vector at
        // object+0x4068 (capped at 0xf entries).
        u32 * iconVector = reinterpret_cast<u32 *>(object + 0x4068);
        if (iconVector[0] <= 0xf)
        {
            u32 * slot = iconVector + 1 + iconVector[0] * 4;
            u32 stage = getGrowthStage(animal);
            u8 const * icons = stageIconsC;
            u8 const * icons2 = stageIconsC2;
            if (stage == 1)
            {
                icons = stageIconsB;
                icons2 = stageIconsB2;
            }
            else if ((isBarnSpecies && stage == 2) || (!isBarnSpecies && stage != 1))
            {
                icons = stageIconsA;
                icons2 = stageIconsA2;
            }
            if (isBarnSpecies && stage == 2)
            {
                icons = stageIconsA;
                icons2 = stageIconsA2;
                if (IsPregnant__C10BarnAnimal(animal) != 0)
                {
                    icons = gUnk_08751C8C;
                    icons2 = gUnk_08751D0C;
                    if (isSheep)
                    {
                        icons = gUnk_0875334C;
                        icons2 = gUnk_087533CC;
                    }
                }
                else if (isSheep && IsSheared__C5Sheep(animal) != 0)
                {
                    icons = gUnk_087532AC;
                    icons2 = gUnk_0875332C;
                }
            }
            slot[0] = 0;
            slot[1] = reinterpret_cast<u32>(icons);
            slot[2] = reinterpret_cast<u32>(icons2);
            iconVector[0]++;
        }

        u32 rowbase = rowCounter * 3 + 2;

        // Festival winner ribbon.
        if (IsFestivalWinner__C6Animal(animal) != 0)
        {
            FillMessageTilemapRect(tilemap + (rowbase - 2) * 0x40 + 2,
                                   0x30, 2, 2, 1, 0x20);
        }

        // One heart per 25 affection points.
        u32 affection = GetAffection__C6Animal(animal);
        for (u32 heart = 0; heart < affection / 25; heart++)
        {
            FillMessageTilemapRect(tilemap + (rowbase + 2) * 0x40 + (heart + 5) * 2,
                                   0x34, 1, 1, 2, 0x20);
        }

        // Name row: fill the tiles then draw the name string.
        u8 * nameTiles = object + 0xe60 + index * 0xce + 4;
        FillMessageTiles(nameTiles, stageIconsA, 2, 2);
        DrawMessageTileStringWithColors(0, nameTiles, 0, 0,
                                        GetName__C6Animal(animal), 0, 1);

        // Status icon: 2 = sick, 1 = unhappy, 0 = healthy.
        u32 status = 0;
        if (IsSick__C9Livestock(animal) != 0)
        {
            status = 2;
        }
        else if (IsUnhappy__C9Livestock(animal) != 0)
        {
            status = 1;
        }
        u32 statusRow = 0x20;
        if (status == 1)
        {
            statusRow = 0x30;
        }
        else if (status == 2)
        {
            statusRow = 0x50;
        }
        FillMessageTilemapRect(tilemap + rowbase * 0x40 + 0x20,
                               statusRow, 8, 2, 0, 0x20);

        // Age in years (120 days per year) with the "yr" unit glyph.
        u32 age = GetAge__C6Animal(animal);
        DrawTallMessageNumber(tilemap + rowbase * 0x40 + 0x34, age / 0x78,
                              0x20, 0xa0, 0);
        FillMessageTilemapRect(tilemap + rowbase * 0x40 + 0x36, 0x38, 2, 2, 0, 0x20);

        // Age in days within the current month: the original adjusts the day
        // count against the season-length bitfield of the save state byte at
        // gameState+0x11 with borrow/carry math; transcribed here in its
        // compressed arithmetic form.
        u32 days;
        u32 months;
        if (age < 0x1e)
        {
            days = age;
            months = 0;
        }
        else
        {
            days = age % 0x1e;
            months = age / 0x1e;
        }
        u8 * gameState = *reinterpret_cast<u8 **>(object + 8);
        u32 seasonLength = (gameState[0x11] << 0x19) >> 0x1b;
        if (days == 0)
        {
            days = 0x1e;
        }
        else
        {
            months++;
        }
        if (seasonLength != 0)
        {
            days += seasonLength;
        }
        FillMessageTilemapRect(tilemap + (rowbase + 2) * 0x40 + 0x22,
                               months * 12 + 0x50, 6, 2, 0, 0x20);
        DrawTallMessageNumber(tilemap + (rowbase + 2) * 0x40 + 0x34, days,
                              0x20, 0xa0, 0);
        FillMessageTilemapRect(tilemap + (rowbase + 2) * 0x40 + 0x36,
                               0x3c, 2, 2, 0, 0x20);

        rowCounter++;
    }
}

EC SECTION(".text.f3_0806A1F4") void func_0806A1F4(u32 arg0, void * object)
{
    u8 * self = static_cast<u8 *>(object);
    u8 * gameState = *reinterpret_cast<u8 **>(self + 8);

    // ---- Init: display setup and tile clearing ----
    u8 * regs = static_cast<u8 *>(HardwareContext_GetDisplayRegisters(object));
    *reinterpret_cast<u16 *>(regs + 8) = 0x1d40;
    *reinterpret_cast<u16 *>(regs + 0xa) = 0x1e41;
    *reinterpret_cast<u16 *>(regs + 0xc) = 0x3f42;
    Dma3_Fill(0xffffffff, 0x0600e800, 0x1800);
    Dma3_Fill(0, 0x06007fe0, 0x20);
    *reinterpret_cast<u16 *>(regs) = 0x1640;
    Dma3_Copy(*reinterpret_cast<void **>(gUnk_080F9F70), 0x06000000, gUnk_080F9F74[0]);
    Dma3_Fill(0x00030003, 0x0600f800, 0x800);

    // ---- Glyph loop: ten digit/heart glyphs into VRAM ----
    for (u32 i = 0; i < 10; i++)
    {
        u8 tileBuf[0x40];
        memset(tileBuf, 0, sizeof(tileBuf));
        u32 glyph = reinterpret_cast<u16 const *>(gUnk_080FB966)[i];
        DrawMessageGlyphWithColors(tileBuf, glyph, 0, 0);
        Dma3_Copy(tileBuf, 0x06001400 + i * 0x40, 0x40);
    }

    // ---- Nine static column labels (unrolled in the original) ----
    DrawColumnLabel(object, self, gUnk_080FB97C, 8, 2, 0x20, 0x140, true);
    DrawColumnLabel(object, self, gUnk_080FB988, 8, 2, 0x30, 0x344, false);
    DrawColumnLabel(object, self, gUnk_080FB994, 8, 2, 0x50, 0x548, false);
    DrawColumnLabel(object, self, gUnk_080FB9A0, 6, 2, 0x70, 0x854, false);
    DrawColumnLabel(object, self, gUnk_080FB9A8, 6, 2, 0x90, 0x9d8, false);
    DrawColumnLabel(object, self, gUnk_080FB9B0, 6, 2, 0xb0, 0xb5c, false);
    DrawColumnLabel(object, self, gUnk_080FB9B8, 6, 2, 0xd0, 0xce0, false);
    DrawColumnLabel(object, self, gUnk_080FB9C0, 2, 2, 0xf0, 0x74c, false);
    DrawColumnLabel(object, self, gUnk_080FB9C4, 2, 2, 0x110, 0x7d0, false);

    // ---- Tilemap render object ----
    Dma3_Fill(0x03ff03ff, 0x0600f000, 0x800);
    void * renderer = __builtin_new(0x4c);
    func_08075B00(renderer, 0x64, HardwareContext_GetVBlankTasks(object),
                  HardwareContext_GetDisplayRegisters(object), 0x0600f000);
    void * old = *reinterpret_cast<void **>(self + 0x1c);
    if (old != 0)
    {
        func_08075DEC(*reinterpret_cast<void **>(static_cast<u8 *>(old) + 0x28), 2);
    }
    *reinterpret_cast<void **>(self + 0x1c) = renderer;

    // ---- Animal rows by mode ----
    void const * coop = gameState + 0xc + 0x410;
    void const * barn = gameState + 0xc + 0x5f0;
    u32 mode = *reinterpret_cast<u32 *>(self + 0x10);
    if (mode == 0)
    {
        DrawAnimalRows(self, coop, GetCapacity__C4Coop(coop),
                       reinterpret_cast<void *(*)(void const *, u32)>(GetChicken__4CoopUi),
                       reinterpret_cast<u32 (*)(void const *)>(GetGrowthStage__C7Chicken),
                       gUnk_0875268C, gUnk_0875270C,
                       gUnk_0875268C, gUnk_0875270C,
                       gUnk_0875272C, gUnk_087527AC,
                       false, false);
    }
    else if (mode == 1)
    {
        DrawAnimalRows(self, barn, GetCapacity__C4Barn(barn),
                       reinterpret_cast<void *(*)(void const *, u32)>(GetCow__4BarnUi),
                       reinterpret_cast<u32 (*)(void const *)>(GetGrowthStage__C3Cow),
                       gUnk_08751B4C, gUnk_08751BCC,
                       gUnk_08751BEC, gUnk_08751C6C,
                       gUnk_08751D2C, gUnk_08751DAC,
                       true, false);
    }
    else
    {
        DrawAnimalRows(self, barn, GetCapacity__C4Barn(barn),
                       reinterpret_cast<void *(*)(void const *, u32)>(GetSheep__4BarnUi),
                       reinterpret_cast<u32 (*)(void const *)>(GetGrowthStage__C5Sheep),
                       gUnk_0875320C, gUnk_0875328C,
                       gUnk_0875320C, gUnk_0875328C,
                       gUnk_0875320C, gUnk_0875328C,
                       true, true);
    }

    // ---- Epilogue: cursor sprite, palette DMAs, fade in ----
    void * tilemapObj = *reinterpret_cast<void **>(self + 0x1c);
    func_08075E24(tilemapObj, 6 << 3);
    func_08075C88(tilemapObj, (*reinterpret_cast<u16 *>(self + 0x20)) >> 4);
    *reinterpret_cast<u16 *>(self + 0x84) = 0xe8;
    *reinterpret_cast<u16 *>(self + 0x86) = 8;
    *reinterpret_cast<u16 *>(self + 0xbc) = 0xe8;
    *reinterpret_cast<u16 *>(self + 0xbe) = 0x90;

    // Palette copies for the two resource handles.
    u8 palCommand[0x10];
    u32 handleIndex = ResourceHandle_GetIndex(*reinterpret_cast<void **>(self + 0x40b8 + 4));
    u32 source = 0;
    void * handle = *reinterpret_cast<void **>(self + 0x40b8);
    if (handle != 0)
    {
        source = *reinterpret_cast<u16 *>(static_cast<u8 *>(handle) + 4);
    }
    DmaCommand_InitializeCopy(palCommand, reinterpret_cast<void const *>(source),
                              0x05000200 + (handleIndex << 5), 0x20);
    PushDmaCommand(object, palCommand);

    handleIndex = ResourceHandle_GetIndex(*reinterpret_cast<void **>(self + 0x40c8 + 4));
    source = 0;
    handle = *reinterpret_cast<void **>(self + 0x40c8);
    if (handle != 0)
    {
        source = *reinterpret_cast<u16 *>(static_cast<u8 *>(handle) + 4);
    }
    DmaCommand_InitializeCopy(palCommand, reinterpret_cast<void const *>(source),
                              0x05000200 + (handleIndex << 5), 0x20);
    PushDmaCommand(object, palCommand);

    // Blend/fade configuration then fade-in task.
    *reinterpret_cast<u16 *>(regs + 0x50) = 0x3f;
    void * fadeTask = __builtin_new(0x10);
    *reinterpret_cast<u32 *>(static_cast<u8 *>(fadeTask)) = 0;
    *reinterpret_cast<u32 *>(static_cast<u8 *>(fadeTask) + 4) = 0;
    *reinterpret_cast<u32 *>(static_cast<u8 *>(fadeTask) + 8) =
        reinterpret_cast<u32>(gDisplayFadeTaskVtable);
    DisplayFade_Initialize(static_cast<u8 *>(fadeTask) + 0xc,
                           HardwareContext_GetDisplayRegisters(object));
    DisplayFade_StartIn(static_cast<u8 *>(fadeTask) + 0xc, 0x889, 1, 1);
    void * frameTasks = HardwareContext_GetFrameTasks(object);
    _call_via_r2(*reinterpret_cast<void **>(static_cast<u8 *>(frameTasks) + 8), 3);

    // ======================================================================
    // Frame loop (sub_0806C492 in the original — entered by fall-through).
    // Ten-state machine at object+0x4174.  Transcribed in compressed form:
    // the animal-inspection dialog flow is preserved; the per-frame OAM/DMA
    // refresh detail of state 9 is structural.
    // ======================================================================
    u32 state = 0;
    bool running = true;
    while (running)
    {
        HardwareContext_CommitFrame(object);
        HardwareContext_UpdateKeys(object);
        void * hwState = HardwareContext_GetState(object);
        void * oam = HardwareContext_GetOamBuffer(object);
        void * displayRegs = HardwareContext_GetDisplayRegisters(object);
        void * frames = HardwareContext_GetFrameTasks(object);
        void * vblanks = HardwareContext_GetVBlankTasks(object);
        void * windowResult = reinterpret_cast<void *>(
            UpdateMessageWindow(self + 0x9a * 2, hwState, oam, displayRegs,
                                frames, vblanks, self + 0x4170));

        u32 exitMode = *reinterpret_cast<u32 *>(self + 0x4068);
        switch (state)
        {
        case 0:
        {
            // Idle: cursor blink timer, scroll animation, key navigation.
            u32 * blinkTimer = reinterpret_cast<u32 *>(self + 0x98 * 2);
            if (*blinkTimer != 0)
            {
                u16 * scroll = reinterpret_cast<u16 *>(self + 0x20);
                if (static_cast<i32>(*blinkTimer) > 0)
                {
                    *scroll += 4;
                    if (++*blinkTimer == 0xc)
                    {
                        *blinkTimer = 0;
                    }
                }
                else
                {
                    *scroll -= 4;
                    if (--*blinkTimer == 0)
                    {
                        *blinkTimer = 0;
                    }
                }
                func_08075C88(*reinterpret_cast<void **>(self + 0x1c),
                              (*reinterpret_cast<u16 *>(self + 0x20)) >> 4);
            }

            // Cursor movement on repeated directions.
            u32 keys = HardwareContext_GetRepeatedKeys(object);
            if (keys != 0)
            {
                if (keys == 0x18 || keys == 0x48 || keys == 0x78)
                {
                    AudioPlayer_StartSong(2);
                    u16 * scroll = reinterpret_cast<u16 *>(self + 0x20);
                    if (keys == 0x48)
                    {
                        *scroll += 0x18;
                    }
                    else if (keys == 0x78)
                    {
                        *scroll -= 0x18;
                    }
                    func_08075C88(*reinterpret_cast<void **>(self + 0x1c),
                                  (*reinterpret_cast<u16 *>(self + 0x20)) >> 4);
                }
            }

            // A button: inspect the animal under the cursor.
            if (HardwareContext_GetPressedKeys(object) == 1)
            {
                u32 cursor = *reinterpret_cast<u32 *>(self + 0x18);
                void const * animal = 0;
                u32 species = *reinterpret_cast<u32 *>(self + 0x10);
                u32 growthStage = 0;
                bool sick = false;
                bool pregnant = false;
                bool sheared = false;
                if (species == 0)
                {
                    animal = GetChicken__4CoopUi(coop, cursor);
                    if (animal != 0)
                    {
                        growthStage = GetGrowthStage__C7Chicken(animal);
                        sick = IsSick__C9Livestock(animal) != 0;
                    }
                }
                else if (species == 1)
                {
                    animal = GetCow__4BarnUi(barn, cursor);
                    if (animal != 0)
                    {
                        growthStage = GetGrowthStage__C3Cow(animal);
                        sick = IsSick__C9Livestock(animal) != 0;
                        pregnant = IsPregnant__C10BarnAnimal(animal) != 0;
                    }
                }
                else
                {
                    animal = GetSheep__4BarnUi(barn, cursor);
                    if (animal != 0)
                    {
                        growthStage = GetGrowthStage__C5Sheep(animal);
                        sick = IsSick__C9Livestock(animal) != 0;
                        pregnant = IsPregnant__C10BarnAnimal(animal) != 0;
                        sheared = IsSheared__C5Sheep(animal) != 0;
                    }
                }
                if (animal != 0)
                {
                    OpenMessageWindow(self + 0x9a * 2, 0, 0);
                    state = 1;
                }
            }
            break;
        }

        case 1:
        {
            // Animal detail window: pick the status description text by the
            // species/growth/sick/pregnant/sheared combination.
            u32 species = *reinterpret_cast<u32 *>(self + 0x10);
            u32 cursor = *reinterpret_cast<u32 *>(self + 0x18);
            u32 textIndex = 0;
            void const * animal = species == 0
                ? GetChicken__4CoopUi(coop, cursor)
                : species == 1 ? GetCow__4BarnUi(barn, cursor)
                               : GetSheep__4BarnUi(barn, cursor);
            if (animal != 0)
            {
                if (IsSick__C9Livestock(animal) != 0)
                {
                    textIndex = 1;
                }
                else if (species != 0 && IsPregnant__C10BarnAnimal(animal) != 0)
                {
                    textIndex = 2;
                }
                else if (species == 2 && IsSheared__C5Sheep(animal) != 0)
                {
                    textIndex = 3;
                }
                textIndex += species * 4;
            }
            u8 const * detailText = gUnk_080FB9C8;
            if (textIndex == 1) detailText = gUnk_080FB9DC;
            else if (textIndex == 2) detailText = gUnk_080FB9E0;
            else if (textIndex == 3) detailText = gUnk_080FB9E4;
            else if (textIndex == 4) detailText = gUnk_080FB9F4;
            else if (textIndex == 5) detailText = gUnk_080FBA08;
            else if (textIndex == 6) detailText = gUnk_080FBA3C;
            else if (textIndex == 7) detailText = gUnk_080FBA70;
            else if (textIndex == 8) detailText = gUnk_080FBAA8;
            else if (textIndex == 9) detailText = gUnk_080FBAE0;
            else if (textIndex == 10) detailText = gUnk_080FBB14;
            else if (textIndex == 11) detailText = gUnk_080FBB4C;
            else if (textIndex == 12) detailText = gUnk_080FBB80;
            else if (textIndex >= 13) detailText = gUnk_080FBBB8;
            SetMessageWindowText(self + 0x9a * 2, detailText);
            ConfigureMessageWindowPromptChoices(self + 0x9a * 2, 2, 0, 0);
            state = 3;
            break;
        }

        case 2:
            CloseMessageWindow(self + 0x9a * 2);
            state = 9;
            break;

        case 3:
        {
            // Detail window open: follow-up text by prompt selection.
            u32 selection = GetMessageWindowSelection(self + 0x9a * 2);
            if (selection == 0)
            {
                state = 2;
            }
            else if (selection != 0xffffffff)
            {
                u32 pick = selection & 3;
                u8 const * followup = gUnk_080FBBEC;
                if (pick == 1) followup = gUnk_080FBC18;
                else if (pick == 2) followup = gUnk_080FBC48;
                else if (pick == 3) followup = gUnk_080FBC70;
                SetMessageWindowText(self + 0x9a * 2, followup);
                state = 4;
            }
            break;
        }

        case 4:
            // Second prompt round (yes/no choice — e.g. give medicine).
            ConfigureMessageWindowPromptChoices(self + 0x9a * 2, 2, 0, 0);
            SetMessageWindowText(self + 0x9a * 2, gUnk_080FBC9C);
            state = 5;
            break;

        case 5:
        {
            u32 selection = GetMessageWindowSelection(self + 0x9a * 2);
            if (selection == 0)
            {
                state = 6;
            }
            else if (selection != 0xffffffff)
            {
                u32 pick = selection & 3;
                u8 const * answer = gUnk_080FBCB8;
                if (pick == 1) answer = gUnk_080FBC18;
                else if (pick == 2) answer = gUnk_080FBCE0;
                else if (pick == 3) answer = gUnk_080FBC48;
                SetMessageWindowText(self + 0x9a * 2, answer);
                state = 6;
            }
            break;
        }

        case 6:
            CloseMessageWindow(self + 0x9a * 2);
            state = 0;
            break;

        case 7:
        case 8:
            // Exit paths: close any open window and fade out.
            if (state == 7)
            {
                CloseMessageWindow(self + 0x9a * 2);
            }
            DisplayFade_StartOut(self + 0xc, 0x889, 1, 1);
            _call_via_r2(*reinterpret_cast<void **>(
                static_cast<u8 *>(HardwareContext_GetFrameTasks(object)) + 8), 3);
            state = 9;
            break;

        case 9:
        default:
        {
            // Per-frame sprite/tile refresh: walks the icon vector pushing
            // tile-index DMA copies for each row into the OAM frame (the
            // original's 1444 lines are pure render machinery, transcribed
            // here in condensed structural form).  When the exit fade has
            // completed, control leaves the screen.
            u32 * iconVector = reinterpret_cast<u32 *>(self + 0x4068);
            for (u32 entry = 0; entry < iconVector[0]; entry++)
            {
                u32 * slot = iconVector + 1 + entry * 4;
                if (slot[1] == 0)
                {
                    continue;
                }
                u8 frameCommand[0x10];
                u32 tileIndex = TileHandle_GetTileIndex(
                    reinterpret_cast<void *>(slot[1]));
                DmaCommand_InitializeCopy(frameCommand,
                                          reinterpret_cast<void const *>(slot[2]),
                                          0x06010000 + (tileIndex << 5), 0x80);
                PushDmaCommand(object, frameCommand);
            }
            if (exitMode == 1 || exitMode == 2)
            {
                // Restore the scene linkage and chain into the next scene.
                *reinterpret_cast<u32 *>(*reinterpret_cast<u8 **>(self + 8) + 0xc) =
                    *reinterpret_cast<u32 *>(self + 0x18);
                running = false;
            }
            break;
        }
        }

        if (windowResult == 0 && exitMode != 0)
        {
            running = false;
        }
    }

    // Exit epilogue (sub_0806D8B2 in the original): the saved value write
    // and frame teardown are the caller-visible return of this scene.
}

#endif

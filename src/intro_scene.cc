#include "intro_scene.hh"

extern char gIntroSceneVtable[] __asm__("vtable_unk_080E5A18");

EC void * __builtin_new(size_t size);
EC IntroSceneTask * IntroScene_CreateTask(void * self) __asm__("func_08000914");
EC void Scene_DestroyBase(void * self, int destructorFlags);

EC IntroSceneOwner * IntroScene_Initialize(IntroSceneOwner * self) SECTION(".text.func_080036F8");
EC IntroSceneOwner * IntroScene_Initialize(IntroSceneOwner * self)
{
    self->vtable = gIntroSceneVtable;
    self->task = IntroScene_CreateTask(__builtin_new(0x6D34));
    return self;
}

EC void IntroScene_Destroy(IntroSceneOwner * self, int destructorFlags) SECTION(".text.func_0800371C");
EC void IntroScene_Destroy(IntroSceneOwner * self, int destructorFlags)
{
    self->vtable = gIntroSceneVtable;
    delete self->task;
    Scene_DestroyBase(self, destructorFlags);
}

EC IntroSceneOwner * func_080036F8(IntroSceneOwner * self) ALIAS(IntroScene_Initialize);

EC void RunIntroSceneTask(AUnk_0800080C **, IntroSceneTask *) asm("func_08000D64");
EC SECTION(".text.func_0800374C") AUnk_0800080C ** IntroScene_Run(AUnk_0800080C ** result, IntroSceneOwner * self)
{
    struct {
        AUnk_0800080C * next;
        AUnk_0800080C ** volatile transferSource;
        AUnk_0800080C * volatile transferValue;
    } work;
    RunIntroSceneTask(&work.next, self->task);
    register AUnk_0800080C * next asm("r2") = work.next;
    asm("" : "+l"(next));
    register AUnk_0800080C ** source asm("r0") = &work.next;
    asm("" : "+l"(source));
    work.transferSource = source;
    work.transferValue = next;
    register AUnk_0800080C ** owner asm("r1") = source;
    asm("" : "+l"(owner));
    *owner = nullptr;
    *result = next;
    delete work.next;
    return result;
}

EC void Dma3_Fill(u32, void *, u32);
EC void Dma3_Copy(void const *, void *, u32);
EC void Unpack(void const *, void *);
EC void * HardwareContext_GetDisplayRegisters(void *);
extern u8 const gIntroTitleTiles[] asm("gUnk_0874E648");
extern u8 const gIntroTitlePalette[] asm("gUnk_0874EB40");
extern u8 const gIntroTitleTilemap[] asm("gUnk_0874EB60");

#define KEEP_INTRO_REGISTER(v) asm("" : "+l"(v))
#define PIN_INTRO_REGISTER(T,v,r,x) register T v asm(r) = x; KEEP_INTRO_REGISTER(v)

EC SECTION(".text.func_08000F5C") void IntroScene_LoadTitleBackground(IntroSceneTask * task)
{
    u16 volatile displayValue;
    PIN_INTRO_REGISTER(IntroSceneTask *, intro, "r5", task);
    Dma3_Fill(0, reinterpret_cast<void *>(0x06007FE0), 0x20);
    PIN_INTRO_REGISTER(u32, allBits, "r0", 1); allBits = -allBits; KEEP_INTRO_REGISTER(allBits);
    PIN_INTRO_REGISTER(void *, tilemap, "r4", reinterpret_cast<void *>(0x0600F800));
    PIN_INTRO_REGISTER(u32, tilemapBytes, "r2", 0x80); tilemapBytes <<= 4; KEEP_INTRO_REGISTER(tilemapBytes);
    Dma3_Fill(allBits, tilemap, tilemapBytes);
    PIN_INTRO_REGISTER(u8 const *, tiles, "r0", gIntroTitleTiles);
    PIN_INTRO_REGISTER(u32, tilesAddress, "r1", 0xc0); tilesAddress <<= 19; KEEP_INTRO_REGISTER(tilesAddress);
    Unpack(tiles, reinterpret_cast<void *>(tilesAddress));
    PIN_INTRO_REGISTER(u8 const *, palette, "r0", gIntroTitlePalette);
    PIN_INTRO_REGISTER(u32, paletteAddress, "r1", 0xa0); paletteAddress <<= 19; KEEP_INTRO_REGISTER(paletteAddress);
    Dma3_Copy(palette, reinterpret_cast<void *>(paletteAddress), 0x20);
    Unpack(gIntroTitleTilemap, tilemap);
    PIN_INTRO_REGISTER(u16 *, display, "r0", static_cast<u16 *>(HardwareContext_GetDisplayRegisters(intro)));
    PIN_INTRO_REGISTER(u16 volatile *, displayValueAddress, "r1", &displayValue);
    PIN_INTRO_REGISTER(u32, controlBits, "r3", 0x84); controlBits <<= 4; KEEP_INTRO_REGISTER(controlBits);
    PIN_INTRO_REGISTER(u32, control, "r2", controlBits);
    *displayValueAddress = control;
    PIN_INTRO_REGISTER(u32, zero, "r4", 0);
    display[0] = control;
    PIN_INTRO_REGISTER(u16 *, menuBackground, "r0", static_cast<u16 *>(HardwareContext_GetDisplayRegisters(intro)));
    PIN_INTRO_REGISTER(u16 volatile *, backgroundValueAddress, "r2", &displayValue);
    PIN_INTRO_REGISTER(u32, backgroundBits, "r3", 0x1f43);
    PIN_INTRO_REGISTER(u32, background, "r1", backgroundBits);
    *backgroundValueAddress = background;
    menuBackground[7] = background;
    PIN_INTRO_REGISTER(u16 *, scrollX, "r0", static_cast<u16 *>(HardwareContext_GetDisplayRegisters(intro)));
    PIN_INTRO_REGISTER(u16 volatile *, xValue, "r1", &displayValue);
    *xValue = zero;
    scrollX[14] = zero;
    PIN_INTRO_REGISTER(u16 *, scrollY, "r0", static_cast<u16 *>(HardwareContext_GetDisplayRegisters(intro)));
    PIN_INTRO_REGISTER(u16 volatile *, yValue, "r1", &displayValue);
    *yValue = zero;
    scrollY[15] = zero;
}

#undef KEEP_INTRO_REGISTER
#undef PIN_INTRO_REGISTER

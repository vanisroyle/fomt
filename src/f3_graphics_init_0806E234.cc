#include "prelude.h"

EC u16 * HardwareContext_GetDisplayRegisters(void *);
EC void Dma3_Fill(u32, void *, u32);
EC void Dma3_Copy(void const *, void *, u32);
EC void DrawMessageFrame(void *, u32, u32, u32, u32, u32, u32);
EC void DrawMessageGlyphWithColors(u32, void *, u32, u32, u32, u32, u32);
EC u32 ResourceHandle_GetIndex(void *, u32);
EC u32 TileHandle_GetTileIndex(void *, u32);
EC u8 const * const gUnk_080F9F70;
EC u32 const gUnk_080F9F74;
EC u8 const * const gUnk_080F9F78;
EC u16 const gUnk_080FBD30[];

EC SECTION(".text.f3_0806E234")
void func_0806E234(void * self)
{
    struct {
        u16 scratch;
        u16 pad;
        u32 unused;
        u8 tileBuffer[0x40];
        u16 width;
        u16 height;
    } work;
    register i32 zero2 asm("r5");
    register void * selfCopy asm("r6") = self;
    u16 * display = HardwareContext_GetDisplayRegisters(self);
    register u16 * firstScratchPtr asm("r1") = &work.scratch;
    register u16 zero asm("r4") = 0;
    asm volatile("strh %0,[%1]" : : "r"(zero), "r"(firstScratchPtr));
    display[12] = zero;
    display = HardwareContext_GetDisplayRegisters(selfCopy);
    {
        register u16 * scratchPtr asm("r1") = &work.scratch;
        asm volatile("strh %0,[%1]" : : "r"(zero), "r"(scratchPtr));
    }
    display[13] = zero;
    display = HardwareContext_GetDisplayRegisters(selfCopy);
    {
        register u16 * scratchPtr asm("r1") = &work.scratch;
        asm volatile("strh %0,[%1]" : : "r"(zero), "r"(scratchPtr));
    }
    display[14] = zero;
    display = HardwareContext_GetDisplayRegisters(selfCopy);
    {
        register u16 * scratchPtr asm("r1") = &work.scratch;
        asm volatile("strh %0,[%1]" : : "r"(zero), "r"(scratchPtr));
    }
    display[15] = zero;
    Dma3_Fill(0, (void *)0x06007FE0, 0x20);
    register u32 fill asm("r4") = 0xffffffff;
    register void * baseMap asm("sb") = (void *)0x0600E000;
    register u32 mapSizeLow asm("r1") = 0x800;
    asm volatile("" : "+r"(mapSizeLow));
    register u32 mapSize asm("r8") = mapSizeLow;
    asm volatile("" : "+r"(mapSize));
    Dma3_Fill(fill, baseMap, mapSize);
    register u32 frameMapLow asm("r2") = 0x0600E800;
    asm volatile("" : "+r"(frameMapLow));
    register void * frameMap asm("sl") = (void *)frameMapLow;
    Dma3_Fill(fill, frameMap, mapSize);
    display = HardwareContext_GetDisplayRegisters(selfCopy);
    {
        register u16 * scratchPtr asm("r1") = &work.scratch;
        register u16 value asm("r2") = 0x1840;
        asm volatile("strh %0,[%1]" : : "r"(value), "r"(scratchPtr));
        asm volatile("movs %0, #0" : "=r"(zero2));
        display[0] = value;
    }
    display = HardwareContext_GetDisplayRegisters(selfCopy);
    {
        register u16 * scratchPtr asm("r2") = &work.scratch;
        register u16 value asm("r1") = 0x1c03;
        asm volatile("strh %0,[%1]" : : "r"(value), "r"(scratchPtr));
        display[7] = value;
    }
    Dma3_Copy(gUnk_080F9F70, (void *)0x06000000, gUnk_080F9F74);
    Dma3_Fill(0x00030003, baseMap, mapSize);
    display = HardwareContext_GetDisplayRegisters(selfCopy);
    {
        register u16 * scratchPtr asm("r1") = &work.scratch;
        asm volatile("strh %0,[%1]" : : "r"(zero2), "r"(scratchPtr));
    }
    display[14] = zero2;
    display = HardwareContext_GetDisplayRegisters(selfCopy);
    {
        register u16 * scratchPtr asm("r1") = &work.scratch;
        asm volatile("strh %0,[%1]" : : "r"(zero2), "r"(scratchPtr));
    }
    display[15] = zero2;
    DrawMessageFrame(frameMap, 0, 0, 0x20, 3, zero2, zero2);
    display = HardwareContext_GetDisplayRegisters(selfCopy);
    {
        register u16 * scratchPtr asm("r1") = &work.scratch;
        asm volatile("strh %0,[%1]" : : "r"(zero2), "r"(scratchPtr));
    }
    display[12] = zero2;
    display = HardwareContext_GetDisplayRegisters(selfCopy);
    {
        register u16 * scratchPtr asm("r1") = &work.scratch;
        asm volatile("strh %0,[%1]" : : "r"(zero2), "r"(scratchPtr));
    }
    display[13] = zero2;
    display = HardwareContext_GetDisplayRegisters(selfCopy);
    {
        register u16 * scratchPtr asm("r1") = &work.scratch;
        asm volatile("strh %0,[%1]" : : "r"(zero2), "r"(scratchPtr));
    }
    display[10] = zero2;
    display = HardwareContext_GetDisplayRegisters(selfCopy);
    {
        register u16 * scratchPtr asm("r1") = &work.scratch;
        asm volatile("strh %0,[%1]" : : "r"(zero2), "r"(scratchPtr));
    }
    display[11] = zero2;
    Dma3_Copy(gUnk_080F9F78, (void *)0x05000000, 0x20);
    volatile u16 * palette = (volatile u16 *)0x05000040;
    u32 transparent = 0x3e0;
    register u32 transparentKeep asm("r8") = transparent;
    palette[0] = transparent;
    palette++;
    palette[0] = zero2;
    palette++;
    register u32 shadowLow asm("r2") = 0x4218;
    asm volatile("" : "+r"(shadowLow));
    register u32 shadow asm("sb") = shadowLow;
    palette[0] = shadowLow;
    u8 * resource = (u8 *)selfCopy + 0x20;
    u32 handle = *(u32 *)(resource + 4);
    u32 index = ResourceHandle_GetIndex(resource, handle);
    u32 scaledPalette0 = index * 0x20;
    register u32 objPalette0 asm("r3") = 0x05000200;
    asm volatile("" : "+r"(objPalette0));
    u32 transparentAddress = scaledPalette0 + objPalette0;
    register u32 transparentOut asm("r1") = transparentKeep;
    asm volatile("" : "+r"(transparentOut));
    *(volatile u16 *)transparentAddress = transparentOut;
    handle = *(u32 *)(resource + 4);
    index = ResourceHandle_GetIndex(resource, handle);
    u32 scaledPalette1 = index * 0x20;
    register u32 objPalette1 asm("r2") = 0x05000202;
    asm volatile("" : "+r"(objPalette1));
    *(volatile u16 *)(scaledPalette1 + objPalette1) = zero2;
    handle = *(u32 *)(resource + 4);
    index = ResourceHandle_GetIndex(resource, handle);
    u32 scaledPalette2 = index * 0x20;
    register u32 objPalette2 asm("r3") = 0x05000204;
    asm volatile("" : "+r"(objPalette2));
    u32 shadowAddress = scaledPalette2 + objPalette2;
    register u32 shadowOut asm("r1") = shadow;
    asm volatile("" : "+r"(shadowOut));
    *(volatile u16 *)shadowAddress = shadowOut;
    register u16 * dimensionTemp asm("r2") = &work.width;
    asm volatile("" : "+r"(dimensionTemp));
    register u16 * dimensions asm("sb") = dimensionTemp;
    asm volatile("" : "+r"(dimensions));
    register u8 * tileTemp asm("r3") = work.tileBuffer;
    asm volatile("" : "+r"(tileTemp));
    register u8 * tileBuffer asm("r8") = tileTemp;
    u32 one = 1;
    asm volatile("" : "+r"(one));
    register u32 twoLow asm("r0") = 2;
    asm volatile("" : "+r"(twoLow));
    register u32 two asm("sl") = twoLow;
    asm volatile("" : "+r"(two));
    register u8 * tileResource asm("r6") = (u8 *)selfCopy + 0x18;
    asm volatile("" : "+r"(tileResource));
    do
    {
        register u16 const * table asm("r0") = gUnk_080FBD30;
        asm volatile("" : "+r"(table));
        register u32 pairIndex asm("r4") = zero2 * 2;
        register u32 glyphId asm("r1") = *(u16 const *)(pairIndex + (u32)table);
        asm volatile("" : "+r"(glyphId));
        register u32 packedDimensions asm("r0");
        register u32 glyphAndBuffer asm("r1") = glyphId;
        asm volatile("add r0, sp, #0x54\n\tstrh r7, [r0]\n\tmov r3, sl\n\tmov r2, sb\n\tstrh r3, [r2, #2]\n\tldr r0, [sp, #0x54]\n\tstr %1, [sp]\n\tmovs r1, #0\n\tstr r1, [sp, #4]\n\tstr r7, [sp, #8]\n\tadd r1, sp, #0x14\n\tmovs r2, #0\n\tmovs r3, #0\n\tbl DrawMessageGlyphWithColors"
            : "=r"(packedDimensions), "+r"(glyphAndBuffer)
            : "h"(dimensions), "r"(one), "r"(two) : "r2", "r3", "memory", "cc");
        u32 tileHandle = *(u32 *)(tileResource + 4);
        u32 tile = TileHandle_GetTileIndex(tileResource, tileHandle);
        u32 tileOffset = (tile + pairIndex) * 0x20;
        register u32 objVram asm("r2") = 0x06010000;
        asm volatile("" : "+r"(objVram));
        Dma3_Copy(tileBuffer, (void *)(tileOffset + objVram), 0x40);
        zero2++;
    } while (zero2 < 43);
}

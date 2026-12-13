#include "prelude.h"

EC u16 * HardwareContext_GetDisplayRegisters(void *);
EC void Dma3_Fill(u32, void *, u32);
EC void Dma3_Copy(void const *, void *, u32);
EC void DrawMessageFrame(void *, u32, u32, u32, u32, u32, u32);
EC u32 ResourceHandle_GetIndex(void *, u32);
EC u8 const * const gUnk_080F9F70;
EC u32 const gUnk_080F9F74;
EC u8 const * const gUnk_080F9F78;

EC SECTION(".text.f3_08079860")
void func_08079860(void * self)
{
    struct {
        u16 scratch;
        u16 pad;
        u16 tilemap[0x400];
    } work;
    register void * selfCopy asm("r5") = self;
    u16 * display = HardwareContext_GetDisplayRegisters(self);
    register u16 * firstScratchPtr asm("r1") = &work.scratch;
    register u16 zero asm("r4") = 0;
    asm volatile("strh %0,[%1]" : : "r"(zero), "r"(firstScratchPtr));
    display[10] = zero;
    display = HardwareContext_GetDisplayRegisters(selfCopy);
    {
        register u16 * scratchPtr asm("r1") = &work.scratch;
        asm volatile("strh %0,[%1]" : : "r"(zero), "r"(scratchPtr));
    }
    display[11] = zero;
    display = HardwareContext_GetDisplayRegisters(selfCopy);
    {
        register u16 * scratchPtr asm("r1") = &work.scratch;
        asm volatile("strh %0,[%1]" : : "r"(zero), "r"(scratchPtr));
    }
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
    register u32 fill asm("sl") = 0xffffffff;
    register void * baseMap = (void *)0x0600E000;
    register u32 mapSize asm("r8") = 0x800;
    Dma3_Fill(fill, baseMap, mapSize);
    register void * frameMap asm("r6") = (void *)0x0600E800;
    Dma3_Fill(fill, frameMap, mapSize);
    Dma3_Fill(fill, (void *)0x0600F000, mapSize);
    display = HardwareContext_GetDisplayRegisters(selfCopy);
    {
        register u16 * scratchPtr asm("r2") = &work.scratch;
        register u16 value asm("r1") = 0x1c43;
        asm volatile("strh %0,[%1]" : : "r"(value), "r"(scratchPtr));
        display[7] = value;
    }
    display = HardwareContext_GetDisplayRegisters(selfCopy);
    {
        register u16 * scratchPtr asm("r2") = &work.scratch;
        register u16 value asm("r1") = 0x1d41;
        asm volatile("strh %0,[%1]" : : "r"(value), "r"(scratchPtr));
        display[6] = value;
    }
    display = HardwareContext_GetDisplayRegisters(selfCopy);
    {
        register u16 * scratchPtr asm("r2") = &work.scratch;
        register u16 value asm("r1") = 0x1e42;
        asm volatile("strh %0,[%1]" : : "r"(value), "r"(scratchPtr));
        display[5] = value;
    }
    Dma3_Copy(gUnk_080F9F70, (void *)0x06000000, gUnk_080F9F74);
    Dma3_Fill(0x00030003, baseMap, mapSize);
    DrawMessageFrame(frameMap, 0, 0, 0x20, 3, 0, 0);
    Dma3_Copy(gUnk_080F9F78, (void *)0x05000000, 0x20);
    volatile u16 * palette = (volatile u16 *)0x05000040;
    register u32 transparent asm("r6");
    asm volatile("movs r7, #0xf8\n\tlsl r7, r7, #2\n\tadd %0, r7, #0" : "=r"(transparent) : : "cc");
    palette[0] = transparent;
    palette++;
    palette[0] = 0;
    palette++;
    u32 shadowLow = 0x4218;
    register u32 shadow asm("sb") = shadowLow;
    palette[0] = shadowLow;
    register u32 resourceOffset asm("r3") = 0x828;
    asm volatile("" : "+r"(resourceOffset));
    u8 * resource = (u8 *)selfCopy + resourceOffset;
    u32 handle = *(u32 *)(resource + 4);
    u32 index = ResourceHandle_GetIndex(resource, handle);
    u32 scaledIndex0 = index * 0x20;
    register u32 objPalette0 asm("r7") = 0x05000200;
    asm volatile("" : "+r"(objPalette0));
    *(volatile u16 *)(scaledIndex0 + objPalette0) = transparent;
    handle = *(u32 *)(resource + 4);
    index = ResourceHandle_GetIndex(resource, handle);
    *(volatile u16 *)(0x05000202 + index * 0x20) = 0;
    handle = *(u32 *)(resource + 4);
    index = ResourceHandle_GetIndex(resource, handle);
    u32 shadowAddress = 0x05000204 + index * 0x20;
    register u32 shadowOut asm("r7") = shadow;
    asm volatile("" : "+r"(shadowOut));
    *(volatile u16 *)shadowAddress = shadowOut;
    u16 * tilemapEnd = work.tilemap;
    Dma3_Fill(fill, tilemapEnd, mapSize);
    u16 tile = 0x2060;
    register i32 row asm("r2") = 0;
    register u16 * tilemapCopy asm("sb") = tilemapEnd;
    register u8 * tileBase asm("r8") = (u8 *)work.tilemap + 2;
    asm volatile("" : "+r"(tileBase));
    do
    {
        register i32 column asm("r5") = 0;
        u32 firstOffset = row * 0x80;
        u32 secondRow = row * 2;
        u32 nextTile = tile + 0x38;
        fill = row + 1;
        u32 secondOffset = (secondRow + 1) * 0x40;
        register u32 secondTile asm("r3") = tile + 0x1c;
        register u16 * second asm("r2") = (u16 *)(secondOffset + (u32)tileBase);
        register u16 * first asm("r1") = (u16 *)(firstOffset + tileBase);
        do
        {
            *first = tile + column;
            *second = secondTile;
            secondTile++;
            second++;
            first++;
            column++;
        } while (column < 28);
        tile = nextTile;
        row = fill;
    } while (row < 16);
    Dma3_Copy(tilemapCopy, (void *)0x0600F000, 0x800);
}

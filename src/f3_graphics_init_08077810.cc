#include "prelude.h"

EC u16 * HardwareContext_GetDisplayRegisters(void *);
EC void Dma3_Fill(u32, void *, u32);
EC void Dma3_Copy(void const *, void *, u32);
EC void Unpack(void const *, void *);
EC u8 const gUnk_0874E648[];
EC u8 const gUnk_0874EB40[];
EC u8 const gUnk_0874ECCC[];

EC SECTION(".text.f3_08077810")
void func_08077810(void * self)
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
    Dma3_Fill(0, (void *)0x0600FFE0, 0x20);
    register u32 fill asm("r6") = 0xffffffff;
    register void * tilesVram asm("sb") = (void *)0x0600C800;
    register u32 mapSize asm("r8") = 0x800;
    Dma3_Fill(fill, tilesVram, mapSize);
    Dma3_Fill(fill, (void *)0x0600F000, mapSize);
    register u32 slreg asm("sl");
    display = HardwareContext_GetDisplayRegisters(selfCopy);
    {
        register u16 * scratchPtr asm("r1") = &work.scratch;
        register u16 value asm("r2") = 0x240;
        asm volatile("strh %0,[%1]" : : "r"(value), "r"(scratchPtr));
        register u32 zeroValue = 0;
        slreg = zeroValue;
        display[0] = value;
    }
    display = HardwareContext_GetDisplayRegisters(selfCopy);
    {
        register u16 * scratchPtr asm("r2") = &work.scratch;
        register u16 value asm("r1") = 0x994a;
        asm volatile("strh %0,[%1]" : : "r"(value), "r"(scratchPtr));
        display[6] = value;
    }
    display = HardwareContext_GetDisplayRegisters(selfCopy);
    {
        register u16 * scratchPtr asm("r2") = &work.scratch;
        register u32 constant = 0x1e42;
        register u16 value asm("r1") = constant;
        asm volatile("strh %0,[%1]" : : "r"(value), "r"(scratchPtr));
        display[5] = value;
    }
    Unpack(gUnk_0874E648, (void *)0x06008000);
    Dma3_Copy(gUnk_0874EB40, (void *)0x05000000, 0x20);
    Unpack(gUnk_0874ECCC, tilesVram);
    register u32 paletteZero asm("r0") = slreg;
    *(volatile u16 *)0x05000000 = paletteZero;
    *(volatile u16 *)0x05000042 = 0x7bde;
    *(volatile u16 *)0x05000044 = 0x3def;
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
        slreg = row + 1;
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
        row = slreg;
    } while (row < 16);
    Dma3_Copy(tilemapCopy, (void *)0x0600F000, 0x800);
}

#include "prelude.h"

EC void * CopySpriteFrame(void *, void const *, size_t) asm("memcpy");
EC void func_08075AE8(void *, void *, void const *, i32, i32);
EC unsigned int func_0805E8F0(void *);
EC void * HardwareContext_GetOamBuffer(void *);
EC char SaveProgress_GetFlagA(void *);
EC char SaveProgress_GetFlagB(void *);
EC char SaveProgress_GetFlagC(void *);
EC char func_080782C4(void *, i32, i32, void const *);
EC unsigned int GetRivalEventCount__C12Bachelorette(void *);
EC void SetMessageWindowTextOptions(void *, char const *, int, int);
EC char gUnk_080FD080[];
EC char gUnk_080FD094[];
EC char gUnk_080FD0A8[];
EC char gUnk_080FCE14[];
EC char gUnk_080FD550[];

EC SECTION(".text.f3_08078044")
void func_08078044(u8 * self, i32 dx, i32 dy)
{
    i32 x;
    i32 y;
    i32 cellX;
    i32 cellY;
    u8 buffer[32];
    i32 index;
    char const * text;
    char const ** slot;

    x = *(i32 *)(self + 0x8c) + dx;
    if (x > 0xE800)
    {
        x = 0xE800;
    }
    else if (x <= 0x7FF)
    {
        x = 0x800;
    }
    y = *(i32 *)(self + 0x90) + dy;
    if (y > 0x6000)
    {
        y = 0x6000;
    }
    else if (y <= 0x3FF)
    {
        y = 0x400;
    }
    *(i32 *)(self + 0x8c) = x;
    *(i32 *)(self + 0x90) = y;
    cellX = x / 256;
    cellY = y / 256;

    if (dx == 0 && dy == 0)
    {
        u8 * animator = self + 0x78;
        void * oam;
        func_0805E8F0(animator);
        oam = HardwareContext_GetOamBuffer(self);
        {
            u8 * entries = *(u8 **)(self + 0x78);
            u32 table = *(u32 *)entries;
            u32 frame = (*(u16 *)(animator + 0xc)) * 4;
            u16 index = *(u16 *)(*(u8 **)(self + 0x7c) + frame);
            register void * bufp asm("r0") = buffer;
            (*(void (**)(void *, u8 *, u16))(table + 0x10))(bufp, entries, index);
        }
        CopySpriteFrame(buffer, buffer, 0x20);
        func_08075AE8(self + 0x20, oam, buffer, cellX, cellY);
    }
    else
    {
        void * oam = HardwareContext_GetOamBuffer(self);
        func_08075AE8(self + 0x20, oam, self + 0x58, cellX, cellY);
    }

    index = *(i32 *)(self + 0x94);
    {
    i32 * indexSlot = (i32 *)(self + 0x94);

    if (dx != 0 || dy != 0)
    {
        index = 0x28;
        if (SaveProgress_GetFlagA(*(void **)(self + 8)) != 0)
        {
            if (func_080782C4(self, cellX, cellY, gUnk_080FD080) != 0)
            {
                index = 0;
                goto storeIndex;
            }
        }
        if (SaveProgress_GetFlagB(*(void **)(self + 8)) != 0)
        {
            if (func_080782C4(self, cellX, cellY, gUnk_080FD0A8) != 0)
            {
                index = 2;
                goto storeIndex;
            }
        }
        if (SaveProgress_GetFlagC(*(void **)(self + 8)) != 0)
        {
            if (func_080782C4(self, cellX, cellY, gUnk_080FD094) != 0)
            {
                index = 1;
                goto storeIndex;
            }
        }
        {
            i32 bit = (i32)(*(u8 *)(*(u8 **)(self + 8) + 0x2210) << 0x1e);
            i32 start = 9;
            i32 i;
            if (bit < 0) start = 3;
            for (i = start; i <= 0x27; i++)
            {
                if (func_080782C4(self, cellX, cellY, gUnk_080FD080 + i * 20) != 0)
                {
                    index = i;
                    break;
                }
            }
        }
storeIndex:
        *indexSlot = index;
    }

    switch (index)
    {
    case 0x28:
        text = gUnk_080FCE14;
        break;
    case 0x1d:
        if (*(u8 *)(self + 0x14) != 0)
            text = (char const *)(self + 0x118);
        else
            text = (char const *)(self + 0x98);
        break;
    case 0xa:
        if (*(u8 *)(self + 0x14) != 0)
        {
            if (GetRivalEventCount__C12Bachelorette(*(u8 **)(self + 8) + 0x1E28) > 4)
            {
                text = gUnk_080FD550;
                break;
            }
            if (*(u8 *)(self + 0x14) != 0)
            {
                char * p = gUnk_080FD080;
                p += 0xcc;
                text = *(char const **)p;
                break;
            }
        }
        {
            char * p = gUnk_080FD080;
            p += 0xc8;
            text = *(char const **)p;
        }
        break;
    default:
        if (*(u8 *)(self + 0x14) != 0)
        {
            char * base = gUnk_080FD080;
            u32 offset = index * 20;
            base += 4;
            text = *(char const **)(base + offset);
        }
        else
        {
            char * base = gUnk_080FD080;
            u32 offset = index * 20;
            text = *(char const **)(base + offset);
        }
        break;
    }
    if (text == 0) text = gUnk_080FCE14;
    slot = (char const **)(self + 0x198);
    if (text != *slot)
    {
        SetMessageWindowTextOptions(self + 0x18, text, 0, 0);
        *slot = text;
    }
    }
}

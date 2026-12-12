#include "prelude.h"

struct Oam
{
    u8 y;
    u8 attr0;
    u16 x : 9;
    u16 attr1 : 7;
    u16 attr2;
    u16 value;
};

struct Menu
{
    u8 pad0[0x38];
    i8 column;
    i8 row;
    u8 pad3a[2];
    Oam sprites[9];
    u8 pad84[0x449 - 0x84];
    i8 selected;
    i8 number;
};

static inline void FillDigits(Menu * self, i32 first, i32 last, i32 v)
{
    i32 b = (i32) &self->sprites[first].value;
    i32 n = v;
    i32 p = (i32) &self->sprites[last].value;
    do
    {
        *(u16 *) p = n--;
        p -= 8;
    } while (p >= b);
}

EC SECTION(".text.f3_0806E02C") void func_0806E02C(Menu * self)
{
    self->sprites[0].x = self->column << 4;
    if (self->row > 0)
        self->sprites[0].y = (self->row - 1) * 18 + 0x40;
    else
        self->sprites[0].y = 0x28;
    if (self->row == 0)
    {
        self->selected = self->column;
        switch (self->selected)
        {
        case 0: FillDigits(self, 1, 6, 15); break;
        case 4: FillDigits(self, 1, 6, 21); break;
        case 8: FillDigits(self, 1, 6, 27); break;
        default: FillDigits(self, 1, 6, 33); break;
        }
    }
    else
    {
        self->number = self->column / 2 + (self->row - 1) * 7 + 1;
        i32 ones = (i8) (self->number % 10);
        i32 d = (i8) (self->number / 10);
        i32 tens;
        asm("" : : "l"(tens));
        tens = d;
        asm("" : "+l"(tens));
        i32 t = 0x1a;
        if (d != 0) t = tens;
        asm("" : : "l"(ones), "l"(ones), "l"(ones), "l"(ones));
        self->sprites[7].value = t;
        self->sprites[8].value = ones;
    }
}

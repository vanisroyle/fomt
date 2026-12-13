#include "prelude.h"

struct Wave4Flags
{
    STRUCT_PAD(0x0000, 0x21AB);
    u8 pad0 : 4;
    u8 f36 : 2;
    u8 f32 : 2;
    u8 f0 : 2;
    u8 f1 : 2;
    u8 f2 : 2;
    u8 f3 : 2;
    u8 f4 : 2;
    u8 f5 : 2;
    u8 f6 : 2;
    u8 f7 : 2;
    u8 f8 : 2;
    u8 f9 : 2;
    u8 f10 : 2;
    u8 f11 : 2;
    u8 f12 : 2;
    u8 f13 : 2;
    u8 f14 : 2;
    u8 f15 : 2;
    u8 f16 : 2;
    u8 f17 : 2;
    u8 f18 : 2;
    u8 f19 : 2;
    u8 f20 : 2;
    u8 f21 : 2;
    u8 f22 : 2;
    u8 f23 : 2;
    u8 f24 : 2;
    u8 f25 : 2;
    u8 f26 : 2;
    u8 f27 : 2;
    u8 f28 : 2;
    u8 f29 : 2;
    u8 f30 : 2;
    u8 f31 : 2;
    u8 f33 : 2;
    u8 f34 : 2;
    u8 f35 : 2;
};

struct Wave4Scene
{
    STRUCT_PAD(0x00, 0x08);
    Wave4Flags * flags;
};

EC SECTION(".text.f3_0807A2AC") bool func_0807A2AC(Wave4Scene * self, u32 code)
{
    bool result = false;
    u32 level;
    switch (code / 10)
    {
    case 0: level = self->flags->f0; break;
    case 1: level = self->flags->f1; break;
    case 2: level = self->flags->f2; break;
    case 3: level = self->flags->f3; break;
    case 4: level = self->flags->f4; break;
    case 5: level = self->flags->f5; break;
    case 6: level = self->flags->f6; break;
    case 7: level = self->flags->f7; break;
    case 8: level = self->flags->f8; break;
    case 9: level = self->flags->f9; break;
    case 10: level = self->flags->f10; break;
    case 11: level = self->flags->f11; break;
    case 12: level = self->flags->f12; break;
    case 13: level = self->flags->f13; break;
    case 14: level = self->flags->f14; break;
    case 15: level = self->flags->f15; break;
    case 16: level = self->flags->f16; break;
    case 17: level = self->flags->f17; break;
    case 18: level = self->flags->f18; break;
    case 19: level = self->flags->f19; break;
    case 20: level = self->flags->f20; break;
    case 21: level = self->flags->f21; break;
    case 22: level = self->flags->f22; break;
    case 23: level = self->flags->f23; break;
    case 24: level = self->flags->f24; break;
    case 25: level = self->flags->f25; break;
    case 26: level = self->flags->f26; break;
    case 27: level = self->flags->f27; break;
    case 28: level = self->flags->f28; break;
    case 29: level = self->flags->f29; break;
    case 30: level = self->flags->f30; break;
    case 31: level = self->flags->f31; break;
    case 32: level = self->flags->f32; break;
    case 33: level = self->flags->f33; break;
    case 34: level = self->flags->f34; break;
    case 35: level = self->flags->f35; break;
    case 36: level = self->flags->f36; break;
    default: level = 0; break;
    }
    if (level <= code % 10)
        result = true;
    return result;
}

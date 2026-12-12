#include "prelude.h"
#include "utility/vec2.hh"

EC void FillMessageTiles(Vec2 dimensions, void * tiles, u32 color);
EC void DrawMessageTileString(Vec2 dimensions, void * tiles, u32 x, u32 y, char const * text);
EC void DrawFarmReportPanel(void * self) asm("func_08076EA8");

struct Wave3ReportRow
{
    i16 y;
    u16 pad2;
    char text[0x20];
    u32 bitmap;
    u8 drawn;
};

struct Wave3RowBitmap
{
    u32 unk0;
    u8 tiles[0x500];
    void Fill(u32 color) { FillMessageTiles(Vec2(20, 2), tiles, color); }
    void Draw(u32 x, u32 y, char const * text) { DrawMessageTileString(Vec2(20, 2), tiles, x, y, text); }
};

inline void Wave3DrawRowText(char const * text, Wave3RowBitmap & bitmap) { bitmap.Draw(0, 0, text); }

struct Wave3TextReport
{
    STRUCT_PAD(0x000, 0x590);
    i16 scroll;
    STRUCT_PAD(0x592, 0x5B8);
    Wave3ReportRow rows[120];
    Wave3RowBitmap bitmaps[1];
};

EC SECTION(".text.f3_08070CA4") u32 func_08070CA4(Wave3TextReport * self)
{
    i32 i = 0;
    while (self->rows[i].y >= 0 && self->rows[i].y + 0x30 < self->scroll)
    {
        self->rows[i].drawn = 0;
        i++;
    }
    for (; self->rows[i].y >= 0; i++)
    {
        if (self->rows[i].y <= self->scroll + 0xa0)
        {
            if (!self->rows[i].drawn)
            {
                u32 bitmap = self->rows[i].bitmap;
                self->bitmaps[bitmap].Fill(0);
                Wave3DrawRowText(self->rows[i].text, self->bitmaps[bitmap]);
                self->rows[i].drawn = 1;
            }
        }
        else
            self->rows[i].drawn = 0;
    }
    DrawFarmReportPanel(self);
    return 1;
}

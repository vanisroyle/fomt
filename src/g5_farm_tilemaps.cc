#include "field.hh"
#include "g5_graphics.hh"

struct G1MapState;
EC void ReloadMapTilemaps(G1MapState *);
// The variant is already in the fifth argument stack slot.
EC void DrawPreparedFarmPlot(u8 *, int, int, FieldPlot *) asm("MapGraphics_DrawFieldPlot");

struct FarmTilemap
{
    void * vtable;
    u32 map_id;
    STRUCT_PAD(8, 0x94);
    FieldPlot plots[7 * 12];
};

#define KEEP(value) asm("" : "+l"(value))
#define KEEP_HIGH(value) asm("" : "+h"(value))

EC SECTION(".text.g5_080CFBAC") void MapGraphics_ReloadFarmTilemaps(FarmTilemap * input)
{
    struct
    {
        Unk_Something const * outgoing_variant;
        FarmTilemap * graphics;
        int previous_row;
    } scratch;
    asm(".ifnc \"%0\", \"[sp]\"\n\t"
        ".error \"Field plot variant must be in the outgoing argument slot\"\n\t"
        ".endif" : : "m"(scratch.outgoing_variant));
    scratch.graphics = input;
    ReloadMapTilemaps(reinterpret_cast<G1MapState *>(input));
    register FarmTilemap * renderer asm("r1") = scratch.graphics;
    if (renderer->map_id != 62)
        return;

    register int row_zero asm("r0") = 0;
    KEEP(row_zero);
    register int row asm("sl") = row_zero;
    KEEP_HIGH(row);
    register FieldPlot * plots = renderer->plots;
    KEEP(plots);
    do
    {
        register int column asm("r4") = 0;
        KEEP(column);
        register int row_copy asm("r1") = row;
        KEEP(row_copy);
        row_copy *= 2;
        KEEP(row_copy);
        register int tile_row asm("r9") = row_copy;
        KEEP_HIGH(tile_row);
        register int next_row_low asm("r0") = 1;
        KEEP(next_row_low);
        next_row_low += row;
        KEEP(next_row_low);
        register int next_row asm("r8") = next_row_low;
        KEEP_HIGH(next_row);
        register int previous_row_low asm("r1") = row;
        KEEP(previous_row_low);
        scratch.previous_row = previous_row_low - 1;
        asm("" : : "m"(scratch.previous_row));
        register int south_row asm("r5") = next_row;
        KEEP(south_row);
        do
        {
            register int offset asm("r0") = tile_row;
            KEEP(offset);
            offset += row;
            KEEP(offset);
            offset *= 4;
            KEEP(offset);
            offset = column + offset;
            KEEP(offset);
            register FieldPlot * plot asm("r6") = plots + offset;
            KEEP(plot);
            register FieldPlot * center asm("r3") = plot;
            KEEP(center);
            register int valid asm("r0") = 0;
            KEEP(valid);
            if (column >= 0 && next_row >= 0 && column <= 11 && south_row <= 6)
                valid = 1;
            KEEP(valid);
            register FieldPlot const * south asm("r1");
            if (valid)
            {
                register int offset asm("r0") = south_row * 2;
                KEEP(offset);
                offset += south_row;
                KEEP(offset);
                offset *= 4;
                KEEP(offset);
                offset = column + offset;
                KEEP(offset);
                south = plots + offset;
            }
            else
                south = 0;
            KEEP(south);
            register int north_row asm("r2") = scratch.previous_row;
            KEEP(north_row);
            valid = 0;
            KEEP(valid);
            if (column >= 0 && north_row >= 0 && column <= 11 && north_row <= 6)
                valid = 1;
            KEEP(valid);
            register FieldPlot const * north asm("r2");
            if (valid)
            {
                register int offset asm("r0") = north_row * 2;
                KEEP(offset);
                offset += north_row;
                KEEP(offset);
                offset *= 4;
                KEEP(offset);
                offset = column + offset;
                KEEP(offset);
                north = plots + offset;
            }
            else
                north = 0;
            KEEP(north);
            register Unk_Something const * variant asm("r0") = center->method_0800AF5C(south, north);
            register int x asm("r1") = column * 2;
            asm("" : "+l"(x) : "l"(variant));
            scratch.outgoing_variant = variant;
            asm("" : : "m"(scratch.outgoing_variant));
            register FarmTilemap * output asm("r0") = scratch.graphics;
            KEEP(output);
            register int y asm("r2") = tile_row + 7;
            KEEP(y);
            DrawPreparedFarmPlot(reinterpret_cast<u8 *>(output), x, y, plot);
            ++column;
        } while (static_cast<u32>(column) <= 11);
        row = next_row;
        KEEP_HIGH(row);
    } while (static_cast<u32>(row) <= 6);
}

asm(".pushsection .text.g5_080CFBAC, \"ax\"\n\t"
    ".balign 4, 0\n\t"
    ".popsection");

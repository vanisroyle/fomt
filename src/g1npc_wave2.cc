#include "g1_map.hh"

struct MapDaylightColors
{
    u16 colors[16];
};

struct MapDaylightBlend
{
    u32 first : 5;
    u32 second : 5;

    // Stores a weight the caller already reduced to five bits.
    void SetMaskedFirst(u32 weight)
    {
        i8 * low = reinterpret_cast<i8 *>(this);
        *low = (*low & -0x20) | weight;
    }
};

typedef void (*MapDaylightBlendFunction)(MapDaylightColors *, MapDaylightColors const *, MapDaylightColors const *, MapDaylightBlend);

EC void BlendMapDaylightColors(MapDaylightColors *, MapDaylightColors const *, MapDaylightColors const *, MapDaylightBlend) asm("func_03000C2C");

// Blends the 15 background palettes between the two loaded daylight endpoints.
EC SECTION(".text.g1_080A5DFC") void func_080A5DFC(G1MapState * self, u32 first, u32 second) // 0x080A5DFC
{
    u32 i = 0;
    first &= 0x1f;
    MapDaylightColors const * to = (MapDaylightColors const *)self->palettes[1];
    MapDaylightColors const * from = (MapDaylightColors const *)self->palettes[0];
    MapDaylightColors * current = (MapDaylightColors *)self->palettes[2];
    for (; i < 15; i++)
    {
        MapDaylightBlend blend;
        blend.SetMaskedFirst(first);
        blend.second = second;
        // The original long call into IWRAM loads its target in r4 after the arguments.
        register MapDaylightColors * output asm("r0") = current;
        register MapDaylightColors const * first_colors asm("r1") = from;
        register MapDaylightColors const * second_colors asm("r2") = to;
        register MapDaylightBlend weights asm("r3") = blend;
        asm("" : "+l"(weights));
        register MapDaylightBlendFunction blend_colors asm("r4") = BlendMapDaylightColors;
        asm("" : "+l"(blend_colors) : "l"(output), "l"(first_colors), "l"(second_colors), "l"(weights));
        blend_colors(output, first_colors, second_colors, weights);
        to++;
        from++;
        current++;
    }
    self->palettes_dirty = true;
}

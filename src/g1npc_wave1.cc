#include "actor.hh"

struct SpecialDropRegion
{
    i32 map;
    i32 left;
    i32 top;
    i32 right;
    i32 bottom;
    i32 type;
};

extern SpecialDropRegion const gUnk_0810563C[8];

EC SECTION(".text.g1_080A45A8") i32 func_080A45A8(Location const * location) // 0x080A45A8
{
    i32 result = 7;
    i32 x = location->GetX() / 8;
    i32 y = location->GetY() / 8;
    i32 i = 0;
    u32 raw = *reinterpret_cast<u16 const *>(location);
    for (; i < 8; i++)
    {
        // Low 10 bits are Location::map.
        if (((raw << 22) >> 22) == gUnk_0810563C[i].map
            && x >= gUnk_0810563C[i].left && x <= gUnk_0810563C[i].right
            && y >= gUnk_0810563C[i].top && y <= gUnk_0810563C[i].bottom)
        {
            result = gUnk_0810563C[i].type;
            break;
        }
    }
    return result;
}

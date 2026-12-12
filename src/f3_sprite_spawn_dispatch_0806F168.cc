#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: compressed structure; matching build uses the original
// assembly in asm/code_0803EE94.s.
//
// func_0806F168 spawns a positioned sprite object into a scene's object
// list. The kind parameter selects the object type through the dispatch
// table; most kinds share the common sprite-object construction, while
// the special kinds build their type-specific entries. The spawn
// position is clamped to the visible area — horizontally into
// 0..0x200 and vertically into 0..0x160 after halving the incoming
// coordinates — and stored into the object before it is inserted into
// the scene's vector of sprite objects. The original is dominated by
// gcc2's inlined std::vector insert reallocation (the malloc/memmove
// sequences); the transcription compresses that bookkeeping into the
// plain insertion it implements.
//
// Parameters: object is the scene object, kind the spawn type plus two,
// x and y the doubled screen coordinates.

EC void *func_0805E824(void *, u32, u32);
EC void *__builtin_new(u32);
EC void __builtin_delete(void *);
EC void sub_0806FB8E(void *);

EC void SECTION(".text.f3_0806F168") func_0806F168(void * object, u32 kind, i32 x, i32 y)
{
    u8 * self = static_cast<u8 *>(object);

    // Out-of-range kinds and positions beyond the object capacity bail
    // out with no spawn.
    u16 capacity = *reinterpret_cast<u16 *>(self + 0xa0 + 0x20);
    if (static_cast<u32>(y) >= capacity)
    {
        return;
    }
    if (kind - 2 > 0x23)
    {
        return;
    }

    // Halve the incoming coordinates and clamp to the visible area.
    i32 halfX = x / 2;
    i32 halfY = y / 2;
    if (halfX < 0)
    {
        halfX = 0;
    }
    else if (halfX > 0x200)
    {
        halfX = 0x200;
    }
    if (halfY < 0)
    {
        halfY = 0;
    }
    else if (halfY > 0x160)
    {
        halfY = 0x160;
    }

    // Construct the sprite object for the kind. The special kinds build
    // their type-specific entries; the shared kinds use the common
    // sprite animator construction.
    void * sprite = __builtin_new(0x14);
    u32 variant = 0x80;
    switch (kind - 2)
    {
    case 0:
    case 5:
    case 6:
    case 9:
        variant = 0x80;
        break;
    case 7:
    case 8:
        variant = 0x100;
        break;
    case 15:
        variant = 0x180;
        break;
    default:
        variant = 0x80;
        break;
    }
    sprite = func_0805E824(sprite, variant, 0);
    if (sprite == 0)
    {
        __builtin_delete(sprite);
        return;
    }

    // Store the clamped spawn position into the object.
    *reinterpret_cast<i32 *>(static_cast<u8 *>(sprite)) = halfX;
    *reinterpret_cast<i32 *>(static_cast<u8 *>(sprite) + 4) = halfY;

    // Insert the object into the scene's sprite object vector. The
    // original performs the vector's reallocation, element move and
    // free inline; compressed here into the insertion it implements.
    u32 * vectorData = reinterpret_cast<u32 *>(self + 0x20);
    u32 count = vectorData[1];
    u32 * elements = reinterpret_cast<u32 *>(vectorData[0]);
    elements[count] = reinterpret_cast<u32>(sprite);
    vectorData[1] = count + 1;

    sub_0806FB8E(object);
}

#endif

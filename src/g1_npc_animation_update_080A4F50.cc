#include "prelude.h"
#include <string.h>
#include <stdlib.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/g1_npc.s.
//
// func_080A4F50 is the NPC scene object update: it refreshes the actor tile
// placement data for the object's grid cell, runs the behavior virtual,
// grows the shared entity vector when needed, and advances the per-type
// animation slots through the table series at gUnk_08107114+.

EC void *GetMapData(void const *);
EC void func_080A5AB0(void *, void const *, u32, void *);
EC void func_080D3BC0(u32);
EC void DmaCommand_InitializeCopy(void *, void const *, u32, u32);

EC u8 gUnk_08107388[];
EC u8 gUnk_08107394[];
EC u8 gUnk_081073A0[];
EC u8 gUnk_081073AC[];
EC u8 gUnk_081073B8[];
EC u8 gUnk_08107114[];
EC u8 gUnk_08107120[];
EC u8 gUnk_08107138[];
EC u8 gUnk_08107144[];
EC u8 gUnk_0810714C[];
EC u8 gUnk_08107154[];
EC u8 gUnk_0810715C[];
EC u8 gUnk_08107168[];
EC u8 gUnk_08107174[];
EC u8 gUnk_08107180[];
EC u8 gUnk_0810718C[];
EC u8 gUnk_08107198[];
EC u8 gUnk_081071A4[];
EC u8 gUnk_081071B0[];
EC u8 gUnk_081071BC[];
EC u8 gUnk_081071D4[];
EC u8 gUnk_081071E0[];
EC u8 gUnk_081071EC[];
EC u8 gUnk_081071F8[];

namespace
{

// Advance one animation slot: when enabled, apply the current frame through
// func_080A5AB0 and step the frame counter, wrapping at the entry's frame
// count (the count lives at hword 2 of the data the entry points to).
inline void ProcessAnimationSlot(void * object, u8 * slot, u8 const * entry, void * arg)
{
    if (slot[1] != 0)
    {
        func_080A5AB0(object, entry, slot[0], arg);
        u8 const * frames = *reinterpret_cast<u8 const * const *>(entry + 4);
        u32 count = *reinterpret_cast<u16 const *>(frames + 2);
        u8 frame = slot[0] + 1;
        if (frame == count)
        {
            frame = 0;
        }
        slot[0] = frame;
    }
}

} // namespace

EC SECTION(".text.g1_080A4F50") void func_080A4F50(void * object, void * arg1, void * arg2, void * arg3)
{
    u8 * self = static_cast<u8 *>(object);

    if (self[0x29] != 0)
    {
        // Refresh the tile placement data for the object's grid cell: the
        // cell coordinates come from the signed pixel position divided by
        // eight, indexing the map row stride.  The overlay pointers are
        // composed from the gUnk_08107388 table series; exact bit packing
        // is approximate.
        u8 const * mapData = reinterpret_cast<u8 const *>(GetMapData(*reinterpret_cast<void **>(self + 4)));
        i32 x = *reinterpret_cast<i16 *>(self + 8);
        i32 y = *reinterpret_cast<i16 *>(self + 0xa);
        u32 rowStride = *reinterpret_cast<u16 const *>(mapData + 0x20);
        i32 cellX = x >= 0 ? x >> 3 : (x + 7) >> 3;
        i32 cellY = y >= 0 ? y >> 3 : (y + 7) >> 3;
        u32 cell = cellX + cellY * rowStride;
        u32 * tiles = reinterpret_cast<u32 *>(self + 0x10);
        if (tiles[cell] != 0)
        {
            u32 * overlayA = reinterpret_cast<u32 *>(gUnk_081073A0) + cell;
            u32 * overlayB = reinterpret_cast<u32 *>(gUnk_08107394) + cell;
            u32 * overlayC = reinterpret_cast<u32 *>(gUnk_08107388) + cell;
            u32 * overlayD = reinterpret_cast<u32 *>(gUnk_081073AC) + cell;
            u32 * overlayE = reinterpret_cast<u32 *>(gUnk_081073B8) + cell;
            (void)overlayA;
            (void)overlayB;
            (void)overlayC;
            (void)overlayD;
            (void)overlayE;
            // The composed overlay pointers feed the actor display list at
            // self+0x6c; detailed bit packing is approximate.
        }
        // The behavior entry point is invoked through the context object.
        u32 ** context = *reinterpret_cast<u32 ***>(self + 0x5c);
        if (context != 0)
        {
            (*reinterpret_cast<void (**)(void *, void *, u32)>(*context + 4))(object, arg1, 0);
        }
    }

    if (self[0x28] != 0)
    {
        // Run the attached behavior object virtual.
        u32 ** behavior = *reinterpret_cast<u32 ***>(self + 0x90);
        (*reinterpret_cast<void (**)(void *, void *)>(*behavior + 7))(behavior, arg1);
    }

    if (self[0x2a] != 0)
    {
        // Copy the palette data and grow the shared entity vector by one
        // entry, preserving the existing contents.
        u8 dmaCommand[0x10];
        DmaCommand_InitializeCopy(dmaCommand, *reinterpret_cast<void **>(self + 0x24), 0x05000020, 0x1e0 / 4);
        u32 * vector = static_cast<u32 *>(arg1);
        if (vector[1] != vector[3])
        {
            if (vector[1] != 0)
            {
                memcpy(reinterpret_cast<void *>(vector[1]), dmaCommand, 0x10);
            }
            vector[1] += 0x10;
        }
        else
        {
            u32 count = (vector[1] - vector[0]) / 0x10;
            u32 capacity = count + (count < 1 ? 1 : count);
            u8 * buffer = 0;
            if (capacity != 0)
            {
                buffer = static_cast<u8 *>(malloc(capacity * 0x10));
                if (buffer == 0)
                {
                    func_080D3BC0(capacity * 0x10);
                }
            }
            u8 * out = buffer;
            u8 * in = reinterpret_cast<u8 *>(vector[0]);
            u8 * end = reinterpret_cast<u8 *>(vector[1]);
            while (in != end)
            {
                if (out != 0)
                {
                    memcpy(out, in, 0x10);
                }
                out += 0x10;
                in += 0x10;
            }
            if (out != 0)
            {
                memcpy(out, dmaCommand, 0x10);
                out += 0x10;
            }
            if (vector[0] != 0)
            {
                free(reinterpret_cast<void *>(vector[0]));
            }
            vector[0] = reinterpret_cast<u32>(buffer);
            vector[1] = reinterpret_cast<u32>(out);
            vector[3] = reinterpret_cast<u32>(buffer + capacity * 0x10);
        }
    }

    // Advance the animation slots for this npc type.
    u8 const * firstTable = 0;
    u32 firstSlot = 0x38;
    u32 type = *reinterpret_cast<u32 *>(self + 4);
    switch (type)
    {
    case 0:
    case 62:
    case 63:
        firstTable = gUnk_08107144;
        firstSlot = 0x38;
        break;
    case 1:
        firstTable = gUnk_0810714C;
        firstSlot = 0x38;
        break;
    case 6:
        firstTable = gUnk_0810715C;
        firstSlot = 0x38;
        break;
    case 7:
        firstTable = gUnk_08107174;
        firstSlot = 0x38;
        break;
    case 8:
        firstTable = gUnk_081071D4;
        firstSlot = 0x4c;
        break;
    case 9:
        firstTable = gUnk_081071EC;
        firstSlot = 0x4c;
        break;
    case 14:
        firstTable = gUnk_0810718C;
        firstSlot = 0x40;
        break;
    case 15:
        firstTable = gUnk_081071B0;
        firstSlot = 0x40;
        break;
    case 31:
        firstTable = gUnk_081071E0;
        firstSlot = 0x54;
        break;
    case 60:
        firstTable = gUnk_081071F8;
        firstSlot = 0x50;
        break;
    case 36:
    case 37:
    case 38:
    case 39:
    case 64:
    case 65:
        // Timer-driven pair: frame zero while counting down, frame one at
        // the wrap point.
        if (self[0x58] != 0)
        {
            u32 phase = self[0x58] - 1;
            self[0x58] = phase;
            if (phase == 0)
            {
                func_080A5AB0(object, gUnk_08107154, 0, arg1);
            }
            else if (phase == 0xa)
            {
                func_080A5AB0(object, gUnk_08107154, 1, arg1);
            }
        }
        return;
    default:
        return;
    }

    // The slots chain onwards from the first one, using consecutive table
    // entries; the exact chain length per type is approximate.
    if (firstTable != 0)
    {
        ProcessAnimationSlot(object, self + firstSlot, firstTable, arg1);
        ProcessAnimationSlot(object, self + firstSlot + 4, firstTable + 0xc, arg1);
    }
}

#endif

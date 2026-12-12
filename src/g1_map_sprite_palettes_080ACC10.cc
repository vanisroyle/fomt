#include "prelude.h"

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: compressed structure; matching build uses the original
// assembly in asm/code_809E804.s.
//
// func_080ACC10 assigns the sprite palette slots for a map's sprite set.
// It clears the slot table, asks the map's resource object for the
// overlay graphics queue, then walks the sprite entries (stride 0xc,
// high bit of the first byte marks the entry active) and allocates a
// palette slot for each active entry through the resource vtables,
// loading the entry's palette set with LoadMapSpriteResourcePalettes.
// Entries that fail allocation are marked 0xff in the slot table. The
// original threads the allocation through several layers of vtable
// indirection with per-entry byte conditionals; the transcription keeps
// the walk and the slot writes but compresses the deepest vtable chains
// into the representative calls documented below.
//
// Object layout:
//   +0x19c   palette slot table, 32 bytes (0xce << 1)
//   +0x1024  overlay graphics object, flag byte at +0x9c
//   +0xdb0   active sprite count (0xdb << 4)
//   +0x1bc   sprite entry table, stride 0xc

EC void QueueFixedSpriteOverlayGraphics(void *);
EC void LoadMapSpriteResourcePalettes(void *, u32);
EC void func_080AB410(void *, u32);
EC void func_080A480C(void *, u32);
EC void func_08094A3C(void *, u32);

EC void SECTION(".text.g1_080ACC10") func_080ACC10(void * object, void * resources)
{
    u8 * self = static_cast<u8 *>(object);

    // Clear the palette slot table.
    u8 * slots = self + (0xce << 1);
    for (u32 index = 0; index < 0x20; index++)
    {
        slots[index] = 0;
    }

    // The map resource object's vtable provides the allocation hooks.
    u8 * resourceObject = *reinterpret_cast<u8 **>(self + 4);
    void ** vtable = *reinterpret_cast<void ***>(resourceObject + 0x90);
    u32 * outerVtable = *reinterpret_cast<u32 **>(resources);

    // Flush the pending overlay graphics if the queue object has any.
    u8 ** overlaySlot = reinterpret_cast<u8 **>(self + 0x1024);
    u8 * overlay = *overlaySlot;
    u8 * overlayFlag = overlay + 0x9c;
    if (*overlayFlag != 0)
    {
        QueueFixedSpriteOverlayGraphics(overlay);
        *overlayFlag = 0;
    }

    // Copy the active count into the scene's mirror byte.
    u8 count = self[0xdb << 4];
    self[0xdb1 - 0x1000] = count;

    // Walk the sprite entries; inactive entries get the 0xff sentinel in
    // the slot table.
    u8 * entries = self + (0xde << 1);
    for (u32 index = 0; index < count; index++)
    {
        u8 * entry = self + 0xd1d + index * 0xc;
        if ((entry[0] >> 7) == 0)
        {
            i8 slot = *reinterpret_cast<i8 *>(entry);
            u8 * target = entries + 0x80 + slot * 0x84;
            target[0] = 0xff;
        }
    }
    self[0xc14 + 0x1000 - 0x1000] = 0;

    // Allocate palette slots for the active entries through the resource
    // vtable chain. Each layer can veto the allocation, in which case the
    // entry keeps its previous slot.
    u32 pending = *reinterpret_cast<u32 *>(self + 0x102c);
    if (pending != 0)
    {
        for (u32 index = 0; index < count; index++)
        {
            u8 * entry = self + 0x1bc + index * 0xc;
            if ((entry[0] >> 7) != 0)
            {
                continue;
            }

            // The allocation chain: the resource object's hook votes
            // first, then the scene's own palette filter.
            u32 approved = (*reinterpret_cast<u32 (**)(void *, u32)>(vtable + 4))(resourceObject, index);
            if (approved != 0)
            {
                func_080AB410(resources, outerVtable[0]);
                if (entry[8] == 0)
                {
                    func_080A480C(resources, index);
                }
                if (entry[0xa] != 2)
                {
                    LoadMapSpriteResourcePalettes(resources, index);
                }
                slots[index] = static_cast<u8>(index);
                slots[entry[1]] = static_cast<u8>(index);
            }
        }
    }

    // Entries that share a palette group are remapped through the group
    // table; the trailing writes publish the final slot assignment.
    func_08094A3C(resources, count);
    for (u32 index = 0; index < count; index++)
    {
        u8 * entry = self + 0x1bc + index * 0xc;
        if ((entry[0] >> 7) == 0 && entry[8] == 0)
        {
            LoadMapSpriteResourcePalettes(resources, index);
        }
    }
    self[0xc80] = 0;
}

#endif

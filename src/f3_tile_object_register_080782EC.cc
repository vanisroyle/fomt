#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_080782EC registers a packed map object position into the scene's
// tile-object structures.  The position record's low 10 bits select a hit
// rectangle table; the packed x/y fields are tested against each rectangle
// and the matching rectangle payload (or a type-range default) becomes the
// registration key.  Keys live in a sorted binary tree at object+0x1dc and
// each registration appends a 7-word entry to the vector at object+0x1cc.

EC void func_0805E824(void *, void *, u32, u32);
EC void func_080E3054(void *, void *, void *, void *);
EC void func_080D3BC0(u32);
EC void *malloc(u32);
EC void free(void *);

EC u8 gUnk_080FD3A0[];
EC u8 gUnk_080FD540[];
EC u8 gUnk_080FD548[];

static SECTION(".text.f3_080782EC") void PushTileObjectEntry080782EC(u8 * vectorOwner, u32 const * entry)
{
    u8 ** vector = reinterpret_cast<u8 **>(vectorOwner);
    u8 * finish = vector[1];
    if (finish != vector[3])
    {
        if (finish != 0)
        {
            memcpy(finish, entry, 0x1c);
        }
        vector[1] = finish + 0x1c;
        return;
    }

    u32 count = (finish - vector[0]) / 0x1c;
    u32 grow = count >= 1 ? count : 1;
    u32 newCount = count + grow;
    u8 * storage = 0;
    u32 bytes = 0;
    if (newCount != 0)
    {
        bytes = newCount * 0x1c;
        storage = static_cast<u8 *>(malloc(bytes));
        if (storage == 0)
        {
            func_080D3BC0(bytes);
        }
    }

    u8 * src = vector[0];
    u8 * dst = storage;
    while (src != finish)
    {
        if (dst != 0)
        {
            memcpy(dst, src, 0x1c);
        }
        src += 0x1c;
        dst += 0x1c;
    }

    if (grow == 1)
    {
        if (dst != 0)
        {
            memcpy(dst, entry, 0x1c);
        }
        dst += 0x1c;
    }
    else
    {
        for (u32 i = 0; i < grow; i++)
        {
            if (dst != 0)
            {
                memcpy(dst, entry, 0x1c);
            }
            dst += 0x1c;
        }
    }

    u8 * end = vector[1];
    if (vector[0] != 0)
    {
        free(vector[0]);
    }
    vector[0] = storage;
    vector[1] = dst;
    vector[3] = storage + bytes;
}

EC SECTION(".text.f3_080782EC") void func_080782EC(void * object, u16 const * position, u32 index)
{
    u8 * self = static_cast<u8 *>(object);

    if (index >= *reinterpret_cast<u16 *>(self + 0x1bc))
    {
        return;
    }

    u8 const * key = 0;
    u32 type = position[0] & 0x3ff;
    if (type <= 0x33)
    {
        u8 const * tableEntry = gUnk_080FD3A0 + type * 8;
        u16 const * rectangle = *reinterpret_cast<u16 *const *>(tableEntry + 4);
        if (rectangle != 0)
        {
            i16 x = static_cast<i16>(((position[1] & 0x3ff) << 6) | (reinterpret_cast<u8 const *>(position)[1] >> 2));
            i16 y = static_cast<i16>(((position[2] & 0x3ff) << 6) | (reinterpret_cast<u8 const *>(position)[3] >> 2));
            while (rectangle[0] < rectangle[2] && rectangle[1] < rectangle[3])
            {
                if (rectangle[0] <= x && x < rectangle[2] && rectangle[1] <= y && y < rectangle[3])
                {
                    key = reinterpret_cast<u8 const *>(rectangle) + 8;
                    break;
                }
                rectangle += 6;
            }
        }
        if (key == 0)
        {
            key = tableEntry;
        }
    }
    else if (type - 0x34 <= 0xff)
    {
        key = gUnk_080FD540;
    }
    else if (type - 0x134 <= 0xff)
    {
        key = gUnk_080FD548;
    }

    if (key == 0)
    {
        return;
    }

    // Locate the key in the sorted tree at object+0x1dc.  Nodes store their
    // two key bytes at +0x10/+0x11, the left child at +8 and right at +0xc.
    u8 * tree = self + 0x1dc;
    u8 * header = *reinterpret_cast<u8 **>(tree + 4);
    u8 * parent = header;
    u8 * node = *reinterpret_cast<u8 **>(header + 4);
    while (node != 0)
    {
        bool goRight;
        if (node[0x10] < key[0])
        {
            goRight = true;
        }
        else if (key[0] < node[0x10])
        {
            goRight = false;
        }
        else
        {
            goRight = node[0x11] < key[1];
        }
        if (goRight)
        {
            node = *reinterpret_cast<u8 **>(node + 0xc);
        }
        else
        {
            parent = node;
            node = *reinterpret_cast<u8 **>(node + 8);
        }
    }

    u8 * position2 = parent;
    bool insert;
    if (position2 == header)
    {
        insert = true;
    }
    else if (key[0] < position2[0x10])
    {
        insert = true;
    }
    else if (position2[0x10] < key[0])
    {
        insert = false;
    }
    else
    {
        insert = key[1] < position2[0x11];
    }

    if (insert)
    {
        u8 keyCopy[8] = {};
        *reinterpret_cast<u32 *>(keyCopy) = *reinterpret_cast<u32 const *>(key);
        u8 * positionCopy = position2;
        u8 * inserted[1] = {};
        func_080E3054(inserted, tree, &positionCopy, keyCopy);
        position2 = inserted[0];
    }

    u32 useCount = position2[0x14];
    position2[0x14] = useCount + 1;

    u32 renderData[5];
    func_0805E824(renderData, self + 0x19c, 0x100, index);

    u32 entry[7];
    entry[0] = ((useCount << 0x18) >> 0x15) + key[0];
    entry[1] = key[1];
    memcpy(entry + 2, renderData, sizeof(renderData));
    PushTileObjectEntry080782EC(self + 0x1cc, entry);
}

#endif

#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_08096B88 refreshes the inventory slot panel: it rebuilds each slot's
// animated icon entry (wrapped items use icon 0x160, foods and articles use
// their own icon ids), clears unused slots, rewrites the special slot count
// tile positions in the tilemap at object+0x2bd0, queues the tilemap copy
// to the BG at 0x0600f800, and updates the paging state bytes.

EC void __12RucksackItem(void *);
EC u8 IsEmpty__C12RucksackItem(void *);
EC u8 IsWrapped__C12RucksackItem(void *);
EC u32 GetKind__C12RucksackItem(void *);
EC void GetFood__C12RucksackItem(void *, void *);
EC u32 GetIconId__C4Food(void *);
EC u32 GetArticle__C12RucksackItem(void *);
EC u32 GetIconId__C7Article(u32);
EC u8 func_08096EE8(void *, void *, u32, u32);
EC void InventoryMenu_SetAnimatedResourceSlotEntry(void *, u32, void const *, u32, u32);
EC void ClearRightInventorySlotCount(void *, u32);
EC void *HardwareContext_GetDmaQueue(void *);
EC void DmaCommand_InitializeCopy(void *, void const *, void const *, u32);
EC void func_080D3BC0(u32);
EC void *malloc(u32);
EC void free(void *);

EC u8 gUnk_086678A0[];
EC u8 gInventorySpecialSlotCountPosition[];

static SECTION(".text.f3_08096B88") void PushDmaCommand08096B88(u8 * vectorOwner, u32 const * command)
{
    u8 ** vector = reinterpret_cast<u8 **>(vectorOwner);
    u8 * finish = vector[1];
    if (finish != vector[3])
    {
        if (finish != 0)
        {
            memcpy(finish, command, 0x10);
        }
        vector[1] = finish + 0x10;
        return;
    }

    u32 count = (finish - vector[0]) / 0x10;
    u32 grow = count >= 1 ? count : 1;
    u32 newCount = count + grow;
    u8 * storage = 0;
    u32 bytes = 0;
    if (newCount != 0)
    {
        bytes = newCount * 0x10;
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
            memcpy(dst, src, 0x10);
        }
        src += 0x10;
        dst += 0x10;
    }
    if (grow == 1)
    {
        if (dst != 0)
        {
            memcpy(dst, command, 0x10);
        }
        dst += 0x10;
    }
    else
    {
        for (u32 i = 0; i < grow; i++)
        {
            if (dst != 0)
            {
                memcpy(dst, command, 0x10);
            }
            dst += 0x10;
        }
    }

    if (vector[0] != 0)
    {
        free(vector[0]);
    }
    vector[0] = storage;
    vector[1] = dst;
    vector[3] = storage + bytes;
}

EC SECTION(".text.f3_08096B88") void func_08096B88(void * object)
{
    u8 * self = static_cast<u8 *>(object);

    u8 item[0x18];
    __12RucksackItem(item);

    u32 slotCount = 8;
    if (self[0x2b90] == 0)
    {
        slotCount = *reinterpret_cast<u32 *>(self + 0x2ba0);
    }

    for (u32 slot = 0; slot < slotCount; slot++)
    {
        u8 mode = self[0x2b90];
        u32 flags = func_08096EE8(object, item, mode, slot);
        if (IsEmpty__C12RucksackItem(item) != 0)
        {
            ClearRightInventorySlotCount(*reinterpret_cast<void **>(self + 0x7c), slot);
            continue;
        }

        u32 iconId;
        if (IsWrapped__C12RucksackItem(item) != 0)
        {
            iconId = 0x160;
        }
        else if (GetKind__C12RucksackItem(item) == 0)
        {
            u8 food[0x10];
            GetFood__C12RucksackItem(food, item);
            iconId = GetIconId__C4Food(food);
        }
        else
        {
            iconId = GetIconId__C7Article(GetArticle__C12RucksackItem(item));
        }
        InventoryMenu_SetAnimatedResourceSlotEntry(*reinterpret_cast<void **>(self + 0x7c), slot, gUnk_086678A0, iconId, flags);
    }
    for (u32 slot = slotCount; slot <= 7; slot++)
    {
        ClearRightInventorySlotCount(*reinterpret_cast<void **>(self + 0x7c), slot);
    }

    u32 positions = 8;
    if (self[0x2b90] == 0)
    {
        positions = *reinterpret_cast<u16 *>(self + 0x2ba0);
    }
    u16 fillTile = self[0x2b90] == 0 ? 0x101c : 3;

    // Active positions get the 0x101c tile pair over two rows.
    if (positions != 0)
    {
        for (u32 slot = 1; slot <= positions; slot++)
        {
            u8 const * position = gInventorySpecialSlotCountPosition + slot * 4;
            u32 x = static_cast<u8>(position[0] + 0xf);
            u32 y = position[1];
            u16 * first = reinterpret_cast<u16 *>(self + y * 0x40 + (x + 1) * 2 + 0x2bd0);
            u16 * second = reinterpret_cast<u16 *>(self + y * 0x40 + x * 2 + 0x2bd0);
            for (i32 row = 1; row >= 0; row--)
            {
                second[0] = 0x101c;
                first[0] = 0x101c;
                first += 0x20;
                second += 0x20;
            }
        }
    }

    // Inactive positions get the empty tile 3.
    if (positions <= 7)
    {
        for (u32 slot = positions + 1; slot <= 8; slot++)
        {
            u8 const * position = gInventorySpecialSlotCountPosition + slot * 4;
            u32 x = static_cast<u8>(position[0] + 0xf);
            u32 y = position[1];
            u16 * first = reinterpret_cast<u16 *>(self + y * 0x40 + (x + 1) * 2 + 0x2bd0);
            u16 * second = reinterpret_cast<u16 *>(self + y * 0x40 + x * 2 + 0x2bd0);
            for (i32 row = 1; row >= 0; row--)
            {
                second[0] = 3;
                first[0] = 3;
                first += 0x20;
                second += 0x20;
            }
        }
    }

    for (u32 row = 0; row <= 1; row++)
    {
        u16 * tiles = reinterpret_cast<u16 *>(self + 0x2c32 + row * 0x40);
        tiles[0] = fillTile;
        tiles[1] = fillTile;
    }

    u32 command[4];
    DmaCommand_InitializeCopy(command, self + 0x2bd0, reinterpret_cast<const void *>(0x0600f800), 0x300);
    PushDmaCommand08096B88(static_cast<u8 *>(HardwareContext_GetDmaQueue(object)), command);

    self[0x369] = self[0x2b90];
    self[0x36a] = 0xd;
    self[0x36b] = 8;
    self[0x2ba4] = 0;
    self[0x2ba5] = 0xff;
    self[0x2ba6] = 0xff;
    if (self[0x2b90] == 0)
    {
        self[0x2ba4] = 8;
        u32 mode = *reinterpret_cast<u32 *>(self + 0x2ba0);
        if (mode == 2)
        {
            self[0x2ba5] = 0xfc;
            self[0x2ba6] = 0xf0;
        }
        else if (mode == 4)
        {
            self[0x2ba6] = 0xf0;
        }
    }
}

#endif

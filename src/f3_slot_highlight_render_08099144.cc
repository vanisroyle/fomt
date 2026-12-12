#include "prelude.h"
#include <string.h>
#include <stdlib.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_08099144 draws the organize-mode slot highlight sprites: the grid
// slots for one bitmask, the shifted slots for a second, and the extra row
// markers when the all-slots mode is active.

EC void *HardwareContext_GetDmaQueue(void *);
EC void *HardwareContext_GetOamBuffer(void *);
EC u32 func_0805E8F0(void *);
EC void func_0805E99C(void *, u32, u32, void *);
EC u32 TileHandle_GetTileIndex(void *, u32);
EC u32 ResourceHandle_GetIndex(u32);
EC void DmaCommand_InitializeCopy(void *, u32, u32, u32);
EC void func_080D3BC0(u32);

EC u8 gInventorySpecialSlotPosition[];

static SECTION(".text.f3_08099144") void PushDmaCommand08099144(u8 * queue, u32 const * command)
{
    u8 * tail = *reinterpret_cast<u8 **>(queue + 4);
    if (tail != *reinterpret_cast<u8 **>(queue + 0xc))
    {
        if (tail != 0)
        {
            memcpy(tail, command, 0x10);
        }
        *reinterpret_cast<u8 **>(queue + 4) = tail + 0x10;
        return;
    }

    u8 * end = tail;
    u32 capacity = 1;
    u32 count = (end - *reinterpret_cast<u8 **>(queue)) / 0x10;
    u32 total = count + (count < 1 ? capacity : count < capacity ? capacity : count);
    u32 bytes = 0;
    u8 * buffer = 0;
    if (total != 0)
    {
        bytes = total * 0x10;
        buffer = static_cast<u8 *>(malloc(bytes));
        if (buffer == 0)
        {
            func_080D3BC0(bytes);
        }
    }
    u8 * out = buffer;
    u8 * in = *reinterpret_cast<u8 **>(queue);
    while (in != end)
    {
        if (out != 0)
        {
            memcpy(out, in, 0x10);
        }
        in += 0x10;
        out += 0x10;
    }
    if (capacity == 1)
    {
        if (out != 0)
        {
            memcpy(out, command, 0x10);
        }
        out += 0x10;
    }
    else
    {
        u32 n = capacity;
        u8 * at = out;
        while (n != 0)
        {
            if (at != 0)
            {
                memcpy(at, command, 0x10);
            }
            n -= 1;
            at += 0x10;
        }
        out = at;
    }
    u8 * head = *reinterpret_cast<u8 **>(queue);
    if (head != 0)
    {
        free(head);
    }
    *reinterpret_cast<u8 **>(queue) = buffer;
    *reinterpret_cast<u8 **>(queue + 4) = out;
    *reinterpret_cast<u8 **>(queue + 0xc) = buffer + bytes;
}

EC SECTION(".text.f3_08099144") void func_08099144(void * object, u32 maskA, u32 maskB, u32 mode)
{
    u8 * self = static_cast<u8 *>(object);
    maskA &= 0xffff;
    maskB &= 0xffff;
    mode &= 0xff;

    u8 sprite[0x1c] = {};
    u32 frame[8] = {};

    u8 * animator = self + 0x270;
    self[0x2a0] = static_cast<u8>(func_0805E8F0(animator));
    u32 tileset = *reinterpret_cast<u32 *>(animator);
    u32 frameEntry = *reinterpret_cast<u32 *>(self + 0x274 + static_cast<u16>(*reinterpret_cast<u16 *>(animator + 0xc)) * 4);
    u32 command[4];
    (*reinterpret_cast<void (**)(void *, u32, u32)>(*reinterpret_cast<void ***>(tileset) + 4))(command, frameEntry, *reinterpret_cast<u16 *>(animator + 0xc));
    memcpy(frame, command, 0x20);
    memcpy(sprite, self + 0x284, 0x1c);
    *reinterpret_cast<u16 *>(sprite + 6) = static_cast<u16>(TileHandle_GetTileIndex(self + 0x318, *reinterpret_cast<u32 *>(self + 0x31c)));
    *reinterpret_cast<u16 *>(sprite + 4) = static_cast<u16>(ResourceHandle_GetIndex(*reinterpret_cast<u32 *>(self + 0x324)));
    *reinterpret_cast<u16 *>(sprite + 8) = 2;
    sprite[0x18] = 1;

    if ((self[0x2a0] & 2) != 0 && frame[2] != 0)
    {
        u8 * queue = static_cast<u8 *>(HardwareContext_GetDmaQueue(object));
        u32 tileIndex = TileHandle_GetTileIndex(self + 0x318, *reinterpret_cast<u32 *>(self + 0x31c));
        DmaCommand_InitializeCopy(command, frame[0], tileIndex * 0x20 + 0x06010000, frame[2]);
        PushDmaCommand08099144(queue, command);
    }

    // Grid slots for the first mask.
    for (u32 i = 0; i < 7; i++)
    {
        if (((maskA >> i) & 1) == 0)
        {
            continue;
        }
        u8 const * position = gInventorySpecialSlotPosition + (i + 1) * 4;
        *reinterpret_cast<u16 *>(sprite) = position[0] + 8;
        *reinterpret_cast<u16 *>(sprite + 2) = position[1];
        void * oam = HardwareContext_GetOamBuffer(object);
        func_0805E99C(oam, frame[0], frame[0] != 0 ? static_cast<u16>(frame[1]) : 0, sprite);
    }

    // The combined eighth slot marker.
    if ((maskA & 0xf80) != 0)
    {
        u8 const * position = gInventorySpecialSlotPosition + 0x20;
        *reinterpret_cast<u16 *>(sprite) = position[0] + 8;
        *reinterpret_cast<u16 *>(sprite + 2) = position[1];
        void * oam = HardwareContext_GetOamBuffer(object);
        func_0805E99C(oam, frame[0], frame[0] != 0 ? static_cast<u16>(frame[1]) : 0, sprite);
    }

    if (mode != 1)
    {
        // Shifted grid slots for the second mask.
        for (u32 i = 0; i < 8; i++)
        {
            if (((maskB >> i) & 1) == 0)
            {
                continue;
            }
            u8 const * position = gInventorySpecialSlotPosition + (i + 1) * 4;
            *reinterpret_cast<u16 *>(sprite) = position[0] + 0x80;
            *reinterpret_cast<u16 *>(sprite + 2) = position[1];
            void * oam = HardwareContext_GetOamBuffer(object);
            func_0805E99C(oam, frame[0], frame[0] != 0 ? static_cast<u16>(frame[1]) : 0, sprite);
        }
        return;
    }

    // All-slots mode: the extra-row markers use the second animator.
    animator = self + 0x2a8;
    self[0x2d8] = static_cast<u8>(func_0805E8F0(animator));
    tileset = *reinterpret_cast<u32 *>(animator);
    frameEntry = *reinterpret_cast<u32 *>(self + 0x2ac + static_cast<u16>(*reinterpret_cast<u16 *>(animator + 0xc)) * 4);
    (*reinterpret_cast<void (**)(void *, u32, u32)>(*reinterpret_cast<void ***>(tileset) + 4))(command, frameEntry, *reinterpret_cast<u16 *>(animator + 0xc));
    memcpy(frame, command, 0x20);
    memcpy(sprite, self + 0x2bc, 0x1c);
    *reinterpret_cast<u16 *>(sprite + 6) = static_cast<u16>(TileHandle_GetTileIndex(self + 0x328, *reinterpret_cast<u32 *>(self + 0x32c)));
    *reinterpret_cast<u16 *>(sprite + 4) = static_cast<u16>(ResourceHandle_GetIndex(*reinterpret_cast<u32 *>(self + 0x324)));
    *reinterpret_cast<u16 *>(sprite + 8) = 2;
    sprite[0x18] = 1;

    if ((self[0x2d8] & 2) != 0 && frame[2] != 0)
    {
        u8 * queue = static_cast<u8 *>(HardwareContext_GetDmaQueue(object));
        u32 tileIndex = TileHandle_GetTileIndex(self + 0x328, *reinterpret_cast<u32 *>(self + 0x32c));
        DmaCommand_InitializeCopy(command, frame[0], tileIndex * 0x20 + 0x06010000, frame[2]);
        PushDmaCommand08099144(queue, command);
    }

    for (u32 i = 0; i < 5; i++)
    {
        if (((maskA >> (i + 7)) & 1) == 0)
        {
            continue;
        }
        *reinterpret_cast<u16 *>(sprite) = 0x90;
        *reinterpret_cast<u16 *>(sprite + 2) = static_cast<u16>(i * 0x10 + 0x10);
        void * oam = HardwareContext_GetOamBuffer(object);
        func_0805E99C(oam, frame[0], frame[0] != 0 ? static_cast<u16>(frame[1]) : 0, sprite);
    }
}

#endif

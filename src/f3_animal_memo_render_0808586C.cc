#include "prelude.h"
#include <string.h>
#include <stdlib.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_0808586C renders one page of the barn animal memo: for every stall
// it draws the animal name, the affection hearts and the festival winner
// mark.  Cows and sheep use separate icon tables; arg1 selects the animal
// kind (0x1e for cows).

EC void *HardwareContext_GetDmaQueue(void *);
EC void DmaCommand_InitializeCopy(void *, void const *, u32, u32);
EC void FillMessageTiles(void *, void const *, u32, u32);
EC void FillMessageTilemapRect(void *, u32, u32, u32, u32);
EC void DrawMessageTileStringWithColors(void *, void const *, u32, u8 const *, u32, u32, u32);
EC void func_080D3BC0(u32);
EC u32 GetCapacity__C4Barn(void const *);
EC void *GetCow__4BarnUi(void const *, u32);
EC void *GetSheep__4BarnUi(void const *, u32);
EC u8 const *GetName__C6Animal(void const *);
EC u32 GetAffection__C6Animal(void const *);
EC u8 IsFestivalWinner__C6Animal(void const *);

EC u8 gUnk_08751B4C[];
EC u8 gUnk_08751BCC[];
EC u8 gUnk_0875320C[];
EC u8 gUnk_0875328C[];
EC u8 gUnk_0875196C[];
EC u8 gUnk_087519EC[];
EC u8 gUnk_0875254C[];
EC u8 gUnk_087525CC[];

EC SECTION(".text.f3_0808586C") void func_0808586C(void * object, u32 animalKind)
{
    u8 * self = static_cast<u8 *>(object);
    u8 * gameState = *reinterpret_cast<u8 **>(self + 8);
    u8 const * barn = gameState + 0x5f0;
    u32 * entries = reinterpret_cast<u32 *>(self + 0x20);

    // Trim the entry vector tail.
    u32 count = entries[0];
    entries[0] = count - count;

    u32 capacity = GetCapacity__C4Barn(barn);
    for (u32 stall = 0; stall < capacity; stall++)
    {
        void const * animal;
        u8 const * icons;
        u8 const * winnerIcons;
        if (animalKind == 0x1e)
        {
            animal = GetCow__4BarnUi(barn, stall);
            icons = gUnk_08751B4C;
            winnerIcons = gUnk_08751BCC;
        }
        else
        {
            animal = GetSheep__4BarnUi(barn, stall);
            icons = gUnk_0875320C;
            winnerIcons = gUnk_0875328C;
        }

        // The base row icons go into the entry vector.
        if (entries[0] <= 0x27)
        {
            u32 * slot = entries + 1 + entries[0] * 4;
            slot[0] = 0;
            slot[1] = reinterpret_cast<u32>(icons);
            slot[2] = reinterpret_cast<u32>(winnerIcons);
            entries[0]++;
        }
        if (IsFestivalWinner__C6Animal(animal) != 0 && entries[0] <= 0x27)
        {
            u32 * slot = entries + 1 + entries[0] * 4;
            slot[0] = 0;
            slot[1] = reinterpret_cast<u32>(gUnk_0875196C);
            slot[2] = reinterpret_cast<u32>(gUnk_087519EC);
            entries[0]++;
        }

        // The animal name row.  Tile offsets follow the row stride; exact
        // tilemap addressing is approximate.
        u32 row = stall * 2 + 4;
        FillMessageTiles(self + 0x774 + row * 4, icons, 2, 2);
        DrawMessageTileStringWithColors(self + 0x774 + row * 4, icons, 2,
                                        GetName__C6Animal(animal), 1, 2, 2);

        // Affection hearts and the winner mark are copied with the dma
        // queue into the row tiles.
        u32 affection = GetAffection__C6Animal(animal);
        u8 dmaCommand[0x10];
        void * dmaQueue = HardwareContext_GetDmaQueue(object);
        DmaCommand_InitializeCopy(dmaCommand, self + 0x774 + row * 4,
                                  (row + 9) * 0x20, affection / 4);
        u32 * queue = static_cast<u32 *>(dmaQueue);
        if (queue[1] != queue[3])
        {
            if (queue[1] != 0)
            {
                memcpy(reinterpret_cast<void *>(queue[1]), dmaCommand, 0x10);
            }
            queue[1] += 0x10;
        }
        else
        {
            // Grow the dma command vector, preserving the queued copies.
            u32 pending = (queue[1] - queue[0]) / 0x10;
            u32 capacity2 = pending + (pending < 1 ? 1 : pending);
            u8 * buffer = static_cast<u8 *>(malloc(capacity2 * 0x10));
            if (buffer == 0)
            {
                func_080D3BC0(capacity2 * 0x10);
            }
            u8 * out = buffer;
            u8 * in = reinterpret_cast<u8 *>(queue[0]);
            u8 * end = reinterpret_cast<u8 *>(queue[1]);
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
            free(reinterpret_cast<void *>(queue[0]));
            queue[0] = reinterpret_cast<u32>(buffer);
            queue[1] = reinterpret_cast<u32>(out);
            queue[3] = reinterpret_cast<u32>(buffer + capacity2 * 0x10);
        }

        // The second tile block (affection hearts row).
        FillMessageTilemapRect(self + 0x774 + row * 4, 0x20, 2, 2, 0x20);
        DmaCommand_InitializeCopy(dmaCommand, gUnk_0875254C, (row + 9) * 0x20, 2);
    }
}

#endif

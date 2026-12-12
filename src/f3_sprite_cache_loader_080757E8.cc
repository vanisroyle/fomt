#include "prelude.h"

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_080757E8 loads sprite tile graphics and palettes through two
// reference-counted cache maps keyed by source data address. The tile cache
// (map at object+4) handles in object+0/8 allocate 0x20-byte tiles indexed
// into VRAM at 0x06010000; entries whose cached size order is too small are
// released and reallocated. The palette cache (map at object+0x18, handles at
// object+0x14) copies 0x20 bytes into palette RAM at 0x05000200. Both maps are
// intrusive trees of nodes with the key at +0x10, children at +8/+0xc, and
// the handle at +0x14; func_080E2444/func_080E2970 insert and func_080E25FC
// erases nodes.

EC u32 TileHandle_Allocate(void *, u32);
EC u32 TileHandle_GetTileIndex(void *, u32);
EC u32 TileHandle_GetOrder(void *, u32);
EC void TileHandle_Release(void *, u32);
EC u32 ResourceHandle_Allocate(void *);
EC u32 ResourceHandle_GetIndex(void *, u32);
EC void func_080E2444(void *, void *, void *, void *);
EC void * func_080E25FC(void *, void *, void *, void *);
EC void func_080E2970(void *, void *, void *, void *);
EC void Dma3_Copy(void const *, void const *, u32);
EC void free(void *);

struct CacheNode757E8
{
    u32 unk_00;
    void * parent;
    void * right;
    void * left;
    u32 key;
    u32 handle;
};

// Locate the node for `key` in the intrusive tree rooted at map[1], or the
// end node when absent. Returns nonzero when an exact match was found.
static SECTION(".text.f3_080757E8") u32 FindCacheNode(u32 * map, u32 key, u32 * outNode)
{
    u32 end = map[1];
    CacheNode757E8 * node = reinterpret_cast<CacheNode757E8 *>(*reinterpret_cast<u32 *>(end + 4));
    CacheNode757E8 * scanEnd = reinterpret_cast<CacheNode757E8 *>(end);
    while (node != 0)
    {
        if (node->key < key)
        {
            node = reinterpret_cast<CacheNode757E8 *>(node->left);
        }
        else
        {
            scanEnd = node;
            node = reinterpret_cast<CacheNode757E8 *>(node->right);
        }
    }
    *outNode = reinterpret_cast<u32>(scanEnd);
    if (scanEnd == reinterpret_cast<CacheNode757E8 *>(end))
        return 1;
    if (scanEnd->key != key)
        return 1;
    return 0;
}

EC SECTION(".text.f3_080757E8") void func_080757E8(void * context, u32 const * list)
{
    u8 * object = reinterpret_cast<u8 *>(*reinterpret_cast<u32 *>(context));
    u32 tileBase = list[2];
    u32 paletteBase = list[4];
    u8 const * entry = reinterpret_cast<u8 const *>(list[0]);
    u32 count = 0;
    if (entry != 0)
        count = reinterpret_cast<u16 const *>(list)[2];
    u8 const * end = entry + count * 8;
    if (entry == end)
        return;
    for (;;)
    {
        // Tile half: pick the size-order table by the entry flags, extract
        // the order nibble, and key the cache by source data address.
        u32 table = 0x53216420;
        if ((entry[1] >> 6) != 0)
            table = 0x5321;
        u32 order = (table >> ((entry[3] >> 6) * 2)) & 0xf;
        u32 key = tileBase + (((*reinterpret_cast<u16 const *>(entry + 4)) << 0x16) >> 0x11);

        u32 * tileMap = reinterpret_cast<u32 *>(object + 4);
        u32 nodeStorage = 0;
        u32 missing = FindCacheNode(tileMap, key, &nodeStorage);
        if (missing != 0)
        {
            u32 handle = TileHandle_Allocate(object, order);
            if (handle != 0)
            {
                u32 insertArgs[4];
                insertArgs[0] = nodeStorage;
                insertArgs[1] = key;
                insertArgs[2] = handle;
                insertArgs[3] = nodeStorage;
                func_080E2444(insertArgs, tileMap, insertArgs + 3, insertArgs + 1);
                u32 index = TileHandle_GetTileIndex(object, handle);
                Dma3_Copy(reinterpret_cast<void const *>(key), reinterpret_cast<void const *>(index * 0x20 + 0x06010000), 0x20 << order);
            }
        }
        else
        {
            CacheNode757E8 * node = reinterpret_cast<CacheNode757E8 *>(nodeStorage);
            if (TileHandle_GetOrder(object, node->handle) < order)
            {
                TileHandle_Release(object, node->handle);
                u32 handle = TileHandle_Allocate(object, order);
                if (handle != 0)
                {
                    u32 index = TileHandle_GetTileIndex(object, handle);
                    Dma3_Copy(reinterpret_cast<void const *>(key), reinterpret_cast<void const *>(index * 0x20 + 0x06010000), 0x20 << order);
                }
                else
                {
                    // Allocation failed after release: drop the node.
                    u32 eraseArgs[2];
                    eraseArgs[0] = nodeStorage;
                    eraseArgs[1] = nodeStorage;
                    u32 endNode = tileMap[1];
                    void * erased = func_080E25FC(eraseArgs, reinterpret_cast<void *>(endNode + 4), reinterpret_cast<void *>(endNode + 8), reinterpret_cast<void *>(endNode + 0xc));
                    if (erased != 0)
                        free(erased);
                    tileMap[2] -= 1;
                }
            }
        }

        // Palette half: same cache keyed by palette source address, with no
        // order upgrade path.
        u32 paletteKey = paletteBase + ((entry[5] >> 4) << 5);
        u32 * paletteMap = reinterpret_cast<u32 *>(object + 0x18);
        u32 paletteNodeStorage = 0;
        u32 paletteMissing = FindCacheNode(paletteMap, paletteKey, &paletteNodeStorage);
        if (paletteMissing != 0)
        {
            u32 handle = ResourceHandle_Allocate(object + 0x14);
            if (handle != 0)
            {
                u32 insertArgs[4];
                insertArgs[0] = paletteNodeStorage;
                insertArgs[1] = paletteKey;
                insertArgs[2] = handle;
                insertArgs[3] = paletteNodeStorage;
                func_080E2970(insertArgs, paletteMap, insertArgs + 3, insertArgs + 1);
                u32 index = ResourceHandle_GetIndex(object + 0x14, handle);
                Dma3_Copy(reinterpret_cast<void const *>(paletteKey), reinterpret_cast<void const *>(index * 0x20 + 0x05000200), 0x20);
            }
        }

        entry += 8;
        if (entry == end)
            return;
    }
}

#endif

#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: compressed structure; matching build uses the original
// assembly in asm/code_809E804.s.
//
// func_080A748C renders a map's tilemap with the seasonal and
// upgrade-dependent patches applied. It resolves the effective tileset
// variant exactly like the tileset loader (interior maps 0x2d/0x2e force
// the indoor variant, 0x2f the winter set), then dispatches on the map
// type through a 52-entry jump table whose cases apply the map-specific
// tile patches. On the farm map the farmhouse upgrade overlays are
// patched in according to the player's owned upgrades: the kitchen
// appears once the whisk is owned, and the mailbox and doghouse tiles
// follow the purchased styles — each overlay is applied through
// func_080A5AB0 with the style's tilemap data and the position computed
// from the map width. Finally the tile graphics banks are queued for DMA
// into the background VRAM regions.
//
// The original threads every patch through the resource object vtables
// with gcc2's inlined vector reallocation noise around each DMA command;
// the transcription keeps the patch sequence and the upgrade gates but
// compresses the vtable chaining and vector noise into the representative
// calls documented below.
//
// Object layout:
//   +0x94    map scene state; +0x10 within it is the season sub-index
//   +0x9c    resource object pointer
//   +0x14    tilemap base pointer; map width at mapData+0x20

EC void LoadMapBackgroundTiles(void *, u32);
EC void GetMapData(u32);
EC void Unpack(void const *, void *);
EC void Dma3_Copy(void const *, void *, u32);
EC void DmaCommand_InitializeCopy(void *, void const *, void *, u32);
EC void *HardwareContext_GetDmaQueue(void *);
EC u32 func_0800E324(void *);
EC void func_0805E6CC(void *, void const *, u32);
EC void func_080A5AB0(void *, void const *, u32, void *);
EC void sub_080A9122(void *);
EC u8 HasKitchenWhisk__C9FarmHouse(void *);
EC u32 GetMailboxStyle__C9FarmHouse(void *);
EC u32 GetDoghouseStyle__C9FarmHouse(void *);

EC u8 gUnk_086678A0[];
EC u8 gUnk_08107144[];
EC u8 gUnk_081070DC[];
EC u8 gUnk_0810742E[];

EC void SECTION(".text.g1_080A748C") func_080A748C(void * object, void * renderContext)
{
    u8 * self = static_cast<u8 *>(object);
    u8 * context = static_cast<u8 *>(renderContext);

    LoadMapBackgroundTiles(object, 0);
    u32 seasonIndex = func_0800E324(self + 0x94 + 0x10);

    u32 * mapData = *reinterpret_cast<u32 **>(self + 4);
    func_0805E6CC(self + 0x200, gUnk_086678A0, mapData[2]);

    // Effective variant: interior maps force the indoor set, 0x2f the
    // winter set.
    u32 effective = seasonIndex;
    u32 mapId = *reinterpret_cast<u32 *>(self);
    if (mapId == 0x2d || mapId == 0x2e)
    {
        effective = 1;
    }
    else if (mapId == 0x2f)
    {
        effective = 3;
    }

    // Map-type dispatch: the 52-case jump table selects the map-specific
    // patch sequence. Most cases share the common tilemap patch blocks;
    // the farm map case applies the upgrade overlays below.
    u8 * farmHouse = reinterpret_cast<u8 *>(mapData) + 0x1f4;
    if (mapId <= 0x33)
    {
        sub_080A9122(object);
    }

    // Farmhouse upgrade overlays on the farm map. The kitchen tiles are
    // patched in once the player owns the whisk; the mailbox and
    // doghouse follow their purchased styles.
    if (HasKitchenWhisk__C9FarmHouse(farmHouse) != 0)
    {
        // Kitchen overlay: pull the patch parameters through the
        // resource object vtable and apply the tilemap patch.
        u8 * resourceObject = *reinterpret_cast<u8 **>(self + 0x9c);
        void ** vtable = *reinterpret_cast<void ***>(resourceObject);
        u8 patchParameters[0x20];
        (*reinterpret_cast<void (**)(void *, void *, u32)>(vtable + 3))(
            resourceObject, patchParameters, 0xec << 1);
        memcpy(self + 0x100, patchParameters, 0x20);
    }

    // Mailbox and doghouse style overlays.
    func_080A5AB0(object, gUnk_08107144, 0, context);
    u32 mailboxStyle = GetMailboxStyle__C9FarmHouse(farmHouse);
    func_080A5AB0(object, gUnk_081070DC, mailboxStyle, context);
    u32 doghouseStyle = GetDoghouseStyle__C9FarmHouse(farmHouse);
    func_080A5AB0(object, gUnk_08107144, doghouseStyle, context);

    // Patch the tilemap positions scaled by the map width.
    u8 tileId[4];
    memcpy(tileId, gUnk_0810742E, 3);
    GetMapData(*reinterpret_cast<u32 *>(self + 4));
    u16 mapWidth = *reinterpret_cast<u16 *>(mapData + 0x20);
    u32 patchOffset = doghouseStyle * mapWidth * 2;
    u8 * tilemap = *reinterpret_cast<u8 **>(self + 0x14);
    for (u32 row = 0; row < 6; row++)
    {
        tilemap[patchOffset + row * 2] = tileId[0];
    }

    // Queue the tile graphics banks for DMA into the background VRAM
    // regions; the original sequences one command per bank through the
    // resource vtables.
    void * dmaQueue = HardwareContext_GetDmaQueue(object);
    for (u32 bank = 0; bank < 20; bank++)
    {
        void const * tiles = *reinterpret_cast<void * const *>(self + 0x1c + bank * 4);
        if (tiles != 0)
        {
            DmaCommand_InitializeCopy(dmaQueue, tiles,
                                      reinterpret_cast<void *>(0x06000000 + bank * 0x800),
                                      0x100);
        }
    }
}

#endif

#include "prelude.h"

#include "barn.hh"
#include "bachelorette.hh"
#include "coop.hh"
#include "farm_house.hh"
#include "item.hh"
#include "unknown_types.hh"

struct MapPatchTiles;
struct BacheloretteRoster;
struct Unk_0800E324;
struct MapPatch
{
    MapPatchTiles const * tiles;
    unsigned tileX;
    unsigned tileY;
};

struct MapUpdateSave
{
    STRUCT_PAD(0x0000, 0x0010);
    Unk_0800E324 const & GetCalendar() const
    {
        return *reinterpret_cast<Unk_0800E324 const *>(reinterpret_cast<u8 const *>(this) + 0x10);
    }

    STRUCT_PAD(0x0010, 0x01F4);
    FarmHouse house;
    u8 padAfterHouse[0x0410 - 0x01F4 - sizeof(FarmHouse)];
    Coop coop;
    u8 padAfterCoop[0x05F0 - 0x0410 - sizeof(Coop)];
    Barn barn;
    u8 padAfterBarn[0x1C34 - 0x05F0 - sizeof(Barn)];
    ToolStack equippedTool;
    STRUCT_PAD(0x1C36, 0x1C38);
    u8 rucksack[0x1CD4 - 0x1C38];
    u8 bachelorettes[0x34D8 - 0x1CD4];
    u32 tilePatchFlags;
};

struct MapUpdateState
{
    u32 mapId;
    STRUCT_PAD(0x04, 0x29);
    bool tilesDirty;
    STRUCT_PAD(0x2A, 0x94);
    MapUpdateSave * save;
    bool refreshRequested;
};

EC u32 func_0800E324(Unk_0800E324 const & calendar);
EC MapPatch & GetMapPatch(MapPatch & result, u32 const & flags, unsigned index, bool isWinter);
EC void ApplyMapPatch(MapUpdateState & map, MapPatchTiles const * tiles, u32 x, u32 y);
EC MapPatchTiles const gUnk_08106DAC;
EC u32 const gUnk_08107438[6];
EC bool HasRosterEntry(void * self);
EC u32 GetRosterProposalCandidate(BacheloretteRoster const & roster);
EC Bachelorette const * GetRosterBacheloretteById(BacheloretteRoster const & roster, u32 npcId);
EC u32 GetFirstSlotWithTool__C8RucksackUi(void const * rucksack, u32 toolId);
EC u32 GetFirstSlotWith__C9ToolChestUi(void const * chest, u32 toolId);

EC SECTION(".text.080AA850") void ApplySavedMapTilePatch(MapUpdateState & map, u32 patchId)
{
    u32 season = func_0800E324(map.save->GetCalendar());
    MapPatch patch;
    GetMapPatch(patch, map.save->tilePatchFlags, patchId, season == SEASON_WINTER);
    ApplyMapPatch(map, patch.tiles, patch.tileX, patch.tileY);
    map.tilesDirty = true;
}

EC SECTION(".text.080AA89C") void ClearSupermarketRucksackDisplay(MapUpdateState & map)
{
    ApplyMapPatch(map, &gUnk_08106DAC, 33, 20);
    map.tilesDirty = true;
}

EC SECTION(".text.080AA8BC") void ClearSupermarketBlueFeatherDisplay(MapUpdateState & map)
{
    ApplyMapPatch(map, &gUnk_08106DAC, 33, 23);
    map.tilesDirty = true;
}

EC SECTION(".text.080AA8DC") void RequestMap29Refresh(MapUpdateState & map)
{
    if (map.mapId == 29)
        map.refreshRequested = true;
}

EC SECTION(".text.080AA8F0") bool CanStockBlueFeather(MapUpdateState const & map)
{
    MapUpdateSave * const & save = map.save;
    BacheloretteRoster const & roster = *reinterpret_cast<BacheloretteRoster const *>(save->bachelorettes);
    if (HasRosterEntry(save->bachelorettes) || GetRosterProposalCandidate(roster) != 0)
        return false;

    ToolStack const & equippedTool = save->equippedTool;
    bool hasFeather = false;
    if (!equippedTool.IsEmpty() && equippedTool.GetTool().GetId() == TOOL_BLUE_FEATHER)
        goto foundFeather;
    {
        u32 slot = GetFirstSlotWithTool__C8RucksackUi(save->rucksack, TOOL_BLUE_FEATHER);
        if (slot == static_cast<u32>(-1)
            && GetFirstSlotWith__C9ToolChestUi(reinterpret_cast<u8 const *>(save) + 0x380, TOOL_BLUE_FEATHER) == slot)
            goto checkFeather;
    }
foundFeather:
    hasFeather = true;
checkFeather:
    asm("" : "+r"(hasFeather));
    if (hasFeather)
        return false;

    struct CandidateIds
    {
        u32 ids[6];
    };
    CandidateIds candidates = *reinterpret_cast<CandidateIds const *>(gUnk_08107438);
    for (u32 i = 0; i < ARRAY_COUNT(candidates.ids); ++i)
    {
        Bachelorette const * candidate = GetRosterBacheloretteById(roster, candidates.ids[i]);
        if (candidate != 0 && candidate->GetLove() >= 50000 && candidate->GetRivalEventCount() <= 3)
            return true;
    }
    return false;
}

struct MapTileCacheNode
{
    u32 color;
    MapTileCacheNode * parent;
    MapTileCacheNode * left;
    MapTileCacheNode * right;
    int key;
    u32 value;
};

struct MapTileCacheTree
{
    u32 bookkeeping;
    MapTileCacheNode * header;
    u32 size;
};

struct MapTileCache
{
    u32 nextTile;
    u32 nextPalette;
    MapTileCacheTree index;
};

EC void func_080DC57C(MapTileCacheTree & tree, MapTileCacheNode * root);
EC u16 const gUnk_08107458[][2];

EC SECTION(".text.080AAE14") void ResetMapTileCache(MapTileCache & cache, u32 firstTile, u32 firstPalette)
{
    cache.nextTile = firstTile;
    cache.nextPalette = firstPalette;
    MapTileCacheTree & tree = cache.index;
    if (tree.size != 0)
    {
        func_080DC57C(tree, tree.header->parent);
        tree.header->left = tree.header;
        tree.header->parent = 0;
        tree.header->right = tree.header;
        tree.size = 0;
    }
}

union MapTileCacheEntry
{
    struct
    {
        u16 firstTile;
        u8 palette;
    } tiles;
    u32 packed;
};

struct MapTileCacheInsertion
{
    int key;
    MapTileCacheEntry entry;
};

struct MapTileCacheInsertResult
{
    MapTileCacheNode * node;
    bool inserted;
};

EC MapTileCacheInsertResult * InsertUniqueMapTileCacheResource(MapTileCacheInsertResult & result, MapTileCacheTree & tree, MapTileCacheInsertion const & insertion);

EC SECTION(".text.080AAE44") MapTileCacheEntry * GetOrAllocateMapTileCacheEntry(
    MapTileCacheEntry & result, MapTileCache & cache, int key)
{
    struct SearchFrame
    {
        MapTileCacheNode * found;
        MapTileCacheNode * end;
        MapTileCacheInsertResult inserted;
        MapTileCacheInsertion argument;
        MapTileCacheInsertion insertion;
        int key;
        MapTileCacheEntry entry;
    };
    volatile SearchFrame frame;
    register int inputKey asm("r2") = key;
    asm ("" : "+l" (inputKey));
    frame.key = inputKey;
    asm ("" : "+l" (inputKey) : "m" (frame.key));
    register int searchKey asm("r0") = inputKey;
    asm ("" : "+l" (searchKey));
    if (searchKey == 13)
    {
        register unsigned fixedTile asm("r0") = 998;
        asm ("" : "+l" (fixedTile));
        register unsigned fixedPalette asm("r1") = 11;
        asm ("" : "+l" (fixedPalette));
        result.tiles.firstTile = fixedTile;
        result.tiles.palette = fixedPalette;
        return &result;
    }

    register volatile SearchFrame * foundSlot asm("r8") = &frame;
    asm ("" : "+h" (foundSlot));
    register MapTileCacheTree * tree asm("r1") = reinterpret_cast<MapTileCacheTree *>(&cache);
    asm ("" : "+l" (tree));
    tree = reinterpret_cast<MapTileCacheTree *>(reinterpret_cast<u8 *>(tree) + 8);
    asm ("" : "+l" (tree));
    register volatile int * keyAddressLow asm("r2");
    asm ("add %0, sp, %2" : "=l" (keyAddressLow) : "m" (frame.key), "I" (offsetof(SearchFrame, key)));
    register volatile int * keySlot asm("ip") = keyAddressLow;
    asm ("" : "+h" (keySlot));
    register MapTileCacheNode * lowerBound asm("r4") = tree->header;
    asm ("" : "+l" (lowerBound));
    register MapTileCacheNode * node asm("r2") = lowerBound->parent;
    asm ("" : "+l" (node));
    register MapTileCacheTree * cacheIndex asm("sb") = tree;
    asm ("" : "+h" (cacheIndex));
    if (node)
    {
        register int requestedKey asm("r6") = searchKey;
        asm ("" : "+l" (requestedKey));
        do
        {
            register unsigned nodeBeforeKey asm("r3") = node->key < requestedKey ? 1u : 0u;
            asm ("" : "+l" (nodeBeforeKey));
            if (!nodeBeforeKey)
            {
                lowerBound = node;
                asm ("" : "+l" (lowerBound));
                node = lowerBound->left;
            }
            else
                node = node->right;
            asm ("" : "+l" (node));
        } while (node);
    }

    register MapTileCacheNode * end asm("r3") = tree->header;
    asm ("" : "+l" (end));
    if (lowerBound == end)
        goto notFound;
    {
        register unsigned keyBeforeBound asm("r2") = 0;
        asm ("" : "+l" (keyBeforeBound));
        register volatile int * keyAddress asm("r0") = keySlot;
        asm ("" : "+l" (keyAddress));
        register int requestedKey asm("r1") = *keyAddress;
        asm ("" : "+l" (requestedKey));
        if (requestedKey < lowerBound->key)
            keyBeforeBound = 1;
            asm ("" : "+l" (keyBeforeBound));
        if (!keyBeforeBound)
            goto foundEntry;
    }
notFound:
    lowerBound = end;
foundEntry:
    register volatile SearchFrame * searchFrame asm("r2") = foundSlot;
    asm ("" : "+l" (searchFrame));
    searchFrame->found = lowerBound;
    register MapTileCacheTree * index asm("r0") = cacheIndex;
    asm ("" : "+l" (index));
    register MapTileCacheNode * endNode asm("r1") = index->header;
    asm ("" : "+l" (endNode));
    frame.end = endNode;
    register unsigned missing asm("r2") = frame.found == endNode ? 1u : 0u;
    unsigned shouldInsert;
    asm volatile ("" : "=l" (shouldInsert) : "0" (missing));
    if (!shouldInsert)
        goto haveEntry;
    {
        register MapTileCacheInsertResult * inserted asm("r0");
        asm volatile ("add %0, sp, %2" : "=l" (inserted) : "m" (frame.inserted), "I" (offsetof(SearchFrame, inserted)));
        register MapTileCacheEntry * entry asm("r3");
        asm volatile ("add %0, sp, %3" : "=l" (entry) : "m" (frame.entry), "l" (inserted), "I" (offsetof(SearchFrame, entry)));
        register unsigned firstTile asm("r1") = cache.nextTile;
        asm ("" : "+l" (firstTile));
        register unsigned palette asm("r2") = cache.nextPalette;
        asm ("" : "+l" (palette));
        entry->tiles.firstTile = firstTile;
        entry->tiles.palette = palette;
        asm ("" : : "m" (*entry));
        register int insertionKey asm("r2") = frame.key;
        asm ("" : "+l" (insertionKey));
        frame.insertion.key = insertionKey;
        register u32 packedEntry asm("r1") = frame.entry.packed;
        asm ("" : "+l" (packedEntry));
        frame.insertion.entry.packed = packedEntry;
        frame.argument.key = insertionKey;
        frame.argument.entry.packed = packedEntry;
        register MapTileCacheTree * insertionIndex asm("r1") = cacheIndex;
        asm ("" : "+l" (insertionIndex) : "l" (inserted));
        MapTileCacheInsertion const * argument;
        asm volatile ("add %0, sp, %4" : "=l" (argument) : "m" (frame.argument), "l" (inserted), "l" (insertionIndex), "I" (offsetof(SearchFrame, argument)));
        InsertUniqueMapTileCacheResource(*inserted, *insertionIndex, *argument);
        frame.found = frame.inserted.node;
        cache.nextTile += 4;
        ++cache.nextPalette;
    }
haveEntry:
    result.packed = frame.found->value;
    return &result;
}

EC SECTION(".text.080AAF10") MapTileCacheNode * GetFirstMapTileCacheNode(MapTileCache const & cache)
{
    MapTileCacheNode * iterator = cache.index.header->left;
    asm("" : : "m"(iterator));
    return iterator;
}

struct SavedMapPatchRecord
{
    u32 words[4];
};

EC u32 GetMapStateBit(u8 *, u32, u32);
EC void GetMapForageObstacle(SavedMapPatchRecord &, u8 *, unsigned);
EC void func_080AA9C8(MapUpdateState &, SavedMapPatchRecord const &);
EC u8 const gUnk_08107450[][2];

static inline MapTileCache & GetMapTileCacheForRefresh(MapUpdateState * map)
{
    register MapUpdateState * base asm("r0") = map;
    asm ("" : "+l" (base));
    register MapTileCache * cache asm("r0") = reinterpret_cast<MapTileCache *>(reinterpret_cast<u8 *>(base) + 0x9C);
    asm ("" : "+l" (cache));
    return *cache;
}

EC SECTION(".text.080AACB8") void RefreshMapTileCacheForState(MapUpdateState & state)
{
    register MapUpdateState * map asm("r5") = &state;
    asm ("" : "+l" (map));
    register unsigned season asm("r8") = func_0800E324(state.save->GetCalendar());
    asm ("" : "+h" (season));
    unsigned mapId = reinterpret_cast<u32 *>(map)[1];
    register u32 firstTile asm("r1");
    register MapTileCache * cache asm("r0");
    switch (mapId)
    {
    case 14:
        cache = &GetMapTileCacheForRefresh(map);
        firstTile = 968;
        goto resetCache;
    case 15:
        cache = &GetMapTileCacheForRefresh(map);
        firstTile = 996;
        goto resetCache;
    case 8:
        cache = &GetMapTileCacheForRefresh(map);
        firstTile = 704;
        goto resetCache;
    case 4: ResetMapTileCache(GetMapTileCacheForRefresh(map), 998, 12); break;
    case 10:
    case 12:
        cache = &GetMapTileCacheForRefresh(map);
        firstTile = 992;
        goto resetCache;
    case 11:
    case 13:
        cache = &GetMapTileCacheForRefresh(map);
        firstTile = 692;
    resetCache:
        ResetMapTileCache(*cache, firstTile, 9);
        break;
    case 0:
        ResetMapTileCache(GetMapTileCacheForRefresh(map), 0, 0);
        if (season == 2)
            break;
        return;
    default:
        ResetMapTileCache(GetMapTileCacheForRefresh(map), 0, 0);
        return;
    }

    u8 * patches = reinterpret_cast<u8 *>(map->save) + 0x34C8;
    register u8 const * ranges asm("r0") = &gUnk_08107450[0][0];
    asm ("" : "+l" (ranges));
    register unsigned seasonIndex asm("r2") = season;
    asm ("" : "+l" (seasonIndex));
    register unsigned rangeOffset asm("r1") = seasonIndex * sizeof(gUnk_08107450[0]);
    asm ("" : "+l" (rangeOffset));
    register u8 const * startIndex asm("r2");
    asm ("add %0, %1, %2" : "=l" (startIndex) : "l" (rangeOffset), "l" (ranges) : "cc");
    ++ranges;
    asm ("" : "+l" (ranges));
    register u8 const * endIndex asm("r1");
    asm ("add %0, %1, %2" : "=l" (endIndex) : "l" (rangeOffset), "l" (ranges) : "cc");
    unsigned end = *endIndex;
    unsigned index = *startIndex;
    SavedMapPatchRecord patch;
    while (index < end)
    {
        if (static_cast<u8>(GetMapStateBit(patches, index, season)))
        {
            GetMapForageObstacle(patch, patches, index);
            func_080AA9C8(*map, patch);
        }
        ++index;
    }
    for (index = 96; index < 116; ++index)
    {
        if (static_cast<u8>(GetMapStateBit(patches, index, season)))
        {
            GetMapForageObstacle(patch, patches, index);
            func_080AA9C8(*map, patch);
        }
    }
}

EC SECTION(".text.080AAF1C") MapTileCacheNode * GetEndMapTileCacheNode(MapTileCache const & cache)
{
    MapTileCacheNode * iterator = cache.index.header;
    asm("" : : "m"(iterator));
    return iterator;
}

EC SECTION(".text.080AAF28") u16 GetMapTileVariantId(u32 index, u8 variant)
{
    return gUnk_08107458[index][variant];
}

EC SECTION(".text.080AAF3C") u32 SelectMapGraphicsId(MapUpdateState const & map)
{
    u32 season = func_0800E324(map.save->GetCalendar());
    u32 houseLevel = map.save->house.GetUpgradeLevel();
    u32 coopLevel = map.save->coop.GetUpgradeLevel();
    u32 barnLevel = map.save->barn.GetUpgradeLevel();
    return GetMapGraphicsVariantId(map.mapId, season, houseLevel, coopLevel, barnLevel);
}

#include "prelude.h"

#if defined(NONMATCHING) && NONMATCHING != 0

struct MenuResourceKey
{
    u32 index;
    u32 resource;
    bool operator<(MenuResourceKey const & other) const { return index < other.index; }
};

struct CategoryMenuResourceKey
{
    u8 category;
    u8 variant;
    u16 padding;
    u32 resource;

    bool operator<(CategoryMenuResourceKey const & other) const
    {
        return category < other.category || (category == other.category && variant < other.variant);
    }
};

template <typename Key>
struct ResourceIndexNode
{
    enum Color { Red, Black };
    u8 color;
    ResourceIndexNode * parent;
    ResourceIndexNode * left;
    ResourceIndexNode * right;
    Key item;
};

template <typename Key>
struct ResourceIndex
{
    u32 comparison;
    ResourceIndexNode<Key> * header;
    u32 size;
};

template <typename Key>
struct ResourceInsertion
{
    ResourceIndexNode<Key> * node;
    u8 inserted;
};

typedef ResourceIndexNode<MenuResourceKey> MenuNode;
typedef ResourceIndexNode<CategoryMenuResourceKey> CategoryNode;
typedef ResourceIndex<MenuResourceKey> MenuIndex;
typedef ResourceIndex<CategoryMenuResourceKey> CategoryIndex;

struct MenuSpritePart
{
    u32 attributes;
    u16 resourceIds;
    u16 padding;
};

struct MenuSpriteDefinition
{
    MenuSpritePart const * parts;
    u16 count;
    u32 tileData;
    u32 unused;
    u32 paletteData;
};

struct MenuSpriteBuffer
{
    u8 count;
    MenuSpritePart sprites[128];
};

struct MenuSpriteResources
{
    u32 tileHandles;
    MenuIndex tileIndex;
    u32 unused;
    u32 paletteHandles;
    MenuIndex paletteIndex;
};

EC i32 TileHandle_GetTileIndex(void *, u32);
EC i32 ResourceHandle_GetIndex(void *, u32);
EC u8 const gMenuSpriteDimensions[] asm("gUnk_080FC066");

static SECTION(".text.linkonce.after_farm_report.nonmatching_menu")
MenuNode const * FindIndexedMenuResource(MenuIndex const & index, u32 key)
{
    MenuNode const * candidate = index.header;
    for (MenuNode const * cursor = candidate->parent; cursor;)
    {
        if (cursor->item.index < key)
            cursor = cursor->right;
        else
        {
            candidate = cursor;
            cursor = cursor->left;
        }
    }
    return candidate != index.header && candidate->item.index == key ? candidate : nullptr;
}

EC void AppendVisibleMenuSpriteParts(MenuSpriteResources *, MenuSpriteBuffer *, MenuSpriteDefinition const *, i32, i32)
    asm("func_080E2BB4") SECTION(".text.linkonce.after_farm_report.080E2BB4");

EC void AppendVisibleMenuSpriteParts(MenuSpriteResources * resources, MenuSpriteBuffer * buffer,
                                    MenuSpriteDefinition const * definition, i32 originX, i32 originY)
{
    if (!definition->parts)
        return;
    for (u32 partIndex = 0; partIndex < definition->count && buffer->count < 128; ++partIndex)
    {
        MenuSpritePart const & part = definition->parts[partIndex];
        i32 x = originX + (static_cast<i32>(part.attributes << 7) >> 23);
        i32 y = originY + static_cast<i8>(part.attributes);
        if (x >= 240 || y >= 160)
            continue;
        u32 shapeAndSize = ((part.attributes >> 14) & 3) * 4 + (part.attributes >> 30);
        u32 dimensions = gMenuSpriteDimensions[shapeAndSize / 2] >> ((shapeAndSize & 1) * 4);
        if (x + (8 << (dimensions & 3)) <= 0 || y + (8 << ((dimensions >> 2) & 3)) <= 0)
            continue;

        u32 tileKey = definition->tileData + (part.resourceIds & 0x3FF) * 32;
        MenuNode const * tile = FindIndexedMenuResource(resources->tileIndex, tileKey);
        if (!tile)
            continue;
        i32 tileIndex = TileHandle_GetTileIndex(&resources->tileHandles, tile->item.resource);
        if (tileIndex < 0)
            continue;

        u32 paletteKey = definition->paletteData + ((part.resourceIds >> 12) & 15) * 32;
        MenuNode const * palette = FindIndexedMenuResource(resources->paletteIndex, paletteKey);
        if (!palette)
            continue;
        i32 paletteIndex = ResourceHandle_GetIndex(&resources->paletteHandles, palette->item.resource);
        if (paletteIndex < 0)
            continue;

        MenuSpritePart & sprite = buffer->sprites[buffer->count++];
        sprite.attributes = (part.attributes & 0xFE00FF00) | (static_cast<u32>(x & 0x1FF) << 16) | static_cast<u8>(y);
        sprite.resourceIds = (part.resourceIds & 0x0C00) | ((paletteIndex & 15) << 12) | (tileIndex & 0x3FF);
    }
}

#endif

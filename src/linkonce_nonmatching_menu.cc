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

EC void RotateFarmReportIndexLeft(MenuNode *, MenuNode **);
EC void RotateFarmReportIndexRight(MenuNode *, MenuNode **);

EC MenuNode * DetachFarmReportResourceNode(MenuNode *, MenuNode **, MenuNode **, MenuNode **)
    asm("func_080E25FC") SECTION(".text.linkonce.after_farm_report.080E25FC");

EC MenuNode * DetachFarmReportResourceNode(MenuNode * node, MenuNode ** root, MenuNode ** leftmost, MenuNode ** rightmost)
{
    MenuNode * removed = node;
    MenuNode * child;
    if (!node->left)
        child = node->right;
    else if (!node->right)
        child = node->left;
    else
    {
        removed = node->right;
        while (removed->left)
            removed = removed->left;
        child = removed->right;
    }

    MenuNode * parent = removed->parent;
    u8 removedColor = removed->color;
    MenuNode ** parentLink = *root == node ? root :
        (node->parent->left == node ? &node->parent->left : &node->parent->right);
    if (removed != node)
    {
        node->left->parent = removed;
        removed->left = node->left;
        if (removed == node->right)
            parent = removed;
        else
        {
            if (child)
                child->parent = parent;
            parent->left = child;
            removed->right = node->right;
            node->right->parent = removed;
        }
        *parentLink = removed;
        removed->parent = node->parent;
        removed->color = node->color;
        node->color = removedColor;
    }
    else
    {
        if (child)
            child->parent = parent;
        *parentLink = child;
        if (*leftmost == node)
        {
            MenuNode * first = child ? child : parent;
            if (child)
                while (first->left)
                    first = first->left;
            *leftmost = first;
        }
        if (*rightmost == node)
        {
            MenuNode * last = child ? child : parent;
            if (child)
                while (last->right)
                    last = last->right;
            *rightmost = last;
        }
    }

    if (removedColor != MenuNode::Red)
    {
        while (child != *root && (!child || child->color == MenuNode::Black))
        {
            bool childIsLeft = child == parent->left;
            MenuNode * sibling = childIsLeft ? parent->right : parent->left;
            if (sibling->color == MenuNode::Red)
            {
                sibling->color = MenuNode::Black;
                parent->color = MenuNode::Red;
                if (childIsLeft)
                    RotateFarmReportIndexLeft(parent, root);
                else
                    RotateFarmReportIndexRight(parent, root);
                sibling = childIsLeft ? parent->right : parent->left;
            }

            MenuNode * nearChild = childIsLeft ? sibling->left : sibling->right;
            MenuNode * farChild = childIsLeft ? sibling->right : sibling->left;
            if ((!nearChild || nearChild->color == MenuNode::Black) &&
                (!farChild || farChild->color == MenuNode::Black))
            {
                sibling->color = MenuNode::Red;
                child = parent;
                parent = child->parent;
                continue;
            }

            if (!farChild || farChild->color == MenuNode::Black)
            {
                nearChild->color = MenuNode::Black;
                sibling->color = MenuNode::Red;
                if (childIsLeft)
                    RotateFarmReportIndexRight(sibling, root);
                else
                    RotateFarmReportIndexLeft(sibling, root);
                sibling = childIsLeft ? parent->right : parent->left;
                farChild = childIsLeft ? sibling->right : sibling->left;
            }

            sibling->color = parent->color;
            parent->color = MenuNode::Black;
            if (farChild)
                farChild->color = MenuNode::Black;
            if (childIsLeft)
                RotateFarmReportIndexLeft(parent, root);
            else
                RotateFarmReportIndexRight(parent, root);
            break;
        }
        if (child)
            child->color = MenuNode::Black;
    }
    return node;
}

template <typename Key>
static SECTION(".text.linkonce.after_farm_report.nonmatching_menu") ResourceIndexNode<Key> ** InsertResourceWithHint(
    ResourceIndexNode<Key> ** result, ResourceIndex<Key> * index, ResourceIndexNode<Key> * hint, Key const * key,
    ResourceIndexNode<Key> ** (*insert)(ResourceIndexNode<Key> **, ResourceIndex<Key> *,
                                       ResourceIndexNode<Key> *, ResourceIndexNode<Key> *, Key const *, u32),
    ResourceInsertion<Key> * (*findOrInsert)(ResourceInsertion<Key> *, ResourceIndex<Key> *, Key const *),
    ResourceIndexNode<Key> * (*previous)(ResourceIndexNode<Key> *),
    ResourceIndexNode<Key> * (*next)(ResourceIndexNode<Key> *))
{
    typedef ResourceIndexNode<Key> Node;
    Node * header = index->header;
    if (index->size != 0)
    {
        if (hint == header)
        {
            if (header->right->item < *key)
                return insert(result, index, nullptr, header->right, key, 1);
        }
        else if (*key < hint->item)
        {
            if (hint == header->left)
                return insert(result, index, hint, hint, key, 0);
            Node * predecessor = previous(hint);
            if (predecessor->item < *key)
            {
                if (!predecessor->right)
                    return insert(result, index, nullptr, predecessor, key, 1);
                return insert(result, index, hint, hint, key, 0);
            }
        }
        else if (hint->item < *key)
        {
            Node * successor = next(hint);
            if (successor == header || *key < successor->item)
            {
                if (!hint->right)
                    return insert(result, index, nullptr, hint, key, 1);
                return insert(result, index, successor, successor, key, 0);
            }
        }
        else
        {
            *result = hint;
            return result;
        }
    }
    ResourceInsertion<Key> insertion;
    findOrInsert(&insertion, index, key);
    *result = insertion.node;
    return result;
}

EC MenuNode * AdvanceMenuResourceIndex(MenuNode *);
EC MenuNode * RetreatMenuResourceIndex(MenuNode *);
EC CategoryNode * NextCategoryResource(CategoryNode *) asm("AdvanceMenuResourceIndex");
EC CategoryNode * PreviousCategoryResource(CategoryNode *) asm("RetreatMenuResourceIndex");

#define DEFINE_HINTED_RESOURCE_INSERT(address, name, Node, Index, Key, insert, fallback, previous, next) \
    EC Node ** insert(Node **, Index *, Node *, Node *, Key const *, u32); \
    EC ResourceInsertion<Key> * fallback(ResourceInsertion<Key> *, Index *, Key const *); \
    EC Node ** name(Node **, Index *, Node * const *, Key const *) \
        asm("func_" #address) SECTION(".text.linkonce.after_farm_report." #address); \
    EC Node ** name(Node ** result, Index * index, Node * const * hint, Key const * key) \
    { \
        return InsertResourceWithHint(result, index, *hint, key, insert, fallback, previous, next); \
    }

DEFINE_HINTED_RESOURCE_INSERT(080E2444, InsertFarmReportResourceWithHint, MenuNode, MenuIndex, MenuResourceKey,
    InsertFarmReportResourceNode, InsertUniqueFarmReportResource, RetreatMenuResourceIndex, AdvanceMenuResourceIndex)
DEFINE_HINTED_RESOURCE_INSERT(080E2970, InsertFarmReportDetailResourceWithHint, MenuNode, MenuIndex, MenuResourceKey,
    InsertFarmReportDetailResourceNode, InsertUniqueFarmReportDetailResource, RetreatMenuResourceIndex, AdvanceMenuResourceIndex)
DEFINE_HINTED_RESOURCE_INSERT(080E3054, InsertCategoryMenuResourceWithHint, CategoryNode, CategoryIndex, CategoryMenuResourceKey,
    InsertCategoryMenuResourceNode, InsertUniqueCategoryMenuResource, PreviousCategoryResource, NextCategoryResource)
DEFINE_HINTED_RESOURCE_INSERT(080E5664, InsertScanlineMenuResourceWithHint, MenuNode, MenuIndex, MenuResourceKey,
    InsertScanlineMenuResourceNode, InsertUniqueScanlineMenuResource, RetreatMenuResourceIndex, AdvanceMenuResourceIndex)

#undef DEFINE_HINTED_RESOURCE_INSERT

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

#include "prelude.h"
#include "sprite_animation.hh"

EC void Dma3_Copy(void const *, void *, u32);
EC u32 ResourceHandle_GetIndex(void *, u32);
EC u32 TileHandle_GetTileIndex(void *, u32);

struct Wave2FrameSource
{
    virtual ~Wave2FrameSource();
    virtual SpriteAnimationClip GetClip(u32 clip_id) const;
    virtual SpriteFrameView GetFrame(u32 frame_id) const;
};

struct Wave2Clip
{
    SpriteKeyframe const * keyframes;
    u16 length;

    SpriteKeyframe const & operator[](u32 index) const { return keyframes[index]; }
};

struct Wave2Animator
{
    Wave2FrameSource const * source;
    Wave2Clip clip;
    u16 keyframe;

    SpriteFrameView GetFrame() const { return source->GetFrame(clip[keyframe].frame); }
};

struct Wave2Handle
{
    u32 context;
    u32 handle;

    u32 GetPaletteIndex() { return ResourceHandle_GetIndex(this, handle); }
    u32 GetTileIndex() { return TileHandle_GetTileIndex(this, handle); }
};

struct Wave2Scene7A878
{
    STRUCT_PAD(0x000, 0x744);
    SpriteAnimationData * iconData;
    STRUCT_PAD(0x748, 0x774);
    Wave2Animator cursor;
    STRUCT_PAD(0x784, 0x818);
    Wave2Handle cursorPalette;
    STRUCT_PAD(0x820, 0x830);
    Wave2Handle iconTiles;
    Wave2Handle iconPalette;
};

EC SECTION(".text.f3_0807A878") void func_0807A878(Wave2Scene7A878 * self)
{
    enum { OBJ_PALETTE = 0x05000200, OBJ_VRAM = 0x06010000 };
    SpriteFrameView frame;
    SpriteFrameSlice<u8> * frameTiles = &frame.tile_bytes;
    SpriteFrameSlice<u16> * framePalette = &frame.palette_bytes;

    frame = self->cursor.GetFrame();
    u16 const * cursorPalette = frame.palette_bytes.data;
    Dma3_Copy(cursorPalette, (void *) (self->cursorPalette.GetPaletteIndex() * 32 + OBJ_PALETTE),
        frame.palette_bytes.data != nullptr ? framePalette->length : 0);

    frame = GetSpriteAnimationDataFrame((SpriteAnimationData const *) &self->iconData, 0);
    u16 const * iconPalette = frame.palette_bytes.data;
    Dma3_Copy(iconPalette, (void *) (self->iconPalette.GetPaletteIndex() * 32 + OBJ_PALETTE),
        frame.palette_bytes.data != nullptr ? framePalette->length : 0);

    u8 const * iconTiles = frame.tile_bytes.data;
    Dma3_Copy(iconTiles, (void *) (self->iconTiles.GetTileIndex() * 32 + OBJ_VRAM),
        frame.tile_bytes.data != nullptr ? frameTiles->length : 0);
}

EC void free(void *);
EC void TileHandle_Release(void *, u32);
EC void ResourceHandle_Release(void *, u32);
EC const u8 vtable_unk_080E7B5C[];

struct Wave2TreeNodeBase
{
    u32 color;
    Wave2TreeNodeBase * parent;
    Wave2TreeNodeBase * left;
    Wave2TreeNodeBase * right;
};

EC Wave2TreeNodeBase * Wave2TreeIncrement(Wave2TreeNodeBase *) asm("func_080E2B28");

struct Wave2HandleNode : Wave2TreeNodeBase
{
    u32 key;
    u32 handle;
};

struct Wave2TreeIteratorBase
{
    Wave2TreeNodeBase * node;
};

struct Wave2TreeIterator : Wave2TreeIteratorBase
{
    Wave2TreeIterator(Wave2TreeNodeBase * a_node) { node = a_node; }
    Wave2TreeIterator(Wave2TreeIterator const & other) { node = other.node; }
    Wave2HandleNode * operator->() const { return static_cast<Wave2HandleNode *>(node); }
    Wave2TreeIterator & operator++() { node = Wave2TreeIncrement(node); return *this; }
    bool operator!=(Wave2TreeIterator const & other) const { return node != other.node; }
};

template <void (*EraseSubtree)(void *, Wave2TreeNodeBase *)>
struct Wave2HandleTree
{
    u32 compare;
    Wave2TreeNodeBase * header;
    u32 count;

    Wave2TreeIterator begin() { return header->left; }
    Wave2TreeIterator end() { return header; }
    void clear()
    {
        if (count != 0)
        {
            EraseSubtree(this, header->parent);
            header->left = header;
            header->parent = nullptr;
            header->right = header;
            count = 0;
        }
    }
    ~Wave2HandleTree()
    {
        clear();
        if (header != nullptr)
            free(header);
    }
};

template <void (*EraseSubtree)(void *, Wave2TreeNodeBase *)>
struct Wave2HandleMap
{
    Wave2HandleTree<EraseSubtree> tree;

    Wave2TreeIterator begin() { return tree.begin(); }
    Wave2TreeIterator end() { return tree.end(); }
};

EC void Wave2EraseTileSubtree(void *, Wave2TreeNodeBase *) asm("func_080E2B5C");
EC void Wave2EraseResourceSubtree(void *, Wave2TreeNodeBase *) asm("func_080E2B88");

EC void TileHeapOwner_Destroy(void *, u32);
EC void ResourceHandles_Destroy(void *, u32);

template <class Owner>
inline void Wave2ReleaseHandles(Wave2TreeIterator first, Wave2TreeIterator last, Owner * owner)
{
    for (; first != last; ++first)
        owner->Release(first->handle);
}

struct Wave2TileHeapOwner
{
    u32 heap;
    void Release(u32 handle) { TileHandle_Release(this, handle); }
    ~Wave2TileHeapOwner() { TileHeapOwner_Destroy(this, 2); }
};

struct Wave2ResourceHandles
{
    u32 registry;
    void Release(u32 handle) { ResourceHandle_Release(this, handle); }
    ~Wave2ResourceHandles() { ResourceHandles_Destroy(this, 2); }
};

struct Wave2HandleCache
{
    Wave2TileHeapOwner tiles;
    Wave2HandleMap<Wave2EraseTileSubtree> tileHandles;
    u32 unknown10;
    Wave2ResourceHandles resources;
    Wave2HandleMap<Wave2EraseResourceSubtree> resourceHandles;

    ~Wave2HandleCache()
    {
        Wave2HandleTree<Wave2EraseTileSubtree> * tileTree = &tileHandles.tree;
        Wave2TreeNodeBase * tileHeader = tileTree->header;
        Wave2TreeIterator tile(tileHeader->left);
        Wave2TreeIterator tileEnd(tileHeader);
        for (; tile != tileEnd; ++tile)
            tiles.Release(tile->handle);
        Wave2HandleTree<Wave2EraseResourceSubtree> * resourceTree = &resourceHandles.tree;
        Wave2TreeNodeBase * resourceHeader = resourceTree->header;
        Wave2TreeIterator resource(resourceHeader->left);
        Wave2TreeIterator resourceEnd(resourceHeader);
        for (; resource != resourceEnd; ++resource)
            resources.Release(resource->handle);
    }
};

struct Wave2HandleCacheOwner
{
    Wave2HandleCache * cache;
    void const * vtable;
};

EC SECTION(".text.f3_080756D0") void func_080756D0(Wave2HandleCacheOwner * self, u32 flags)
{
    self->vtable = vtable_unk_080E7B5C;
    if (self->cache != nullptr)
        delete self->cache;
    if (flags & 1)
        delete self;
}

EC void func_08075BC8(void *, i32, i32);

struct Wave2DisplayRegisters
{
    STRUCT_PAD(0x00, 0x16);
    u16 bg1VerticalOffset;

    void StoreBg1VerticalOffset(u16 const & value) { bg1VerticalOffset = value; }
    void SetBg1VerticalOffset(u16 value) { StoreBg1VerticalOffset(value); }
};

struct Wave2ScrollLayer
{
    STRUCT_PAD(0x00, 0x06);
    i16 appliedOffset;
    u16 offset;
    i16 drawnScroll;
    i16 scroll;
    i16 height;
    STRUCT_PAD(0x10, 0x14);
    Wave2DisplayRegisters * display;

    void SetVerticalOffset(u32 value)
    {
        if (display != nullptr)
            display->SetBg1VerticalOffset(value);
        else
            *(volatile u16 *) 0x04000016 = value;
    }
};

EC SECTION(".text.f3_08075C88") void func_08075C88(Wave2ScrollLayer * layer, i16 y)
{
    if (y + 160 > layer->height)
    {
        layer->offset = 96;
        return;
    }
    layer->offset = y % 256;
    if ((i16) layer->offset != layer->appliedOffset)
    {
        layer->SetVerticalOffset(layer->offset);
        layer->appliedOffset = layer->offset;
    }
    if (y - 48 <= 0 || layer->height <= 256)
        layer->scroll = 0;
    else if (y + 208 >= layer->height)
        layer->scroll = layer->height - 256;
    else
        layer->scroll = y - 48;
    if (layer->scroll == layer->drawnScroll)
        return;
    i32 first = 0;
    i32 last = 0;
    if (layer->drawnScroll < 0)
    {
        first = layer->scroll / 8;
        last = (layer->scroll + 256) / 8;
    }
    else if (layer->scroll > layer->drawnScroll)
    {
        if (layer->scroll - layer->drawnScroll > 7)
        {
            first = (layer->drawnScroll + 256) / 8;
            last = (layer->scroll + 256) / 8;
        }
    }
    else if (layer->drawnScroll > layer->scroll)
    {
        if (layer->drawnScroll - layer->scroll > 7)
        {
            first = layer->scroll / 8;
            last = layer->drawnScroll / 8;
        }
    }
    func_08075BC8(layer, first, last);
}

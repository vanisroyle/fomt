#include "prelude.h"
#include <new>
#include <stddef.h>
#include "smart_ptr.hh"

template <typename T>
struct OwnedPtr
{
    OwnedPtr() : inner(nullptr) {}

    OwnedPtr & operator=(T * ptr)
    {
        T * old = inner;
        if (ptr != old)
            delete old;
        inner = ptr;
        return *this;
    }

    T * operator->() const { return inner; }

    T * inner;
};

struct MessageTileSize
{
    u16 width, height;
    MessageTileSize(u16 w, u16 h) : width(w), height(h) {}
};

EC void * TilePool_Acquire(void *, void *, u32);
EC void * TileHeapOwner_Initialize(void *);
EC void TileHeapOwner_Destroy(void *, u32);
EC void TileHandle_Release(void *, u32);
EC u32 TileHandle_Retain(void *, u32);
EC void FillMessageTiles(MessageTileSize size, void * pixels, u32 color);
EC u8 vtable_unk_080E78C0[];

struct GlyphTileOwner
{
    u32 heap;
    u32 handle;

    GlyphTileOwner()
    {
        TileHeapOwner_Initialize(this);
        handle = 0;
    }
    GlyphTileOwner(void * pool, u32 order)
    {
        TilePool_Acquire(this, pool, order);
    }
    ~GlyphTileOwner()
    {
        TileHandle_Release(this, handle);
        TileHeapOwner_Destroy(this, 2);
    }
    bool IsValid() const { return handle != 0; }
    GlyphTileOwner & operator=(const GlyphTileOwner & source)
    {
        if (&source != this)
        {
            TileHandle_Release(this, handle);
            handle = TileHandle_Retain(this, source.handle);
        }
        return *this;
    }
};

struct GlyphPixels
{
    u32 fontPalette;
    u8 pixels[0x100];
};

struct GlyphTile
{
    SmartPtr<GlyphPixels> buffer;
    GlyphTileOwner tiles;
    u8 dirty;
    u8 padding[3];

    GlyphTile() : buffer(new GlyphPixels), dirty(0) {}
};

struct GlyphRow
{
    GlyphTile tiles[7];
};

// Three rotating rows of seven 32x16-pixel tiles hold 28 half-width columns.
struct MessageTextCursor
{
    void * vtable;
    void * fontPalette;
    OwnedPtr<GlyphRow> rows[3];
    u16 column;
    u16 row;
    u8 firstRow;
    u8 needsClear;
    u8 changed;
    u8 printedNonSpace;

    MessageTextCursor(void * fontPalette, void * tilePool) asm("InitializeMessageTextCursor") SECTION(".text.message_window.0805116C");
};

MessageTextCursor::MessageTextCursor(void * fontPalette, void * tilePool)
    : vtable(vtable_unk_080E78C0), fontPalette(fontPalette), column(0), row(0), firstRow(0), needsClear(0), changed(0), printedNonSpace(0)
{
    for (int row = 0; row <= 2; ++row)
    {
        rows[row] = new GlyphRow;
        for (int column = 0; column <= 6; ++column)
        {
            GlyphTile * glyph = &rows[row]->tiles[column];
            GlyphTileOwner * assigned;
            {
                GlyphTileOwner allocatedTiles(tilePool, 3);
                assigned = &(glyph->tiles = allocatedTiles);
            }
            bool valid = assigned->handle != 0;
            if (valid)
            {
                GlyphPixels * buffer = glyph->buffer.Get();
                FillMessageTiles(MessageTileSize(4, 2), buffer->pixels, 0);
                valid = true;
            }
            glyph->dirty = valid;
        }
    }
    changed = 1;
}

struct SpriteBits
{
    i32 y : 8;
    u32 affine_mode : 2;
    u32 object_mode : 2;
    u32 mosaic : 1;
    u32 color_mode : 1;
    u32 shape : 2;
    i32 x : 9;
    u32 affine_index_low : 3;
    u32 horizontal_flip : 1;
    u32 vertical_flip : 1;
    u32 size : 2;
    u32 tile : 10;
    u32 priority : 2;
    u32 palette : 4;
    i16 affine_parameter;
};

EC u32 TileHandle_GetTileIndex(void *, u32);

struct SpriteList
{
    u8 count;
    u8 padding[3];
    SpriteBits sprites[128];

    void Append(SpriteBits const & sprite)
    {
        u32 index = count;
        if (index < 128)
        {
            SpriteBits * destination = &sprites[index];
            *reinterpret_cast<u32 *>(destination) = *reinterpret_cast<u32 const *>(&sprite);
            *(reinterpret_cast<u16 *>(destination) + 2) = *(reinterpret_cast<u16 const *>(&sprite) + 2);
            count = index + 1;
        }
    }
};

union SpriteWord
{
    u64 value;
    SpriteBits bits;
};

static inline SpriteWord MakeGlyphSprite(GlyphTile & glyph)
{
    SpriteWord base;
    base.value = 0;
    base.bits.mosaic = 1;
    base.bits.shape = 1;
    base.bits.size = 2;
    if (glyph.tiles.IsValid())
        base.bits.tile = static_cast<u16>(TileHandle_GetTileIndex(&glyph.tiles, glyph.tiles.handle));
    else
        base.bits.affine_mode = 2;
    return base;
}

struct PaletteOwner
{
    u32 registry;
    u32 handle;
};

EC i32 ResourceHandle_GetIndex(void *, u32);

EC SECTION(".text.message_window.08050FA0") void DrawMessageTextCursorRows(MessageTextCursor * cursor, SpriteList * oam)
{
    PaletteOwner * paletteOwner = static_cast<PaletteOwner *>(cursor->fontPalette);
    i32 palette = ResourceHandle_GetIndex(paletteOwner, paletteOwner->handle);
    if (palette < 0)
        return;
    for (int row = 0, y = 107; row <= 2; ++row, y += 17)
    {
        int physicalRow = row + cursor->firstRow;
        if (physicalRow > 2)
            physicalRow -= 3;
        GlyphTile * glyphs = (*reinterpret_cast<GlyphRow **>(reinterpret_cast<u8 *>(cursor) + physicalRow * 4 + 8))->tiles;
        for (int column = 0, x = 8; column <= 6; ++column, x += 32)
        {
            SpriteWord sprite = MakeGlyphSprite(glyphs[column]);
            sprite.bits.y = y;
            SpriteBits * placed = &sprite.bits;
            placed->x = x;
            placed->palette = palette;
            oam->Append(sprite.bits);
        }
    }
}

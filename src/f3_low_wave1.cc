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

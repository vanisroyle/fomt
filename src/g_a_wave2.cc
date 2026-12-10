// Map-scene routines from asm/code_809E804.s (0x080A6660-0x080B4FFF).
#include "prelude.h"
#include <new>
#include <stdlib.h>

EC void * func_080D3BC0(u32);

template <class T> inline T const & WaveMax(T const & a, T const & b)
{
    return a < b ? b : a;
}

template <class T> inline void WaveConstruct(T * p, T const & value)
{
    new (p) T(value);
}

template <class T> inline void WaveDestroyOne(T * p)
{
    p->~T();
}

template <class T> inline void WaveDestroyRange(T * first, T * last)
{
    for (; first != last; ++first)
        WaveDestroyOne(first);
}

template <class T> inline void WaveDestroy(T * first, T * last)
{
    WaveDestroyRange(first, last);
}

template <class T> inline T * WaveUninitializedCopy(T * first, T * last, T * result)
{
    T * cur = result;
    for (; first != last; ++first, ++cur)
        WaveConstruct(cur, *first);
    return cur;
}

template <class T> inline T * WaveUninitializedFill(T * first, u32 n, T const & value)
{
    T * cur = first;
    for (; n > 0; --n, ++cur)
        WaveConstruct(cur, value);
    return cur;
}

inline void * WaveAllocateBytes(u32 bytes)
{
    void * result = malloc(bytes);
    if (result == 0)
        result = func_080D3BC0(bytes);
    return result;
}

template <class T> struct WaveVector
{
    T * start;
    T * finish;
    u32 allocator;
    T * endOfStorage;

    u32 size() const { return finish - start; }

    static T * Allocate(u32 n) { return n != 0 ? static_cast<T *>(WaveAllocateBytes(n * sizeof(T))) : 0; }

    void InsertOverflow(T * position, T const & value, u32 fillLength)
    {
        u32 const oldSize = size();
        u32 const length = oldSize + WaveMax(oldSize, fillLength);
        T * newStart = Allocate(length);
        T * newFinish = newStart;
        newFinish = WaveUninitializedCopy(start, position, newStart);
        if (fillLength == 1)
        {
            WaveConstruct(newFinish, value);
            ++newFinish;
        }
        else
            newFinish = WaveUninitializedFill(newFinish, fillLength, value);
        Clear();
        Set(newStart, newFinish, newStart + length);
    }

    static void Deallocate(T * p)
    {
        if (p != 0)
            free(p);
    }

    void Clear()
    {
        WaveDestroy(start, finish);
        Deallocate(start);
    }

    void Set(T * newStart, T * newFinish, T * newEnd)
    {
        start = newStart;
        finish = newFinish;
        endOfStorage = newEnd;
    }

    void push_back(T const & value)
    {
        if (finish != endOfStorage)
        {
            WaveConstruct(finish, value);
            ++finish;
        }
        else
            InsertOverflow(finish, value, 1);
    }
};

struct WaveDmaCommand
{
    u32 isFill;
    void const * source;
    void * destination;
    u32 control;

    WaveDmaCommand(void const * source, void * destination, u32 bytes) asm("DmaCommand_InitializeCopy");
};

struct MapEffectTileHandle;
EC u32 TileHandle_GetTileIndex(MapEffectTileHandle *, u32);

struct MapEffectTileHandle
{
    u32 metadata;
    u32 handle;

    u32 GetTileIndex() { return TileHandle_GetTileIndex(this, handle); }
};

struct MapEffectPixels
{
    void const * pixels;
    u16 bytes;

    void const * Pixels() const { return pixels; }
    u32 Bytes() const { return pixels != 0 ? bytes : 0; }
};

struct MapEffectFrame
{
    u8 unknown_00[8];
    MapEffectPixels tiles;
    void const * palette;
    u8 unknown_14[0xc];
};

struct MapEffectEntry
{
    u8 loaded;
    u8 dirty;
    u8 unknown_02[2];
    MapEffectFrame frames[2];
    MapEffectTileHandle tiles[2];
};

struct MapEffectSprite
{
    i16 x;
    i16 y;
    u8 active;
    u8 kind;
    u8 entry;
    u8 unknown_07;
};

struct MapEffectGraphics;
struct MapEffectGraphicsMethods
{
    STRUCT_PAD(0x00, 0x18);
    i32 (*get_x)(MapEffectGraphics *);
    i32 (*get_y)(MapEffectGraphics *);
    STRUCT_PAD(0x20, 0x54);
    void (*load_palette)(MapEffectGraphics *, void const *, u32, u32);
};
struct MapEffectGraphics { MapEffectGraphicsMethods * methods; };

struct MapEffectState
{
    MapEffectGraphics * graphics;
    u8 unknown_04;
    u8 tilesDirty;
    u8 paletteDirty;
    u8 unknown_07;
    MapEffectEntry entries[10];
    u32 paletteCount;
    u8 paletteSlot;
    STRUCT_PAD(0x355, 0x364);
    u8 paletteEntry;
    STRUCT_PAD(0x365, 0x368);
    MapEffectSprite sprites[16];
};

struct MapEffects { MapEffectState * state; };

typedef u32 (*QueueMapEffectFrameFunc)(void *, i32, i32, u32, u32, MapEffectFrame const *, MapEffectGraphics *, u32, u32 const *);
// The IWRAM sprite queue routine is reached through an address literal (ldr + _call_via_r4), never a direct bl.
// Offsetting an alias by one keeps agbcc from folding the call into a bl while the literal still relocates
// against func_030004DC itself.
asm(".set func_030004DC_minus1, func_030004DC - 1");
EC u8 const gQueueMapEffectFrameBase[] asm("func_030004DC_minus1");
#define QueueMapEffectFrame reinterpret_cast<QueueMapEffectFrameFunc>(reinterpret_cast<u32>(gQueueMapEffectFrameBase) + 1)

static inline void QueueMapEffectTiles(WaveVector<WaveDmaCommand> * queue, void const * source, u32 tile, u32 bytes)
{
    queue->push_back(WaveDmaCommand(source, reinterpret_cast<u8 *>(0x06010000) + tile * 32, bytes));
}

EC SECTION(".text.080AB410") void func_080AB410(MapEffects * self, void * sprites, WaveVector<WaveDmaCommand> * queue) // 0x080AB410
{
    MapEffectState * state = self->state;
    MapEffectGraphics * graphics = state->graphics;

    if (state->tilesDirty)
    {
        for (u32 i = 0; i < 10; i++)
        {
            MapEffectEntry * entry = &state->entries[i];
            if (entry->loaded && entry->dirty)
            {
                for (u32 j = 0; j < 2; j++)
                {
                    QueueMapEffectTiles(queue, entry->frames[j].tiles.Pixels(), entry->tiles[j].GetTileIndex(), entry->frames[j].tiles.Bytes());
                }
                entry->dirty = 0;
            }
        }
        state->tilesDirty = 0;
    }

    if (state->paletteDirty)
    {
        graphics->methods->load_palette(graphics, *reinterpret_cast<void const **>(reinterpret_cast<u8 *>(state) + state->paletteEntry * 0x54 + 0x1c), state->paletteSlot, 1);
        state->paletteDirty = 0;
    }

    i32 cameraX = graphics->methods->get_x(graphics);
    i32 cameraY = graphics->methods->get_y(graphics);
    u32 k = 0;
    u32 const * palette = &state->paletteCount;
    MapEffectSprite * sprite = state->sprites;
    for (; k < 16;)
    {
        if (sprite->active)
        {
            MapEffectEntry * entry = &state->entries[sprite->entry];
            u32 which = 0;
            if (sprite->kind <= 6)
                which = 1;
            i32 y = sprite->y;
            i32 depth = 0x8000 - y;
            i32 screenX = sprite->x - cameraX;
            i32 screenY = y - cameraY;
            MapEffectFrame * frame = &entry->frames[which];
            MapEffectTileHandle * handle = &entry->tiles[which];
            u32 tile = handle->GetTileIndex();
            QueueMapEffectFrame(sprites, screenX, screenY, 0xaa, depth, frame, graphics, tile, palette);
        }
        sprite++;
        // The original materializes the loop step in r4, the register just freed by the IWRAM call.
        register u32 step asm("r4") = 1;
        asm("" : "+l"(step));
        k += step;
    }
}

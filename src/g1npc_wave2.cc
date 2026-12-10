#include "g1_map.hh"
#include <new>
#include <stdlib.h>

EC void * func_080D3BC0(u32);

struct MapDaylightColors
{
    u16 colors[16];
};

struct MapDaylightBlend
{
    u32 first : 5;
    u32 second : 5;

    // Stores a weight the caller already reduced to five bits.
    void SetMaskedFirst(u32 weight)
    {
        i8 * low = reinterpret_cast<i8 *>(this);
        *low = (*low & -0x20) | weight;
    }
};

typedef void (*MapDaylightBlendFunction)(MapDaylightColors *, MapDaylightColors const *, MapDaylightColors const *, MapDaylightBlend);

EC void BlendMapDaylightColors(MapDaylightColors *, MapDaylightColors const *, MapDaylightColors const *, MapDaylightBlend) asm("func_03000C2C");

// Blends the 15 background palettes between the two loaded daylight endpoints.
EC SECTION(".text.g1_080A5DFC") void func_080A5DFC(G1MapState * self, u32 first, u32 second) // 0x080A5DFC
{
    u32 i = 0;
    first &= 0x1f;
    MapDaylightColors const * to = (MapDaylightColors const *)self->palettes[1];
    MapDaylightColors const * from = (MapDaylightColors const *)self->palettes[0];
    MapDaylightColors * current = (MapDaylightColors *)self->palettes[2];
    for (; i < 15; i++)
    {
        MapDaylightBlend blend;
        blend.SetMaskedFirst(first);
        blend.second = second;
        // The original long call into IWRAM loads its target in r4 after the arguments.
        register MapDaylightColors * output asm("r0") = current;
        register MapDaylightColors const * first_colors asm("r1") = from;
        register MapDaylightColors const * second_colors asm("r2") = to;
        register MapDaylightBlend weights asm("r3") = blend;
        asm("" : "+l"(weights));
        register MapDaylightBlendFunction blend_colors asm("r4") = BlendMapDaylightColors;
        asm("" : "+l"(blend_colors) : "l"(output), "l"(first_colors), "l"(second_colors), "l"(weights));
        blend_colors(output, first_colors, second_colors, weights);
        to++;
        from++;
        current++;
    }
    self->palettes_dirty = true;
}
template <class T> inline T const & MapQueueMax(T const & a, T const & b)
{
    return a < b ? b : a;
}

template <class T> inline void MapQueueConstruct(T * p, T const & value)
{
    new (p) T(value);
}

template <class T> inline void MapQueueDestroyOne(T * p)
{
    p->~T();
}

template <class T> inline void MapQueueDestroyRange(T * first, T * last)
{
    for (; first != last; ++first)
        MapQueueDestroyOne(first);
}

template <class T> inline void MapQueueDestroy(T * first, T * last)
{
    MapQueueDestroyRange(first, last);
}

template <class T> inline T * MapQueueUninitializedCopy(T * first, T * last, T * result)
{
    T * cur = result;
    for (; first != last; ++first, ++cur)
        MapQueueConstruct(cur, *first);
    return cur;
}

template <class T> inline T * MapQueueUninitializedFill(T * first, u32 n, T const & value)
{
    T * cur = first;
    for (; n > 0; --n, ++cur)
        MapQueueConstruct(cur, value);
    return cur;
}

inline void * MapQueueAllocateBytes(u32 bytes)
{
    void * result = malloc(bytes);
    if (result == 0)
        result = func_080D3BC0(bytes);
    return result;
}

template <class T> struct MapQueueVector
{
    T * start;
    T * finish;
    u32 allocator;
    T * endOfStorage;

    u32 size() const { return finish - start; }

    static T * Allocate(u32 n) { return n != 0 ? static_cast<T *>(MapQueueAllocateBytes(n * sizeof(T))) : 0; }

    void InsertOverflow(T * position, T const & value, u32 fillLength)
    {
        u32 const oldSize = size();
        u32 const length = oldSize + MapQueueMax(oldSize, fillLength);
        T * newStart = Allocate(length);
        T * newFinish = newStart;
        newFinish = MapQueueUninitializedCopy(start, position, newStart);
        if (fillLength == 1)
        {
            MapQueueConstruct(newFinish, value);
            ++newFinish;
        }
        else
            newFinish = MapQueueUninitializedFill(newFinish, fillLength, value);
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
        MapQueueDestroy(start, finish);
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
            MapQueueConstruct(finish, value);
            ++finish;
        }
        else
            InsertOverflow(finish, value, 1);
    }
};

struct MapQueueDmaCommand
{
    u32 isFill;
    void const * source;
    void * destination;
    u32 control;

    MapQueueDmaCommand(void const * source, void * destination, u32 bytes) asm("DmaCommand_InitializeCopy");
};

struct MapAnimationFrames
{
    u16 tiles_per_frame;
    u16 frame_count;
};

struct MapAnimationData
{
    u16 tile_index;
    u16 reserved;
    MapAnimationFrames const * frames;
    u16 delay;
    u16 reserved_0A;
};

// Queues the tiles for one frame of a background tile animation.
EC SECTION(".text.g1_080A5AB0") void func_080A5AB0(G1MapState *, MapAnimationData const * data, u32 frame,
    MapQueueVector<MapQueueDmaCommand> * queue) // 0x080A5AB0
{
    MapAnimationFrames const * frames = data->frames;
    u32 tiles = frames->tiles_per_frame;
    u8 const * source = reinterpret_cast<u8 const *>(frames + 1);
    source += tiles * frame * 32;
    u32 tile_index = data->tile_index;
    u32 bytes = tiles * 32;
    queue->push_back(MapQueueDmaCommand(source, reinterpret_cast<u8 *>(0x06000000) + tile_index * 32, bytes));
}

struct MapSpriteTileHandle;
EC u32 TileHandle_GetTileIndex(MapSpriteTileHandle *, u32);

struct MapSpriteTileHandle
{
    u32 metadata;
    u32 handle;

    u32 GetTileIndex() { return TileHandle_GetTileIndex(this, handle); }
};

struct MapSpriteTileOwner
{
    u32 reserved;
    MapSpriteTileHandle tiles;
};

struct MapSpritePixels
{
    void const * pixels;
    u16 bytes;

};

// Queues an object's pixels for copying to its allocated OBJ tiles.
EC SECTION(".text.g1_080A480C") void func_080A480C(MapSpriteTileOwner * self, MapQueueVector<MapQueueDmaCommand> * queue,
    MapSpritePixels const * source) // 0x080A480C
{
    void const * pixels = source->pixels;
    u32 bytes = 0;
    if (pixels != nullptr)
        bytes = source->bytes;
    if (bytes != 0)
        queue->push_back(MapQueueDmaCommand(pixels, reinterpret_cast<u8 *>(0x06010000) + self->tiles.GetTileIndex() * 32, bytes));
}

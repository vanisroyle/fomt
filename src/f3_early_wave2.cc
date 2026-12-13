#include "prelude.h"
#include <memory>
#include <stdlib.h>

EC void * func_080D3BC0(u32);
EC void Unpack(void const *, void *);

template <class T> inline T * FillN(T * first, u32 n, const T & x)
{
    for (; n > 0; --n, ++first) *first = x;
    return first;
}
struct TrueType {};
template <class T> inline T * UninitializedFillNAux(T * first, u32 n, const T & x, TrueType)
{
    return FillN(first, n, x);
}
template <class T> inline T * UninitializedFillN(T * first, u32 n, const T & x)
{
    return UninitializedFillNAux(first, n, x, TrueType());
}
static inline void * AllocateOrRetry(u32 bytes)
{
    void * p = malloc(bytes);
    if (p == 0) p = func_080D3BC0(bytes);
    return p;
}
template <class T> struct Allocator
{
    Allocator() {}
    Allocator(const Allocator &) {}
    ~Allocator() {}
    T * allocate(u32 n) const { return n != 0 ? (T *) AllocateOrRetry(n * sizeof(T)) : 0; }
    void deallocate(T * p, u32) const { if (p) free(p); }
};
template <class T> struct AllocProxy
{
    Allocator<T> allocator;
    T * data;
    AllocProxy(const Allocator<T> & a, T * p) : allocator(a), data(p) {}
};
template <class T> struct VectorBase
{
    T * start;
    T * finish;
    AllocProxy<T> end_of_storage;

    VectorBase(u32 n, const Allocator<T> & a) : start(0), finish(0), end_of_storage(a, 0)
    {
        start = end_of_storage.allocator.allocate(n);
        finish = start;
        end_of_storage.data = start + n;
    }
    ~VectorBase() { end_of_storage.allocator.deallocate(start, end_of_storage.data - start); }
};
template <class T> struct Vector : VectorBase<T>
{
    explicit Vector(u32 n) : VectorBase<T>(n, Allocator<T>())
    {
        finish = UninitializedFillN(start, n, T());
    }
    T * begin() { return start; }
};

static inline u16 * ScreenEntry(u32 base, u32 x, u32 y)
{
    u32 block = base + ((y >> 5) * 2 + (x >> 5));
    u32 row = (y & 0x1f) * 0x40 + 0x06000000;
    return (u16 *) (block * 0x800 + row + (x & 0x1f) * 2);
}

EC SECTION(".text.f3_0806EB70") void func_0806EB70(void * self, u32 base, void const * compressed)
{
    if (compressed != 0)
    {
        Vector<u16> tiles(0xb00);
        Unpack(compressed, tiles.begin());
        u16 * source = tiles.begin();
        for (u32 y = 0; y < 0x2c; y++)
        {
            for (u32 x = 0; x < 0x40; x++) *ScreenEntry(base, x, y) = *source++;
        }
    }
}

EC void Dma3_Copy(void const *, void *, u32);
EC void Dma3_Fill(u32, void *, u32);
EC u32 TileHandle_GetTileIndex(void *, u32);
EC u32 ResourceHandle_GetIndex(void *, u32);
EC u16 const * const gUnk_080F9F78;

struct TileHandle
{
    u32 registry;
    u32 handle;
    u32 Index() { return TileHandle_GetTileIndex(this, handle); }
};

struct PaletteHandle
{
    u32 registry;
    u32 handle;
    u32 Index() { return ResourceHandle_GetIndex(this, handle); }
};

struct CursorSpriteBits
{
    u32 y : 8;
    u32 affine_mode : 2;
    u32 object_mode : 2;
    u32 mosaic : 1;
    u32 colors : 1;
    u32 shape : 2;
    u32 x : 9;
    u32 matrix : 5;
    u32 size : 2;
    u16 tile : 10;
    u16 priority : 2;
    u16 palette : 4;
    i16 affine_parameter;
};

struct NameCursorScene
{
    u8 padding0[0x28];
    TileHandle tiles;
    PaletteHandle palette;
    i8 column;
    i8 row;
    u8 padding3A[2];
    CursorSpriteBits sprite;
};

EC SECTION(".text.f3_0806E43C") void func_0806E43C(NameCursorScene * scene)
{
    u16 const * colors = gUnk_080F9F78;
    Dma3_Copy(colors, (void *) (0x05000200 + scene->palette.Index() * 32), 0x20);
    *(u16 *) (0x0500020e + scene->palette.Index() * 32) = 0x27f;
    Dma3_Fill(0, &scene->sprite, 8);
    scene->sprite.size = 1;
    scene->sprite.shape = 0;
    scene->sprite.object_mode = 1;
    scene->sprite.tile = scene->tiles.Index();
    scene->sprite.palette = scene->palette.Index();
    scene->sprite.priority = 3;
    for (i32 tile = 0; tile <= 7; tile++)
    {
        for (i32 row = 0; row <= 7; row++)
            *(u32 *) (0x06010000 + (scene->tiles.Index() + tile) * 32 + row * 4) = 0x77777777;
    }
    scene->sprite.x = scene->column * 16;
    scene->sprite.y = 0x28;
}

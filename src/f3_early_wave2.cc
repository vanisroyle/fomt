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

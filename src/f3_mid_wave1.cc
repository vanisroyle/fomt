#include "prelude.h"
#include <new>

EC void * malloc(u32);
EC void free(void *);
EC void * func_080D3BC0(u32);

template <class T> inline const T & Max(const T & a, const T & b) { return a < b ? b : a; }
template <class T> inline void Construct(T * p, const T & v) { new (p) T(v); }
template <class T> inline void Destroy(T *) {}
template <class T> inline void DestroyAux(T * first, T * last) { for (; first != last; ++first) Destroy(first); }
template <class T> inline void Destroy(T * first, T * last) { DestroyAux(first, last); }
template <class T> inline T * UninitializedCopy(T * first, T * last, T * result)
{
    T * cur = result;
    for (; first != last; ++first, ++cur) Construct(cur, *first);
    return cur;
}
template <class T> inline T * UninitializedFillN(T * first, u32 n, const T & x)
{
    T * cur = first;
    for (; n > 0; --n, ++cur) Construct(cur, x);
    return cur;
}
static inline void * AllocateOrRetry(u32 bytes)
{
    void * p = malloc(bytes);
    if (p == 0) p = func_080D3BC0(bytes);
    return p;
}
template <class T> struct Allocator
{
    T * allocate(u32 n) const
    {
        return n != 0 ? (T *) AllocateOrRetry(n * sizeof(T)) : 0;
    }
    void deallocate(T * p, u32) const { if (p) free(p); }
};
template <class T> struct AllocProxy
{
    Allocator<T> allocator;
    T * data;
};
template <class T> struct Vector
{
    T * start;
    T * finish;
    AllocProxy<T> end_of_storage;

    u32 size() const { return finish - start; }
    void Clear()
    {
        Destroy(start, finish);
        end_of_storage.allocator.deallocate(start, end_of_storage.data - start);
    }
    void Set(T * s, T * f, T * e) { start = s; finish = f; end_of_storage.data = e; }
    void InsertOverflow(T * position, const T & x, u32 fill_len, bool atend = false)
    {
        const u32 old_size = size();
        const u32 len = old_size + Max(old_size, fill_len);
        T * new_start = end_of_storage.allocator.allocate(len);
        T * new_finish = new_start;
        new_finish = UninitializedCopy(start, position, new_start);
        if (fill_len == 1) { Construct(new_finish, x); ++new_finish; }
        else new_finish = UninitializedFillN(new_finish, fill_len, x);
        if (!atend) new_finish = UninitializedCopy(position, finish, new_finish);
        Clear();
        Set(new_start, new_finish, new_start + len);
    }
    void push_back(const T & x)
    {
        if (finish != end_of_storage.data) { Construct(finish, x); ++finish; }
        else InsertOverflow(finish, x, 1, true);
    }
};

struct Entry
{
    u16 kind;
    u32 a;
    u32 b;
    u32 c;
};

EC SECTION(".text.f3_08075334") void func_08075334(u8 * self, u32 a, u16 kind, u32 b, u32 c)
{
    Entry e;
    e.a = a;
    e.kind = kind;
    e.b = b;
    e.c = c;
    ((Vector<Entry> *) (self + 0x594))->push_back(e);
}

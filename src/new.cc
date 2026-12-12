/*
 * implementation of the new and delete operators
 */

#include "prelude.h"

#include <stddef.h>
#include <stdlib.h>
#include <new>

extern std::new_handler __new_handler;

EC void * __builtin_new(u32);
EC void __builtin_delete(void *);

// 0x0800057C
EC SECTION(".text.placement_new") void * func_0800057C(u32, void * placement)
{
    return placement;
}

// 0x08000580
EC SECTION(".text.placement_vec_new") void * func_08000580(u32, void * placement)
{
    return placement;
}

// 0x08000584
EC SECTION(".text.new_forward") void * func_08000584(u32 size)
{
    return __builtin_new(size);
}

// 0x08000590
EC SECTION(".text.delete_forward") void func_08000590(void * ptr)
{
    __builtin_delete(ptr);
}

static void * alloc(size_t size)
{
    for (;;)
    {
        void * result = malloc(size);

        if (result != nullptr)
            return result;

        if (__new_handler == nullptr)
            return nullptr;

        __new_handler();
    }
}

std::new_handler std::set_new_handler(std::new_handler nh)
{
    new_handler old = __new_handler;
    __new_handler = nh;
    return old;
}

void * operator new(std::size_t size)
{
    void * result = alloc(size);

    if (result == nullptr)
        return nullptr;

    return result;
}

void * operator new[](std::size_t size)
{
    return operator new(size);
}

void * operator new(std::size_t size, std::nothrow_t const & nothrow)
{
    return alloc(size);
}

void * operator new[](std::size_t size, std::nothrow_t const & nothrow)
{
    return operator new(size, nothrow);
}

void operator delete(void * ptr)
{
    free(ptr);
}

void operator delete[](void * ptr)
{
    operator delete(ptr);
}

void operator delete(void * ptr, std::nothrow_t const & nothrow)
{
    free(ptr);
}

void operator delete[](void * ptr, std::nothrow_t const & nothrow)
{
    operator delete(ptr, nothrow);
}

#ifndef MERGE2_H
#define MERGE2_H

#include <cstddef>
#include <new>

/*
VARIANT II - merge2

SECURITY ANALYSIS (original merge):
1. No capacity check for output array c
2. Not exception-safe if T throws during assignment
3. Array c may be partially modified
4. No cleanup of partially written elements

FIX (merge_safe):
1. Signature changed to avoid using external buffer
2. Allocates memory internally
3. Uses placement new (constructor instead of assignment)
4. Cleans up properly on exception

BASIC GUARANTEE:
- No memory leaks
- No invalid state
*/

// ORIGINAL VERSION
template<class T>
T* merge(const T* a, std::size_t sa,
         const T* b, std::size_t sb,
         T* c)
{
    std::size_t i = 0, j = 0, k = 0;

    while (i < sa && j < sb) {
        if (b[j] < a[i]) {
            c[k++] = b[j++];
        } else {
            c[k++] = a[i++];
        }
    }

    while (i < sa) c[k++] = a[i++];
    while (j < sb) c[k++] = b[j++];

    return c + k;
}

// SAFE VERSION
template<class T>
T* merge_safe(const T* a, std::size_t sa,
              const T* b, std::size_t sb)
{
    std::size_t sc = sa + sb;
    T* res = static_cast<T*>(::operator new(sizeof(T) * sc));
    std::size_t constructed = 0;

    std::size_t i = 0, j = 0;

    try {
        while (i < sa && j < sb) {
            if (b[j] < a[i]) {
                new (res + constructed) T(b[j++]);
            } else {
                new (res + constructed) T(a[i++]);
            }
            ++constructed;
        }

        while (i < sa) {
            new (res + constructed) T(a[i++]);
            ++constructed;
        }

        while (j < sb) {
            new (res + constructed) T(b[j++]);
            ++constructed;
        }
    } catch (...) {
        while (constructed > 0) {
            res[--constructed].~T();
        }
        ::operator delete(res);
        throw;
    }

    return res;
}

template<class T>
void destroy_array(T* ptr, std::size_t count)
{
    while (count > 0) {
        ptr[--count].~T();
    }
    ::operator delete(ptr);
}

#endif

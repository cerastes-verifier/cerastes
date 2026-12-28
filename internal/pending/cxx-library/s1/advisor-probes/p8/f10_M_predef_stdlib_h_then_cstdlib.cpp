#define _GLIBCXX_INCLUDE_NEXT_C_HEADERS
#include <stdlib.h>
#include <cstdlib>

#ifdef _GLIBCXX_STDLIB_H
#define B4 4
#else
#define B4 0
#endif
#ifdef _GLIBCXX_CSTDLIB
#define B8 8
#else
#define B8 0
#endif
#ifdef _STDLIB_H
#define B16 16
#else
#define B16 0
#endif
#ifdef _LIBCPP_STDLIB_H
#define B32 32
#else
#define B32 0
#endif
#ifdef EXIT_FAILURE
#define B128 128
#else
#define B128 0
#endif
#ifdef NULL
#define B256 256
#else
#define B256 0
#endif
#ifdef _GLIBCXX_INCLUDE_NEXT_C_HEADERS
#define B512 512
#else
#define B512 0
#endif
template<int N> struct Show;
#ifdef B16X
Show<B4 + B8 + B16 + B32 + B128 + B256 + B512> x;
#else
Show<(sizeof(abs(1L)) == sizeof(long) ? 1 : 0) + (sizeof(div(1L, 1L)) == sizeof(ldiv_t) ? 2 : 0) + B4 + B8 + B16 + B32 + B128 + B256 + B512> x;
#endif

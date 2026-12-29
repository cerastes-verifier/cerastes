#include <cerastes.h>
#include <limits.h>
#include <stdint.h>
#if INT_MAX < 2147483647
#error "int"
#endif
#if UINT_MAX == 0xffffffff
typedef unsigned u32;
#endif
#if SIZE_MAX > UINT_MAX && LONG_MAX > INT_MAX
typedef unsigned long u64;
#endif
#ifndef SIZE_MAX
#define SIZE_MAX ((size_t)-1)
#endif
#ifndef INT_MAX
#define INT_MAX 0x7fffffff
#endif
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    u32 a = 1;
    return (int)a;
}

#include <cerastes.h>
#include <stddef.h>
char* my_strcpy_r(char* __restrict dest, const char* __restrict src, size_t len)
    CERASTES_REQUIRES(cerastes_reads_range(src, len + 1) && cerastes_owns_range(dest, len + 1))
    CERASTES_ENSURES(r, cerastes_reads_range(src, len + 1) && cerastes_owns_range(dest, len + 1) && r == dest)
{
    dest[0] = src[0];
    return dest;
}

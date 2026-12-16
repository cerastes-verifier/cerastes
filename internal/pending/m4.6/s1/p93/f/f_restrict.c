#include <cerastes.h>
#include <stddef.h>
char* my_strcpy_r(char* restrict dest, const char* restrict src, size_t len)
    CERASTES_REQUIRES(cerastes_reads_range(src, len + 1) && cerastes_owns_range(dest, len + 1))
    CERASTES_ENSURES(r, cerastes_reads_range(src, len + 1) && cerastes_owns_range(dest, len + 1) && r == dest)
{
    size_t i = 0U;
    CERASTES_INVARIANT(i <= len) CERASTES_DECREASES(len - i)
    while (i < len)
    {
        dest[i] = src[i];
        ++i;
    }
    dest[i] = '\0';
    return dest;
}

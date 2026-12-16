#include <cerastes.h>
#include <stddef.h>
void* my_memcpy_v(void* dest, const void* src, size_t n)
    CERASTES_REQUIRES(cerastes_owns_range((char*)dest, n) && cerastes_reads_range((const char*)src, n))
    CERASTES_ENSURES(r, cerastes_owns_range((char*)dest, n) && cerastes_reads_range((const char*)src, n) && r == dest)
{
    char* d = (char*)dest;
    const char* s = (const char*)src;
    size_t i = 0U;
    CERASTES_INVARIANT(i <= n) CERASTES_DECREASES(n - i)
    while (i < n)
    {
        d[i] = s[i];
        ++i;
    }
    return d;
}

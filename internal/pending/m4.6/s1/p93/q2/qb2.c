#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool byte_same(size_t k, const char *a, const char *b, size_t i, size_t n)
{
    return !(i <= k && k < n) || a[k] == b[k];
}

CERASTES_PURE bool bytes_equal(const char *a, const char *b, size_t i, size_t n)
    CERASTES_REQUIRES(i <= n && cerastes_reads_range(a, n) && cerastes_reads_range(b, n))
    CERASTES_ENSURES(r, !cerastes_forall(byte_same, a, b, i, n) || r)
    CERASTES_DECREASES(n - i)
{
    return i == n || (a[i] == b[i] && bytes_equal(a, b, i + 1, n));
}

#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE bool same_at(long k, const char *a, const char *b, size_t n) { return !(0 <= k && (size_t)k < n) || a[k] == b[k]; }
void copy(char *dst, const char *src, size_t n)
    CERASTES_REQUIRES(cerastes_owns_range(dst, n) && cerastes_reads_range(src, n))
    CERASTES_ENSURES(cerastes_owns_range(dst, n) && cerastes_reads_range(src, n) && cerastes_forall(same_at, dst, src, n))
{
  size_t i = 0;
  CERASTES_INVARIANT(i <= n && cerastes_forall(same_at, dst, src, i))
  CERASTES_DECREASES(n - i)
  while (i < n) { dst[i] = src[i]; i++; }
}

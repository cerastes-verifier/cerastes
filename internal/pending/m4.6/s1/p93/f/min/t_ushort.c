#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE bool same_at(int k, const unsigned short *a, const unsigned short *b, int n) { return !(0 <= k && k < n) || a[k] == b[k]; }
void copy(unsigned short *dst, const unsigned short *src, int n)
    CERASTES_REQUIRES(cerastes_owns_range(dst, n) && cerastes_reads_range(src, n))
    CERASTES_ENSURES(cerastes_owns_range(dst, n) && cerastes_reads_range(src, n) && cerastes_forall(same_at, dst, src, n))
{
  int i = 0;
  CERASTES_INVARIANT(i <= n && cerastes_forall(same_at, dst, src, i))
  CERASTES_DECREASES(n - i)
  while (i < n) { dst[i] = src[i]; i++; }
}

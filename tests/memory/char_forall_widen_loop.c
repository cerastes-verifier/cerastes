// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: Audit A's should-fix 1 (record 0075 item 1's exception F1): a mixed-width copy loop, an int range against an unsigned char range and against a signed char range: the later class's character read is promoted to int (value-preserving), the first class is an int
// Pre-registered from record 0075 item 1's exception F1 (Part A), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE bool same_iu(int k, const int *a, const unsigned char *b, int n)
{
  return !(0 <= k && k < n) || a[k] == b[k];
}

void widen_u(int *dst, const unsigned char *src, int n)
    CERASTES_REQUIRES(cerastes_owns_range(dst, n) && cerastes_reads_range(src, n))
    CERASTES_ENSURES(cerastes_owns_range(dst, n) && cerastes_reads_range(src, n) && cerastes_forall(same_iu, dst, src, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(same_iu, dst, src, i))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    dst[i] = src[i];
    i++;
  }
}

CERASTES_PURE bool same_is(int k, const int *a, const signed char *b, int n)
{
  return !(0 <= k && k < n) || a[k] == b[k];
}

void widen_s(int *dst, const signed char *src, int n)
    CERASTES_REQUIRES(cerastes_owns_range(dst, n) && cerastes_reads_range(src, n))
    CERASTES_ENSURES(cerastes_owns_range(dst, n) && cerastes_reads_range(src, n) && cerastes_forall(same_is, dst, src, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(same_is, dst, src, i))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    dst[i] = src[i];
    i++;
  }
}

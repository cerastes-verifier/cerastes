// expect: error invariant-preserved @ L18
// mode: c23, c++20
// twin: tests/memory/char_forall_copy_loop.c
// Pins: 0075 item 1's exception (tests/memory/negative/forall_copy_loop_zero.c): the loop stores 0 instead of src[i], so the two-class invariant is not preserved (one error)
// Pre-registered from record 0075 item 1's exception F1 (Part A), before any run: invariant-preserved at the marked line
#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE bool same_at_u(int k, const unsigned char *a, const unsigned char *b, int n)
{
  return !(0 <= k && k < n) || a[k] == b[k];
}

void copy_u(unsigned char *dst, const unsigned char *src, int n)
    CERASTES_REQUIRES(cerastes_owns_range(dst, n) && cerastes_reads_range(src, n))
    CERASTES_ENSURES(cerastes_owns_range(dst, n) && cerastes_reads_range(src, n) && cerastes_forall(same_at_u, dst, src, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(same_at_u, dst, src, i))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    dst[i] = 0;
    i++;
  }
}

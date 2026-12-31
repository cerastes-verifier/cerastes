// expect: error uninitialized @ L20
// mode: c23, c++20
// twin: tests/memory/must_init_loop_apply_prefix.c
// Pins: 0087 item 6: the same invariant with the function applied over the whole range, which is not yet filled: `uninitialized` at the invariant, in time (question 2302: the two shapes that run out of time are M8's)
// Expected from record 0087 item 6 and table T-G, before this file's first run on the build
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool zero_at(int k, const int *p, int m)
{
  return !(0 <= k && k < m) || p[k] == 0;
}
CERASTES_PURE int lastn(const int *a, int n) CERASTES_REQUIRES(0 < n && cerastes_reads_range(a, n)) { return a[n - 1]; }

void fill(int *p CERASTES_MUST_INIT, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 < n && n <= 100)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(zero_at, p, i) && (lastn(p, n) == 0 || i < n))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i] = 0;
    i++;
  }
}

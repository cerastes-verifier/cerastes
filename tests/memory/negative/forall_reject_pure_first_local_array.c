// expect: rejected cerastes-unsupported_annotation @ L24
// mode: c23, c++20
// twin: tests/memory/forall_pure_first_way.c
// Pins: record 0086 item 7 (E22): a `check` applies a `pure` function whose quantified clause reads `a[0]`, over a local array
// Pre-registered from record 0086 (S19 Part B), before its code
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool ge_first(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= a[0];
}

CERASTES_PURE int least(const int *a, int n)
    CERASTES_REQUIRES(0 < n && cerastes_reads_range(a, n) && cerastes_forall(ge_first, a, n))
{
  return a[0] + 0 * n;
}

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  int s[4] = {0, 1, 2, 3};
  CERASTES_CHECK(least(s, 4) == 0);
  return s[0];
}

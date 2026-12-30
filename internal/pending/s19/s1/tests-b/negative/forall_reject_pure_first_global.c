// expect: rejected cerastes-unsupported_annotation @ L26
// mode: c23, c++20
// twin: tests/memory/forall_pure_first_way.c
// Pins: record 0086 item 7: the quantified clause reads `a[r]`, over a global array
// Pre-registered from record 0086 (S19 Part B), before its code
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool ge_at(int i, const int *a, int n, int r)
{
  return !(0 <= i && i < n) || a[i] >= a[r];
}

CERASTES_PURE int element_at(const int *a, int n, int r)
    CERASTES_REQUIRES(0 <= r && r < n && cerastes_reads_range(a, n) && cerastes_forall(ge_at, a, n, r))
{
  return a[r] + 0 * n;
}

int limit[4];

int f(void)
    CERASTES_REQUIRES(cerastes_reads(limit) && cerastes_forall(ge_at, limit, 4, 0))
    CERASTES_ENSURES(r, cerastes_reads(limit) && r == 0)
{
  CERASTES_CHECK(element_at(limit, 4, 0) == limit[0]);
  return 0;
}

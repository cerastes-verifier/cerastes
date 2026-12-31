// expect: rejected cerastes-unsupported_annotation @ L24
// mode: c23, c++20
// twin: tests/memory/forall_pure_first_way.c
// Pins: record 0086 item 7: the quantified clause reads `*a`, over a pointer parameter
// Pre-registered from record 0086 (S19 Part B), before its code
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool ge_head(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= *a;
}

CERASTES_PURE int lowest(const int *a, int n)
    CERASTES_REQUIRES(0 < n && cerastes_reads_range(a, n) && cerastes_forall(ge_head, a, n))
{
  return *a + 0 * n;
}

int f(const int *s)
    CERASTES_REQUIRES(cerastes_reads_range(s, 2) && s[0] == 0 && s[1] == 1)
    CERASTES_ENSURES(r, cerastes_reads_range(s, 2) && r == 0)
{
  CERASTES_CHECK(lowest(s, 2) == 0);
  return s[0];
}

// expect: error out-of-bounds @ L20
// expect: error permission @ L20
// mode: c23, c++20
// twin: tests/memory/forall_or_right_invariant.c
// Pins: record 0086 item 8: the quantifier under the guard reads one element past the local array, under `c > 0 ||` (the bound row and the permission row of that one read)
// Pre-registered from record 0086 (S19 Part B), before its code
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

int under_or(int c)
    CERASTES_ENSURES(r, r == 0)
{
  int a[4] = {1, 2, 3, 4};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && (c > 0 || cerastes_forall(nonneg, a, i + 1)))
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    i = i + 1;
  }
  (void)a[0];
  (void)c;
  return 0;
}

int has_negative(const int *a, int n)
    CERASTES_REQUIRES(n >= 0 && cerastes_reads_range(a, n))
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && (r != 0 || cerastes_forall(nonneg, a, n)))
{
  int i = 0;
  int found = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && (found != 0 || cerastes_forall(nonneg, a, i)))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (a[i] < 0) {
      found = 1;
    }
    i = i + 1;
  }
  return found;
}

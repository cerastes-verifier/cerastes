// expect: error postcondition @ L19
// mode: c23, c++20
// twin: tests/memory/forall_set_one_old.c
// Pins: 0061 item 8, 0082 item 11: the body also writes a[0], so the quantified keep-its-value clause, the only clause over the values, fails at the closing brace. With its `old` dropped in the `ensures` (which the lint cannot see) each element would be compared with itself and this file would verify
#include <cerastes.h>

CERASTES_PURE bool kept(int i, const int *a, int n, int j)
{
  return !(0 <= i && i < n && i != j) || a[i] == cerastes_old(a[i]);
}

void set_one(int *a, int n, int j, int v)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && 0 <= j && j < n)
    CERASTES_ENSURES(cerastes_owns_range(a, n) && cerastes_forall(kept, a, n, j))
{
  (void)n;
  a[j] = v;
  a[0] = 7;
}  // <- here

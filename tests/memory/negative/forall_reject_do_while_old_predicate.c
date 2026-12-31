// expect: rejected cerastes-old_outside_ensures @ L17
// mode: c23, c++20
// twin: tests/memory/forall_pointer_loads_positions.c
// Pins: record 0086 item 8: the invariant of a `do ... while (0)` is lowered as a `check`: a quantifier whose function uses `cerastes_old` is refused there as in a `check`, at the clause's line
// Pre-registered from record 0086 (S19 Part B), written after its code (test-mutator-8), before its first run
#include <cerastes.h>

CERASTES_PURE bool same(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] == cerastes_old(a[i]);
}

void f(int *p, int n, int c)
    CERASTES_REQUIRES(n >= 1 && cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  CERASTES_INVARIANT(cerastes_forall(same, p, n))
  do {
  } while (0);
  (void)p;
  (void)n;
  (void)c;
}

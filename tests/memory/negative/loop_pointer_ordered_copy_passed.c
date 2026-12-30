// expect: error lifetime @ L28
// mode: c23, c++20
// twin: tests/memory/loop_pointer_ordered_copy.c
// Pins: record 0086 item 10 (c) (2240): the same copy passed: the row stands at the pass (a false alarm with its way out)
// From record 0086 item 10 (S19 Part C), written after its code
#include <cerastes.h>
#include <stddef.h>

void sinki(int *)
{
  (void)0;
}

void f(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 2 <= n && n <= 100)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int *q = &p[0];
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n - 1 && p <= q && q <= p + n - 1)
  CERASTES_DECREASES(n - i)
  while (i < n - 1 && q < p + n - 1)
  {
    q++;
    i++;
  }
  int *r = q;
  sinki(r);
}

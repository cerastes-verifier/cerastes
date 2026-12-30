// expect: error lifetime @ L28
// expect: error lifetime @ L43
// expect: error lifetime @ L63
// expect: error lifetime @ L65
// mode: c23, c++20
// twin: tests/memory/loop_pointer_ordered_copy.c
// Pins: record 0086 item 10 (c): a pointer written only in the step of a `for`, in a loop's condition, or in a loop under an `if` that also copies it there, is a loop pointer too
// From record 0086 item 10 (S19 Part C), written after its code
#include <cerastes.h>
#include <stddef.h>

void sinki(int *)
{
  (void)0;
}

void step(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 2 <= n && n <= 100)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int *q = &p[0];
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n - 1 && p <= q && q <= p + i)
  CERASTES_DECREASES(n - i)
  for (; i < n - 1; i++, q++)
  {
  }
  sinki(q);
}

void cond(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 2 <= n && n <= 100)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int *q = &p[0];
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n - 1 && p <= q && q <= p + i)
  CERASTES_DECREASES(n - i)
  while (i < n - 1 && q++ < p + n - 1)
  {
    i++;
  }
  sinki(q);
}

void branch(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n && n <= 100)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int *q = &p[0];
  int *r = &p[0];
  if (n > 2)
  {
    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= n)
    CERASTES_DECREASES(n - i)
    while (i < n)
    {
      int x = 0;
      q = &x;
      i = i + 1;
    }
    r = q;
  }
  sinki(r);
}

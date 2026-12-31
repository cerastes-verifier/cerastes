// expect: error lifetime @ L33
// expect: error lifetime @ L50
// expect: error lifetime @ L67
// expect: error lifetime @ L85
// expect: error lifetime @ L101
// expect: error lifetime @ L68
// mode: c23, c++20
// twin: tests/memory/loop_pointer_passed.c
// Pins: record 0086 item 10 (c): a pointer to an object that ended is passed and returned: `lifetime`, not the internal row behind it
// From record 0086 item 10 (S19 Part C), written after its code
#include <cerastes.h>
#include <stddef.h>

void sinki(int *)
{
  (void)0;
}

void pass(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n && n <= 100)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int *q = &p[0];
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n)
  {
    int x = 0;
    q = &x;
    i = i + 1;
  }
  sinki(q);
}

int * give(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n && n <= 100)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  int *q = &p[0];
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n)
  {
    int x = 0;
    q = &x;
    i = i + 1;
  }
  return q;
}

void either(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n && n <= 100)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int *q = &p[0];
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n)
  {
    int x = 0;
    q = &x;
    i = i + 1;
  }
  sinki(n > 5 ? q : p);
  sinki(n > 5 ? p : q);
}

void after(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n && n <= 100)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int *q = &p[0];
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n)
  {
    int x = 0;
    q = &x;
    i = i + 1;
  }
  sinki((i++, q));
}

void step(int *p, int n)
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
  sinki(q++);
}

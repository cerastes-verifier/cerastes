// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0086 item 10 (c) (2240): a copy of a loop pointer, a chain of copies and an assignment used as a value are passed with the tie
// From record 0086 item 10 (S19 Part C), written after its code
#include <cerastes.h>
#include <stddef.h>

void sinki(int *)
{
  (void)0;
}

void copy(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n && n <= 100)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int *q = &p[0];
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && ((i == 0 && q == p) || (0 < i && q == p + (i - 1))))
  CERASTES_DECREASES(n - i)
  while (i < n)
  {
    q = &p[i];
    i = i + 1;
  }
  int *r = q;
  sinki(r);
}

void chain(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n && n <= 100)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int *q = &p[0];
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && ((i == 0 && q == p) || (0 < i && q == p + (i - 1))))
  CERASTES_DECREASES(n - i)
  while (i < n)
  {
    q = &p[i];
    i = i + 1;
  }
  int *r;
  r = q;
  int *s = r;
  int *t;
  sinki((t = s));
  sinki(t);
}

void inside(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n && n <= 100)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int *q = &p[0];
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && ((i == 0 && q == p) || (0 < i && q == p + (i - 1))))
  CERASTES_DECREASES(n - i)
  while (i < n)
  {
    q = &p[i];
    i = i + 1;
  }
  int *t;
  int *u = (t = q);
  sinki(t);
  sinki(u);
}

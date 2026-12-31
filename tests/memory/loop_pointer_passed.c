// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0086 item 10 (c) (2206): a pointer local that a loop writes is passed (also as the value of `?:`, of a comma and of `q++`) and returned, with the invariant that ties it to the counter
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
  CERASTES_INVARIANT(0 <= i && i <= n && ((i == 0 && q == p) || (0 < i && q == p + (i - 1))))
  CERASTES_DECREASES(n - i)
  while (i < n)
  {
    sinki(q);
    q = &p[i];
    i = i + 1;
  }
}

int * give(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n && n <= 100)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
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
  return q;
}

void either(int *p, int n)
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
  sinki(n > 5 ? q : p);
  sinki(n > 5 ? p : q);
}

void after(int *p, int n)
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
  sinki((i++, q));
}

void step(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 2 <= n && n <= 100)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int *q = &p[0];
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n - 1 && q == p + i)
  CERASTES_DECREASES(n - i)
  while (i < n - 1 && q < p + n - 1)
  {
    q++;
    i++;
  }
  sinki(q++);
}

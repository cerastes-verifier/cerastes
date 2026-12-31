// expect: verified
// expect: native-ok
// mode: c23
// c-only: a compound literal is not C++
// Pins: record 0086 item 10 (c): a structure written where it is passed or returned, holding a pointer that a loop writes, with the tie
// From record 0086 item 10 (S19 Part C), written after its code
#include <cerastes.h>
#include <stddef.h>

struct H
{
  int *q;
};

void sinks(struct H)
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
    q = &p[i];
    i = i + 1;
  }
  sinks((struct H){q});
}

struct H give(int *p, int n)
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
  return (struct H){q};
}

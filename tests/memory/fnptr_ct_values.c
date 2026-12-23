// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 items 1, 3, 5, 6: a contract type with value clauses and a named result: an implementer proved at its conversion; callers learn the type's `ensures` (the loop's bound needs it) and meet its `requires`
#include <cerastes.h>
#include <stddef.h>

typedef bool int_predicate(int x)
    CERASTES_REQUIRES(x >= 0)
    CERASTES_ENSURES(r, !r || x < 100);

bool below_fifty(int x)
    CERASTES_REQUIRES(x >= 0)
    CERASTES_ENSURES(r, r == (x < 50))
{
  return x < 50;
}

int first_small(int_predicate *p, int x)
    CERASTES_REQUIRES(p != NULL && x >= 0)
    CERASTES_ENSURES(r, r == -1 || (r == x && r < 100))
{
  if (p(x)) {
    return x;
  }
  return -1;
}

int count(int_predicate *p, int n)
    CERASTES_REQUIRES(p != NULL && n >= 0)
    CERASTES_ENSURES(r, 0 <= r && r <= n && r <= 100)
{
  int c = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && 0 <= c && c <= i && c <= 100)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (p(i)) {
      c = c + 1;
    }
    i = i + 1;
  }
  return c;
}

int use(void)
{
  int a = first_small(below_fifty, 5);
  int b = count(below_fifty, 7);
  return a < b;
}

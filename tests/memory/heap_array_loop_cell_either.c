// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 19a (S11 Part A: a pointer local of an array-allocated type takes the one-cell place beside its range place, on where the function does not hold the block's token): a pointer that is EITHER the array's base or a structure's member at run time (the planning's spike s19): the range place carries it where the function holds the token, the cell place where not
// Pre-registered from .claude/plans/s11-loop-places.md section 3 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct pair { int a; int b; };

int f(int n, int c)
    CERASTES_REQUIRES(2 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0 || r == -1)
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return -1;
  }
  struct pair *s = (struct pair *)malloc(sizeof(struct pair));
  if (s == NULL) {
    free(p);
    return -1;
  }
  s->a = 1;
  s->b = 1;
  p[0] = 1;
  int *r = p;
  if (c != 0) {
    r = &s->b;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *r = 9;
    i++;
  }
  CERASTES_CHECK(s->a == 1);
  free(s);
  free(p);
  return 0;
}

int g(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0)
{
  int *p = (int *)malloc(n * sizeof(int));
  free(p);
  return 0;
}

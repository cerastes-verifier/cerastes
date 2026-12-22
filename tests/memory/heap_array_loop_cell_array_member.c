// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 19a (S11 Part A: a pointer local of an array-allocated type takes the one-cell place beside its range place, on where the function does not hold the block's token): an element of an ARRAY member (`r = &s->a[1]`, the planning's spike s16) beside an unrelated `int` array; `s->a[0]` and `s->k` keep their values across the loop
// Pre-registered from .claude/plans/s11-loop-places.md section 3 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct buf { int a[4]; int k; };

int f(int n)
    CERASTES_REQUIRES(2 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0 || r == -1)
{
  struct buf *s = (struct buf *)malloc(sizeof(struct buf));
  if (s == NULL) {
    return -1;
  }
  s->a[0] = 5;
  s->a[1] = 1;
  s->k = 6;
  int *r = &s->a[1];
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *r = 9;
    i++;
  }
  CERASTES_CHECK(s->a[0] == 5 && s->k == 6);
  free(s);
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

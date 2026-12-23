// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 19a (S11 Part A: a pointer local of an array-allocated type takes the one-cell place beside its range place, on where the function does not hold the block's token): a `char` member (`r = &s->c`, the planning's spike s06) beside an unrelated `char` buffer; the sibling `s->k` keeps its value across the loop
// Pre-registered from .claude/plans/s11-loop-places.md section 3 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct rec { char c; int k; };

int f(int n)
    CERASTES_REQUIRES(2 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0 || r == -1)
{
  struct rec *s = (struct rec *)malloc(sizeof(struct rec));
  if (s == NULL) {
    return -1;
  }
  s->c = 1;
  s->k = 5;
  char *r = &s->c;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *r = 9;
    i++;
  }
  CERASTES_CHECK(s->k == 5);
  free(s);
  return 0;
}

int g(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0)
{
  char *p = (char *)malloc(n);
  free(p);
  return 0;
}

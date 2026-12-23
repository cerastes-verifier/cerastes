// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 19a (S11 Part A, the written sites' rows against the cell place): a loop whose invariant WRITES `cerastes_owns_block(u)` for one block while it writes through `r = &s->b`, a pointer into another heap structure's member, beside an unrelated `int` array: the written block site and the cell place are apart
// Pre-registered from record 0065 item 19 "Amended by S11" and .claude/plans/s11-loop-places.md, before any run
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct pair { int a; int b; };
struct box { int v; };

int f(struct box *t, int n)
    CERASTES_REQUIRES(2 <= n && n <= 100 && cerastes_owns_block(t))
    CERASTES_ENSURES(res, (res == 0 || res == -1) && cerastes_owns_block(t))
{
  struct pair *s = (struct pair *)malloc(sizeof(struct pair));
  if (s == NULL) {
    return -1;
  }
  s->a = 1;
  s->b = 1;
  int *r = &s->b;
  struct box *u = t;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_owns_block(u))
  CERASTES_INVARIANT(i == 0 || *r == 2)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *r = 2;
    u->v = 3;
    i++;
  }
  CERASTES_CHECK(*r == 2 && s->a == 1);
  free(s);
  return 0;
}

int g(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
    CERASTES_ENSURES(res, res == 0)
{
  int *p = (int *)malloc(n * sizeof(int));
  free(p);
  return 0;
}

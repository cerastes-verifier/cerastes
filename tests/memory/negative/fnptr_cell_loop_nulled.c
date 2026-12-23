// expect: error invariant-preserved @ L25
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_loop.c
// Pins: record 0076 item 9: the loop body nulls the member, so the invariant is not preserved
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

struct ops {
  int (*cb)(int);
  int k;
};

static int apply_n(struct ops *s, int n)
    CERASTES_REQUIRES(cerastes_owns(*s) && s->cb != NULL && 0 <= n && n <= 100)
    CERASTES_ENSURES(r, cerastes_owns(*s))
{
  int acc = 0;
  CERASTES_INVARIANT(cerastes_owns(*s) && s->cb != NULL && 0 <= n && n <= 100)  // <- here
  CERASTES_DECREASES(n)
  while (n > 0) {
    acc = s->cb(acc);
    s->cb = NULL;
    n -= 1;
  }
  return acc;
}

int use(void)
{
  struct ops s = {inc, 0};
  int r = apply_n(&s, 3);
  return r > s.k;
}

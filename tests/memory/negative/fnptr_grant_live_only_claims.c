// expect: error check @ L28
// mode: c23, c++20
// twin: tests/memory/fnptr_grant_live_only.c
// Pins: G1: after a function that has `cerastes_live` only, the cell is what the caller stored
// Pre-registered from briefings/grants.md (G1 to G5) and edg-backend-c-report-3 before the runs of M4.7 session 4; checked against them
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

typedef int plain_fn(int x);

struct ops {
  plain_fn *cb;
};

void look(const struct ops *p)
    CERASTES_REQUIRES(cerastes_live(p))
    CERASTES_ENSURES(cerastes_live(p));

void count(struct ops *p, int *q)
    CERASTES_REQUIRES(cerastes_owns(*q))
    CERASTES_ENSURES(cerastes_owns(*q));

static int f(int x)
{
  struct ops o = {f};
  look(&o);
  CERASTES_CHECK(o.cb == NULL);  // <- here
  return x;
}

static int g(int x)
{
  struct ops o = {g};
  int k = 0;
  count(&o, &k);
  CERASTES_CHECK(o.cb != NULL);
  return x;
}

int use(int x)
{
  return f(x) > 0 ? g(x) : 0;
}

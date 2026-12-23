// expect: rejected cerastes-function_pointer_recursion @ L34
// mode: c23, c++20
// twin: tests/memory/fnptr_grant_sibling.c
// Pins: G2: a function type found through a grant hands over what its own `requires` gives
// Pre-registered from briefings/grants.md (G1 to G5) and edg-backend-c-report-3 before the runs of M4.7 session 4; checked against them
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

typedef int plain_fn(int x);

struct cells {
  plain_fn *cb;
};

typedef void fill_fn(struct cells *o)
    CERASTES_REQUIRES(cerastes_owns(*o))
    CERASTES_ENSURES(cerastes_owns(*o));

struct filler {
  fill_fn *fill;
};

void run(const struct filler *m)
    CERASTES_REQUIRES(cerastes_reads(*m))
    CERASTES_ENSURES(cerastes_reads(*m));

static int f(int x);

static void put(struct cells *o)
    CERASTES_REQUIRES(cerastes_owns(*o))
    CERASTES_ENSURES(cerastes_owns(*o))
{
  o->cb = f;  // <- here
}

static int f(int x)
{
  struct filler m = {put};
  run(&m);
  return x;
}

int use(int x)
{
  return f(x);
}

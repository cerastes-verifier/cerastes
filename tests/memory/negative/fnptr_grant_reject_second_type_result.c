// expect: rejected cerastes-function_pointer_recursion @ L34
// mode: c23, c++20
// twin: tests/memory/fnptr_grant_sibling.c
// Pins: G2: a function type found through a grant hands over what its result's `ensures` gives
// Pre-registered from briefings/grants.md (G1 to G5) and edg-backend-c-report-3 before the runs of M4.7 session 4; checked against them
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

typedef int plain_fn(int x);

struct cells {
  plain_fn *cb;
};

typedef struct cells *make_fn(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_reads(*r));

struct maker {
  make_fn *make;
};

void run(const struct maker *m)
    CERASTES_REQUIRES(cerastes_reads(*m))
    CERASTES_ENSURES(cerastes_reads(*m));

static int f(int x);

static struct cells held = {NULL};

static struct cells *make(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_reads(*r))
{
  held.cb = f;  // <- here
  return &held;
}

static int f(int x)
{
  struct maker m = {make};
  run(&m);
  return x;
}

int use(int x)
{
  return f(x);
}

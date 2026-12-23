// expect: rejected cerastes-function_pointer_recursion @ L24
// mode: c23, c++20
// twin: tests/memory/fnptr_grant_empty_contract.c
// Pins: G1: an atom under a guard gives the object all the same
// Pre-registered from briefings/grants.md (G1 to G5) and edg-backend-c-report-3 before the runs of M4.7 session 4; checked against them
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

typedef int plain_fn(int x);

struct ops {
  plain_fn *cb;
};

static int f(int x);

void run(const struct ops *p)
    CERASTES_REQUIRES(p == NULL || cerastes_reads(*p))
    CERASTES_ENSURES(p == NULL || cerastes_reads(*p));

static int f(int x)
{
  struct ops o = {f};  // <- here
  run(&o);
  return x;
}

int use(int x)
{
  return f(x);
}

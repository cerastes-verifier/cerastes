// expect: error check @ L22
// mode: c23, c++20
// twin: tests/memory/fnptr_grant_empty_contract.c
// Pins: G1: the caller's knowledge after the call is exact, not anything
// Pre-registered from briefings/grants.md (G1 to G5) and edg-backend-c-report-3 before the runs of M4.7 session 4; checked against them
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

typedef int plain_fn(int x);

struct ops {
  plain_fn *cb;
};

void run(struct ops *p) CERASTES_ENSURES(true);

static int f(int x)
{
  struct ops o = {f};
  run(&o);
  CERASTES_CHECK(o.cb == NULL);  // <- here
  return x;
}

int use(int x)
{
  return f(x);
}

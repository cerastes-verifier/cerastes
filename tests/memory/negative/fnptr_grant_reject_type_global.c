// expect: rejected cerastes-function_pointer_recursion @ L32
// mode: c23, c++20
// twin: tests/memory/fnptr_grant_empty_contract.c
// Pins: G1: a global named by the contract of a function type without parameters, at a call through the type
// Pre-registered from briefings/grants.md (G1 to G5) before the runs of M4.7 session 4; checked against them
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

typedef int plain_fn(int x);

struct ops {
  plain_fn *cb;
};

struct ops g;

typedef void run_fn(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g));

void ext_run(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g));

static int f(int x);

static int call(run_fn *r, int x)
    CERASTES_REQUIRES(r != NULL && cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g))
{
  g.cb = f;  // <- here
  r();
  return x;
}

static int f(int x)
{
  return call(ext_run, x);
}

int use(int x)
{
  return f(x);
}

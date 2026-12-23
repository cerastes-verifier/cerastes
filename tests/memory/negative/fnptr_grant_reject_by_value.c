// expect: rejected cerastes-function_pointer_recursion @ L23
// mode: c23, c++20
// twin: tests/memory/fnptr_grant_empty_contract.c
// Pins: G1: a by-value parameter of the function type, with no atom
// Pre-registered from briefings/grants.md (G1 to G5) and edg-backend-c-report-3 before the runs of M4.7 session 4; checked against them
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

typedef int plain_fn(int x);

struct ops {
  plain_fn *cb;
};

static int f(int x);

void run(plain_fn *c)
    CERASTES_ENSURES(true);

static int f(int x)
{
  run(f);  // <- here
  return x;
}

int use(int x)
{
  return f(x);
}

// expect: rejected cerastes-function_pointer_recursion @ L29
// mode: c23, c++20
// twin: tests/memory/fnptr_grant_empty_contract.c
// Pins: G1: at any depth by value inside the object
// Pre-registered from briefings/grants.md (G1 to G5) and edg-backend-c-report-3 before the runs of M4.7 session 4; checked against them
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

typedef int plain_fn(int x);

struct ops {
  plain_fn *cb;
};

static int f(int x);

struct outer {
  struct ops in;
  int k;
};

void run(const struct outer *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(cerastes_reads(*p));

static int f(int x)
{
  struct outer o = {{f}, 0};  // <- here
  run(&o);
  return x;
}

int use(int x)
{
  return f(x);
}

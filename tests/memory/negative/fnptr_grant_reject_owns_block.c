// expect: rejected cerastes-function_pointer_recursion @ L27
// mode: c23, c++20
// twin: tests/memory/fnptr_grant_empty_contract.c
// Pins: G1: a block atom gives the block's members
// Pre-registered from briefings/grants.md (G1 to G5) and edg-backend-c-report-3 before the runs of M4.7 session 4; checked against them
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

typedef int plain_fn(int x);

struct ops {
  plain_fn *cb;
};

static int f(int x);

void run(struct ops *p)
    CERASTES_REQUIRES(cerastes_owns_block(p));

static int f(int x)
{
  struct ops *o = (struct ops *)malloc(sizeof(struct ops));
  if (o == NULL) {
    abort();
  }
  o->cb = f;  // <- here
  run(o);
  return x;
}

int use(int x)
{
  return f(x);
}

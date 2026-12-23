// expect: rejected cerastes-function_pointer_recursion @ L26
// mode: c23, c++20
// twin: tests/memory/fnptr_grant_empty_contract.c
// Pins: G4: an `owning` parameter: what it owns counts, with no contract
// Pre-registered from briefings/grants.md (G1 to G5) and edg-backend-c-report-3 before the runs of M4.7 session 4; checked against them
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

typedef int plain_fn(int x);

struct ops {
  plain_fn *cb;
};

static int f(int x);

void run(CERASTES_OWNING struct ops *p);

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

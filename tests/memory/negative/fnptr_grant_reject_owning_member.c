// expect: rejected cerastes-function_pointer_recursion @ L32
// mode: c23, c++20
// twin: tests/memory/fnptr_grant_empty_contract.c
// Pins: G4: an `owning` member of an object the contract gives: what it owns counts
// Pre-registered from briefings/grants.md (G1 to G5) and edg-backend-c-report-3 before the runs of M4.7 session 4; checked against them
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

typedef int plain_fn(int x);

struct ops {
  plain_fn *cb;
};

static int f(int x);

struct holder {
  CERASTES_OWNING struct ops *p;
};

void run(struct holder *h)
    CERASTES_REQUIRES(cerastes_owns(*h) && h->p != NULL)
    CERASTES_ENSURES(cerastes_owns(*h));

static int f(int x)
{
  struct ops *o = (struct ops *)malloc(sizeof(struct ops));
  if (o == NULL) {
    abort();
  }
  o->cb = f;  // <- here
  struct holder h = {o};
  run(&h);
  free(o);
  return x;
}

int use(int x)
{
  return f(x);
}

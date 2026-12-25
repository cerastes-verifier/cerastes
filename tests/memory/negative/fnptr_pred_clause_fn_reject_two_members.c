// expect: rejected cerastes-predicate @ L21
// mode: c23, c++20
// twin: tests/memory/fnptr_pred_clause_fn.c
// Pins: record 0076 item 24: `==` of two members is no clause
// Pre-registered from record 0076 item 24 before Part Q's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

struct holder {
  int (*cb)(int);
  int (*other)(int);
};

CERASTES_PREDICATE bool holder(struct holder *h)  // <- here
{
  return cerastes_owns_block(h) && h->cb == h->other;
}

int use(struct holder *h)
    CERASTES_REQUIRES(holder(h))
    CERASTES_ENSURES(r, holder(h))
{
  return 0;
}

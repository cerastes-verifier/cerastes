// expect: rejected cerastes-unsupported_expression @ L23
// mode: c23
// c-only: C++ forbids the address of `main` in the front end or has its own rules
// twin: tests/memory/fnptr_pred_clause_fn.c
// Pins: record 0076 item 24: a clause that names `main` (item 4, "Not built")
// Pre-registered from record 0076 item 24 before Part Q's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

int main(void)
{
  return 0;
}

struct holder {
  int (*cb)(void);
};

CERASTES_PREDICATE bool holder(struct holder *h)
{
  return cerastes_owns_block(h) && h->cb == main;  // <- here
}

int use(struct holder *h)
    CERASTES_REQUIRES(holder(h))
    CERASTES_ENSURES(r, holder(h))
{
  return 0;
}

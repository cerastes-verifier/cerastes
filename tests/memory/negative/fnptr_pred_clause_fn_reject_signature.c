// expect: rejected incompatible_operands @ L23
// mode: c23
// c-only: in C++ the comparison is an error of the front end
// twin: tests/memory/fnptr_pred_clause_fn.c
// Pins: record 0076 item 24: a function of another signature than the member's type: the front end refuses the comparison (the check of item 4 is reached by `..._reject_enum.c`)
// Pre-registered from record 0076 item 24 before Part Q's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

long wide(long x)
{
  return x;
}

struct holder {
  int (*cb)(int);
};

CERASTES_PREDICATE bool holder(struct holder *h)
{
  return cerastes_owns_block(h) && h->cb == wide;  // <- here
}

int use(struct holder *h)
    CERASTES_REQUIRES(holder(h))
    CERASTES_ENSURES(r, holder(h))
{
  return 0;
}

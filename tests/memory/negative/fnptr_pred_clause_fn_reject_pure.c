// expect: rejected cerastes-unsupported_expression @ L22
// mode: c23, c++20
// twin: tests/memory/fnptr_pred_clause_fn.c
// Pins: record 0076 item 24: a clause that names a `pure` function (item 4)
// Pre-registered from record 0076 item 24 before Part Q's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

CERASTES_PURE bool positive(int x)
{
  return x > 0;
}

struct holder {
  bool (*cb)(int);
};

CERASTES_PREDICATE bool holder(struct holder *h)
{
  return cerastes_owns_block(h) && h->cb == positive;  // <- here
}

int use(struct holder *h)
    CERASTES_REQUIRES(holder(h))
    CERASTES_ENSURES(r, holder(h))
{
  return 0;
}

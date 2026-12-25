// expect: rejected cerastes-function_pointer_recursion @ L32
// mode: c23, c++20
// twin: tests/memory/fnptr_pred_clause_fn_ct.c
// Pins: record 0076 item 24: a recursion that closes through the named function: the only conversion on the cycle is the clause
// Pre-registered from record 0076 item 24 before Part Q's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

typedef int step_fn(int x)
    CERASTES_REQUIRES(0 <= x && x < 100)
    CERASTES_ENSURES(r, r > x);

struct holder {
  step_fn *cb;
};

int step(int x)
    CERASTES_REQUIRES(0 <= x && x < 100)
    CERASTES_ENSURES(r, r == x + 1)
{
  step_fn *again = NULL;
  if (again != NULL) {
    (void)again(x);
  }
  return x + 1;
}

CERASTES_PREDICATE bool holder(struct holder *h)
{
  return cerastes_owns_block(h) && h->cb == step;  // <- here
}

int run(struct holder *h)
    CERASTES_REQUIRES(holder(h))
    CERASTES_ENSURES(r, holder(h))
{
  CERASTES_UNFOLD(holder(h));
  int r = h->cb(3);
  CERASTES_CHECK(r > 3);
  CERASTES_FOLD(holder(h));
  return r;
}

// expect: error null-dereference @ L27
// mode: c23, c++20
// twin: tests/memory/fnptr_pred_guarded.c
// Pins: record 0076 item 9 (question 722, the owner's (b)): the guarded form without the clause (the parenthesized atom alone is the shape record 0070 item 1 reads)
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

struct holder {
  int (*cb)(int);
};

CERASTES_PREDICATE bool holder(struct holder *h)
{
  return h == NULL || (cerastes_owns_block(h));
}

int run(struct holder *h, int x)
    CERASTES_REQUIRES(holder(h))
    CERASTES_ENSURES(r, holder(h))
{
  if (h == NULL) {
    return x;
  }
  CERASTES_UNFOLD(holder(h));
  int r = h->cb(x);  // <- here
  CERASTES_FOLD(holder(h));
  return r;
}

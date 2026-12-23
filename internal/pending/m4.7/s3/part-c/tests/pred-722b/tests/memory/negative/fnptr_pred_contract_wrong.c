// expect: error check @ L28
// mode: c23, c++20
// twin: tests/memory/fnptr_pred_contract.c
// Pins: record 0076 item 9 (question 722, the owner's (b)): the type's `ensures` and no more comes back from a call of the unfolded member
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int nat_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

struct holder {
  nat_fn *cb;
};

CERASTES_PREDICATE bool holder(struct holder *h)
{
  return cerastes_owns_block(h) && h->cb != NULL;
}

int run(struct holder *h, int x)
    CERASTES_REQUIRES(holder(h))
    CERASTES_ENSURES(r, holder(h))
{
  CERASTES_UNFOLD(holder(h));
  int r = h->cb(x);
  CERASTES_CHECK(r > 0);  // <- here
  CERASTES_FOLD(holder(h));
  return r;
}

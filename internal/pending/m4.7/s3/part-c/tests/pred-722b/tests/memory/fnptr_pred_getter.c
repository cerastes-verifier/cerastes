// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 9 (question 722, the owner's (b)): a getter over an `int` member of a predicate that has a value clause (il-analyst's risk 2: such a predicate is not `plain()`, which refuses some getter positions)
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

struct holder {
  int (*cb)(int);
  int k;
};

CERASTES_PREDICATE bool holder(struct holder *h)
{
  return cerastes_owns_block(h) && h->cb != NULL;
}

CERASTES_PURE int holder_k(struct holder *h)
    CERASTES_REQUIRES(holder(h))
{
  return cerastes_unfolding(holder(h), h->k);
}

int bump(struct holder *h)
    CERASTES_REQUIRES(holder(h) && holder_k(h) == 0)
    CERASTES_ENSURES(r, holder(h) && holder_k(h) == 1)
{
  CERASTES_UNFOLD(holder(h));
  h->k += 1;
  int r = h->cb(h->k);
  CERASTES_FOLD(holder(h));
  return r;
}

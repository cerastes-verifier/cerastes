// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 9: a member of a contract type behind a user predicate: after `unfold` the call owes the type's `requires` and gives its `ensures`
// Pre-registered from record 0076 item 9 before the run of M4.7 session 4; checked against it
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

typedef int nat_fn(int x)
    CERASTES_REQUIRES(x >= 0)
    CERASTES_ENSURES(r, r >= 0);

struct holder {
  nat_fn *cb;
};

CERASTES_PREDICATE bool holder(struct holder *h)
{
  return cerastes_owns_block(h) && h->cb != NULL;
}

int run(struct holder *h, int x)
    CERASTES_REQUIRES(holder(h) && x >= 0)
    CERASTES_ENSURES(r, holder(h) && r >= 0)
{
  CERASTES_UNFOLD(holder(h));
  int r = h->cb(x);
  CERASTES_FOLD(holder(h));
  return r;
}

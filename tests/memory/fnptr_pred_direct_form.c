// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 9 (D1): `cerastes_unfolding` in a contract over a predicate with a member clause reads an `int` member, as for a predicate without one
// Pre-registered from record 0076 item 9 before the run of M4.7 session 4; checked against it
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

struct box {
  int (*cb)(int);
  int k;
};

CERASTES_PREDICATE bool box(struct box *b)
{
  return cerastes_owns_block(b) && b->cb != NULL;
}

int look(struct box *b)
    CERASTES_REQUIRES(box(b) && cerastes_unfolding(box(b), b->k) == 0)
    CERASTES_ENSURES(r, box(b))
{
  CERASTES_UNFOLD(box(b));
  CERASTES_CHECK(b->k == 0);
  int r = b->cb(1);
  CERASTES_FOLD(box(b));
  return r;
}

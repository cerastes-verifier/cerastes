// expect: verified
// expect: native-ok
// mode: c++20
// Pins: record 0076 item 24: `== nullptr` and `nullptr ==` as the null constant of the clause
// Pre-registered from record 0076 item 24 before Part Q's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

struct hook {
  int (*cb)(int);
  int (*other)(int);
  int k;
};

CERASTES_PREDICATE bool quiet(struct hook *h)
{
  return cerastes_owns_block(h) && h->cb == nullptr && nullptr == h->other;
}

int use(struct hook *h)
    CERASTES_REQUIRES(quiet(h))
    CERASTES_ENSURES(r, quiet(h))
{
  CERASTES_UNFOLD(quiet(h));
  CERASTES_CHECK(h->cb == nullptr && h->other == nullptr);
  int r = h->k;
  CERASTES_FOLD(quiet(h));
  return r;
}

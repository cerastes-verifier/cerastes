// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 24: a clause that names a `static` function, in a `static` predicate
// Pre-registered from record 0076 item 24 before Part Q's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

struct holder {
  int (*cb)(int);
};

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

// `static`, since C refuses a `static` function in an inline function that is not; `maybe_unused`, since only annotations apply it
[[maybe_unused]] CERASTES_PREDICATE static bool holder(struct holder *h)
{
  return cerastes_owns_block(h) && h->cb == inc;
}

int run(struct holder *h, int x)
    CERASTES_REQUIRES(holder(h))
    CERASTES_ENSURES(r, holder(h))
{
  CERASTES_UNFOLD(holder(h));
  CERASTES_CHECK(h->cb == &inc);
  int r = h->cb(x);
  CERASTES_FOLD(holder(h));
  return r;
}

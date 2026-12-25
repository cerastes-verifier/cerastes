// expect: error check @ L27
// mode: c++20
// twin: tests/memory/fnptr_pred_clause_null_cpp.cpp
// Pins: record 0076 item 24: `unfold` of a `== nullptr` clause gives the null, so the contrary `check` fails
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
  CERASTES_CHECK(h->cb != nullptr);  // <- here
  int r = h->k;
  CERASTES_FOLD(quiet(h));
  return r;
}

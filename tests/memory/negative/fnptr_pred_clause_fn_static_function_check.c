// expect: error check @ L31
// mode: c23, c++20
// twin: tests/memory/fnptr_pred_clause_fn_static_function.c
// Pins: record 0076 item 24: the identity of a `static` function after `unfold`: the contrary `check` fails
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
  CERASTES_CHECK(h->cb != &inc);  // <- here
  int r = h->cb(x);
  CERASTES_FOLD(holder(h));
  return r;
}

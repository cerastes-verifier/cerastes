// expect: error permission @ L23
// mode: c23, c++20
// twin: tests/memory/pred_fold_unfold_local.c
// Pins: 0069 item 6: `unfold` asserts `perm(P(a)) >= write` (message: unfolds `cell(c)`, which this function does not hold); the first `unfold` gave the instance up
// Pre-registered from record 0069 item 6, before any run; one error: `permission` at the second `unfold` (the instance is no longer held after the first); the ensures holds for any state
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

void f(struct cell *c)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
  CERASTES_UNFOLD(cell(c));
  CERASTES_UNFOLD(cell(c));  // <- here
  CERASTES_FOLD(cell(c));
}

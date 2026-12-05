// expect: error permission @ L25
// mode: c23, c++20
// twin: tests/memory/pred_fold_unfold_local.c
// Pins: 0069 item 6: `fold` gives the rows a call gives for a callee whose `requires` is `cerastes_owns_block(a)`: the token and each leaf's permission (message: folds `cell(c)` without owning)
// Pre-registered from record 0069 item 6, before any run; one error: `permission` at the second `fold` (after the first the cells are no longer held); UNSURE: the count of errors at that line (record 0069 item 6 makes every line of the predicate's body an explicit row, so the token row, the leaf's row and the length and tie rows may each report; all are `permission`, or `internal` for `d ==> range`)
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
  c->x = 1;
  CERASTES_FOLD(cell(c));
  CERASTES_FOLD(cell(c));  // <- here
}

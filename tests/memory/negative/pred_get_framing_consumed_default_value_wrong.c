// expect: error permission @ L27
// expect: error permission @ L31
// mode: c23, c++20
// twin: tests/memory/pred_get_basic.c
// Pins: 0069 item 8 (the value row after a failed framing row): the cell is disposed, so no instance stands in the post state; the clause claims 1 where the default is 0, but the failed framing row `perm(P(c)) > none` is assumed afterwards and ends the path, so the value row never reports: only the two framing errors print. It documents that a value row under a false guard is reached only where the framing row passed (the next file)
// Pre-registered from record 0069 item 8 and the first `viper_mutate.py` run, before any run; first registered with a `postcondition` at the closing brace too; corrected (question 160, first run): a failed row is assumed afterwards, so two `permission` errors only (the `ensures` line, from `f__wf`, and the closing brace, the return's framing row)
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

CERASTES_PURE int cell_value(struct cell *c)
    CERASTES_REQUIRES(cell(c))
{
  return cerastes_unfolding(cell(c), c->x);
}

void dispose_and_claim_one(struct cell *c)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell_value(c) == 1)  // <- here
{
  CERASTES_UNFOLD(cell(c));
  free(c);
}  // <- here2

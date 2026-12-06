// expect: error permission @ L27
// expect: error postcondition @ L29
// mode: c23, c++20
// twin: tests/memory/pred_get_basic.c
// Pins: 0069 item 8 (the same shape with a result: `r == cell_value(c)`; `viper_mutate.py`'s twin for `assert res == (false ? pg(..) : 0)`): no instance in the `ensures`, so the guard is false and the value 0, the instance is still held at the return (the framing row passes), the function returns 5: the value row fails
// Pre-registered from record 0069 item 8, before any run (the exact error set is a question-160 candidate); first registered with a `leak` at the closing brace too; corrected (question 160, first run): a failed row is assumed afterwards and ends the path, so no `leak` row reports; two errors: `permission` at the `ensures` line (f__wf) and `postcondition` at the `return`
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

int result_claim(struct cell *c)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(r, r == cell_value(c))  // <- here
{
  return 5;  // <- here2
}  // <- here3

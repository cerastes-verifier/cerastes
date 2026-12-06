// expect: error permission @ L27
// expect: error postcondition @ L29
// mode: c23, c++20
// twin: tests/memory/pred_get_basic.c
// Pins: 0069 item 8 (the clause row under a FALSE guard that the return's framing row lets through; `viper_mutate.py`'s missing twin): the application is written BEFORE its instance, so the guard does not see it (false) and the value is the default 0; the instance IS held at the return, so the framing row passes, and the clause claims 1: the value row is what fails (with `f__wf`'s row at the contract line, the listed false alarm of the clause order)
// Pre-registered from record 0069 item 8, before any run; two errors: `permission` at the `ensures` line (f__wf) and `postcondition` at the closing brace (the value row: 0 == 1); a dropped value row is noticed only here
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

void keep_and_claim_one(struct cell *c)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell_value(c) == 1 && cell(c))  // <- here
{
}  // <- here2

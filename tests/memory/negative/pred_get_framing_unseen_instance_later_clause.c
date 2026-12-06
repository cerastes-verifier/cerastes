// expect: error permission @ L27
// expect: error postcondition @ L30
// mode: c23, c++20
// twin: tests/memory/pred_get_basic.c
// Pins: 0069 item 8 (a plain value clause under a FALSE guard that the return's framing row lets through; `viper_mutate.py`'s second missing twin): the instance stands in a LATER `ensures`, so the guard of the first clause does not see it (false) and its value is the default 0; the instance is held at the return, so the framing row passes, and the clause claims 1: only the value row fails (with `f__wf`'s row at the contract line)
// Pre-registered from record 0069 item 8, before any run; two errors: `permission` at the first `ensures` line (f__wf) and `postcondition` at the closing brace (the value row `(false ? pg(c) : 0) == 1`)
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

void later_clause(struct cell *c)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell_value(c) == 1)  // <- here
    CERASTES_ENSURES(cell(c))
{
}  // <- here2

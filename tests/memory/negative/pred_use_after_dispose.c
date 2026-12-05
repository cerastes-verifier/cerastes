// expect: error permission @ L39
// mode: c23, c++20
// twin: tests/memory/pred_create_dispose.c
// Pins: 0069 item 4 (call rows) and item 5 (the liveness cell leaves with the block): a use after `cell_dispose`
// Pre-registered from record 0069 item 4, before any run; one error: `permission` at the call: record 0069 item 4 puts the instance rows of a call BEFORE the arguments' liveness use rows (S56 (a): use after dispose and double dispose fail at `perm(P(c)) >= write`), so the first failure is the instance row; UNSURE: whether a second error (`lifetime` at the argument's use row) follows it (question 160: the first run shows; only what the rule text implies is registered); the wrapper's own `ensures cell(c)` holds for any state
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

void cell_set(struct cell *c, int v)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
  CERASTES_UNFOLD(cell(c));
  c->x = v;
  CERASTES_FOLD(cell(c));
}

void cell_dispose(struct cell *c)
    CERASTES_REQUIRES(cell(c))
{
  CERASTES_UNFOLD(cell(c));
  free(c);
}

void f(struct cell *c)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
  cell_dispose(c);
  cell_set(c, 5);  // <- here
}

// expect: error permission @ L30
// mode: c23, c++20
// twin: tests/memory/pred_set_call.c
// Pins: 0069 item 4: the return row for an ensures instance (held), at the closing brace of a `void` function
// Pre-registered from record 0069 item 4, before any run; one error: `permission` at the closing brace: the `ensures cell(c)` is not given back because the body disposed the cell (nothing is left held, so there is no leak)
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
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
}  // <- here

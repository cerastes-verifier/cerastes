// expect: error postcondition @ L31
// mode: c23, c++20
// twin: tests/memory/pred_get_basic.c
// Pins: 0069 item 10 (`cerastes_old_value` against the post state): `cell_set` claims that the ENTRY value was `v`; the entry value is arbitrary
// Pre-registered from record 0069 item 10, before any run; one error: `postcondition` at the closing brace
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

void cell_set(struct cell *c, int v)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c) && cerastes_old_value(cell_value(c)) == v)
{
  CERASTES_UNFOLD(cell(c));
  c->x = v;
  CERASTES_FOLD(cell(c));
}  // <- here

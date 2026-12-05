// expect: error permission @ L35
// mode: c23, c++20
// twin: tests/memory/pred_swap_two_instances.c
// Pins: 0069 item 4: `a != b` per pair of instances of one clause list, at the call
// Pre-registered from record 0069 item 4, before any run; one error: `permission` at the call: the same cell is passed twice, so the row `a != b` of the clause list fails (each instance row alone holds: S56 (d)'s twin)
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

void cell_swap(struct cell *c1, struct cell *c2)
    CERASTES_REQUIRES(cell(c1) && cell(c2))
    CERASTES_ENSURES(cell(c1) && cell(c2))
{
  CERASTES_UNFOLD(cell(c1));
  CERASTES_UNFOLD(cell(c2));
  int tmp = c1->x;
  c1->x = c2->x;
  c2->x = tmp;
  CERASTES_FOLD(cell(c1));
  CERASTES_FOLD(cell(c2));
}

void f(struct cell *c)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
  cell_swap(c, c);  // <- here
}

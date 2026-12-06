// expect: error permission @ L31
// expect: error permission @ L27
// mode: c23, c++20
// twin: tests/memory/pred_get_basic.c
// Pins: 0069 item 8 (an instance present only in the `requires`, for a post-state application; the advisor's twin 2): the cell is disposed, so no instance stands in the post state; the clause `cell_value(c) == 0` holds by the default and only the framing row fails
// Pre-registered from record 0069 item 8, before any run; first registered one `permission` at the closing brace; corrected (question 160, first run): the same unframed application is reported twice, by the `f__wf` row at the `ensures` line and by the return's framing row at the closing brace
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

void dispose_and_claim(struct cell *c)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell_value(c) == 0)  // <- here2
{
  CERASTES_UNFOLD(cell(c));
  free(c);
}  // <- here

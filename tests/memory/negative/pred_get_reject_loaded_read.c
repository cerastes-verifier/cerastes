// expect: rejected cerastes-unsupported_expression @ L23
// mode: c23, c++20
// twin: tests/memory/pred_get_basic.c
// Pins: 0069 item 8 and P87 (e) (home M4.5f2): `E` reads through a loaded pointer (a global pointer's member), not a leaf of the unfolded object
// Pre-registered from record 0069 item 8, before any run; rejected at the `return`; first registered `unsupported_annotation`, corrected (question 160, edg-backend reports 4 and 5): a read of a global is the older rule of decision 0041 item 12 (`unsupported_expression`), which fires first, so this file pins that rule, not 0069's loaded read
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

struct cell *g_cell;

CERASTES_PURE int via_global(struct cell *c)
    CERASTES_REQUIRES(cell(c))
{
  return cerastes_unfolding(cell(c), g_cell->x);  // <- here
}

// expect: rejected cerastes-unsupported_annotation @ L20
// mode: c23, c++20
// twin: tests/memory/pred_get_direct_form.c
// Pins: 0069 item 9 and the Not built list (home M8; audit B, N3): the direct form's value names a parameter other than its instance's (`cerastes_unfolding(cell(c), c->x + v)`)
// Pre-registered from record 0069 item 9 and audit B, before any run; rejected: `unsupported_annotation` at the clause (edg-backend report 6: at the clause, M8)
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

void add_claim(struct cell *c, int v)
    CERASTES_REQUIRES(cell(c) && 0 <= v && v <= 1000)
    CERASTES_ENSURES(cell(c) && cerastes_unfolding(cell(c), c->x + v) == 0)  // <- here
{
}

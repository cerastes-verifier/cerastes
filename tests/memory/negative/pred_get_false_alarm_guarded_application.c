// expect: error permission @ L31
// mode: c23, c++20
// twin: tests/memory/pred_get_basic.c
// Pins: 0069 item 8 (a listed limit, fail closed; audit B, N2: a false alarm, never a proof): the application is guarded in the contract (`c1 != c2 || cell_value(c2) == 7`), but the call and return framing rows `perm(P(c2)) > none` are unconditional, so a right program is reported at the return: `permission` for the application
// Pre-registered from audit B probe g5b_guarded_ok.c, before any run; first registered with the probe's `lifetime` too; corrected (question 160, first run): the probe's `lifetime` came from its own `(void)c2;` use of the unheld pointer, not from the guard; this file has no such use, so one `permission` at the closing brace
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

void f(struct cell *c1, struct cell *c2)
    CERASTES_REQUIRES(cell(c1))
    CERASTES_ENSURES(cell(c1) && (c1 != c2 || cell_value(c2) == 7))
{
  CERASTES_UNFOLD(cell(c1));
  c1->x = 7;
  CERASTES_FOLD(cell(c1));
}  // <- here

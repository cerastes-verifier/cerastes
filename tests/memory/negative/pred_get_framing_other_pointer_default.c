// expect: error permission @ L26
// expect: error permission @ L28
// mode: c23, c++20
// twin: tests/memory/pred_get_basic.c
// Pins: 0069 item 8 (the framing row; the advisor's twin 1): `r == cell_value(c2)` for a pointer with no instance (the contract holds none), so the guard is false and the application is the type's default, 0, which is what the body returns: the clause holds, and ONLY the framing rows `perm(P(c2)) > none` can fail it
// Pre-registered from record 0069 item 8, before any run; first registered with an instance for another pointer (one `permission` at the closing brace); corrected (question 160, first run): that guard `c2 == c1` may be true, so a `postcondition` also failed, and a `(void)c2` drew `lifetime`; restructured to a contract with no instance: two `permission` errors for the one application: the `f__wf` row at the `ensures` line and the return's framing row at the `return`. The return row can fail only where the `__wf` row did (il-analyst report 4): a survivor of `viper_mutate.py` on this test is explained by that, not by a missing twin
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

int f(struct cell *c2)
    CERASTES_ENSURES(r, r == cell_value(c2))  // <- here2
{
  return 0;  // <- here
}

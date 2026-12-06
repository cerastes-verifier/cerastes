// expect: error permission @ L25
// mode: c23, c++20
// twin: tests/memory/pred_get_basic.c
// Pins: 0069 item 10 (`cerastes_old_value` over a pointer the `requires` holds no instance of; the advisor's twins 1 and 2 for the entry state): the guard reads the `requires` instances, so the value is the default 0 and the clause holds; only the entry-state framing row fails. (An instance present only in the `ensures` cannot be made without also failing the `ensures`'s own instance row at the same line and category: the second form of twin 2 is not built)
// Pre-registered from record 0069 item 10, before any run; first registered with an instance for another pointer, which drew a `lifetime` (a `(void)c2` use), a `postcondition` (the guard `c2 == c1` may be true) and the `permission` at the contract line, not the brace; corrected (question 160, first run): a contract with no instance, one error: `permission` from `f__wf`'s row at the `ensures` line (an application under `old` has no framing row at a return)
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
    CERASTES_ENSURES(r, r == cerastes_old_value(cell_value(c2)))  // <- here
{
  return 0;
}

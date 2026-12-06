// expect: rejected cerastes-unsupported_annotation @ L27
// mode: c23, c++20
// twin: tests/memory/pred_get_basic.c
// Pins: 0069 item 8 (home M4.5f2; edg-backend report 5, 1b): the value of a getter applies a `pure` function (`dbl`); a getter's value is computed from its parameters and the object its instance unfolds and applies no function
// Pre-registered from record 0069 item 8 and edg-backend report 5 (probe t3/p/b1.c), before any run; rejected: `unsupported_annotation` at the `return`; the lint refuses the same shape in the Viper, so encoder and lint agree
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

CERASTES_PURE int dbl(int n)
    CERASTES_REQUIRES(-1000 <= n && n <= 1000)
{
  return 2 * n;
}

CERASTES_PURE int bad(struct cell *c, int n)
    CERASTES_REQUIRES(cell(c) && -1000 <= n && n <= 1000)
{
  return cerastes_unfolding(cell(c), c->x + dbl(n));  // <- here
}

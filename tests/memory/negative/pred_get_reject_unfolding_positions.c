// expect: rejected cerastes-unsupported_annotation @ L31
// expect: rejected cerastes-unsupported_annotation @ L44
// expect: rejected cerastes-unsupported_annotation @ L51
// mode: c23, c++20
// twin: tests/memory/pred_get_direct_form.c
// Pins: 0069 item 9 and the Not built list (home M8): `cerastes_unfolding` in a loop invariant, in a `decreases` and in a `pure` function's contract
// Pre-registered from record 0069 item 9 and edg-backend report 4, before any run; three refusals at the clause (the tag is the encoder's)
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

void in_invariant(struct cell *c, int n)
    CERASTES_REQUIRES(cell(c) && 0 <= n)
    CERASTES_ENSURES(cell(c))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_unfolding(cell(c), c->x) == 0)  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i++;
  }
}

void in_decreases(struct cell *c, int n)
    CERASTES_REQUIRES(cell(c) && 0 <= n && n <= 1000)
    CERASTES_ENSURES(cell(c))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(cerastes_unfolding(cell(c), c->x) * 0 + n - i)  // <- here2
  while (i < n) {
    i++;
  }
}

CERASTES_PURE int in_pure_contract(struct cell *c)
    CERASTES_REQUIRES(cell(c) && cerastes_unfolding(cell(c), c->x) > 0)  // <- here3
{
  return cerastes_unfolding(cell(c), c->x);
}

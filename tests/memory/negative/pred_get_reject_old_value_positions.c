// expect: rejected cerastes-unsupported_annotation @ L37
// expect: rejected cerastes-unsupported_annotation @ L46
// expect: rejected cerastes-unsupported_annotation @ L53
// expect: rejected cerastes-unsupported_annotation @ L60
// mode: c23, c++20
// twin: tests/memory/pred_get_basic.c
// Pins: 0069 item 10 (homes M4.5f2 and M8): `cerastes_old_value` in a `check`, in a `decreases`, in a `pure` function's contract, and over an argument that is not a bare parameter (`n + 1`)
// Pre-registered from record 0069 item 10 and edg-backend report 4, before any run; four refusals at the clause (the tag is the encoder's)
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

CERASTES_PURE int cell_plus(struct cell *c, int n)
    CERASTES_REQUIRES(cell(c) && 0 <= n && n < 100)
{
  return cerastes_unfolding(cell(c), c->x);
}

void in_check(struct cell *c)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
  CERASTES_CHECK(cerastes_old_value(cell_value(c)) == 0);  // <- here
}

void in_decreases(struct cell *c, int n)
    CERASTES_REQUIRES(cell(c) && 0 <= n && n <= 1000)
    CERASTES_ENSURES(cell(c))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(cerastes_old_value(cell_value(c)) * 0 + n - i)  // <- here2
  while (i < n) {
    i++;
  }
}

CERASTES_PURE int in_pure(struct cell *c)
    CERASTES_REQUIRES(cell(c) && cerastes_old_value(cell_value(c)) == 0)  // <- here3
{
  return cerastes_unfolding(cell(c), c->x);
}

void expression_argument(struct cell *c, int n)
    CERASTES_REQUIRES(cell(c) && 0 <= n && n < 99)
    CERASTES_ENSURES(cell(c) && cell_plus(c, n) == cerastes_old_value(cell_plus(c, n + 1)))  // <- here4
{
}

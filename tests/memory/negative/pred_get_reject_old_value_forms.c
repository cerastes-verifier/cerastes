// expect: rejected cerastes-unsupported_annotation @ L35
// expect: rejected cerastes-unsupported_annotation @ L45
// expect: rejected cerastes-unsupported_annotation @ L53
// expect: rejected cerastes-unsupported_annotation @ L60
// expect: rejected cerastes-unsupported_annotation @ L67
// mode: c23, c++20
// twin: tests/memory/pred_get_basic.c
// Pins: 0069 item 10 (home M8, except the loop invariant, which M4.5f2 Part D lifts by record 0070 item 9): `cerastes_old_value` in a `requires`, in a loop invariant, over a plain parameter, over a call of a non-getter `pure` function, and naming the result
// Pre-registered from record 0069 item 10, before any run; five refusals at the clause (the tag and the lines are question-160 candidates)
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

CERASTES_PURE int dbl(int n)
    CERASTES_REQUIRES(-1000 <= n && n <= 1000)
{
  return 2 * n;
}

void in_requires(struct cell *c)
    CERASTES_REQUIRES(cell(c) && cerastes_old_value(cell_value(c)) == 0)  // <- here
    CERASTES_ENSURES(cell(c))
{
}

void in_invariant(struct cell *c, int n)
    CERASTES_REQUIRES(cell(c) && 0 <= n)
    CERASTES_ENSURES(cell(c))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_old_value(cell_value(c)) == cerastes_old_value(cell_value(c)))  // <- here2
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i++;
  }
}

int plain_parameter(int n)
    CERASTES_ENSURES(r, r == cerastes_old_value(n))  // <- here3
{
  return n;
}

int non_getter(int n)
    CERASTES_REQUIRES(-1000 <= n && n <= 1000)
    CERASTES_ENSURES(r, r == cerastes_old_value(dbl(n)))  // <- here4
{
  return 2 * n;
}

struct cell *names_result(struct cell *c)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(r, cell(r) && cerastes_old_value(cell_value(r)) == 0)  // <- here5
{
  return c;
}

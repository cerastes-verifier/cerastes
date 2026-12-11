// expect: rejected cerastes-unsupported_annotation @ L38
// expect: rejected cerastes-unsupported_annotation @ L51
// mode: c23, c++20
// twin: tests/memory/pred_get_basic.c
// Pins: 0069 item 8 and the plan's section 1 (home M8; M4.5f2 lets an invariant apply a getter only after an instance of the same invariant): a getter application in a `check`, in a loop invariant and in a `decreases` is refused at the clause (UNSURE of the tag: the encoder's own `unsupported_annotation`; the instance in a `check` keeps `call_in_annotation`, but the getter is the call that is judged here)
// Lifted: record 0074 item 17 (M4.5f3 Part G) lifted the `check` form (in_check, L30): a getter in a `check` is built, covered by tests/memory/ghost_getter_check.c and its twins; the expect line for L30 was deleted with the owner's approval (question Q-s3-3) and this line takes its place, so L38 and L51 keep their numbers
// Pre-registered from record 0069 item 8 and the Not built list, before any run; three refusals, one per function; the tag and the lines are question-160 candidates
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

void in_check(struct cell *c)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
  CERASTES_CHECK(cell_value(c) == cell_value(c));  // <- here
}

void in_invariant(struct cell *c, int n)
    CERASTES_REQUIRES(cell(c) && 0 <= n)
    CERASTES_ENSURES(cell(c))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cell_value(c) == cell_value(c))  // <- here2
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
  CERASTES_DECREASES(cell_value(c) * 0 + n - i)  // <- here3
  while (i < n) {
    i++;
  }
}

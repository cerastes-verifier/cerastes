// expect: rejected cerastes-unsupported_annotation @ L21
// mode: c23, c++20
// twin: tests/memory/pred_get_basic.c
// Pins: 0069 item 8 (the advisor's twin 3): `E` reads a leaf of an object other than the unfolded instance's; `b` has an instance in the `requires`, but only `a` is unfolded, so `b->x` is not framed
// Pre-registered from record 0069 item 8, before any run; rejected at the `return` (the tag and the line are question-160 candidates)
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

CERASTES_PURE int sum_two(struct cell *a, struct cell *b)
    CERASTES_REQUIRES(cell(a) && cell(b))
{
  return cerastes_unfolding(cell(a), a->x + b->x);  // <- here
}

// expect: rejected cerastes-unsupported_annotation @ L33
// expect: rejected cerastes-pure_function @ L39
// mode: c23, c++20
// twin: tests/memory/pred_get_basic.c
// Pins: 0069 item 8 and P87 (e) (home M4.5f2): `E` reads through a pointer parameter that is no instance's argument (`*q`); and a body that unfolds an instance the `requires` does not hold (`box(c)` of another predicate over the same object)
// Pre-registered from record 0069 item 8 and edg-backend report 4, before any run; two refusals at the `return`: `unsupported_annotation` for the read, `pure_function` for the shape (question-160 candidates)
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

CERASTES_PREDICATE bool box(struct cell *c)
{
  return cerastes_owns_block(c);
}

CERASTES_PURE int via_other(struct cell *c, int *q)
    CERASTES_REQUIRES(cell(c))
{
  return cerastes_unfolding(cell(c), *q);  // <- here
}

CERASTES_PURE int via_box(struct cell *c)
    CERASTES_REQUIRES(cell(c))
{
  return cerastes_unfolding(box(c), c->x);  // <- here2
}

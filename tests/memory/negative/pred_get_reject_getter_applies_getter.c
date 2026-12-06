// expect: rejected cerastes-unsupported_annotation @ L28
// expect: rejected cerastes-unsupported_annotation @ L32
// mode: c23, c++20
// twin: tests/memory/pred_get_basic.c
// Pins: 0069 item 8 (home M8; M4.5f2 builds a getter that applies a getter only to the nested instance's argument `g(p->m)`): a getter whose `E` applies a getter to its own parameter, and a getter whose `requires` applies a getter
// Pre-registered from record 0069 item 8 and the Not built list, before any run; two refusals; the tag and the lines are question-160 candidates (the application's line)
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

CERASTES_PURE int cell_twice(struct cell *c)
    CERASTES_REQUIRES(cell(c))
{
  return cerastes_unfolding(cell(c), c->x + cell_value(c));  // <- here
}

CERASTES_PURE int cell_guarded(struct cell *c)
    CERASTES_REQUIRES(cell(c) && cell_value(c) > 0)  // <- here2
{
  return cerastes_unfolding(cell(c), c->x);
}

// expect: rejected cerastes-predicate @ L13
// mode: c23, c++20
// twin: tests/memory/pred_create_dispose.c
// Pins: 0069 item 1 (the plan's section 1, home M4.5f2): a value parameter, so two parameters (question 548); the tag is `predicate`, at the predicate, once
// Pre-registered from record 0069 item 1, before any run; a value parameter, so two parameters (question 548)
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell_with(struct cell *c, int v)  // <- here
{
  (void)v;
  return cerastes_owns_block(c);
}

void use(struct cell *c)
    CERASTES_REQUIRES(cell_with(c, 0))
{
  (void)c;
}

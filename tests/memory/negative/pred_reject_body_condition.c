// expect: rejected cerastes-predicate @ L13
// mode: c23, c++20
// twin: tests/memory/pred_create_dispose.c
// Pins: 0069 item 1 (the plan's section 1, home M4.5f2): a condition in the body (`c != NULL &&` before the block atom); the tag is `predicate`, at the predicate, once
// Pre-registered from record 0069 item 1, before any run; a condition in the body (`c != NULL &&` before the block atom)
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell_nonnull(struct cell *c)  // <- here
{
  return c != NULL && cerastes_owns_block(c);
}

void use(struct cell *c)
    CERASTES_REQUIRES(cell_nonnull(c))
{
  (void)c;
}

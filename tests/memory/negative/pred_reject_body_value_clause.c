// expect: rejected cerastes-predicate @ L13
// mode: c23, c++20
// twin: tests/memory/pred_create_dispose.c
// Pins: 0069 item 1 (the plan's section 1, home M8: M4.5f2 builds only a value clause over a getter of the nested instance): a value clause that reads a member in a predicate body (`c->x == 0` beside the block atom); the tag is `predicate`, at the predicate, once
// Pre-registered from record 0069 item 1, before any run; a value clause in a predicate body (`c->x == 0` beside the block atom)
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool zero_cell(struct cell *c)  // <- here
{
  return cerastes_owns_block(c) && c->x == 0;
}

void use(struct cell *c)
    CERASTES_REQUIRES(zero_cell(c))
{
  (void)c;
}

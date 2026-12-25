// expect: rejected cerastes-unsupported_annotation @ L25
// mode: c23, c++20
// twin: tests/memory/pred_loop_dispose.c
// Pins: R3: the clause over a predicate that does not nest itself (`cell(c)`)
// Pre-registered from record 0077 item 11 and the reader's forms (edg-backend-b/keeps-forms.md, S14 Commit 2b), before any run; one rejection
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int value;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

void touch(struct cell *c)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
  int i = 0;
  CERASTES_INVARIANT(cell(c) && 0 <= i && i <= 1)
  CERASTES_DECREASES(1 - i)
  CERASTES_KEEPS()  // <- here
  while (i < 1) {
    i++;
  }
}

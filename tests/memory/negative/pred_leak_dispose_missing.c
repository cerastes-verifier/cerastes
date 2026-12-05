// expect: error leak @ L21
// mode: c23, c++20
// twin: tests/memory/pred_create_dispose.c
// Pins: 0069 item 7 (the trap of the traps' section 1: `forperm t [t.tok]` sees top-level tokens only, a folded cell is invisible to it)
// Pre-registered from record 0069 item 7, before any run; one error: `leak` at the closing brace: the function takes an instance (no `ensures`) and neither unfolds-and-frees nor passes it on, which only item 7's second row (`forperm x [P(x)] :: false`) can see
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

void cell_dispose(struct cell *c)
    CERASTES_REQUIRES(cell(c))
{
}  // <- here

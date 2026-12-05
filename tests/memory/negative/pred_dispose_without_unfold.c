// expect: error invalid-free @ L22
// (first-run correction, question 160: no `leak` error is reported after the failing row, which is assumed afterwards and ends the path; the leak of a held instance is covered by pred_leak_dispose_missing.c (and pred_leak_main.c))
// mode: c23, c++20
// twin: tests/memory/pred_create_dispose.c
// Pins: 0069 items 5 and 7: `free` needs the token at top level, which a folded instance hides; the instance left at the end would also be item 7's second leak row, but a failed row ends the path (question 160)
// Pre-registered from record 0069 item 7, before any run; first registered as two errors, `invalid-free` at the `free` (the token is inside the folded instance: the trap of the traps' section 7) and `leak` at the closing brace; corrected after its first run (question 160) to ONE error: `invalid-free` at the `free`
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
  free(c);  // <- here
}  // <- here

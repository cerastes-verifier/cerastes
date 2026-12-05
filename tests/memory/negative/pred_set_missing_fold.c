// expect: error permission @ L25
// (first-run correction, question 160: no `leak` error is reported after the failing row, which is assumed afterwards and ends the path; the raw-token leak is covered by tests/memory/negative/account_dispose_leak.c (0047 item 7) and the instance leak by pred_leak_dispose_missing.c)
// mode: c23, c++20
// twin: tests/memory/pred_set_call.c
// Pins: 0069 item 4: the return row of an ensures instance, at the closing brace; the unfolded token left at the end would also be a leak (item 7), but a failed `perm` row ends the path, so it is not reported (question 160)
// Pre-registered from record 0069 item 4 and 7, before any run; first registered as two errors from one omission (cell.c's "a missing `fold`"), `permission` and `leak` at the closing brace; corrected after its first run (question 160) to ONE error: `permission` at the closing brace (the ensures instance is not held)
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

void cell_set(struct cell *c, int v)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
  CERASTES_UNFOLD(cell(c));
  c->x = v;
}  // <- here

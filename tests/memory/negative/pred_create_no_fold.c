// expect: error permission @ L27
// (first-run correction, question 160: no `leak` error is reported after the failing row, which is assumed afterwards and ends the path; the raw-token leak row at a function's end is covered by tests/memory/negative/account_dispose_leak.c (0047 item 7) and the instance leak by pred_leak_dispose_missing.c)
// mode: c23, c++20
// twin: tests/memory/pred_create_dispose.c
// Pins: 0069 item 4: the return row (held) of an ensures instance; the raw token that stays unfolded is also a leak (0047 item 7), but a failed `perm` row is assumed afterwards and ends the path, so the leak is not reported here (question 160; covered by account_dispose_leak.c and pred_leak_dispose_missing.c)
// Pre-registered from record 0069 item 4 and 7, before any run; first registered as two errors, `permission` at the `return` and `leak` at the closing brace; corrected after its first run (question 160) to ONE error: `permission` at the `return` (the ensures instance of the result is not held: the cell was never folded); the leak is not reported after the failed row
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

struct cell *create_cell(void)
    CERASTES_ENSURES(r, cell(r))
{
  struct cell *c = (struct cell *)malloc(sizeof(struct cell));
  if (c == NULL) {
    abort();
  }
  c->x = 0;
  return c;  // <- here
}  // <- here

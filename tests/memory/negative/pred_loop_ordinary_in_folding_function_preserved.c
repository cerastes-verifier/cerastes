// expect: error invariant-preserved @ L25
// mode: c23, c++20
// twin: tests/memory/pred_loop_ordinary_in_folding_function.c
// Pins: 0070 item 11 (an ordinary loop is lowered as today, so its invariant is checked): `i < n` is not preserved by the last iteration (`requires 0 < n` makes it hold on entry); one error, `invariant-preserved` at the invariant clause; no sign of the old refusal
// Pre-registered from record 0070 item 11, before any run; one error: `invariant-preserved` at the invariant line
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

void bump(struct cell *c, int n)
    CERASTES_REQUIRES(cell(c) && 0 < n)
    CERASTES_ENSURES(cell(c))
{
  (void)c;
  CERASTES_UNFOLD(cell(c));
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i < n)  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i++;
  }
  CERASTES_FOLD(cell(c));
}

struct cell *make_cell(void)
    CERASTES_ENSURES(r, cell(r))
{
  struct cell *c = (struct cell *)malloc(sizeof(struct cell));
  if (c == NULL) {
    abort();
  }
  c->x = 0;
  CERASTES_FOLD(cell(c));
  return c;
}

int main(void)
{
  struct cell *c = make_cell();
  bump(c, 3);
  CERASTES_UNFOLD(cell(c));
  free(c);
  return 0;
}

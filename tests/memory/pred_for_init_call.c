// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0069 item 4 (as built: an instance-holding call assigned to an automatic local in a `for` loop's FIRST clause is admitted, re-read Ar2): the call stands before the loop, the instance is held there, and the loop (invariant and decreases as in negative/pred_reject_call_for_step.c, whose step form is refused) leaves it folded around the iterations
// Pre-registered from record 0069 item 4 (as built) and the re-read Ar2 of audit A's fix batch, before any run; verifies in both modes; the auditor's probe a2.c
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

CERASTES_PREDICATE bool icell(int *p)
{
  return cerastes_owns_block(p);
}

struct cell *create_cell(void)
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

void cell_set(struct cell *c, int v)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
  CERASTES_UNFOLD(cell(c));
  c->x = v;
  CERASTES_FOLD(cell(c));
}

int cell_get(struct cell *c)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
  CERASTES_UNFOLD(cell(c));
  int v = c->x;
  CERASTES_FOLD(cell(c));
  return v;
}

void cell_dispose(struct cell *c)
    CERASTES_REQUIRES(cell(c))
{
  CERASTES_UNFOLD(cell(c));
  free(c);
}

int main(void)
{
  struct cell *c = create_cell();
  int y = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  for (y = cell_get(c); i < 3; i = i + 1) {
    y = y + 0;
  }
  cell_dispose(c);
  return y;
}

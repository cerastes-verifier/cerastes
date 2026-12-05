// expect: rejected cerastes-unsupported_expression @ L68
// mode: c23, c++20
// twin: tests/memory/pred_set_call.c
// Pins: 0069 item 4 (the stand-alone rule; re-read Ar: the encoder admitted an instance-holding call or assignment in the step of a `for`; home M8, no consumer needs it): `unsupported_expression` at the call
// Pre-registered from record 0069 item 4 and the re-read Ar of audit A's fix batch, before any run; the step of the `for` assigns an instance-holding call to a local; the loop carries the `invariant` and `decreases` it needs (shape of tests/scalar/measure_for.c); UNSURE: that no other refusal (the loop's measure over a step that is not an increment) comes first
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

void for_step(void)
{
  struct cell *c = create_cell();
  int y = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  for (i = 0; i < 3; y = cell_get(c)) {  // <- here
    i++;
  }
  if (y < 0) { abort(); }
  cell_dispose(c);
}

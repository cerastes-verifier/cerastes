// expect: error permission @ L69
// mode: c23, c++20
// twin: tests/memory/pred_for_init_call.c
// Pins: 0069 item 4 (the call's rows stand before the arguments' liveness use rows: the held row `perm(P(c)) >= write` fails first, as in pred_use_after_dispose.c) at a call in a `for` loop's first clause after `cell_dispose(c)`
// Pre-registered from record 0069 item 4 and the re-read Ar2, before any run; one error: `permission` at the call (the cell was disposed, the instance is not held); the auditor's probe t1.c; UNSURE: whether a second error (`lifetime` at the argument's use row) follows, as for pred_use_after_dispose.c (the first run shows)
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

void f(void)
{
  struct cell *c = create_cell();
  int y = 0;
  int i = 0;
  cell_dispose(c);
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  for (y = cell_get(c); i < 3; i = i + 1) {  // <- here
    y = y + 0;
  }
  if (y < 0) {
    abort();
  }
}

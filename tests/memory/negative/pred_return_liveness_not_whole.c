// expect: error permission @ L77
// mode: c23, c++20
// twin: tests/memory/pred_create_dispose.c
// Pins: 0069 item 4 (the return row for an ensures instance: the whole liveness cell; message: returns without `cell(r)` without the whole liveness cell of its allocation) and item 5; audit A should-fix 2 (the liveness row at a return had no twin)
// Pre-registered from record 0069 item 4 and 5 and audit A should-fix 2, before any run; one error: `permission` at the `return`: the result's instance is held but a fraction of its liveness cell went to `keep(c)`, so the return row (whole liveness cell) fails (the auditor's l2); UNSURE: the line (the `return`, as for pred_create_no_fold.c)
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

void keep(struct cell *p)
    CERASTES_REQUIRES(cerastes_live(p))
{
  (void)p;
}

struct cell *make(void)
    CERASTES_ENSURES(r, cell(r))
{
  struct cell *c = (struct cell *)malloc(sizeof(struct cell));
  if (c == NULL) {
    abort();
  }
  c->x = 0;
  keep(c);
  CERASTES_FOLD(cell(c));
  return c;  // <- here
}

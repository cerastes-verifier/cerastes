// expect: error permission @ L76
// mode: c23, c++20
// twin: tests/memory/pred_set_call.c
// Pins: 0069 item 4 (the call's row: the whole liveness cell is held, message: the call needs `cell(c)` without the whole liveness cell of its allocation) and item 5; audit A should-fix 2 (the liveness row at a call had no twin); the rows of the same line after the first failing one are not reported (a failed row ends the path)
// Pre-registered from record 0069 item 4 and 5 and audit A should-fix 2, before any run; one error: `permission` at the call: `keep(c)` borrowed (and, with no `ensures`, kept) a fraction of the block's liveness cell before the `fold`, so the instance is held but its liveness cell is not whole: the call's liveness row (`perm(lvloc(block_of(a)).lv) == write`) is the one that fails (the auditor's l1; the held row passes)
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

void f(void)
{
  struct cell *c = (struct cell *)malloc(sizeof(struct cell));
  if (c == NULL) {
    abort();
  }
  c->x = 0;
  keep(c);
  CERASTES_FOLD(cell(c));
  cell_set(c, 1);  // <- here
}

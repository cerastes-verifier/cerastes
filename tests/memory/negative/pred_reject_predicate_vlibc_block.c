// expect: rejected cerastes-predicate @ L62
// mode: c23
// c-only: cerastes_owns_vlibc_block is a C-only specification function (decision 0052 item 7: the front end rejects it in C++)
// twin: tests/memory/pred_create_dispose.c
// Pins: 0069 item 1 (home M8: `cerastes_owns_vlibc_block` in a body); audit A should-fix 2 (`judge_predicate`, a vlibc block)
// Pre-registered from record 0069 item 1 and audit A should-fix 2, before any run; item 1: `cerastes_owns_vlibc_block` in a predicate body: tag `predicate` at the predicate (C only: the front end rejects it in C++)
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

CERASTES_PREDICATE bool vlibc_cell(struct cell *c)  // <- here
{
  return cerastes_owns_vlibc_block(c);
}

void use_vlibc(struct cell *c)
    CERASTES_REQUIRES(vlibc_cell(c))
{
  (void)c;
}

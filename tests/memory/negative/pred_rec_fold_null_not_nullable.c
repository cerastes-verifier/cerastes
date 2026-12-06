// expect: error permission @ L69
// mode: c23, c++20
// twin: tests/memory/pred_rec_nested_other.c
// Pins: 0070 item 6 (the null constant is a `fold`'s argument for any predicate; a non-nullable `cell` folds only over an allocation the function owns)
// Pre-registered from record 0070 item 6, before any run; one error: `permission` at `fold cell(NULL)`: no block is owned at NULL (the block atom's token row). no rejection, the rows fail (orchestrator, 2026-12-06): the first row `block_rows` writes is the null row, `permission`; Silicon's continuation may add later rows, and the first run decides (question 160)
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int x;
};

struct box {
  struct cell *c;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

CERASTES_PREDICATE bool box(struct box *b)
{
  return cerastes_owns_block(b) && cell(b->c);
}

struct box *box_create(void)
    CERASTES_ENSURES(r, box(r))
{
  struct cell *c = (struct cell *)malloc(sizeof(struct cell));
  if (c == NULL) {
    abort();
  }
  c->x = 0;
  CERASTES_FOLD(cell(c));
  struct box *b = (struct box *)malloc(sizeof(struct box));
  if (b == NULL) {
    abort();
  }
  b->c = c;
  CERASTES_FOLD(box(b));
  return b;
}

void box_set(struct box *b, int v)
    CERASTES_REQUIRES(box(b))
    CERASTES_ENSURES(box(b))
{
  CERASTES_UNFOLD(box(b));
  struct cell *c = b->c;
  CERASTES_UNFOLD(cell(c));
  c->x = v;
  CERASTES_FOLD(cell(c));
  CERASTES_FOLD(box(b));
}

void box_dispose(struct box *b)
    CERASTES_REQUIRES(box(b))
{
  CERASTES_UNFOLD(box(b));
  struct cell *c = b->c;
  CERASTES_UNFOLD(cell(c));
  free(c);
  free(b);
}

void fold_null_cell(void)
{
  CERASTES_FOLD(cell(NULL));  // <- here
}

int main(void)
{
  struct box *b = box_create();
  box_set(b, 5);
  box_dispose(b);
  return 0;
}

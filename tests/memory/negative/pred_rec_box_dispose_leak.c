// expect: error leak @ L65
// mode: c23, c++20
// twin: tests/memory/pred_rec_nested_other.c
// Pins: 0070 item 7 (the nested allocation is a top-level token after both unfolds)
// Pre-registered from record 0070 item 7, before any run; one error: `leak` at the closing brace of `box_dispose`: the cell's block is unfolded and never freed (`free(c)` becomes a write, so `c` stays used)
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
  c->x = 0;
  free(b);
}  // <- here

int main(void)
{
  struct box *b = box_create();
  box_set(b, 5);
  box_dispose(b);
  return 0;
}

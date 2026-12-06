// expect: error permission @ L41
// expect: error uninitialized @ L41
// mode: c23, c++20
// twin: tests/memory/pred_rec_nested_other.c
// Pins: 0070 items 1 and 6 (the link `b->c` is a pointer leaf of the block atom; its flag is a row of `fold`, before the nested instance's rows)
// Pre-registered from record 0070 items 1 and 6, before any run (question-160 correction after the first run: the unset link leaves the nested instance's value unknown, so the nested held row fails too, `permission`, at the same `fold`); one error: `uninitialized` at `fold box(b)`: `b->c` was never written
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
  CERASTES_FOLD(box(b));  // <- here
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

int main(void)
{
  struct box *b = box_create();
  box_set(b, 5);
  box_dispose(b);
  return 0;
}

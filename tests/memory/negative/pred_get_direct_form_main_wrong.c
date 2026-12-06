// expect: error check @ L71
// mode: c23, c++20
// twin: tests/memory/pred_get_direct_form.c
// Pins: 0069 item 9 (the direct form at a call): after `cell_add(c, 3)` on 5 the read is 8, not 9
// Pre-registered from record 0069 items 9 and 10, before any run; one error: `check`
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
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
    CERASTES_ENSURES(cell(c) && cerastes_unfolding(cell(c), c->x) == v)
{
  CERASTES_UNFOLD(cell(c));
  c->x = v;
  CERASTES_FOLD(cell(c));
}

int cell_read(struct cell *c)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(r, cell(c) && r == cerastes_old_value(cerastes_unfolding(cell(c), c->x)) && cerastes_unfolding(cell(c), c->x) == r)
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

void cell_add(struct cell *c, int v)
    CERASTES_REQUIRES(cell(c) && 0 <= cerastes_unfolding(cell(c), c->x) && cerastes_unfolding(cell(c), c->x) <= 1000 && 0 <= v && v <= 1000)
    CERASTES_ENSURES(cell(c) && cerastes_unfolding(cell(c), c->x) == cerastes_old_value(cerastes_unfolding(cell(c), c->x)) + v)
{
  CERASTES_UNFOLD(cell(c));
  c->x += v;
  CERASTES_FOLD(cell(c));
}

int main(void)
{
  struct cell *c = create_cell();
  cell_set(c, 5);
  cell_add(c, 3);
  int r = cell_read(c);
  CERASTES_CHECK(r == 9);  // <- here
  (void)r;
  cell_dispose(c);
  return 0;
}

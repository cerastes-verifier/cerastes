// expect: error overflow @ L68
// expect: error overflow @ L65
// mode: c23, c++20
// twin: tests/memory/pred_get_inc.c
// Pins: 0069 item 8 and 0022 (overflow at the boundary): the bounds are 2^30 each, so `c->x + v` may be 2^31
// Pre-registered from record 0069 items 8 and 10, before any run; first registered one `overflow` at the `+=`; corrected (question 160, first run): the contract's own `old + v` overflows too and is reported at its `ensures` line (the definition check), so two `overflow` errors
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

CERASTES_PURE int cell_value(struct cell *c)
    CERASTES_REQUIRES(cell(c))
{
  return cerastes_unfolding(cell(c), c->x);
}

struct cell *create_cell(void)
    CERASTES_ENSURES(r, cell(r) && cell_value(r) == 0)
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
    CERASTES_ENSURES(cell(c) && cell_value(c) == v)
{
  CERASTES_UNFOLD(cell(c));
  c->x = v;
  CERASTES_FOLD(cell(c));
}

int cell_get(struct cell *c)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(r, cell(c) && r == cerastes_old_value(cell_value(c)) && cell_value(c) == r)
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

void cell_inc(struct cell *c, int v)
    CERASTES_REQUIRES(cell(c) && 0 <= cell_value(c) && cell_value(c) <= 1073741824 && 0 <= v && v <= 1073741824)
    CERASTES_ENSURES(cell(c) && cell_value(c) == cerastes_old_value(cell_value(c)) + v)  // <- here2
{
  CERASTES_UNFOLD(cell(c));
  c->x += v;  // <- here
  CERASTES_FOLD(cell(c));
}

int main(void)
{
  struct cell *c = create_cell();
  cell_set(c, 5);
  cell_inc(c, 3);
  int v = cell_get(c);
  CERASTES_CHECK(v == 8);
  (void)v;
  cell_dispose(c);
  return 0;
}

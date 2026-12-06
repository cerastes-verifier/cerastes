// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0069 items 8 and 10 (cell.c's `cell_inc`): the bound is an Adaptation (VeriFast's `x + v` has none); the value after is the entry value plus `v`; the sum at the boundary 2^30 - 1 each does not overflow
// Pre-registered from record 0069 items 8 and 10, before any run; verifies in both modes (UNSURE: the field read after `unfold` is the value `cell_value(c)` of the requires, through the predicate's snapshot, as S56 (c) found for the unfold-write-fold case; and the overflow row of the `+` in the ensures clause passes under the bound)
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
    CERASTES_REQUIRES(cell(c) && 0 <= cell_value(c) && cell_value(c) <= 1073741823 && 0 <= v && v <= 1073741823)
    CERASTES_ENSURES(cell(c) && cell_value(c) == cerastes_old_value(cell_value(c)) + v)
{
  CERASTES_UNFOLD(cell(c));
  c->x += v;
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

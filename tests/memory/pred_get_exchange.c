// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0069 items 8 and 10 (the rows at every return): two returns, each gives the instance back with the claimed value; the early one folds an untouched cell
// Pre-registered from record 0069 items 8 and 10, before any run; verifies in both modes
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

void cell_dispose(struct cell *c)
    CERASTES_REQUIRES(cell(c))
{
  CERASTES_UNFOLD(cell(c));
  free(c);
}

int cell_exchange(struct cell *c, int v)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(r, cell(c) && r == cerastes_old_value(cell_value(c)) && cell_value(c) == v)
{
  CERASTES_UNFOLD(cell(c));
  int old = c->x;
  if (old == v) {
    CERASTES_FOLD(cell(c));
    return old;
  }
  c->x = v;
  CERASTES_FOLD(cell(c));
  return old;
}

int main(void)
{
  struct cell *c = create_cell();
  cell_set(c, 4);
  int a = cell_exchange(c, 9);
  CERASTES_CHECK(a == 4);
  int b = cell_exchange(c, 9);
  CERASTES_CHECK(b == 9);
  (void)a;
  (void)b;
  cell_dispose(c);
  return 0;
}

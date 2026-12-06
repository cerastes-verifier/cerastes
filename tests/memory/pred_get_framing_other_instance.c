// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0069 item 8 (S56 (c): the value of one instance is framed across a call on another): `set_other` says `cell_value(c1)` is its entry value after a call that sets `c2`
// Pre-registered from record 0069 items 4 and 8, before any run; verifies in both modes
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

void set_other(struct cell *c1, struct cell *c2)
    CERASTES_REQUIRES(cell(c1) && cell(c2))
    CERASTES_ENSURES(cell(c1) && cell(c2) && cell_value(c1) == cerastes_old_value(cell_value(c1)) && cell_value(c2) == 9)
{
  cell_set(c2, 9);
  (void)c1;
}

int main(void)
{
  struct cell *c1 = create_cell();
  struct cell *c2 = create_cell();
  cell_set(c1, 4);
  set_other(c1, c2);
  int v = cell_get(c1);
  CERASTES_CHECK(v == 4);
  (void)v;
  cell_dispose(c1);
  cell_dispose(c2);
  return 0;
}

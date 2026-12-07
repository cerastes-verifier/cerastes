// expect: verified
// expect: native-ok
// mode: c23, c++20
// A predicate over one heap cell: a getter reads the value, `unfold` opens the predicate to touch the cell and `fold` closes it again.
// tag::source[]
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

struct cell *cell_new(int v)
    CERASTES_ENSURES(r, cell(r) && cell_value(r) == v)
{
  struct cell *c = (struct cell *)malloc(sizeof(struct cell));
  if (c == NULL) {
    abort();
  }
  c->x = v;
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
    CERASTES_ENSURES(r, cell(c) && cell_value(c) == cerastes_old_value(cell_value(c)) && r == cell_value(c))
{
  CERASTES_UNFOLD(cell(c));
  int v = c->x;
  CERASTES_FOLD(cell(c));
  return v;
}

void cell_free(struct cell *c)
    CERASTES_REQUIRES(cell(c))
{
  CERASTES_UNFOLD(cell(c));
  free(c);
}

int main(void)
{
  struct cell *c = cell_new(1);
  cell_set(c, 2);
  int v = cell_get(c);
  CERASTES_CHECK(v == 2);
  cell_free(c);
  (void)v;
  return 0;
}
// end::source[]

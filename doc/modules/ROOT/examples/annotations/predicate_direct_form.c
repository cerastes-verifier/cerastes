// expect: verified
// expect: native-ok
// mode: c23, c++20
// The direct form: `cerastes_unfolding(cell(c), c->x)` names the value inside the instance without a getter.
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

// tag::direct[]
void cell_add(struct cell *c, int v)
    CERASTES_REQUIRES(cell(c) && 0 <= cerastes_unfolding(cell(c), c->x) && cerastes_unfolding(cell(c), c->x) <= 1000 && 0 <= v && v <= 1000)
    CERASTES_ENSURES(cell(c) && cerastes_unfolding(cell(c), c->x) == cerastes_old_value(cerastes_unfolding(cell(c), c->x)) + v)
{
  CERASTES_UNFOLD(cell(c));
  c->x += v;
  CERASTES_FOLD(cell(c));
}
// end::direct[]

void cell_dispose(struct cell *c)
    CERASTES_REQUIRES(cell(c))
{
  CERASTES_UNFOLD(cell(c));
  free(c);
}

int main(void)
{
  struct cell *c = create_cell();
  cell_set(c, 5);
  cell_add(c, 3);
  cell_dispose(c);
  return 0;
}

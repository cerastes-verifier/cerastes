// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0069 item 4 (S56 (d): `cell_swap(c1, c2)`: two instances in one clause list, `a != b` per pair at the call and at the return) and item 6 (two unfolds and two folds in one body)
// Pre-registered from record 0069 item 4, before any run; verifies in both modes: two instances of one clause list over two distinct pointers; `main` passes two distinct cells (the `a != b` row of item 4 holds because each pointer has its own full liveness cell)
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
    CERASTES_ENSURES(cell(c))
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

void cell_swap(struct cell *c1, struct cell *c2)
    CERASTES_REQUIRES(cell(c1) && cell(c2))
    CERASTES_ENSURES(cell(c1) && cell(c2))
{
  CERASTES_UNFOLD(cell(c1));
  CERASTES_UNFOLD(cell(c2));
  int tmp = c1->x;
  c1->x = c2->x;
  c2->x = tmp;
  CERASTES_FOLD(cell(c1));
  CERASTES_FOLD(cell(c2));
}

int main(void)
{
  struct cell *c1 = create_cell();
  struct cell *c2 = create_cell();
  cell_set(c1, 5);
  cell_set(c2, 10);
  cell_swap(c1, c2);
  cell_dispose(c1);
  cell_dispose(c2);
  return 0;
}

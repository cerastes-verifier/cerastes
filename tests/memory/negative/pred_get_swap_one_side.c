// expect: error postcondition @ L70
// mode: c23, c++20
// twin: tests/memory/pred_get_swap.c
// Pins: 0069 item 10 (a swap that swaps nothing on one side): `c2` receives the value read from `c2`
// Pre-registered from record 0069 items 8 and 10, before any run; one error: `postcondition` at the closing brace (only the clause for `c2` fails; the clause for `c1` holds)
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

void cell_swap(struct cell *c1, struct cell *c2)
    CERASTES_REQUIRES(cell(c1) && cell(c2))
    CERASTES_ENSURES(cell(c1) && cell(c2) && cell_value(c1) == cerastes_old_value(cell_value(c2)) && cell_value(c2) == cerastes_old_value(cell_value(c1)))
{
  int tmp1 = cell_get(c1);
  int tmp2 = cell_get(c2);
  cell_set(c1, tmp2);
  cell_set(c2, tmp2);
}  // <- here

int main(void)
{
  struct cell *c1 = create_cell();
  struct cell *c2 = create_cell();
  cell_set(c1, 5);
  cell_set(c2, 10);
  cell_swap(c1, c2);
  int a = cell_get(c1);
  int b = cell_get(c2);
  CERASTES_CHECK(a == 10);
  CERASTES_CHECK(b == 5);
  (void)a;
  (void)b;
  cell_dispose(c1);
  cell_dispose(c2);
  return 0;
}

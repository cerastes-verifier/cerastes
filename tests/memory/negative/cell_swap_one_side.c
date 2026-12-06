// expect: error postcondition @ L72
// mode: c23, c++20
// twin: tests/memory/verifast/cell.c
// Pins: cell.c: `cell_swap` hands `c1` its own value back (`tmp1` for `c1`) and `c2` the value of `c1`: the first clause of the swap fails, the second holds (a swap that swaps one side only: one error)
// Pre-registered from record 0069 item 10, before any run; one error: `postcondition` at `cell_swap`'s closing brace (UNSURE: the whole swap that swaps nothing, `tmp1` and `tmp2` back to their own cells, fails both clauses at one line and category and may print once or twice, so this twin is the one-sided form)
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

void cell_inc(struct cell *c, int v)
    CERASTES_REQUIRES(cell(c) && 0 <= cell_value(c) && cell_value(c) <= 1000 && 0 <= v && v <= 1000)
    CERASTES_ENSURES(cell(c) && cell_value(c) == cerastes_old_value(cell_value(c)) + v)
{
  CERASTES_UNFOLD(cell(c));
  c->x += v;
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

void cell_swap(struct cell *c1, struct cell *c2)
    CERASTES_REQUIRES(cell(c1) && cell(c2))
    CERASTES_ENSURES(cell(c1) && cell(c2) && cell_value(c1) == cerastes_old_value(cell_value(c2)) && cell_value(c2) == cerastes_old_value(cell_value(c1)))
{
  int tmp1 = cell_get(c1);
  int tmp2 = cell_get(c2);
  cell_set(c1, tmp1);
  cell_set(c2, tmp1);
}  // <- here

void cell_dispose(struct cell *c)
    CERASTES_REQUIRES(cell(c))
{
  CERASTES_UNFOLD(cell(c));
  free(c);
}

int main(void)
{
  struct cell *c1 = create_cell();
  struct cell *c2 = create_cell();

  cell_set(c1, 5);
  cell_set(c2, 10);

  cell_swap(c1, c2);

  int tmp = cell_get(c1);
  CERASTES_CHECK(tmp == 10);
  (void)tmp;
  cell_dispose(c1);
  cell_dispose(c2);
  return 0;
}

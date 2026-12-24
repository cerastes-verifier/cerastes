// expect: error precondition @ L64
// mode: c23, c++20
// twin: tests/memory/pred_arg_arithmetic.c
// Pins: record 0076 item 20: an argument under an operator that gives the callee's `requires` a wrong value (`-i * 2000`) is the call's error
// Pre-registered from record 0076 item 20 before Part A's code (session 6); an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

CERASTES_PURE int cell_val(struct cell *c)
    CERASTES_REQUIRES(cell(c))
{
  return cerastes_unfolding(cell(c), c->x);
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
    CERASTES_REQUIRES(cell(c) && -1000 <= v && v <= 1000)
    CERASTES_ENSURES(cell(c) && cell_val(c) == v)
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

void arithmetic(struct cell *c, int i)
    CERASTES_REQUIRES(cell(c) && 0 < i && i < 100)
    CERASTES_ENSURES(cell(c))
{
  cell_set(c, -1);
  CERASTES_CHECK(cell_val(c) == -1);
  cell_set(c, 2 * 3 + 1);
  CERASTES_CHECK(cell_val(c) == 7);
  cell_set(c,
           i - 1);
  CERASTES_CHECK(cell_val(c) == i - 1);
  cell_set(c, -i * 2000);  // <- here
  CERASTES_CHECK(cell_val(c) == -i);
  cell_set(c, i * 2 + i % 3);
  CERASTES_CHECK(cell_val(c) == i * 2 + i % 3);
  cell_set(c, 100 / i);
  CERASTES_CHECK(cell_val(c) == 100 / i);
  cell_set(c, i & 7);
  CERASTES_CHECK(cell_val(c) == (i & 7));
  cell_set(c, (i | 1) & 127);
  CERASTES_CHECK(cell_val(c) == ((i | 1) & 127));
  cell_set(c, (i ^ 3) & 127);
  CERASTES_CHECK(cell_val(c) == ((i ^ 3) & 127));
  cell_set(c, ~i);
  CERASTES_CHECK(cell_val(c) == ~i);
  cell_set(c, i << 2);
  CERASTES_CHECK(cell_val(c) == i << 2);
  cell_set(c, i >> 1);
  CERASTES_CHECK(cell_val(c) == i >> 1);
}

int main(void)
{
  struct cell *c = create_cell();
  arithmetic(c, 5);
  cell_dispose(c);
  return 0;
}

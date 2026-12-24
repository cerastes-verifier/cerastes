// expect: error check @ L66
// mode: c23, c++20
// twin: tests/memory/pred_arg_memory_variable.c
// Pins: record 0076 item 20: the argument is the value the variable holds at the call (7, after the write through `pk`), not its initializer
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

int limit;
struct cell *g;

int main(void)
{
  struct cell *c = create_cell();
  limit = 5;
  cell_set(c, limit);
  CERASTES_CHECK(cell_val(c) == 5);
  int k = 6;
  int *pk = &k;
  *pk = 7;
  cell_set(c, k);
  CERASTES_CHECK(cell_val(c) == 6);  // <- here
  struct cell *d = c;
  struct cell **pd = &d;
  cell_set(d, 1);
  CERASTES_CHECK(cell_val(c) == 1);
  if (pd == NULL) {
    abort();
  }
  g = c;
  cell_dispose(g);
  return 0;
}

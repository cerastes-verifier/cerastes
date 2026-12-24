// expect: error uninitialized @ L87
// mode: c23, c++20
// twin: tests/memory/pred_arg_fnptr.c
// Pins: record 0076 item 20: a cell that was never written, read as an argument, is reported at the argument (`hold` asks nothing of the value, so this row stands alone)
// Written at session 6 after Part A's code, the expectation after a probe of the built binary: not a pre-registered one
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

void cell_dispose(struct cell *c)
    CERASTES_REQUIRES(cell(c))
{
  CERASTES_UNFOLD(cell(c));
  free(c);
}

typedef int step_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

static int zero(int x)
    CERASTES_ENSURES(r, r >= 0)
{
  return x * 0;
}

struct ops {
  step_fn *cb;
};

void apply([[maybe_unused]] struct cell *c, step_fn *f)
    CERASTES_REQUIRES(cell(c) && f != NULL)
    CERASTES_ENSURES(cell(c))
{
  [[maybe_unused]] int r = f(1);
  CERASTES_CHECK(r >= 0);
}

void hold([[maybe_unused]] struct cell *c, [[maybe_unused]] step_fn *f)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
}

int main(void)
{
  struct cell *c = create_cell();
  struct ops *w = (struct ops *)malloc(sizeof(struct ops));
  if (w == NULL) {
    abort();
  }
  w->cb = zero;
  apply(c, w->cb);
  struct ops v;
  v.cb = zero;
  apply(c, v.cb);
  step_fn *table[1];
  table[0] = zero;
  apply(c, table[0]);
  step_fn *held = zero;
  step_fn **ph = &held;
  apply(c, *ph);
  struct ops *u = (struct ops *)malloc(sizeof(struct ops));
  if (u == NULL) {
    abort();
  }
  hold(c, u->cb);  // <- here
  free(u);
  free(w);
  cell_dispose(c);
  return 0;
}

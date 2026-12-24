// expect: rejected cerastes-unsupported_expression @ L76
// mode: c23, c++20
// twin: tests/memory/pred_arg_fnptr.c
// Pins: record 0076 items 3 and 20: a cell of another function type read as the argument: a conversion between function types is refused (M8), as in the program that reads it into a local of its own type first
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

typedef int free_fn(int x);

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

struct raw {
  free_fn *cb;
};

int main(void)
{
  struct cell *c = create_cell();
  struct raw w;
  w.cb = zero;
  apply(c, w.cb);  // <- here
  cell_dispose(c);
  return 0;
}

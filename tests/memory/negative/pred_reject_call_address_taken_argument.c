// expect: rejected cerastes-unsupported_expression @ L51
// mode: c23, c++20
// twin: tests/memory/pred_set_call.c
// Pins: 0069 item 4 (home M4.5f2: each argument is a constant or an unmarked variable whose address is not taken): tag `unsupported_expression` at the call
// Pre-registered from record 0069 item 4, before any run; restructured before its first run (the development run showed that taking `c`'s address refused the initializer call and `cell_dispose(*pc)` too): EXACTLY ONE error, `unsupported_expression` at `cell_set(d, 1)`, the only call whose argument `d` has its address taken (`pd = &d`); `c` is an ordinary local (its initializer call and `cell_dispose(c)` are stand-alone calls item 4 allows) and `d` is initialized by a copy, not by a call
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

int main(void)
{
  struct cell *c = create_cell();
  struct cell *d = c;
  struct cell **pd = &d;
  cell_set(d, 1);  // <- here
  cell_dispose(c);
  if (pd == NULL) {
    abort();
  }
  return 0;
}

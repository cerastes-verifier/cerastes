// expect: error permission @ L43
// mode: c23, c++20
// twin: tests/memory/pred_return_two_results.c
// Pins: 0069 item 4: `a != b` at a return
// Pre-registered from record 0069 item 4, before any run; one error: `permission` at the `return`: the result is the parameter `c`, so `cell(c) && cell(r)` has `a == b` (each instance is held; the fresh cell was disposed, so nothing leaks)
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

void cell_dispose(struct cell *c)
    CERASTES_REQUIRES(cell(c))
{
  CERASTES_UNFOLD(cell(c));
  free(c);
}

struct cell *companion(struct cell *c)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(r, cell(c) && cell(r))
{
  struct cell *d = create_cell();
  cell_dispose(d);
  return c;  // <- here
}

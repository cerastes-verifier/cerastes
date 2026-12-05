// expect: error leak @ L40
// mode: c23, c++20
// twin: tests/memory/pred_loop_alloc_dispose.c
// Pins: 0069 item 7 (a loop's back edge: `loop_may_allocate` learns the callee whose `ensures` holds an instance; without it no row would stand)
// Pre-registered from record 0069 item 7, before any run; one error: `leak` at the loop body's closing brace: each iteration drops the cell it created (the back edge's row, exemption `false`)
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

void churn(int n)
    CERASTES_REQUIRES(0 <= n)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    struct cell *c = create_cell();
    (void)c;
    i++;
  }  // <- here
}

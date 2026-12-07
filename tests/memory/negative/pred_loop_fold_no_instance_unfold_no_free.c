// expect: error leak @ L33
// mode: c23, c++20
// twin: tests/memory/pred_loop_fold_no_instance.c
// Pins: 0070 item 11 (the token row: an `unfold` brings a token to top level, the loop does not carry it): the cell's token is top-level when the iteration ends; one error, `leak` at the body's closing brace
// Pre-registered from record 0070 item 11, before any run; one error: `leak` at the body's closing brace
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

void churn(int n)
    CERASTES_REQUIRES(0 <= n)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    struct cell *c = (struct cell *)malloc(sizeof(struct cell));
    if (c == NULL) {
      abort();
    }
    c->x = i;
    CERASTES_FOLD(cell(c));
    CERASTES_UNFOLD(cell(c));
    i++;
  }  // <- here
}

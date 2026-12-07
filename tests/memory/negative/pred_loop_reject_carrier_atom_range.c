// expect: rejected cerastes-unsupported_statement @ L26
// mode: c23, c++20
// twin: tests/memory/pred_loop_fold_no_instance.c
// Pins: 0070 item 11 (a parameter atom's range, 0060 item 11): `cerastes_owns_range(a, m)` is held by the function and the loop folds and unfolds a cell of its own
// Pre-registered from record 0070 item 11, before any run; one rejection: `unsupported_statement` at the `while` line
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

void f(int *a, int m, int k)
    CERASTES_REQUIRES(cerastes_owns_range(a, m) && 0 <= m && 0 <= k)
    CERASTES_ENSURES(cerastes_owns_range(a, m))
{
  (void)a;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {  // <- here
    struct cell *c = (struct cell *)malloc(sizeof(struct cell));
    if (c == NULL) {
      abort();
    }
    c->x = i;
    CERASTES_FOLD(cell(c));
    CERASTES_UNFOLD(cell(c));
    free(c);
    i++;
  }
}

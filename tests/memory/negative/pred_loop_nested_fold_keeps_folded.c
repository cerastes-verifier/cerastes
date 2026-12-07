// expect: error leak @ L36
// mode: c23, c++20
// twin: tests/memory/pred_loop_nested_fold.c
// Pins: 0070 item 11 (the nested loop is a predicate loop of its own): the inner loop's iteration ends holding `cell(c)`; one error, `leak` at the inner body's closing brace (the outer loop's back edge is not reached on that path)
// Pre-registered from record 0070 item 11, before any run; one error: `leak` at the inner loop body's closing brace
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

void churn2(int n, int m)
    CERASTES_REQUIRES(0 <= n && 0 <= m)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    int j = 0;
    CERASTES_INVARIANT(0 <= j && j <= m)
    CERASTES_DECREASES(m - j)
    while (j < m) {
      struct cell *c = (struct cell *)malloc(sizeof(struct cell));
      if (c == NULL) {
        abort();
      }
      c->x = j;
      CERASTES_FOLD(cell(c));
      j++;
    }  // <- here
    i++;
  }
}

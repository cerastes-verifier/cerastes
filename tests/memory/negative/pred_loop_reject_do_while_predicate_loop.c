// expect: rejected cerastes-unsupported_statement @ L24
// mode: c23, c++20
// twin: tests/memory/pred_loop_fold_no_instance.c
// Pins: 0070 item 10 (names `while` and `for`) and item 11 (VIR contract (d), Form: a `do ... while` loop of predicate-loop shape is refused, no consumer): a `fold` and an `unfold` in a `do ... while (i < n)` body, `unsupported_statement` at the loop
// Pre-registered from record 0070 item 11, before any run; one rejection: `unsupported_statement` at the `do` line
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

void churn_do(int n)
    CERASTES_REQUIRES(0 < n)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  do {  // <- here
    struct cell *c = (struct cell *)malloc(sizeof(struct cell));
    if (c == NULL) {
      abort();
    }
    c->x = i;
    CERASTES_FOLD(cell(c));
    CERASTES_UNFOLD(cell(c));
    free(c);
    i++;
  } while (i < n);
}

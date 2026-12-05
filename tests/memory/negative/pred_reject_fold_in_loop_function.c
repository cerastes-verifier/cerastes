// expect: rejected cerastes-unsupported_statement @ L22
// mode: c23, c++20
// twin: tests/memory/pred_fold_unfold_local.c
// Pins: 0069 item 6 (home M4.5f2: a loop in a function that folds or unfolds): tag `unsupported_statement` at the first `fold` or `unfold`, once
// Pre-registered from record 0069 item 6, before any run; `unfold` and `fold` in a function that holds a loop: the tag is `unsupported_statement` at the first of them (the `unfold`)
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

void f(struct cell *c, int n)
    CERASTES_REQUIRES(cell(c) && 0 <= n)
    CERASTES_ENSURES(cell(c))
{
  CERASTES_UNFOLD(cell(c));  // <- here
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i++;
  }
  CERASTES_FOLD(cell(c));
}

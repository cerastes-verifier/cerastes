// expect: rejected cerastes-unsupported_statement @ L26
// mode: c23, c++20
// twin: tests/memory/pred_loop_fold_no_instance.c
// Pins: 0070 item 11 (no other carrier of heap memory: a predicate loop that would carry a parameter atom's place is `unsupported_statement` at the loop, with `check.cpp`'s backstop): `*p` is held by `cerastes_owns(*p)` and the loop folds and unfolds a cell of its own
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

void f(int *p, int k)
    CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= k)
    CERASTES_ENSURES(cerastes_owns(*p))
{
  (void)p;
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

// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0070 item 11 (a `fold` or an `unfold` OUTSIDE every loop no longer refuses the function; a loop with no instance in its invariant and no `fold` or `unfold` inside it is an ordinary loop, lowered as today): `bump` unfolds `cell(c)`, counts in an ordinary loop that never names `c`, folds again; replaces the pin pred_reject_fold_in_loop_function.c (F3)
// Pre-registered from record 0070 item 11, before any run; verifies in both modes: the loop's heap places are cleared (it touches no memory), the unfolded cells stay in the frame, the `ensures cell(c)` holds after the final `fold`
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

void bump(struct cell *c, int n)
    CERASTES_REQUIRES(cell(c) && 0 < n)
    CERASTES_ENSURES(cell(c))
{
  (void)c;
  CERASTES_UNFOLD(cell(c));
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i++;
  }
  CERASTES_FOLD(cell(c));
}

struct cell *make_cell(void)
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

int main(void)
{
  struct cell *c = make_cell();
  bump(c, 3);
  CERASTES_UNFOLD(cell(c));
  free(c);
  return 0;
}

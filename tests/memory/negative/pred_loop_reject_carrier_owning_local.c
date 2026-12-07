// expect: rejected cerastes-unsupported_statement @ L29
// mode: c23, c++20
// twin: tests/memory/pred_loop_fold_no_instance.c
// Pins: 0070 item 11 (carrier (iii): an `owning` local used in the loop, 0052 item 3; the VIR contract refuses it only when `loop_used_locals` has it): `v` is declared outside and written through in the loop body (`*v = i`), and a predicate loop that would carry it is `unsupported_statement` at the loop (the candidate rule names `v` as well: same tag and line)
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

int f(int k)
    CERASTES_REQUIRES(0 <= k)
{
  CERASTES_OWNING int *v = (int *)malloc(sizeof(int));
  if (v == NULL) {
    return 1;
  }
  *v = 5;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {  // <- here
    struct cell *c = (struct cell *)malloc(sizeof(struct cell));
    if (c == NULL) {
      abort();
    }
    c->x = i;
    *v = i;
    CERASTES_FOLD(cell(c));
    CERASTES_UNFOLD(cell(c));
    free(c);
    i++;
  }
  free(v);
  return 0;
}

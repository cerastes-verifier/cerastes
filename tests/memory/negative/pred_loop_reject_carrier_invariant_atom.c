// expect: rejected cerastes-unsupported_statement @ L29
// mode: c23, c++20
// twin: tests/memory/pred_loop_fold_no_instance.c
// Pins: 0070 item 11 (carrier (ii) of the VIR contract, section (d): a permission atom in an invariant of a predicate loop, here `cerastes_owns(*v)` on a heap cell, is a carrier that could hold a liveness cell or token an instance also holds): `unsupported_statement` at the loop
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
  int *v = (int *)malloc(sizeof(int));
  if (v == NULL) {
    return 1;
  }
  *v = 5;
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*v) && 0 <= i && i <= k)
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
  free(v);
  return 0;
}

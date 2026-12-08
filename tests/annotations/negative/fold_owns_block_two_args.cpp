// expect: frontend-error cerastes-fold_callee_not_predicate @ L16
// expect: native-ok
// twin: tests/annotations/statements/fold_unfold.cpp
// Pins: record 0071 item 9 and edg-backend report 2 (pin 3): `CERASTES_FOLD(cerastes_owns_block(n, 4))` (the two-argument form, a block of a given size) is not the one-argument `cerastes_owns_block(v)` that item 9 admits: the annotation check keeps `fold_callee_not_predicate` for it; only this diagnostic is reported
// Pre-registered from record 0071 item 9 and edg-backend report 2 (probe p/w1.c, f_two), before any run
#include <cerastes.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void fold_two(struct node *n)
{
  (void)n;
  CERASTES_FOLD(cerastes_owns_block(n, 4));  // <- here
}

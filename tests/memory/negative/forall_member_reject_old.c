// expect: rejected cerastes-unsupported_expression @ L16
// mode: c23, c++20
// twin: tests/memory/forall_member_code.c
// Pins: 0082 items 6 and 9 (F2), M8: `cerastes_old(a[k])` under a quantifier over a member argument in a loop invariant; in a file of its own because a refusal of this stage is not reached beside the encoder's
// Pre-registered from record 0082 item 9 and its "Session 4" (F2), before this file was run; corrected once: the refusal is the entry-value rule's (unsupported_expression) at the read in the quantifier's function, not an annotation refusal at the invariant
#include <cerastes.h>
#include <stddef.h>

struct table {
  int len;
  int val[4];
};

CERASTES_PURE bool same_old(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] == cerastes_old(a[i]);
}

void old_in_loop(struct table *t)
    CERASTES_REQUIRES(cerastes_owns(*t))
    CERASTES_ENSURES(cerastes_owns(*t))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && cerastes_forall(same_old, t->val, 4)) // <- oldloop
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    i = i + 1;
  }
}

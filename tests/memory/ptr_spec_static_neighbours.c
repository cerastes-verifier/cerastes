// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 items 1 and 7, question 478 (audit round C-a, finding 3): the NON-refused neighbours of ptr_spec_reject_static_pairs.c's folded forms: a pointer LOCAL `q` (q = g + 1) ordered against `g + 2` (alone and as a later conjunct), and `g + i < g + n` with variables (alone and as a later conjunct): the front end folds none of them, so they are the code's pointer forms with the ordering as a statement (item 7), and verify (q is at offset 1, `g + 2` at offset 2; `i` is 1 and `n` is 3)
// Pre-registered from audit round C-a (finding 3), before any run: verifies. UNSURE: C23's folded spelling of `g + 2` as the right operand of an ordering with a LOCAL left operand (the audit says it is not refused; one failure fails the whole positive: split it on the orchestrator's word); `main` is the home of the global's initial values as in ptr_spec_global_const_offset.c
#include <cerastes.h>

static int g[4] = {1, 2, 3, 4};

int main(void)
{
  int *q = g + 1;
  int i = 1;
  int n = 3;
  CERASTES_CHECK(q < g + 2);
  CERASTES_CHECK(0 <= i && q < g + 2);
  CERASTES_CHECK(g + i < g + n);
  CERASTES_CHECK(0 <= i && g + i < g + n);
  *q = i;
  g[n] = 0;
  return g[0] - 1;
}

// audit C-a item 7 (question 510): the wrong twins: each marked line must FAIL in both modes, whether the front end folds the operand or not
#include <cerastes.h>
int g[8];
int w_alone(void) { int *q = g + 2; CERASTES_CHECK(q == g + 1); return 0; }                                        // L4 check
int w_later(int i) CERASTES_REQUIRES(0 <= i) { int *q = g + 2; CERASTES_CHECK(0 <= i && q == g + 1); return 0; }   // L5 check
int w_oob_alone(void) { int *q = g; CERASTES_CHECK(q != g + 9); return 0; }                                        // L6 out-of-bounds (g + 9 leaves the array)
int w_oob_later(int i) CERASTES_REQUIRES(0 <= i) { int *q = g; CERASTES_CHECK(0 <= i && q != g + 9); return 0; }   // L7 out-of-bounds: the folded form must keep the row
int w_neg_later(int i) CERASTES_REQUIRES(0 <= i) { int *q = g; CERASTES_CHECK(0 <= i && q != g + -1); return 0; }  // L8 out-of-bounds
int w_sub_later(int i) CERASTES_REQUIRES(0 <= i) { int *q = g; CERASTES_CHECK(0 <= i && q != g - 1); return 0; }   // L9 out-of-bounds
int w_step_past(int i) CERASTES_REQUIRES(0 <= i) { int *q = g; CERASTES_CHECK(0 <= i && q != g + 9 - 2); return 0; }  // L10 out-of-bounds: a step through a value beyond one past the end
int w_inv_oob(int n) CERASTES_REQUIRES(0 <= n) {
  int *q = g; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && q != g + 9)                                                               // L13 out-of-bounds
  CERASTES_DECREASES(n - i)
  while (i < n) { i++; }
  return 0;
}
int w_inv_wrong(int n) CERASTES_REQUIRES(0 <= n) {
  int *q = g + 2; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && q == g + 1)                                                               // L20 invariant does not hold on entry
  CERASTES_DECREASES(n - i)
  while (i < n) { i++; }
  return 0;
}

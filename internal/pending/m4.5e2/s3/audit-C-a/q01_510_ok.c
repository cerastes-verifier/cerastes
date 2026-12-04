// audit C-a item 7 (question 510): a global/static array plus a constant in a check and an invariant: the folded and the written spelling get ONE verdict. All verify.
#include <cerastes.h>
int g[8];
static int sg[8];
int v_alone(void) { int *q = g + 1; CERASTES_CHECK(q == g + 1); return 0; }
int v_first(int i) CERASTES_REQUIRES(0 <= i) { int *q = g + 1; CERASTES_CHECK(q == g + 1 && 0 <= i); return 0; }
int v_later(int i) CERASTES_REQUIRES(0 <= i) { int *q = g + 1; CERASTES_CHECK(0 <= i && q == g + 1); return 0; }
int v_later_addr(int i) CERASTES_REQUIRES(0 <= i) { int *q = g + 1; CERASTES_CHECK(0 <= i && q == &g[1]); return 0; }
int v_static(int i) CERASTES_REQUIRES(0 <= i) { int *q = sg + 2; CERASTES_CHECK(0 <= i && q == sg + 2); return 0; }
int v_end(int i) CERASTES_REQUIRES(0 <= i) { int *q = g + 8; CERASTES_CHECK(0 <= i && q == g + 8); return 0; }
int v_sub(int i) CERASTES_REQUIRES(0 <= i) { int *q = g + 1; CERASTES_CHECK(0 <= i && q == g + 2 - 1); return 0; }
int v_inv(int n) CERASTES_REQUIRES(0 <= n) {
  int *q = g + 1; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && q == g + 1)
  CERASTES_DECREASES(n - i)
  while (i < n) { i++; }
  return 0;
}
int v_inv_first(int n) CERASTES_REQUIRES(0 <= n) {
  int *q = g + 1; int i = 0;
  CERASTES_INVARIANT(q == g + 1 && 0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) { i++; }
  return 0;
}

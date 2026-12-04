// audit C-c B (W1): a caller of a function whose atom's offset is a negative constant the checker does not evaluate: the call must fail. W-marked lines must fail
#include <cerastes.h>
enum E { QM = -1, QP = 1 };
int f(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p + ((__int128)0 - 1), n) && 1 <= n && n <= 3) CERASTES_ENSURES(r, cerastes_owns_range(p + ((__int128)0 - 1), n)) { (void)p; (void)n; return 0; }
int cl(void) { int a[4] = {1, 2, 3, 4}; int r = f(a + 1, 2); /*W*/
  return r + a[0]; }
int cl2(int *q) CERASTES_REQUIRES(cerastes_owns_range(q, 4)) CERASTES_ENSURES(r, cerastes_owns_range(q, 4)) { return f(q + 2, 1); /*W*/ }

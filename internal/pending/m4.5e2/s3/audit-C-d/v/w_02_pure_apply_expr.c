// audit C-d item 2 (V1), extra: offset `one() - 2`
#include <cerastes.h>
#include <stddef.h>
enum E { QM = -1, QP = 1, N = 3 };
CERASTES_PURE int one(void) { return 1; }
//
//
//
//
//
//
//
// probe (line 14):
int f(int *p, int n, int k) CERASTES_REQUIRES(cerastes_owns_range(p + (one() - 2), n) && 1 <= n && n <= 3 && 0 <= k && k <= 1) CERASTES_ENSURES(r, cerastes_owns_range(p + (one() - 2), n)) { (void)p; (void)n; (void)k; CERASTES_CHECK(0 == 1); return 0; }

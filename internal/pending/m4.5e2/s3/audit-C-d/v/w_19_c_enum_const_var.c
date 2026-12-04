// audit C-d item 2 (V1), extra: offset `(int)ce + 0`
#include <cerastes.h>
#include <stddef.h>
enum E { QM = -1, QP = 1, N = 3 };
static const enum E ce = QM;
//
//
//
//
//
//
//
// probe (line 14):
int f(int *p, int n, int k) CERASTES_REQUIRES(cerastes_owns_range(p + ((int)ce + 0), n) && 1 <= n && n <= 3 && 0 <= k && k <= 1) CERASTES_ENSURES(r, cerastes_owns_range(p + ((int)ce + 0), n)) { (void)p; (void)n; (void)k; CERASTES_CHECK(0 == 1); return 0; }

// audit C-d item 2 (V1): symneg offset `k - k - 1` (range, both)
#include <cerastes.h>
#include <stddef.h>
#include <limits.h>
enum E { QM = -1, QP = 1, N = 3 };
struct S { int x; int y; };
#define M1 (-1)
#define NM 4
static const int cm = -1;
static const int cK = 2;
static int ga[4];
//
// probe (line 14):
int f(struct S *p, int n, int k) CERASTES_REQUIRES(cerastes_owns_range(p + (k - k - 1), n) && 1 <= n && n <= 3 && 0 <= k && k <= 1) CERASTES_ENSURES(r, cerastes_owns_range(p + (k - k - 1), n)) { (void)p; (void)n; (void)k; CERASTES_CHECK(0 == 1); return 0; }
int caller(void) { struct S a[4] = {{0, 0}, {0, 0}, {0, 0}, {0, 0}}; return f(a + 1, 2, 0); /* must fail */ }

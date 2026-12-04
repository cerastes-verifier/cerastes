// audit C-d item 2 (V1): pos offset `offsetof(struct S, y) / sizeof(int)` (range, both)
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
int f(int *p, int n, int k) CERASTES_REQUIRES(cerastes_owns_range(p + (offsetof(struct S, y) / sizeof(int)), n) && 1 <= n && n <= 3 && 0 <= k && k <= 1) CERASTES_ENSURES(r, cerastes_owns_range(p + (offsetof(struct S, y) / sizeof(int)), n)) { (void)p; (void)n; (void)k; CERASTES_CHECK(0 == 1); return 0; }

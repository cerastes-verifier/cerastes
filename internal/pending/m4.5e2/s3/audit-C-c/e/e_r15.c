// audit C-c B (W1): a constant negative offset of an atom; line 14 is the probe (W: a function that verifies does so vacuously)
#include <cerastes.h>
#include <stddef.h>
#include <limits.h>
enum E { QM = -1, QP = 1 };
static const int cm = -1;
//
//
//
//
//
//
// probe:
int f(int *p, int n, int k) CERASTES_REQUIRES(cerastes_owns_range(p + ((int)sizeof(int) - 8), n) && 1 <= n && n <= 3 && 0 <= k && k <= 1) CERASTES_ENSURES(r, cerastes_owns_range(p + ((int)sizeof(int) - 8), n)) { (void)p; (void)n; (void)k; CERASTES_CHECK(0 == 1); return 0; } /*W*/

// audit C-c A.3: a callee's quantified clause that uses its pointer arguments as VALUES (a == b), applied at offsets: the value is the argument's, not the root's
#include <cerastes.h>
CERASTES_PURE bool nn_or_same(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a == b || a[i] >= 0; }
CERASTES_PURE int pf(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nn_or_same, a, b, n)) { return a[0]; }
int same(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && pf(p + 1, p + 1, n - 1) >= -5) CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { (void)p; (void)n; return 0; }
int differ(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && pf(p + 1, p, n - 1) >= -5) /*W*/
    CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { (void)p; (void)n; return 0; }

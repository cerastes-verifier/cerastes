#include <cerastes.h>
#include <stddef.h>

struct Q { int c; };
CERASTES_PURE bool f_q(int i, struct Q *const *a, int n) { return !(0 <= i && i < n) || a[i] != 0; }
int gq(struct Q *const *a, int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && 0 < n && cerastes_forall(f_q, a, n))
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && r == 1) { (void)a; (void)n; return 1; }

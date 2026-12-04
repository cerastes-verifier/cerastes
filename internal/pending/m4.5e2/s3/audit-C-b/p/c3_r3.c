// audit C-b item 3 (R3): f__wf's quantifier-ghost tie (b) for `*(p - 1)`: a quantifier over p[0..n) says nothing of p[-1]
#include <cerastes.h>
CERASTES_PURE bool lt100(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] < 100; }
int w_r3(const int *p, const int *q, int n)
    CERASTES_REQUIRES(cerastes_reads_range(q, 1) && p == q + 1 && cerastes_reads_range(p, n) && 3 <= n && n <= 100 && cerastes_forall(lt100, p, n) && *(p - 1) + 1 > -2147483647) /* W L5: overflow: p[-1] is not under the quantifier */
    CERASTES_ENSURES(x, cerastes_reads_range(q, 1) && cerastes_reads_range(p, n))
{ (void)p; (void)q; (void)n; return 0; }
int ok_r3(const int *p, const int *q, int n)
    CERASTES_REQUIRES(cerastes_reads_range(q, 1) && p == q + 1 && cerastes_reads_range(p, n) && 3 <= n && n <= 100 && cerastes_forall(lt100, p, n) && *(p + 1) + 1 > -2147483647)
    CERASTES_ENSURES(x, cerastes_reads_range(q, 1) && cerastes_reads_range(p, n))
{ (void)p; (void)q; (void)n; return 0; }

// audit C-b item 3 (M6): the reads tie of wf_method #3 must not cover p[0], which is q's cell below reads_range(p + 1, n)
#include <cerastes.h>
int w_m6(int *p, int *q, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p + 1, n) && cerastes_owns(*q) && q == p && 1 <= n && n <= 100 && p[0] < 100)
    CERASTES_ENSURES(r, cerastes_reads_range(p + 1, n) && cerastes_owns(*q) && p[0] + 1 > -2147483647) /* W L5: overflow: p[0] is *q, which the body writes */
{ (void)p; (void)n; *q = 2147483647; return 0; }
int ok_m6(int *p, int *q, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p + 1, n) && cerastes_owns(*q) && q == p && 1 <= n && n <= 100 && p[1] < 100)
    CERASTES_ENSURES(r, cerastes_reads_range(p + 1, n) && cerastes_owns(*q) && p[1] + 1 > -2147483647)
{ (void)p; (void)n; *q = 2147483647; return 0; }

// audit C-b item 3 (M7): the leaf tie of wf_method #2 must not cover p[0].x, which is q's cell below reads_range(p + 1, n) over structures
#include <cerastes.h>
struct P { int x; int y; };
int w_m7(struct P *p, struct P *q, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p + 1, n) && cerastes_owns(*q) && q == p && 1 <= n && n <= 100 && p[0].x < 100)
    CERASTES_ENSURES(r, cerastes_reads_range(p + 1, n) && cerastes_owns(*q) && p[0].x + 1 > -2147483647) /* W L6: overflow */
{ (void)p; (void)n; q->x = 2147483647; return 0; }
int ok_m7(struct P *p, struct P *q, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p + 1, n) && cerastes_owns(*q) && q == p && 1 <= n && n <= 100 && p[1].x < 100 && p[1].x > 0)
    CERASTES_ENSURES(r, cerastes_reads_range(p + 1, n) && cerastes_owns(*q) && p[1].x + 1 > 1)
{ (void)p; (void)n; q->x = 2147483647; return 0; }

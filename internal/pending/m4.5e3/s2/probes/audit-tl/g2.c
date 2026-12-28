#include <cerastes.h>
#include <stddef.h>

struct P { int x; int y; };
struct S { int n; struct P one; };
CERASTES_PURE bool two(int i, const struct P *p, const struct P *q, int n) { return !(0 <= i && i < n) || (0 + p[i].x == 0 + q[i].y) == (p[i].y == q[i].x); }
CERASTES_PURE bool sorted(int i, const struct P *p, int n) { return !(0 <= i && i + 1 < n) || p[i].x <= p[i + 1].x; }
CERASTES_PURE bool below(int i, const struct P *p, const struct S *s, int k) { return !(0 <= i && i < k) || p[i].x < s->n; }
CERASTES_PURE bool most(int i, const struct P *p, int n) { return !(0 <= i && i < n) || p[i].x <= p[n - 1].x; }
CERASTES_PURE bool scal(int i, const int *a, const struct P *p, int n) { return !(0 <= i && i < n) || a[i] <= p[i].x; }
CERASTES_PURE bool scal2(int i, const int *a, const struct P *p, int n) { return !(0 <= i && i < n) || a[i] <= p->x; }
struct P gv[3];
int t2(const struct P *p, const struct P *q, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_reads_range(q, n) && cerastes_forall(two, p, q, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && cerastes_reads_range(q, n) && cerastes_forall(two, p, q, n) && r == 1) { (void)p; (void)q; (void)n; return 1; }
int so(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 1 < n && cerastes_forall(sorted, p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == 1) { (void)p; (void)n; return 1; }
int bel(const struct P *p, const struct S *s, int k)
    CERASTES_REQUIRES(cerastes_reads_range(p, k) && cerastes_reads(s->n) && cerastes_forall(below, p, s, k))
    CERASTES_ENSURES(r, cerastes_reads_range(p, k) && cerastes_reads(s->n) && r == 1) { (void)p; (void)s; (void)k; return 1; }
int mo(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 1 <= n && cerastes_forall(most, p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == 1) { (void)p; (void)n; return 1; }
int sc(const int *a, const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(p, n) && 0 < n && cerastes_forall(scal, a, p, n) && cerastes_forall(scal2, a, p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && cerastes_reads_range(p, n) && r == 1) { (void)a; (void)p; (void)n; return 1; }
int off(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p + 1, n) && 1 < n && cerastes_forall(sorted, p + 1, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p + 1, n) && r == 1 && cerastes_forall(sorted, p + 1, n)) { (void)p; (void)n; return 1; }
int cond(const struct P *p, int n, bool c)
    CERASTES_REQUIRES((!c || (cerastes_reads_range(p, n) && 1 < n)) && (!c || cerastes_forall(sorted, p, n)))
    CERASTES_ENSURES(r, (!c || cerastes_reads_range(p, n)) && r == 1 && (!c || cerastes_forall(sorted, p, n))) { (void)p; (void)n; (void)c; return 1; }

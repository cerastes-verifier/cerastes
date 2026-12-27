#include <cerastes.h>
#include <stddef.h>

struct P { int x; int y; };
struct S { int n; struct P t[4]; struct P one; };
CERASTES_PURE bool sorted(int i, const struct P *p, int n) { return !(0 <= i && i + 1 < n) || p[i].x <= p[i + 1].x; }
int so(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 1 < n && cerastes_forall(sorted, p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == 1) { (void)p; (void)n; return 1; }
struct P gv[3];
int c1(void) CERASTES_REQUIRES(cerastes_owns(gv)) CERASTES_ENSURES(r, cerastes_owns(gv) && r == 1)
{ gv[0].x = 1; gv[1].x = 2; gv[2].x = 3; gv[0].y = 0; gv[1].y = 0; gv[2].y = 0; return so(gv, 3); }
int c2(void) CERASTES_ENSURES(r, r == 1)
{ struct P v[3] = {{1, 1}, {2, 2}, {3, 3}}; return so(&v[1], 2); }
int c3(void) CERASTES_ENSURES(r, r == 1)
{ struct S s = {4, {{1, 1}, {2, 2}, {3, 3}, {4, 4}}, {0, 0}}; return so(s.t, 4); }
int c4(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 1 < n && cerastes_forall(sorted, p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == 1) { return n > 2 ? so(p, n - 1) : so(p, n); }
int c5(void) CERASTES_ENSURES(r, 1 <= r)
{ struct P v[3] = {{1, 1}, {2, 2}, {3, 3}}; int k = 0; int i = 0; CERASTES_INVARIANT(0 <= i && i <= 2 && k == i) CERASTES_DECREASES(2 - i) while (i < 2) { i = i + 1; k = k + so(v, 3); } return k; }

#include <cerastes.h>
#include <stddef.h>
struct T { int x; int y; int z; };
struct U { struct T t; int k; };

CERASTES_PURE bool xyx(int i, const struct T *p, int n) { return !(0 <= i && i < n) || (i > 3 && p[i].x > 0 && p[i].y > 0) || p[i].x < 5; }
CERASTES_PURE bool xyz(int i, const struct T *p, int n) { return !(0 <= i && i < n) || (p[i].x > 0 && p[i].y > p[i].z); }
void f(const struct T *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_forall(xyx, p, n)) CERASTES_ENSURES(cerastes_reads_range(p, n)) { (void)p; (void)n; }
void g(const struct T *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_forall(xyz, p, n)) CERASTES_ENSURES(cerastes_reads_range(p, n)) { (void)p; (void)n; }
void h(const struct T *p, const struct T *q) CERASTES_REQUIRES(cerastes_reads(p->x) && cerastes_reads(q->y) && q == p && cerastes_forall(xyx, p, 1)) { (void)p; (void)q; }

#include <cerastes.h>
#include <stddef.h>
struct T { int x; int y; int z; };
struct U { struct T t; int k; };

CERASTES_PURE bool srt(int i, int j, const struct T *p, int n) { return !(0 <= i && i < j && j < n) || p[i].x <= p[j].x; }
CERASTES_PURE bool mix(int i, int j, const struct T *p, int n) { return !(0 <= i && i < j && j < n) || (p[j].x > 0 && p[i].x <= p[j].y && p[i].z <= p[j].z); }
CERASTES_PURE bool mix2(int i, int j, const struct T *p, const struct T *q, int n) { return !(0 <= i && i < n && 0 <= j && j < n) || (q[j].x > 0 && p[i].x <= q[j].y); }
void f(const struct T *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_forall(srt, p, n)) CERASTES_ENSURES(cerastes_reads_range(p, n)) { (void)p; (void)n; }
void g(const struct T *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_forall(mix, p, n)) CERASTES_ENSURES(cerastes_reads_range(p, n)) { (void)p; (void)n; }
void h(const struct T *p, const struct T *q, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_reads_range(q, n) && cerastes_forall(mix2, p, q, n)) CERASTES_ENSURES(cerastes_reads_range(p, n) && cerastes_reads_range(q, n)) { (void)p; (void)q; (void)n; }

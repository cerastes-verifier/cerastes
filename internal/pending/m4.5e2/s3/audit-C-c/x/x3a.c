// audit C-c C (mutation row X3a): a borrowed cell inside a borrowed range at an offset, with a fraction of the cell kept away: which rows fail
#include <cerastes.h>
void keep_slot(const int *x) CERASTES_REQUIRES(cerastes_reads(*x)) CERASTES_ENSURES(cerastes_live(x)) { (void)x; }
int hc(const int *p, const int *c, int n) CERASTES_REQUIRES(1 <= n && n <= 100 && cerastes_reads_range(p + 2, n) && cerastes_reads(*c)) CERASTES_ENSURES(r, cerastes_reads_range(p + 2, n) && cerastes_reads(*c)) { (void)p; (void)c; (void)n; return 0; }
int k0(int *q) CERASTES_REQUIRES(cerastes_owns_range(q, 6)) { return hc(q, &q[3], 3); }
int k1(int *q) CERASTES_REQUIRES(cerastes_owns_range(q, 6)) { keep_slot(&q[3]); return hc(q, &q[3], 3); }
int k2(int *q) CERASTES_REQUIRES(cerastes_owns_range(q, 6)) { keep_slot(&q[3]); keep_slot(&q[3]); return hc(q, &q[3], 3); }
int k3(int *q) CERASTES_REQUIRES(cerastes_owns_range(q, 6)) { keep_slot(&q[3]); keep_slot(&q[3]); keep_slot(&q[3]); return hc(q, &q[3], 3); }
int j1(int *q) CERASTES_REQUIRES(cerastes_owns_range(q, 6)) { keep_slot(&q[2]); return hc(q, &q[3], 3); }
int j2(int *q) CERASTES_REQUIRES(cerastes_owns_range(q, 6)) { keep_slot(&q[2]); keep_slot(&q[3]); keep_slot(&q[3]); return hc(q, &q[3], 3); }

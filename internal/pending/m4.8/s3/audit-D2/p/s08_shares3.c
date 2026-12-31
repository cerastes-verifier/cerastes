#include <cerastes.h>
struct xyz { int x; int y; int z; };
void keep(const int *p) CERASTES_REQUIRES(cerastes_reads(*p)) { }
void keepy(const struct xyz *p) CERASTES_REQUIRES(cerastes_reads(p->y)) { }
void lend(const int *p, int n) CERASTES_REQUIRES(0 <= n && cerastes_reads_range(p, n)) CERASTES_ENSURES(cerastes_reads_range(p, n)) { }
void lend1(const int *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(cerastes_reads(*p)) { }
void lend2(const int *p, const int *q, int n) CERASTES_REQUIRES(0 <= n && cerastes_reads_range(p, n) && cerastes_reads_range(q, n)) CERASTES_ENSURES(cerastes_reads_range(p, n) && cerastes_reads_range(q, n)) { }
void a_keep_p_lend_q(const int *p, const int *q, int n) CERASTES_REQUIRES(3 <= n && cerastes_reads_range(p, n) && cerastes_reads_range(q, n))
{ keep(&p[1]); lend(q, n); }
void b_keep_p_lend_both(const int *p, const int *q, int n) CERASTES_REQUIRES(3 <= n && cerastes_reads_range(p, n) && cerastes_reads_range(q, n))
{ keep(&p[1]); lend2(p, q, n); }
void c_keep_twice(const int *p, const int *q, int n) CERASTES_REQUIRES(3 <= n && cerastes_reads_range(p, n) && cerastes_reads_range(q, n))
{ keep(&p[1]); keep(&p[1]); keep(&q[2]); lend(p, n); lend(q, n); }
void d_two_single(const int *p, int n, const int *x, const int *y) CERASTES_REQUIRES(3 <= n && cerastes_reads_range(p, n) && cerastes_reads(*x) && cerastes_reads(*y))
{ keep(x); keep(y); keep(&p[2]); lend(p, n); }
void e_copy_third(struct xyz *d, const struct xyz *s, const struct xyz *t) CERASTES_REQUIRES(cerastes_owns(*d) && cerastes_reads(*s) && cerastes_reads(*t))
{ keepy(s); keepy(t); keepy(s); *d = *s; }

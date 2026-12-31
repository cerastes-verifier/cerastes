#include <cerastes.h>
struct xyz { int x; int y; int z; };
void keep(const int *p) CERASTES_REQUIRES(cerastes_reads(*p)) { }
void keepy(const struct xyz *p) CERASTES_REQUIRES(cerastes_reads(p->y)) { }
void lend(const int *p, int n) CERASTES_REQUIRES(0 <= n && cerastes_reads_range(p, n)) CERASTES_ENSURES(cerastes_reads_range(p, n)) { }
void a_one_range(const int *p, int n) CERASTES_REQUIRES(3 <= n && cerastes_reads_range(p, n))
{ keep(&p[1]); lend(p, n); }
void b_two_ranges(const int *p, const int *q, int n) CERASTES_REQUIRES(3 <= n && cerastes_reads_range(p, n) && cerastes_reads_range(q, n))
{ keep(&p[1]); lend(p, n); }
void c_range_and_two(const int *p, int n, const int *x, const int *y) CERASTES_REQUIRES(3 <= n && cerastes_reads_range(p, n) && cerastes_reads(*x) && cerastes_reads(*y))
{ keep(&p[1]); lend(p, n); }
void h1_copy(struct xyz *d, const struct xyz *s) CERASTES_REQUIRES(cerastes_owns(*d) && cerastes_reads(*s))
{ keepy(s); *d = *s; }
void h2_copy_third(struct xyz *d, const struct xyz *s, const struct xyz *t) CERASTES_REQUIRES(cerastes_owns(*d) && cerastes_reads(*s) && cerastes_reads(*t))
{ keepy(s); *d = *s; }

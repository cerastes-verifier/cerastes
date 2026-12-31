#include <cerastes.h>
void keep(const int *p) CERASTES_REQUIRES(cerastes_reads(*p)) { }
void lend(const int *p, int n) CERASTES_REQUIRES(0 <= n && cerastes_reads_range(p, n)) CERASTES_ENSURES(cerastes_reads_range(p, n)) { }
void b_vacuity(const int *p, const int *q, int n) CERASTES_REQUIRES(3 <= n && cerastes_reads_range(p, n) && cerastes_reads_range(q, n))
{ keep(&p[1]); lend(p, n); CERASTES_CHECK(p[0] == 1); }
void c_too_long(const int *p, const int *q, int n) CERASTES_REQUIRES(3 <= n && n <= 9 && cerastes_reads_range(p, n) && cerastes_reads_range(q, n))
{ keep(&p[1]); lend(p, n + 1); }

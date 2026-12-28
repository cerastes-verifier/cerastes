#include <cerastes.h>
#include <stddef.h>
enum kind { EMPTY, FULL };
CERASTES_PURE bool k_div(int i, const enum kind *a, int n) { return !(0 <= i && i < n) || 100 / (2 - (int)a[i]) >= 0; }
void f(const enum kind *a, int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(k_div, a, n))
{ (void)n; (void)a; }
void g(const enum kind *e)
    CERASTES_REQUIRES(cerastes_reads(*e) && 100 / (2 - (int)*e) >= 0)
{ (void)e; }

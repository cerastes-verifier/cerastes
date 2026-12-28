#include <cerastes.h>
struct two { int a[4]; int b[4]; };
CERASTES_PURE bool same_at(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] == i; }
int f(const struct two *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, r == 1 && cerastes_forall(same_at, p->a, 4))
{ (void)p; return 1; }

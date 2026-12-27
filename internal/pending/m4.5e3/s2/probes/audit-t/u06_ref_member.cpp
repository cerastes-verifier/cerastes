#include <cerastes.h>
#include <stddef.h>
struct Q { int x; int &r; };
CERASTES_PURE bool r_pos(int i, const Q *p, int n) { return !(0 <= i && i < n) || p[i].r > 0; }
void f(const Q *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 2 <= n && cerastes_forall(r_pos, p, n))
{ (void)n; (void)p; }

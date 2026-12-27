#include <cerastes.h>
#include <stddef.h>
enum class K : unsigned char { A, B, C };
struct Q { K k; int v; };
CERASTES_PURE bool all_a(int i, const Q *p, int n) { return !(0 <= i && i < n) || p[i].k == K::A; }
int f(const Q *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 2 <= n && cerastes_forall(all_a, p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == 0)
{ (void)n; return p[1].v; }

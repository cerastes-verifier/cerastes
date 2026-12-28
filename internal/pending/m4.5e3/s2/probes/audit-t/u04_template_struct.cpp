#include <cerastes.h>
#include <stddef.h>
template <class T> struct Pair { T a; T b; };
CERASTES_PURE bool a_pos(int i, const Pair<int> *p, int n) { return !(0 <= i && i < n) || p[i].a > 0; }
int f(const Pair<int> *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 2 <= n && cerastes_forall(a_pos, p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r > 0)
{ (void)n; return p[1].b; }

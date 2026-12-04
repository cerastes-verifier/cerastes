// audit C-c A.4: question 510 in a CONTRACT: refused. R-marked lines must be rejected
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int first(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n) { return a[0]; }
CERASTES_PURE int pick(const int *a, int i) { return i; }
int g[4] = {-1, 2, 3, 4};
void f1(void) CERASTES_REQUIRES(cerastes_owns(g) && cerastes_forall(nonneg, g + 1, 3)) /*R*/
    CERASTES_ENSURES(cerastes_owns(g)) { }
void f2(void) CERASTES_REQUIRES(cerastes_owns(g) && cerastes_forall(nonneg, &g[1], 3)) /*R*/
    CERASTES_ENSURES(cerastes_owns(g)) { }
void f3(void) CERASTES_REQUIRES(cerastes_owns(g) && first(g + 1, 3) == 2) /*R*/
    CERASTES_ENSURES(cerastes_owns(g)) { }
void f4(void) CERASTES_REQUIRES(cerastes_owns(g)) CERASTES_ENSURES(cerastes_owns(g) && first(&g[1], 3) == 2) /*R*/
{ }
void f5(void) CERASTES_REQUIRES(cerastes_owns(g) && pick(g + 1, 0) == 0) /*R*/
    CERASTES_ENSURES(cerastes_owns(g)) { }
int *f6(void) CERASTES_REQUIRES(cerastes_owns(g)) CERASTES_ENSURES(r, cerastes_owns(g) && r == g + 1) /*R*/
{ return g + 1; }

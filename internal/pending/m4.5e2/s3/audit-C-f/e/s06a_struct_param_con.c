// audit C-f s06a_struct_param_con: a structure-pointer parameter, bare, in a requires
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
struct P { int x; int y; };
CERASTES_PURE int ms(const int *a, const struct P *u, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return u != 0 ? a[0] : -1; }
int f(const int *p, const struct P *q, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(nonneg, p, n) && ms(p, q, n) == 9) CERASTES_ENSURES(x, cerastes_reads_range(p, n)) { (void)n; return 0; }

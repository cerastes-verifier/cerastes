// audit C-c A.5: a form that must be refused at its C line (R-marked), or whose verdict is recorded (?-marked); line 14 is the probe
#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
enum E { QM = -1, QP = 1 };
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE bool ge_first(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= a[0]; }
CERASTES_PURE bool ge_star(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= *a; }
CERASTES_PURE bool nn_val(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a == b || a[i] >= 0; }
CERASTES_PURE bool xnonneg(int i, const struct P *a, int n) { return !(0 <= i && i < n) || a[i].x >= 0; }
CERASTES_PURE int first(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n) { return a[0]; }
CERASTES_PURE int pick(const int *a, int i) { return i; }
// probe:
void f(const int *p, int n, int k) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && 0 <= k && k <= 1 && cerastes_forall(nonneg, (const int *)(p + 1), n - 1)) /*?*/
    CERASTES_ENSURES(cerastes_reads_range(p, n)) { (void)p; (void)n; (void)k; }

// audit C-c C: a C++ spelling that must be refused (R-marked) or whose verdict is recorded (?); line 6 is the probe
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int* a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int first(const int* a, int n) [[cerastes::requires(cerastes::reads_range(a, n) && 1 <= n)]] { return a[0]; }
int g[4];
void f(const int* p, int n, int k) [[cerastes::requires(cerastes::reads_range(p, n) && 2 <= n && 0 <= k && k <= 1 && cerastes_forall(nonneg, p + k, n - 1))]] { (void)p; (void)n; (void)k; } /*R*/

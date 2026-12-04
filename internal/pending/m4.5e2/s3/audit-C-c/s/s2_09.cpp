// audit C-c C: a C++ spelling that must be refused (R-marked) or whose verdict is recorded (?); line 6 is the probe
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int* a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int first(const int* a, int n) [[cerastes::requires(cerastes::reads_range(a, n) && 1 <= n)]] { return a[0]; }
int g[4];
void f(const int* p, int n) [[cerastes::requires(cerastes::reads_range(p, n) && 2 <= n && cerastes::forall([](int i, const int* a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }, p + 1, n - 1))]] { (void)p; (void)n; } /*?*/

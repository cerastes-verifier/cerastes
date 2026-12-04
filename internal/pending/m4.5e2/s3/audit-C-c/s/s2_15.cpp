// audit C-c C: a C++ spelling that must be refused (R-marked) or whose verdict is recorded (?); line 6 is the probe
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int* a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int first(const int* a, int n) [[cerastes::requires(cerastes::reads_range(a, n) && 1 <= n)]] { return a[0]; }
int g[4];
void f(int* p, bool b, int n) [[cerastes::requires(cerastes::owns_range(p + b, n) && 1 <= n)]] [[cerastes::ensures(cerastes::owns_range(p + b, n))]] { (void)p; (void)n; (void)b; } /*?*/

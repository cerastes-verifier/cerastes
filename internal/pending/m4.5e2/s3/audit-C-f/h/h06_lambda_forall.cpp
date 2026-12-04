// audit C-e: the lambda form cerastes::forall in the callee (C++)
#include <cerastes.h>
[[cerastes::pure]] int mn(const int *a, int n) [[cerastes::requires(cerastes::reads_range(a, n) && 1 <= n && cerastes::forall([](int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }, a, n))]] { return a[0]; }
int f(const int *p, int n) [[cerastes::requires(cerastes::reads_range(p, n) && 3 <= n && mn(p + 1, 2) >= 0)]] [[cerastes::ensures(r, cerastes::reads_range(p, n))]] { (void)p; (void)n; return 0; }

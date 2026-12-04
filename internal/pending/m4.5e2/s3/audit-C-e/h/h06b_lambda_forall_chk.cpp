// audit C-e: the lambda form cerastes::forall in the callee, check (C++)
#include <cerastes.h>
[[cerastes::pure]] int mn(const int *a, int n) [[cerastes::requires(cerastes::reads_range(a, n) && 1 <= n && cerastes::forall([](int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }, a, n))]] { return a[0]; }
int f() { int a[4] = {9, 1, 2, 3}; CERASTES_CHECK(mn(a + 1, 2) >= 0); return a[0]; }

#include <cerastes.h>
int f(int n) CERASTES_REQUIRES(n == 3) CERASTES_ENSURES(r, r == 3) { int i = 0; CERASTES_INVARIANT(i >= 0 && i <= 3 && n == 3) CERASTES_DECREASES(10 - i) while (i < 10) { if (i == n) { goto out; } i = i + 1; } out: return i; }

#include <cerastes.h>
#include <stdlib.h>
struct point { int x; int y; };
CERASTES_PURE int first(const int *a, int n) CERASTES_REQUIRES(1 <= n && cerastes_reads_range(a, n)) { return a[0]; }
CERASTES_PURE int sum_to(const int *a, int n) CERASTES_REQUIRES(0 <= n && n <= 9 && cerastes_reads_range(a, n)) CERASTES_DECREASES(n) { return n == 0 ? 0 : 1 + sum_to(a, n - 1); }
void f(CERASTES_MUST_INIT int m[][3]) CERASTES_REQUIRES(cerastes_owns_range(m, 1)) CERASTES_ENSURES(cerastes_owns_range(m, 1)) { m[0][0] = 1; m[0][1] = 1; m[0][2] = 1; }

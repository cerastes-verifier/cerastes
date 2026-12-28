#include <cerastes.h>
#include <stddef.h>
struct pos { int x; int y; };
struct stack { int items[4]; int top; };
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE bool positive(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] > 0; }
int limit[4];
CERASTES_PURE bool ge_first(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= a[0]; }
CERASTES_PURE int least(const int *a, int n)
    CERASTES_REQUIRES(0 < n && cerastes_reads_range(a, n) && cerastes_forall(ge_first, a, n))
{ return a[0]; }
int f(const int *a) CERASTES_REQUIRES(cerastes_reads_range(a, 2) && a[0] == 0 && a[1] == 1) CERASTES_ENSURES(r, cerastes_reads_range(a, 2) && r == 0)
{ CERASTES_CHECK(least(a, 2) == 0); return 0; }

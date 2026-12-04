// audit C-e: an element address of an array member (check); L6
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mn(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return a[0]; }
struct S { int x; int a[3]; };
int f(void) { struct S s = {9, {1, 2, 3}}; CERASTES_CHECK(mn(&s.a[1], 2) == 2); return s.x; }

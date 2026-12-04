// audit C-d item 1 (X1); expected: V?
#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE bool nz(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || (b != NULL && a[i] >= 0); }
CERASTES_PURE int pz(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nz, a, b, n)) { return a[0]; }
int f(void) { int a[4] = {500, 1, 2, 3}; CERASTES_CHECK(pz(a + 1, a + 1, 3) == 1); return a[0]; }
int g(void) { int a[4] = {500, 1, 2, 3}; CERASTES_CHECK(pz(a + 1, a + 4, 3) == 1); return a[0]; }

// audit C-f z11_memfree_h_offset: gz(a, b + 1, 3): g has no quantified clause; its requires applies hz (memory-free, with one) to its unnamed u; expected F L7 only if accepted
#include <cerastes.h>
CERASTES_PURE bool pz(int i, const int *u, int n) { return !(0 <= i && i < n) || u != 0 || i >= 0; }
CERASTES_PURE int hz(const int *u, int n) CERASTES_REQUIRES(1 <= n && cerastes_forall(pz, u, n)) { return n; }
CERASTES_PURE int gz(const int *a, const int *u, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && hz(u, n) >= 1) { return u == a ? a[0] : -1; }
int ok(void) { int a[3] = {5, 6, 7}; int b[4] = {1, 2, 3, 4}; CERASTES_CHECK(gz(a, b + 1, 3) == -1); return a[0] + b[0]; }
int bad(void) { int a[3] = {5, 6, 7}; int b[4] = {1, 2, 3, 4}; CERASTES_CHECK(gz(a, b + 1, 3) == 5); /*W L7*/ return a[0] + b[0]; }

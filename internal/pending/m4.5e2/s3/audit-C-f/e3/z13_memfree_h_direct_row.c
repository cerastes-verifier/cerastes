// audit C-f z13_memfree_h_direct_row: hz(m[1], 3) directly: u is NAMED by the clause: rejected
#include <cerastes.h>
CERASTES_PURE bool pz(int i, const int *u, int n) { return !(0 <= i && i < n) || u != 0 || i >= 0; }
CERASTES_PURE int hz(const int *u, int n) CERASTES_REQUIRES(1 <= n && cerastes_forall(pz, u, n)) { return n; }
int ok(void) { int m[2][3] = {{1, 2, 3}, {4, 5, 6}}; CERASTES_CHECK(hz(m[1], 3) == 3); return m[0][0]; }

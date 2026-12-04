// audit C-f h07_cond_amp: check: k ? &b[1] : &b[0] (element addresses inside a conditional)
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mu(const int *a, const int *u, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return u == a ? a[0] : -1; }
int ok(int k) CERASTES_REQUIRES(0 <= k && k < 2) { int a[4] = {9, 1, 2, 3}; int b[3] = {1, 2, 3}; CERASTES_CHECK(mu(a, (k ? &b[1] : &b[0]), 3) == -1); return a[0] + b[0]; }
int bad(int k) CERASTES_REQUIRES(0 <= k && k < 2) { int a[4] = {9, 1, 2, 3}; int b[3] = {1, 2, 3}; CERASTES_CHECK(mu(a, (k ? &b[1] : &b[0]), 3) == 9); return a[0] + b[0]; }

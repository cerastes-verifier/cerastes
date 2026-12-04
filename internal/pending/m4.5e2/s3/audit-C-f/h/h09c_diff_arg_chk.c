// audit C-e: a pointer difference as the integer argument (check); expected F L6 only (or an older refusal)
#include <cerastes.h>
CERASTES_PURE bool gek(int i, const int *a, int k, int n) { return !(0 <= i && i < n) || a[i] >= k; }
CERASTES_PURE int mk(const int *a, int k, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(gek, a, k, n)) { return a[0]; }
int ok(void) { int a[4] = {9, 1, 2, 3}; CERASTES_CHECK(mk(a, (int)(&a[1] - a), 4) == 9); return a[0]; }
int bad(void) { int a[4] = {9, 1, 2, 3}; CERASTES_CHECK(mk(a, (int)(&a[2] - a), 4) == 9); /*W L6*/ return a[0]; }

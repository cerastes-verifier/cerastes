// audit C-e: an integer argument that holds an offset pointer (check); expected F L6 only (or an older refusal)
#include <cerastes.h>
CERASTES_PURE bool gek(int i, const int *a, int k, int n) { return !(0 <= i && i < n) || a[i] >= k; }
CERASTES_PURE int mk(const int *a, int k, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(gek, a, k, n)) { return a[0]; }
int ok(void) { int a[4] = {9, 1, 2, 3}; CERASTES_CHECK(mk(a, (a + 1 == a) ? 5 : 1, 4) == 9); return a[0]; }
int bad(void) { int a[4] = {9, 1, 2, 3}; CERASTES_CHECK(mk(a, (a + 1 != a) ? 5 : 1, 4) == 9); /*W L6: 1 >= 5 is false*/ return a[0]; }

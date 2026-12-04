// audit C-f s02_struct_array: v (an array of structures)
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
struct P { int x; int y; };
CERASTES_PURE int ms(const int *a, const struct P *u, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return u != 0 ? a[0] : -1; }
int ok(void)  { int a[4] = {9, 1, 2, 3}; struct P v[2] = {{1, 2}, {3, 4}}; CERASTES_CHECK(ms(a, v, 3) == 9); return a[0] + v[0].x; }
int bad(void)  { int a[4] = {9, 1, 2, 3}; struct P v[2] = {{1, 2}, {3, 4}}; CERASTES_CHECK(ms(a, v, 3) == -1); /*W L7*/ return a[0] + v[0].x; }

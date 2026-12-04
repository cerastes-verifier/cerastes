// audit C-f s01_amp_struct: &s
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
struct P { int x; int y; };
CERASTES_PURE int ms(const int *a, const struct P *u, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return u != 0 ? a[0] : -1; }
int ok(void)  { int a[4] = {9, 1, 2, 3}; struct P s = {1, 2}; CERASTES_CHECK(ms(a, &s, 3) == 9); return a[0] + s.x; }
int bad(void)  { int a[4] = {9, 1, 2, 3}; struct P s = {1, 2}; CERASTES_CHECK(ms(a, &s, 3) == -1); /*W L7*/ return a[0] + s.x; }

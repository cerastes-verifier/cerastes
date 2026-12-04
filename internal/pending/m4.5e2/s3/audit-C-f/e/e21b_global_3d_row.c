// audit C-f e21b: gc[1][0] of a three-dimensional global in main; V
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mu(const int *a, const int *u, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return u == a ? a[0] : -1; }
static int gc[2][2][2] = {{{1, 2}, {3, 4}}, {{5, 6}, {7, 8}}};
int main(void) { int a[4] = {9, 1, 2, 3}; CERASTES_CHECK(mu(a, gc[1][0], 3) == -1); return 0; }

// audit C-e dating: a row of a global matrix for the unnamed pointer parameter (check of main); L6
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mu(const int *a, const int *u, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return u == a ? a[0] : -1; }
static int gm[2][3] = {{1, 2, 3}, {4, 5, 6}};
int main(void) { int a[4] = {9, 1, 2, 3}; CERASTES_CHECK(mu(a, gm[1], 3) == -1); return 0; }

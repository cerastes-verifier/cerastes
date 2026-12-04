// audit C-f j01_global_struct_row: gs.m[1] of a global structure in main
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mu(const int *a, const int *u, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return u == a ? a[0] : -1; }
struct T { int x; int m[2][3]; };
static struct T gs = {7, {{1, 2, 3}, {4, 5, 6}}};
int main(void) { int a[4] = {9, 1, 2, 3}; CERASTES_CHECK(mu(a, gs.m[1], 3) == -1); return 0; }

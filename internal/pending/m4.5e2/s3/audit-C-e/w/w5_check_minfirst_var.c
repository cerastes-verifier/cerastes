// audit C-e: the check workaround (a pointer variable set to a + 1) for a callee whose clause has a read the bound variable does not index: N1's form, with the variable
#include <cerastes.h>
CERASTES_PURE bool ge_first(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= a[0]; }
CERASTES_PURE int minfirst(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(ge_first, a, n)) { return a[0]; }
int f(void) { int a[4] = {9, 1, 2, 3}; const int *q = a + 1; CERASTES_CHECK(minfirst(q, 3) == 1); return a[0]; }

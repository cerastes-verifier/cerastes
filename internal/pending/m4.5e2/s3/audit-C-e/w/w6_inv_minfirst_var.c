// audit C-e: the invariant workaround for the same callee; expected: V then F L6
#include <cerastes.h>
CERASTES_PURE bool ge_first(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= a[0]; }
CERASTES_PURE int minfirst(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(ge_first, a, n)) { return a[0]; }
int ok(void) { int a[4] = {9, 1, 2, 3}; const int *q = a + 1; int i = 0; CERASTES_INVARIANT(0 <= i && i <= 3 && minfirst(q, 3) == 1) CERASTES_DECREASES(3 - i) while (i < 3) { i++; } return a[0]; }
int bad(void) { int a[4] = {9, 1, 2, 3}; const int *q = a + 1; int i = 0; CERASTES_INVARIANT(0 <= i && i <= 3 && minfirst(q, 3) == 9) CERASTES_DECREASES(3 - i) while (i < 3) { i++; } return a[0]; }

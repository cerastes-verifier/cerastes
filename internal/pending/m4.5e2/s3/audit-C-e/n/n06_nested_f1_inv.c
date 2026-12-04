// audit C-e: the nested route with F1 clause in a loop invariant; expected: V
#include <cerastes.h>
CERASTES_PURE bool taut_idx(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a[i] >= b[a == b] || a[i] < b[a == b]; }
CERASTES_PURE int hh(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, 2) && 1 <= n && cerastes_forall(taut_idx, a, b, n)) { return a[0]; }
CERASTES_PURE int gg(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, 2) && 1 <= n) { return hh(a, b, n); }
int ok(void) { int a[4] = {9, 5, 6, 7}; int b[2] = {5, 5}; int i = 0; CERASTES_INVARIANT(0 <= i && i <= 3 && gg(a + 1, b, 3) == 5) CERASTES_DECREASES(3 - i) while (i < 3) { i++; } return a[0] + b[0]; }

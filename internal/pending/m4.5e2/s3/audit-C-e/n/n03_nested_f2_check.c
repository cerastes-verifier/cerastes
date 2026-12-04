// audit C-e: g without a quantified clause applies h with one (F2 clause, a tautology) in its body; g at an offset in a check; expected: F L7 only
#include <cerastes.h>
CERASTES_PURE bool taut_b0(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a[i] >= b[0] || a[i] < b[0]; }
CERASTES_PURE int hh(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, n) && 1 <= n && cerastes_forall(taut_b0, a, b, n)) { return a[0]; }
CERASTES_PURE int gg(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, n) && 1 <= n) { return hh(a, b, n); }
int ok(void) { int a[4] = {9, 5, 6, 7}; int b[3] = {5, 0, 0}; CERASTES_CHECK(gg(a + 1, b, 3) == 5); return a[0] + b[0]; }
int bad(void) { int a[4] = {9, 5, 6, 7}; int b[3] = {5, 0, 0}; CERASTES_CHECK(gg(a + 1, b, 3) == 9); /*W L7*/ return a[0] + b[0]; }

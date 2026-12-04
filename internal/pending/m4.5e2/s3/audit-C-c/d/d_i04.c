// audit C-c A.5: a form that must be refused at its C line (R-marked), or whose verdict is recorded (?-marked); line 14 is the probe
#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
enum E { QM = -1, QP = 1 };
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE bool ge_first(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= a[0]; }
CERASTES_PURE bool ge_star(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= *a; }
CERASTES_PURE bool nn_val(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a == b || a[i] >= 0; }
CERASTES_PURE bool xnonneg(int i, const struct P *a, int n) { return !(0 <= i && i < n) || a[i].x >= 0; }
CERASTES_PURE int first(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n) { return a[0]; }
CERASTES_PURE int pick(const int *a, int i) { return i; }
// probe:
int c(void) { int a[4] = {1, 2, 3, 4}; int *q = a; int k = 1; int x = 5; int i = 0; CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_forall(ge_first, a + 1, 2)) /*R*/
  CERASTES_DECREASES(3 - i) while (i < 3) { i++; } return a[0] + x + k + (q == a); }

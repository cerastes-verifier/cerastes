#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE bool below4(int i, const int *ix, int n) { return !(0 <= i && i < n) || (0 <= ix[i] && ix[i] < 4); }
void f(int c) {
  int ix[2] = {0, 1};
  int b[4] = {0, 0, 0, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && (c > 0 || cerastes_forall(below4, ix, 2)) && (c > 0 || b[ix[0]] == 0))
  CERASTES_DECREASES(2 - i)
  while (i < 2) { ix[i] = 0; i = i + 1; }
}

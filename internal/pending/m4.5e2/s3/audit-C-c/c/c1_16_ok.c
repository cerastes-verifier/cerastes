// audit C-c A.4: question 510: a global or `static` array plus a constant as the argument, in a check or an invariant. W-marked lines must fail
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE bool le2(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a[i] <= b[i]; }
CERASTES_PURE int first(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n) { return a[0]; }
CERASTES_PURE int lastof(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n) { return a[n - 1]; }
static int g[4] = {-1, 2, 3, 4};
int h[4] = {1, 2, 3, -4};
int s2[4] = {9, 1, 3, 2};
int main(void)
{
  static int sl[4] = {-1, 2, 3, 4}; CERASTES_CHECK(cerastes_forall(nonneg, sl + 1, 3)); CERASTES_CHECK(first(sl + 1, 3) == 2); CERASTES_CHECK(lastof(&sl[2], 2) == 4);
  return g[0] + 1;
}

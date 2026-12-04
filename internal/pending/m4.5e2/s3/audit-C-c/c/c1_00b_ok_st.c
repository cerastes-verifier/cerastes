// audit C-c A.4: question 510: a global or `static` array plus a constant as the argument, in a check or an invariant. W-marked lines must fail
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE bool le2(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a[i] <= b[i]; }
CERASTES_PURE int first(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n) { return a[0]; }
CERASTES_PURE int lastof(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n) { return a[n - 1]; }
static int g[4] = {-1, 2, 3, 4};
static int h[4] = {1, 2, 3, -4};
static int s2[4] = {9, 1, 3, 2};
int main(void)
{
  CERASTES_CHECK(cerastes_forall(nonneg, g + 1, 3));
  CERASTES_CHECK(cerastes_forall(nonneg, &g[1], 3));
  CERASTES_CHECK(first(g + 1, 3) == 2);
  CERASTES_CHECK(lastof(&g[1], 3) == 4);
  CERASTES_CHECK(first(g + 3, 1) == 4);
  CERASTES_CHECK(cerastes_forall(nonneg, h, 3));
  CERASTES_CHECK(cerastes_forall(nonneg, h + 1, 2));
  CERASTES_CHECK(cerastes_forall(le2, g, g + 1, 3));
  CERASTES_CHECK(cerastes_forall(le2, s2 + 1, s2 + 2, 1));
  return g[0] + 1;
}

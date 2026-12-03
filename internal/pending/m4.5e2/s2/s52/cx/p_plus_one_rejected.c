// expect: rejected cerastes-unsupported_expression @ L12
// mode: c23, c++20
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool le_at(int i, const int *a, const int *b, int n)
{
  return !(0 <= i && i < n) || a[i] <= b[i];
}

int use(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 1 && cerastes_forall(le_at, p, p + 1, n - 1))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == 0)
{
  (void)n;
  return 0;
}

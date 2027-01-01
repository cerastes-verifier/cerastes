// H30 vacuity probe (gen.py): tt
#include <cerastes.h>
#include <stdlib.h>
int f(int *p, int *q, int n)
    CERASTES_REQUIRES(0 < n && n <= 8 && cerastes_owns_range(p, n) && p <= q && q - p == n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  CERASTES_CHECK(1 == 1);
  int s = 0;
  if (p < q) {
    s = (p[0] > 0);
  }
  return s + (q - p == n);
}
int main(void)
{
  int a[4] = {1, 2, 3, 4};
  int r = f(a, a + 4, 4);
  int r2 = f(a + 1, a + 3, 2);
  r = (r > 0) + (r2 > 0);
  CERASTES_CHECK(1 == 1);
  return r > 100;
}

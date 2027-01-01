#include <cerastes.h>

int fill(int *a, int n)
    CERASTES_REQUIRES(1 <= n && n <= 100 && cerastes_owns_range(a, n))
    CERASTES_ENSURES(cerastes_owns_range(a, n))
{
  int *p = a;
  int k = 0;
  CERASTES_INVARIANT(0 <= k && k <= n + 1 && p == a + k)
  CERASTES_DECREASES(n + 1 - k)
  while (k < n) {
    *p = 0;
    p = p + 2;
    k = k + 2;
  }
  return 0;
}

int main(void)
{
  int v[3] = {1, 2, 3};
  return fill(v, 3);
}

#include <cerastes.h>

int sum(int *a, int n)
    CERASTES_REQUIRES(1 <= n && n <= 100 && cerastes_owns_range(a, n))
    CERASTES_ENSURES(cerastes_owns_range(a, n))
{
  int *p = a + n;
  int k = n;
  CERASTES_INVARIANT(0 <= k && k <= n && p == a + k)
  CERASTES_DECREASES(k)
  while (k > 0) {
    p = p - 1;
    *p = 0;
    k = k - 1;
  }
  return 0;
}

int main(void)
{
  int v[3] = {1, 2, 3};
  return sum(v, 3);
}

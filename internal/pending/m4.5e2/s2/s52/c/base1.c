#include <cerastes.h>

int get(int *p, int n, int i)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= i && i < n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == p[i])
{
  (void)n;
  return p[i];
}

int caller(void)
    CERASTES_ENSURES(r, r == 3)
{
  int a[4] = {1, 2, 3, 4};
  int x = get(&a[1], 3, 1);
  return x;
}

int loop(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n >= 0)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n) CERASTES_DECREASES(n - i) while (i < n) {
    p[i] = 0;
    i++;
  }
  return 0;
}

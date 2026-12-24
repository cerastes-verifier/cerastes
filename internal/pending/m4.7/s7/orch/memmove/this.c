#include <cerastes.h>

int memmove(int x)
    CERASTES_ENSURES(r, r == x)
{
  return x;
}

static void shift(int *a, int n)
    CERASTES_REQUIRES(1 <= n && n <= 64 && cerastes_owns_range(a, n + 1) && a[1] == 1)
    CERASTES_ENSURES(cerastes_owns_range(a, n + 1) && a[0] == 1)
{
  int k = 0;
  CERASTES_INVARIANT(0 <= k && k <= n && (k != 0 || a[1] == 1) && (k == 0 || a[0] == 1))
  CERASTES_DECREASES(n - k)
  for (; k < n; ++k) {
    a[k] = a[k + 1];
  }
}

int main(void)
{
  int a[65] = {0};
  a[1] = 1;
  shift(a, 64);
  CERASTES_CHECK(a[0] == 1);
  return a[0] == 1 ? 0 : 1;
}

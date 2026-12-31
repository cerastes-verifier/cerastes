#include <cerastes.h>
void zero(int *a, int n) CERASTES_REQUIRES(0 <= n && n <= 100 && cerastes_owns_range(a, n)) CERASTES_ENSURES(cerastes_owns_range(a, n))
{
  int *q = a;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && a <= q && q <= a + n && q - a == i)
  CERASTES_DECREASES(n - i)
  while (i < n) { *q = 0; q++; i = i + 1; }
}
void zero2(int *a, int n) CERASTES_REQUIRES(0 <= n && n <= 100 && cerastes_owns_range(a, n)) CERASTES_ENSURES(cerastes_owns_range(a, n))
{
  int *q = a;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && a <= q && q <= a + n)
  CERASTES_DECREASES(n - i)
  while (i < n && q != a + n) { *q = 0; q++; i = i + 1; }
}

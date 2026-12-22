#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
void fill(int *a, int n)
    CERASTES_REQUIRES(0 <= n && cerastes_owns_range(a, n))
    CERASTES_ENSURES(cerastes_owns_range(a, n));
int f(int n)
    CERASTES_REQUIRES(2 <= n && n <= 100)
    CERASTES_ENSURES(res, res == 0 || res == -1)
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) { return -1; }
  int k = 0;
  CERASTES_INVARIANT(0 <= k && k <= n)
  CERASTES_DECREASES(n - k)
  while (k < n) { p[k] = 1; k++; }
  int *r = &p[1];
  int x = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    fill(p, n);
    x = *r;
    i++;
  }
  CERASTES_CHECK(x == 0 || x == 1);
  free(p);
  return 0;
}

int g(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0)
{
  int *p = (int *)malloc(n * sizeof(int));
  free(p);
  return 0;
}

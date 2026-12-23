#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int *get(void)
    CERASTES_ENSURES(q, cerastes_owns(*q));
void put(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p));
int f(int n)
    CERASTES_REQUIRES(2 <= n && n <= 100)
    CERASTES_ENSURES(res, res == 0)
{
  int *r = get();
  *r = 0;
  int i;
  CERASTES_INVARIANT(0 <= i && i <= n && 0 <= *r && *r <= i)
  CERASTES_DECREASES(n - i)
  for (i = 0; i < n; i++) {
    *r = *r + 1;
  }
  int k = 0;
  CERASTES_INVARIANT(0 <= k && k <= 3)
  CERASTES_DECREASES(3 - k)
  do {
    *r = k;
    k++;
  } while (k < 3);
  put(r);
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

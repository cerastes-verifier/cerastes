#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int f(int *a, int *q, int n)
    CERASTES_REQUIRES(2 <= n && n <= 100 && cerastes_owns_range(a, n) && cerastes_owns(*q))
    CERASTES_ENSURES(res, cerastes_owns_range(a, n) && cerastes_owns(*q))
{
  int arr[2];
  arr[0] = 0; arr[1] = 0;
  int *r = q;
  int *t = &arr[1];
  int *u = &a[1];
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *r = 9;
    *t = 9;
    *u = 9;
    a[0] = 1;
    arr[0] = 1;
    i++;
  }
  CERASTES_CHECK(n < 2);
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

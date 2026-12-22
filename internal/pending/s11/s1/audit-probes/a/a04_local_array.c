#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int f(int n)
    CERASTES_REQUIRES(2 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0)
{
  int arr[4];
  arr[0] = 1; arr[1] = 1; arr[2] = 1; arr[3] = 1;
  int *r = &arr[1];
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *r = 9;
    arr[0] = i;
    i++;
  }
  CERASTES_CHECK(arr[1] == 1);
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

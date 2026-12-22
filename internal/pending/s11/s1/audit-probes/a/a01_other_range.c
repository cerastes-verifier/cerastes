#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int f(int n, int c)
    CERASTES_REQUIRES(2 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0 || r == -1)
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) { return -1; }
  int *q = (int *)malloc(n * sizeof(int));
  if (q == NULL) { free(p); return -1; }
  p[1] = 1; q[1] = 1;
  int *r = &q[1];
  if (c != 0) { r = &p[1]; }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *r = 9;
    p[0] = i;
    q[0] = i;
    i++;
  }
  CERASTES_CHECK(p[1] == 1 && q[1] == 1);
  free(q);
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

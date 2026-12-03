#include <cerastes.h>
#include <stdlib.h>
int f(void)
{
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return 0;
  }
  *p = 1;
  int *q = p;
  int n = 0;
  CERASTES_INVARIANT(0 <= n && n <= 2)
  CERASTES_DECREASES(2 - n)
  while (n < 2) {
    q = q + 1;
    n = n + 1;
  }
  free(p);
  return n;
}

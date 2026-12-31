#include <cerastes.h>
#include <stdlib.h>
int f(void) CERASTES_ENSURES(r, r == 5 || r == -1)
{
  int n = 4;
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) { return -1; }
  p[0] = 5;
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < 4) { p[i] = 7; i = i + 1; }
  int x = p[0];
  free(p);
  return x;
}

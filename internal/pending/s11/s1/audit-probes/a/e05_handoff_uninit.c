#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int f(void)
    CERASTES_ENSURES(res, res == 0 || res == 1)
{
  int *w = (int *)malloc(sizeof(int));
  if (w == NULL) { return 1; }
  CERASTES_OWNING int *v = NULL;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && (i < 3 || v != NULL))
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    if (i == 2 && v == NULL) { v = w; }
    i += 1;
  }
  int y = *v;
  free(v);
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

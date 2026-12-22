#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int f(int n)
    CERASTES_REQUIRES(2 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0 || r == -1)
{
  CERASTES_OWNING int *v = (int *)malloc(sizeof(int));
  if (v == NULL) { return -1; }
  *v = 1;
  int *r = v;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && v != NULL)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *r = 9;
    if (*v == 100) { abort(); }
    i++;
  }
  CERASTES_CHECK(*v == 1);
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

#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct s { int a[4]; };
int f(struct s *x, int n)
    CERASTES_REQUIRES(1 <= n && n <= 100 && (x == NULL || cerastes_owns(x->a)))
    CERASTES_ENSURES(r, (x == NULL || cerastes_owns(x->a)))
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return -1;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i] = 1;
    if (x != NULL) {
      x->a[0] = 2;
    }
    i++;
  }
  free(p);
  return 0;
}

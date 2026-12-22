#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct s { int a[4]; };
struct s gs;
int f(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100 && cerastes_owns(gs.a))
    CERASTES_ENSURES(r, cerastes_owns(gs.a))
{
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return -1;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *p = 1;
    i++;
  }
  free(p);
  return 0;
}

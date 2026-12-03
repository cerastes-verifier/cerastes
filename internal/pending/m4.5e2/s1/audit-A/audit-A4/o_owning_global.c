#include <cerastes.h>
#include <stdlib.h>
CERASTES_OWNING int *g;
void f(void)
    CERASTES_REQUIRES(cerastes_owns(g) && g == NULL)
    CERASTES_ENSURES(cerastes_owns(g))
{
  int *q = (int *)malloc(sizeof(int));
  if (q == NULL) {
    return;
  }
  g = q + 1;
  free(q);
}

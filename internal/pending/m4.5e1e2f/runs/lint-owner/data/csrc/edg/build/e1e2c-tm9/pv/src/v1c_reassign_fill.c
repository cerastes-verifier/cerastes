#include <cerastes.h>
#include <stdlib.h>
struct S { int a[4]; int n; };
CERASTES_OWNING struct S *g = NULL;
void f(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    free(g);
    g = (struct S *)calloc(1, sizeof(struct S));
    i += 1;
  }
  if (g == NULL) { return; }
  g->n = 0;
  g->a[0] = 0; g->a[1] = 0; g->a[2] = 0; g->a[3] = 0;
}

// audit B2 probe mg_d2_ok2.c: twin of mg_d2.c (contents initialized), freeing through the alias first (correct)
#include <cerastes.h>
#include <stdlib.h>
#include <stddef.h>

CERASTES_OWNING static int *g = NULL;

int main(void)
{
  int **pp = &g;
  int a[3] = {0, 0, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && (*pp == NULL || cerastes_owns_block(*pp)))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    free(*pp);
    *pp = (int *)malloc(sizeof(int));
    if (*pp != NULL) {
      **pp = 1;
    }
    a[i] = i;
    i += 1;
  }
  return 0;
}

// audit B2 clean probe mn_null_ok.c: main, owning global g: twin: free(g) by name, then NULL through the alias (correct)
#include <cerastes.h>
#include <stdlib.h>
#include <stddef.h>

CERASTES_OWNING static int *g = NULL;

int main(void)
{
  g = (int *)malloc(sizeof(int));
  if (g == NULL) {
    return 1;
  }
  *g = 1;
  int **pp = &g;
  int a[3] = {0, 0, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (g != NULL) {
      a[i] = i;
    }
    free(g);
    *pp = NULL;
    i += 1;
  }
  return 0;
}

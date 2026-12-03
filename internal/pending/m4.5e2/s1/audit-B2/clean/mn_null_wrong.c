// audit B2 clean probe mn_null_wrong.c: main, owning global g: the loop names g and stores NULL through the alias with no free and no allocating call (the block is lost)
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
    *pp = NULL;
    i += 1;
  }
  return 0;
}

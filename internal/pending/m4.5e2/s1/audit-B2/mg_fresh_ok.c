// audit B2 probe mg_fresh_ok.c: main; free through the alias, then fresh malloc through the alias each iteration (correct)
#include <cerastes.h>
#include <stdlib.h>
#include <stddef.h>

CERASTES_OWNING static int *g = NULL;

int main(void)
{
  int **pp = &g;
  int a[3] = {0, 0, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    free(*pp);
    *pp = (int *)malloc(sizeof(int));
    a[i] = i;
    i += 1;
  }
  return 0;
}

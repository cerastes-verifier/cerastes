// audit B2 probe mg_b.c: main; the loop names g; the interior value is made in the body through the alias; main ends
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
  int **pp = &g;
  int a[3] = {0, 0, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (g != NULL && i == 0) {
      (*pp)++;
    }
    a[i] = i;
    i += 1;
  }
  return 0;
}

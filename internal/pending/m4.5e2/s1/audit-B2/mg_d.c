// audit B2 probe mg_d.c: main; a written invariant on *pp (the alias), not naming g; interior made in the body, then break; main ends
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
  CERASTES_INVARIANT(0 <= i && i <= 3 && (*pp == NULL || cerastes_owns_block(*pp)))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    a[i] = i;
    if (i == 1 && *pp != NULL) {
      (*pp)++;
      break;
    }
    i += 1;
  }
  return 0;
}

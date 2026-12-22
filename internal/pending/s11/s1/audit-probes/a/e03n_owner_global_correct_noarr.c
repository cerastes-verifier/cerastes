#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
CERASTES_OWNING static int *gv = NULL;
int main(void)
{
  free(gv);
  gv = (int *)malloc(sizeof(int));
  if (gv == NULL) { return 1; }
  *gv = 1;
  int *r = gv;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && gv != NULL)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    *r = 9;
    if (*gv == 100) { abort(); }
    i++;
  }
  return 0;
}

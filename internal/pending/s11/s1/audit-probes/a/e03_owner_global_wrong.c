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
  CERASTES_CHECK(*gv == 1);
  return 0;
}

int g(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0)
{
  int *p = (int *)malloc(n * sizeof(int));
  free(p);
  return 0;
}

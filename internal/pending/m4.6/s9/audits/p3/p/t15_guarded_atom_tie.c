#include <cerastes.h>
#include <stddef.h>

void g2(char **pp, char *q, int c, int *z)
    CERASTES_REQUIRES(cerastes_owns(*pp) && cerastes_owns(*z))
    CERASTES_ENSURES(cerastes_owns(*pp) && (*pp == cerastes_old(*pp) || cerastes_owns(*z)) && *pp == q);
int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  int zz = 0; char *p = &x[1]; g2(&p, &y[0], 1, &zz);
  return 1;
}

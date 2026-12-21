#include <cerastes.h>
#include <stddef.h>

void g2(char *a, char *b, int *z)
    CERASTES_REQUIRES(cerastes_owns(*z))
    CERASTES_ENSURES(!(a != b) || cerastes_owns(*z));
int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  int zz = 0; g2(&x[1], &y[0], &zz);
  return 1;
}

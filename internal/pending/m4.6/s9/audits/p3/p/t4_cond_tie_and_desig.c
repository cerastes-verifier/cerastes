#include <cerastes.h>
#include <stddef.h>

void g2(char **pp, char *q, int c)
    CERASTES_REQUIRES(cerastes_owns(*pp))
    CERASTES_ENSURES(cerastes_owns(*pp) && (c ? *pp == cerastes_old(*pp) : cerastes_old(*pp) == *pp) && *pp == q);
int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  char *p = &x[1]; g2(&p, &y[0], 1);
  return 1;
}

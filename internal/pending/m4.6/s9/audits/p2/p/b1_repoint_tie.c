#include <cerastes.h>
#include <stddef.h>
void f4(char ***ppp, char **pp, char *q)
    CERASTES_REQUIRES(cerastes_owns(*ppp) && cerastes_owns(**ppp) && cerastes_owns(*pp))
    CERASTES_ENSURES(cerastes_owns(*ppp) && cerastes_owns(*pp) && *ppp == pp && *pp == cerastes_old(*pp) && **ppp == q);

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  char *p = &x[1];
  char *c1 = NULL;
  char **p1 = &c1;
  f4(&p1, &p, &y[0]);
  return 1;
}

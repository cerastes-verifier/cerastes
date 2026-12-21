#include <cerastes.h>
#include <stddef.h>
char *c1;
void f3(char ***ppp, char **pp, char *a, char *b)
    CERASTES_REQUIRES(cerastes_owns(*ppp) && cerastes_owns(**ppp) && cerastes_owns(*pp))
    CERASTES_ENSURES(cerastes_owns(*ppp) && cerastes_owns(*pp) && *ppp == pp && **ppp == a && *pp == b);

int f(void)
    CERASTES_REQUIRES(cerastes_owns(c1))
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  char *p = NULL;
  char **p1 = &c1;
  f3(&p1, &p, &x[1], &y[0]);
  return 1;
}

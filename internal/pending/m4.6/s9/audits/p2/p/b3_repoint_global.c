#include <cerastes.h>
#include <stddef.h>
char *g;
void f6(char ***ppp, char *q)
    CERASTES_REQUIRES(cerastes_owns(g) && cerastes_owns(*ppp) && cerastes_owns(**ppp))
    CERASTES_ENSURES(cerastes_owns(g) && cerastes_owns(*ppp) && *ppp == &g && g == cerastes_old(g) && **ppp == q);

int f(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(r, cerastes_owns(g) && r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  char *c1 = NULL;
  char **p1 = &c1;
  g = &x[1];
  f6(&p1, &y[0]);
  g = NULL;
  return 1;
}

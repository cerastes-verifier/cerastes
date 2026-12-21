#include <cerastes.h>
#include <stddef.h>
char *g;
char *g2(char **pp, char *a)
    CERASTES_REQUIRES(cerastes_owns(g) && pp == &g)
    CERASTES_ENSURES(r, cerastes_owns(g) && g == a && r == *pp);
int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  g2(&g, &x[1]);
  return 1;
}

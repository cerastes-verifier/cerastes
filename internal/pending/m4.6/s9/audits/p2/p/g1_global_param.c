#include <cerastes.h>
#include <stddef.h>
char *g;
void tie(char **pp, char *q)
    CERASTES_REQUIRES(cerastes_owns(g) && pp == &g)
    CERASTES_ENSURES(cerastes_owns(g) && g == cerastes_old(g) && *pp == q);

int f(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(r, cerastes_owns(g) && r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  g = &x[1];
  tie(&g, &y[0]);
  g = NULL;
  return 1;
}

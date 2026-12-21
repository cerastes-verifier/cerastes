#include <cerastes.h>
#include <stddef.h>
char *g;
void g2(char **pp, char *a, char *b)
    CERASTES_REQUIRES(cerastes_owns(*pp) && cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(*pp) && cerastes_owns(g) && *pp == a && g == b);
int f(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(r, cerastes_owns(g) && r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  g2(&g, &x[1], &y[0]);
  return 1;
}

#include <cerastes.h>
#include <stddef.h>
void g2(char **pp, char **pp2, char **qq2, char *a, char *b)
    CERASTES_REQUIRES(cerastes_owns(*pp) && cerastes_owns(*pp2) && qq2 == pp2)
    CERASTES_ENSURES(cerastes_owns(*pp) && cerastes_owns(*pp2) && *pp2 == cerastes_old(*pp2) && *pp == *qq2 && *pp == cerastes_old(*qq2));
int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  char *p = NULL;
  char *p2 = NULL;
  g2(&p, &p2, &p2, &x[1], &y[0]);
  return 1;
}

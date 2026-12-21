#include <cerastes.h>
#include <stddef.h>
void g2(char **pp, char **qq, char *a)
    CERASTES_REQUIRES(cerastes_owns(*pp) && qq == pp)
    CERASTES_ENSURES(cerastes_owns(*pp) && !(*qq != a) && *pp == cerastes_old(*pp));
int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  char *p = &x[1];
  g2(&p, &p, &y[0]);
  return 1;
}

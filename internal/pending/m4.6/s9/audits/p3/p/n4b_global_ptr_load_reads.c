#include <cerastes.h>
#include <stddef.h>
char **gp;
void g2(char **pp, char *a, char *b)
    CERASTES_REQUIRES(cerastes_owns(*pp) && cerastes_reads(gp) && gp == pp)
    CERASTES_ENSURES(cerastes_owns(*pp) && cerastes_reads(gp) && *pp == a && *gp == b);
int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  char *p = NULL; gp = &p; g2(&p, &x[1], &y[0]);
  return 1;
}

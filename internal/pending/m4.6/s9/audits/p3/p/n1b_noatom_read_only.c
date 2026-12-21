#include <cerastes.h>
#include <stddef.h>

char *g2(char **qq)
    CERASTES_REQUIRES(qq != NULL)
    CERASTES_ENSURES(r, r == *qq);
int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  char *p = NULL; char *t = g2(&p);
  return 1;
}

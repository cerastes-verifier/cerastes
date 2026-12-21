#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

void tie(char **pp, char **qq, char *q)
    CERASTES_REQUIRES(cerastes_owns(*pp))
    CERASTES_ENSURES(cerastes_owns(*pp) && *qq == cerastes_old(*qq) && *pp == q);

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  char *p = &x[1];
  tie(&p, &p, &y[0]);
  return 1;
}

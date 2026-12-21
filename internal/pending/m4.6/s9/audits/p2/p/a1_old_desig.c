#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>

void chk(char **pp, char *q)
    CERASTES_REQUIRES(cerastes_owns(*pp))
    CERASTES_ENSURES(cerastes_owns(*pp) && cerastes_old_value(*pp == q));

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  char *p = &x[1];
  chk(&p, &y[0]);
  return 1;
}

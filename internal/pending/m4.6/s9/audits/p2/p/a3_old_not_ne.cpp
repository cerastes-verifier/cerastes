#include <cerastes.h>
void chk(char **pp, char *q)
    CERASTES_REQUIRES(cerastes::owns(*pp))
    CERASTES_ENSURES(cerastes::owns(*pp) && !cerastes::old(*pp != q));

int f()
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  char *p = &x[1];
  chk(&p, &y[0]);
  return 1;
}

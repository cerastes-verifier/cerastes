#include <cerastes.h>
#include <stddef.h>
char *idf(char *p)
    CERASTES_ENSURES(r, NULL <= r);
int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char *t = idf(&x[0]);
  return 1;
}

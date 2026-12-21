#include <cerastes.h>
#include <stddef.h>
int use(char *p)
    CERASTES_REQUIRES(!(NULL < p))
    CERASTES_ENSURES(r, r == 0);
int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  return use(&x[0]);
}

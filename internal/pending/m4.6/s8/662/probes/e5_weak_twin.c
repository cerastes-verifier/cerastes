// probe e5 twin: distinct objects: nothing follows, r == 1 is not proved
#include <cerastes.h>

int w(char *a, char *b)
    CERASTES_ENSURES(r, r == 1 || a != b);

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  char x[1] = {0};
  char y[1] = {0};
  return w(&x[0], &y[0]);
}

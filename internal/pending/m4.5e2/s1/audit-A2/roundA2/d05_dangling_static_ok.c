#include <cerastes.h>
static int s[3] = {1, 2, 3};
int *g(void)
    CERASTES_REQUIRES(cerastes_owns(s))
    CERASTES_ENSURES(r, cerastes_owns(s) && r == &s[1])
{
  int *e = s + 3;
  return e - 2;
}

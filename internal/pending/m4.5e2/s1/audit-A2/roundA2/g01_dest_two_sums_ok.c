#include <cerastes.h>
struct Q { int a[2]; int k; };
int f(void)
    CERASTES_ENSURES(r, r == 5)
{
  struct Q v[2] = {{{1, 2}, 3}, {{4, 5}, 6}};
  *((v + 0) + 1) = v[1];
  return v[1].a[1];
}

#include <cerastes.h>
struct Q { int a[2]; int k; };
int f(void)
    CERASTES_ENSURES(r, r == 2)
{
  struct Q v[2] = {{{1, 2}, 3}, {{4, 5}, 6}};
  struct Q *p = v + 1;
  struct Q t = *(p - 1);
  return t.a[1];
}

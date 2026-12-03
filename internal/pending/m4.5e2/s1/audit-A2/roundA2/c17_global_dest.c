#include <cerastes.h>
struct Q { int a[2]; int k; };
struct Q gt;
int f(void)
    CERASTES_REQUIRES(cerastes_owns(gt))
    CERASTES_ENSURES(r, cerastes_owns(gt))
{
  struct Q v[3] = {{{1, 2}, 3}, {{4, 5}, 6}, {{7, 8}, 9}};
  struct Q *p = v + 1;
  gt = *(p - 1);
  return gt.a[1];
}

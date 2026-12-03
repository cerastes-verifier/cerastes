#include <cerastes.h>
struct Q { int a[2]; int k; };
struct Q mk(void)
    CERASTES_ENSURES(r, r.a[1] == 5)
{
  struct Q v[3] = {{{1, 2}, 3}, {{4, 5}, 6}, {{7, 8}, 9}};
  struct Q *p = v + 1;
  return *(p - 1);
}

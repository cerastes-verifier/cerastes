#include <cerastes.h>
struct Q { int a[2]; int k; };
#define AT(p) (*(p))
int f(void)
    CERASTES_ENSURES(r, r == 2)
{
  struct Q v[3] = {{{1, 2}, 3}, {{4, 5}, 6}, {{7, 8}, 9}};
  struct Q *r = &v[0];
  struct Q t = AT(r);
  return t.a[1];
}

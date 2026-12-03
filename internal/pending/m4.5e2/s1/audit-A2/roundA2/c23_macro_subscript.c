#include <cerastes.h>
struct Q { int a[2]; int k; };
#define ELEM(p, i) ((p)[i])
int f(void)
    CERASTES_ENSURES(r, r == 2)
{
  struct Q v[3] = {{{1, 2}, 3}, {{4, 5}, 6}, {{7, 8}, 9}};
  struct Q *p = v + 1;
  struct Q t = ELEM(p, -1);
  return t.a[1];
}

#include <cerastes.h>
struct Q { int a[2]; int k; };
#define PREV(p) (*((p) - 1))
int f(void)
    CERASTES_ENSURES(r, r == 5)
{
  struct Q v[3] = {{{1, 2}, 3}, {{4, 5}, 6}, {{7, 8}, 9}};
  struct Q *p = v + 1;
  struct Q t = PREV(p);
  return t.a[1];
}

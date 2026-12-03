#include <cerastes.h>
struct Q { int a[2]; int k; };
#define BACK(p) ((p) - 1)
int f(void)
    CERASTES_ENSURES(r, r == 2)
{
  struct Q v[2] = {{{1, 2}, 3}, {{4, 5}, 6}};
  struct Q *p = v + 1;
  v[0] = *BACK(p);
  return v[0].a[1];
}

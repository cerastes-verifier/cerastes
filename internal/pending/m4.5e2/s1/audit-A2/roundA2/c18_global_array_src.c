#include <cerastes.h>
struct Q { int a[2]; int k; };
struct Q gv[3];
int f(void)
    CERASTES_REQUIRES(cerastes_owns(gv))
    CERASTES_ENSURES(r, cerastes_owns(gv))
{
  struct Q t = *(gv + 1);
  return t.a[1];
}

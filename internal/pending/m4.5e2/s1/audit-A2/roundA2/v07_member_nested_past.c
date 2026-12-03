#include <cerastes.h>
struct S { int a[3]; int y; };
struct S gs;
int f(void)
    CERASTES_REQUIRES(cerastes_owns(gs))
    CERASTES_ENSURES(r, cerastes_owns(gs) && r == gs.y)
{
  int *q = &gs.a[1] + 2;
  return *q;
}

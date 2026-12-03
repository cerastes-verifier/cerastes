#include <cerastes.h>
struct S { int a[2]; int y; };
struct S gs;
int f(void)
    CERASTES_REQUIRES(cerastes_owns(gs))
    CERASTES_ENSURES(r, cerastes_owns(gs) && r == gs.y)
{
  int *q = gs.a + 2;
  return *q;
}

#include <cerastes.h>
struct S { int a[3]; int y; };
struct S gs;
int f3(void)
    CERASTES_REQUIRES(cerastes_owns(gs))
    CERASTES_ENSURES(r, cerastes_owns(gs) && gs.a[1] == 5)
{
  int *q = &gs.a[1] + 1;
  *q = 5;
  return 0;
}

#include <cerastes.h>
int ga[4];
struct S { int a[3]; int y; };
struct S gs;
int f1(void)
    CERASTES_REQUIRES(cerastes_owns(ga))
    CERASTES_ENSURES(r, cerastes_owns(ga) && ga[3] == 5)
{
  int *q = &ga[1] + 2;
  *q = 5;
  return 0;
}
int f2(void)
    CERASTES_REQUIRES(cerastes_owns(ga))
    CERASTES_ENSURES(r, cerastes_owns(ga) && ga[3] == 5)
{
  int *q = (ga + 1) + 2;
  *q = 5;
  return 0;
}
int f3(void)
    CERASTES_REQUIRES(cerastes_owns(gs))
    CERASTES_ENSURES(r, cerastes_owns(gs) && gs.a[2] == 5)
{
  int *q = &gs.a[1] + 1;
  *q = 5;
  return 0;
}
int f4(void)
    CERASTES_REQUIRES(cerastes_owns(ga))
    CERASTES_ENSURES(r, cerastes_owns(ga) && ga[1] == 5)
{
  int *q = &ga[3] - 2;
  *q = 5;
  return 0;
}

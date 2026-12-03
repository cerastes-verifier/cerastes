#include <cerastes.h>
int ga[4];
struct S { int a[3]; int y; };
struct S gs;
int f1(void)
    CERASTES_REQUIRES(cerastes_owns(ga))
    CERASTES_ENSURES(r, cerastes_owns(ga) && ga[3] == 5)
{
  ga[3] = 5;
  return 0;
}

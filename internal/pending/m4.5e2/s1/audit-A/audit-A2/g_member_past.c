#include <cerastes.h>
struct S { int x; int b[3]; };
struct S gs;
int f(void)
    CERASTES_REQUIRES(cerastes_owns(gs))
    CERASTES_ENSURES(r, cerastes_owns(gs))
{
  return *(gs.b + 3);
}

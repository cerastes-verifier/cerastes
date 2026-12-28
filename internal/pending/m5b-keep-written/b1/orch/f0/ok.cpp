#include <cerastes.h>
struct S { int x; int y; };
int g()
    CERASTES_ENSURES(r, r == 3)
{
  return S{3, 2}.x;
}

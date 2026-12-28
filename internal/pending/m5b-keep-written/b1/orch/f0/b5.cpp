#include <cerastes.h>
struct S { int x; int y; };
int g;
int h;
int k()
    CERASTES_ENSURES(r, r == 0)
{
  return S{(int)(&g + 1 == &h), 2}.x;
}

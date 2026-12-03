#include <cerastes.h>
struct P { int x; int y; };
int f(void)
    CERASTES_ENSURES(r, r == 4)
{
  struct P v[2] = {{1, 2}, {3, 4}};
  struct P t = *(1 + v);
  return t.y;
}

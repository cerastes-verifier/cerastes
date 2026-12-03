#include <cerastes.h>
struct P { int x; int y; };
int f(void)
    CERASTES_ENSURES(r, r == 7)
{
  struct P v[2] = {{1, 2}, {3, 4}};
  struct P t = {7, 8};
  struct P *p = v + 1;
  *(p - 1) = t;
  return v[1].x;
}

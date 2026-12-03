#include <cerastes.h>
struct P { int x; int y; };
int f(void)
    CERASTES_ENSURES(r, r == 3)
{
  struct P v[2] = {{1, 2}, {3, 4}};
  struct P *p = v + 1;
  struct P t = *(p - 1);
  return t.x;
}

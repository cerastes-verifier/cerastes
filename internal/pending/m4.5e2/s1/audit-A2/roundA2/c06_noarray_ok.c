#include <cerastes.h>
struct P { int x; int y; };
int f(void)
    CERASTES_ENSURES(r, r == 2)
{
  struct P v[3] = {{1, 2}, {3, 4}, {5, 6}};
  struct P *p = v + 1;
  struct P t = *(p - 1);
  return t.y;
}

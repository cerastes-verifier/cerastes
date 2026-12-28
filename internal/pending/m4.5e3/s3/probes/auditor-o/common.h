#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
CERASTES_PURE bool kept_y(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || p[k].y == cerastes_old(p[k].y);
}
CERASTES_PURE bool kept_x(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || p[k].x == cerastes_old(p[k].x);
}

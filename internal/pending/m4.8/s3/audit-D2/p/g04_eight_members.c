#include <cerastes.h>
#include <stdlib.h>
struct s8 { int a; int b; int c; int d; int e; int f; int g; int h; };
CERASTES_PURE bool ok(int i, const struct s8 *t, int n) { return !(0 <= i && i < n) || (t[i].a >= 0 && t[i].b >= 0 && t[i].c >= 0 && t[i].d >= 0 && t[i].e >= 0 && t[i].f >= 0 && t[i].g >= 0 && t[i].h >= 0); }
int f(void)
{
  struct s8 t[2] = {{1, 2, 3, 4, 5, 6, 7, 8}, {1, 2, 3, 4, 5, 6, 7, 8}};
  CERASTES_CHECK(cerastes_forall(ok, t, 2));
  return t[1].a;
}

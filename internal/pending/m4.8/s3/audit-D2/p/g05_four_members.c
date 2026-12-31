#include <cerastes.h>
#include <stdlib.h>
struct s4 { int a; int b; int c; int d; };
CERASTES_PURE bool ok(int i, const struct s4 *t, int n) { return !(0 <= i && i < n) || (t[i].a >= 0 && t[i].b >= 0 && t[i].c >= 0 && t[i].d >= 0); }
int f(void)
{
  struct s4 t[2] = {{1, 2, 3, 4}, {1, 2, 3, 4}};
  CERASTES_CHECK(cerastes_forall(ok, t, 2));
  return t[1].a;
}

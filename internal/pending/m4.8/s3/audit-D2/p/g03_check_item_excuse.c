#include <cerastes.h>
#include <stdlib.h>
struct item { int used; int value; };
CERASTES_PURE bool ok(int i, const struct item *t, int n) { return !(0 <= i && i < n) || !t[i].used || t[i].value >= 0; }
int f(void)
{
  struct item t[2];
  t[0].used = 0; t[1].used = 1; t[1].value = 3;
  CERASTES_CHECK(cerastes_forall(ok, t, 2));
  return t[1].value;
}

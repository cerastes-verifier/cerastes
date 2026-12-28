#include <cerastes.h>
struct S { int x; int y; };
int f(void)
    CERASTES_ENSURES(r, r == -1)
{
  const struct S u = {-1, 2};
  struct S t = u;
  return t.x;
}

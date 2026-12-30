#include <cerastes.h>
struct W { int x; };
struct M { int a[2]; };
void f(void)
{
  struct M v[2];
  v[0].a[0] = 1; v[0].a[1] = 2; v[1].a[0] = 3; v[1].a[1] = 4;
  struct W w;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2) { w.x = i; i = i + 1; }
  CERASTES_CHECK(v[1].a[1] == 4);
}

#include <cerastes.h>
struct W { int x; };
struct M { int a[3]; int n; };
void f(void)
{
  struct M v[2];
  struct M s;
  struct W w;
  v[0].a[0] = 1; v[0].a[1] = 2; v[0].a[2] = 3; v[0].n = 1;
  s = v[0];
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2) { w.x = i; i = i + 1; }
  CERASTES_CHECK(s.a[2] == 3 && v[0].a[1] == 2);
}

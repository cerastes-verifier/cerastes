#include <cerastes.h>
struct W { int x; };
struct P { int a; };
void f(void) CERASTES_ENSURES(1)
{
  struct P v[2];
  v[0].a = 1; v[1].a = 2;
  struct W w;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2) { w.x = i; i = i + 1; }
  CERASTES_CHECK(v[1].a == 2);
}

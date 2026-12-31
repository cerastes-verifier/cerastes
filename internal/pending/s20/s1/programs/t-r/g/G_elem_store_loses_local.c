#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; }; struct S { int n; int m; }; struct P ga[3];
void f()
    CERASTES_REQUIRES(cerastes_owns(ga))
    CERASTES_ENSURES(cerastes_owns(ga))
{
  struct S s = {0, 7};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    ga[i].x = i;
    i = i + 1;
  }
  CERASTES_CHECK(s.m == 7);
}

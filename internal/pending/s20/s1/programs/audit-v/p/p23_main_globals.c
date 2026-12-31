#include <cerastes.h>
#include <stddef.h>
#define LOOP3(i) CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_DECREASES(3 - i) while (i < 3)
struct P { int x; int y; };
struct S { int a[3]; int n; };
struct S gs;
struct S g2;
int gx;
int gv[3];
struct P gw[2];
int main(void)
{
  struct S s = {{1, 2, 3}, 5};
  gs.n = 5;
  g2.a[1] = 7;
  gx = 3;
  gv[1] = 2;
  gw[0].y = 8;
  int i = 0;
  LOOP3(i) { gs.a[1] = i; gw[1].x = i; i = i + 1; }
  CERASTES_CHECK(s.a[1] == 2 && s.n == 5);
  CERASTES_CHECK(gs.n == 5);
  CERASTES_CHECK(g2.a[1] == 7);
  CERASTES_CHECK(gx == 3);
  CERASTES_CHECK(gv[1] == 2);
  CERASTES_CHECK(gw[0].y == 8);
  return 0;
}

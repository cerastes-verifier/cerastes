// right
#include <cerastes.h>
struct P { int x; int y; };

struct T { int a; int b; };
struct Q { struct T t; struct T u; };
int tail(void)
{
  struct Q v[3] = {{{0, 1}, {2, 3}}, {{0, 1}, {2, 3}}, {{0, 1}, {2, 3}}};
  struct T z = {8, 8};
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { v[i].t = z; v[0].u = z; v[i].t.a = 4; i++; }
  CERASTES_CHECK(v[0].t.a == 0 && v[0].t.b == 1);
  return 0;
}

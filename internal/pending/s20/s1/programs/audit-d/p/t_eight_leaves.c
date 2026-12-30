// right
#include <cerastes.h>
struct B { int a; int b; int c; int d; int e; int f; int g; int h; };

int tail(void)
{
  struct B v[4] = {{0, 1, 2, 3, 4, 5, 6, 7}, {0, 1, 2, 3, 4, 5, 6, 7}, {0, 1, 2, 3, 4, 5, 6, 7}, {0, 1, 2, 3, 4, 5, 6, 7}};
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < 4) { v[i].a = i; v[i].b = i; v[i].c = i; v[i].d = i; v[i].e = i; v[i].f = i; v[i].g = i; v[i].h = i; i++; }
  CERASTES_CHECK(v[0].a == 0 && v[0].h == 7);
  return 0;
}

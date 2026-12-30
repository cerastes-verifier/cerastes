// right
#include <cerastes.h>
struct B { int a; int b; int c; int d; int e; int f; int g; int h; };

int tail(void)
{
  struct B v[4] = {{0, 1, 2, 3, 4, 5, 6, 7}, {0, 1, 2, 3, 4, 5, 6, 7}, {0, 1, 2, 3, 4, 5, 6, 7}, {0, 1, 2, 3, 4, 5, 6, 7}};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4)
  CERASTES_INVARIANT(cerastes_forall(k, 0, i, v[k].a == k && v[k].b == 2 && v[k].c == v[k].a))
  CERASTES_DECREASES(4 - i)
  while (i < 4) { v[i].a = i; v[i].b = 2; v[i].c = v[i].a; i++; }
  CERASTES_CHECK(v[3].a == 3 && v[2].b == 2 && v[1].c == 1);
  return 0;
}

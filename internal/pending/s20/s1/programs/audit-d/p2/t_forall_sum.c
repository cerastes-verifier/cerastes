// right
#include <cerastes.h>
struct B { int a; int b; int c; int d; int e; int f; int g; int h; };
CERASTES_PURE bool a_is(int k, const struct B *p, int m) { return !(0 <= k && k < m) || (p[k].a == k && p[k].b == 2 && p[k].c == p[k].a); }
int tail(void)
{
  struct B v[4] = {{0}};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && cerastes_forall(a_is, v, i))
  CERASTES_DECREASES(4 - i)
  while (i < 4) { v[i].a = i; v[i].b = 2; v[i].c = v[i].a; i++; }
  CERASTES_CHECK(v[3].a == 3 && v[2].b == 2 && v[1].c == 1);
  return 0;
}

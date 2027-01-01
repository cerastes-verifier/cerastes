// H30 vacuity probe (gen.py): ft
#include <cerastes.h>
#include <stdlib.h>
struct W { int *p; int k; };
struct W f(int *p)
    CERASTES_REQUIRES(cerastes_live(p))
    CERASTES_ENSURES(r, cerastes_live(p) && r.p == p && r.k == 0)
{
  CERASTES_CHECK(1 == 0);
  struct W w = {p, 0};
  return w;
}
int main(void)
{
  int x = 1;
  int a[2] = {1, 2};
  struct W w = f(&x);
  struct W u = f(a + 2);
  int r = (w.p == &x) + (u.p != a) + w.k + u.k;
  CERASTES_CHECK(1 == 1);
  return r > 100;
}

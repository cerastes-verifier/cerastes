// H30 vacuity probe (gen.py): tf
#include <cerastes.h>
#include <stdlib.h>
int f(int *p, int *q)
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q))
    CERASTES_ENSURES(r, cerastes_live(p) && cerastes_live(q))
{
  CERASTES_CHECK(1 == 1);
  return (p != NULL) + (q != NULL);
}
int main(void)
{
  int a[3] = {1, 2, 3};
  int x = 0;
  int r = f(a + 3, a);
  int r2 = f(a + 1, &x);
  int r3 = f(&x, &x);
  r = (r > 0) + (r2 > 0) + (r3 > 0);
  CERASTES_CHECK(1 == 0);
  return r > 100;
}

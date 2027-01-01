// H30 vacuity probe (gen.py): tf
#include <cerastes.h>
#include <stdlib.h>
struct In { int a[2]; int b; };
struct Out { struct In in[2]; int m[2][2]; int *q; };
int f(struct Out *o)
    CERASTES_REQUIRES(cerastes_owns(*o))
    CERASTES_ENSURES(r, cerastes_owns(*o))
{
  CERASTES_CHECK(1 == 1);
  o->in[1].a[1] = 3;
  o->m[1][1] = 4;
  int *p = &o->in[0].a[0];
  int *e = o->in[0].a + 2;
  int d = (int)(e - p);
  int lt = (p < e);
  int gt = (&o->in[0].b > p);
  return d + lt + gt;
}
int main(void)
{
  struct Out o = {{{{0, 0}, 0}, {{0, 0}, 0}}, {{0, 0}, {0, 0}}, NULL};
  o.q = &o.in[1].b;
  int r = f(&o);
  CERASTES_CHECK(1 == 0);
  return r > 100;
}

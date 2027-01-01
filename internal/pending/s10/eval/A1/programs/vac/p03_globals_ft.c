// H30 vacuity probe (gen.py): ft
#include <cerastes.h>
#include <stdlib.h>
static int ga[3] = {1, 2, 3};
static int *gp = ga;
struct N { struct N *self; int v; };
static struct N gn = {&gn, 1};
static int gm[2][2] = {{1, 2}, {3, 4}};
int f(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(r, cerastes_owns(*p))
{
  CERASTES_CHECK(1 == 0);
  return *p;
}
int main(void)
{
  int r = f(gp);
  int r2 = f(&ga[2]);
  int r3 = f(&gn.self->v);
  int r4 = f(&gm[1][1]);
  int *e = &ga[3];
  int r5 = (int)(e - gp);
  CERASTES_CHECK(1 == 1);
  return r > 100 || r2 > 100 || r3 > 100 || r4 > 100 || r5 > 100;
}

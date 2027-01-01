// H30 vacuity probe (gen.py): ft
#include <cerastes.h>
#include <stdlib.h>
int f(int **pp)
    CERASTES_REQUIRES(cerastes_owns(*pp) && *pp != NULL && cerastes_owns(**pp))
    CERASTES_ENSURES(r, cerastes_owns(*pp) && *pp == cerastes_old(*pp) && cerastes_owns(**pp) && r == 5)
{
  CERASTES_CHECK(1 == 0);
  **pp = 5;
  int *q = *pp;
  return *q;
}
int main(void)
{
  int x = 1;
  int *p = &x;
  int **pp = &p;
  int r = f(pp);
  int r2 = f(&p);
  r = (r == r2) + (x == 5);
  CERASTES_CHECK(1 == 1);
  return r > 100;
}

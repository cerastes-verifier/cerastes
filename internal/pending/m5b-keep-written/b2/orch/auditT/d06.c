#include <cerastes.h>
const int *gp;
typedef __typeof__(*gp) T;
T gx = 5;
int bump(void)
    CERASTES_REQUIRES(cerastes_owns(gx) && gx == 5)
    CERASTES_ENSURES(r, cerastes_owns(gx) && gx == cerastes_old(gx) + 1 && r == 6)
{
  *(int *)&gx = gx + 1;
  return gx;
}
int main(void)
    CERASTES_ENSURES(r, r == 6)
{
  return bump();
}

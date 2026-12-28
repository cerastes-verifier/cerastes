#include <cerastes.h>
const int *gp;
void set(int *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(cerastes_owns(*p) && *p == 6) { *p = 6; }
int main(void)
    CERASTES_ENSURES(r, r == 6)
{
  __typeof__(cerastes_old(*gp)) x = 5;
  set((int *)&x);
  return x;
}

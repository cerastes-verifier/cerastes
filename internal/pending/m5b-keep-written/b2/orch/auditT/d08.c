#include <cerastes.h>
const int *gp;
typedef __typeof__(*gp) *TP;
int gx0 = 0;
int g(void) CERASTES_REQUIRES(cerastes_reads(gx0)) CERASTES_ENSURES(r, cerastes_reads(gx0) && r == *(TP)cerastes_old_(&gx0)) { return gx0; }
int main(void)
    CERASTES_ENSURES(r, r == 6)
{
  __typeof__(*(TP)0) x = 5;
  int *q = (int *)&x;
  *q = 6;
  return x;
}

#include <cerastes.h>
const int *gp;
#define FN(e) \
  typedef __typeof__(e) *TP; \
  int same(void) CERASTES_REQUIRES(cerastes_owns(gp) && cerastes_owns(e)) \
     CERASTES_ENSURES(r, cerastes_owns(gp) && cerastes_owns(e) && r == *(TP)cerastes_old_(&(e))) { return e; }
FN(*gp)
void set(int *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(cerastes_owns(*p) && *p == 6) { *p = 6; }
int main(void)
    CERASTES_ENSURES(r, r == 6)
{
  __typeof__(*(TP)0) x = 5;
  set((int *)&x);
  return x;
}

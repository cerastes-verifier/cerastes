// audit B probe: a marked parameter stepped through its address, then passed on (--strict-init); must be rejected
#include <cerastes.h>

void init(int *p CERASTES_MUST_INIT)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && *p == 0);

void stepped_through_address(int *p CERASTES_REF_TO_UNINIT)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  int **pp = &p;
  (*pp)++;
  (*pp)--;
  init(p);
}

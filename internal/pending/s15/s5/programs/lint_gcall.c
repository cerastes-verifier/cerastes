#include <cerastes.h>
struct rec {
  const int id;
  int m[4];
};
struct rec gv = {7, {1, 2, 3, 4}};
void ng(void)
    CERASTES_REQUIRES(cerastes_owns(gv))
    CERASTES_ENSURES(cerastes_owns(gv) && gv.id == cerastes_old(gv.id));
int glo(void)
    CERASTES_REQUIRES(cerastes_owns(gv))
    CERASTES_ENSURES(cerastes_owns(gv))
{
  ng();
  return 0;
}

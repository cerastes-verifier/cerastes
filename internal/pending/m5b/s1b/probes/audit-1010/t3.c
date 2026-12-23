#include <cerastes.h>
int g;
int *aa(void) CERASTES_REQUIRES(cerastes_owns(g) && g > 0) CERASTES_ENSURES(cerastes_owns(g));
CERASTES_REQUIRES(cerastes_owns(g) && g > 0) CERASTES_ENSURES(cerastes_owns(g)) int *aa(void), (bb)(void) CERASTES_ENSURES(1), cc(void) CERASTES_ENSURES(1), *aa(void), dd(void) CERASTES_ENSURES(1);
int caller(void) CERASTES_REQUIRES(cerastes_owns(g)) CERASTES_ENSURES(cerastes_owns(g))
{
  g = 0;
  return bb() + cc() + dd();
}

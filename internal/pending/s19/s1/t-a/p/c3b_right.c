#include <cerastes.h>
int g0;
int g1;
void ext(void)
    CERASTES_REQUIRES(cerastes_owns(g0) && cerastes_owns(g1))
    CERASTES_ENSURES(cerastes_owns(g0) && cerastes_owns(g1));
void f(void)
    CERASTES_REQUIRES(cerastes_owns(g0) && cerastes_owns(g1))
    CERASTES_ENSURES(cerastes_owns(g0) && cerastes_owns(g1))
{
  ext();
}

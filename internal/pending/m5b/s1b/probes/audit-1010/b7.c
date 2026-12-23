#include <cerastes.h>
int g;
void aa(void) CERASTES_REQUIRES(cerastes_owns(g) && g > 0) CERASTES_ENSURES(cerastes_owns(g));
void bb(void) CERASTES_ENSURES(1);
CERASTES_REQUIRES(cerastes_owns(g) && g > 0) CERASTES_ENSURES(cerastes_owns(g)) void aa(void), bb(void) CERASTES_ENSURES(1);
void caller(void) CERASTES_REQUIRES(cerastes_owns(g)) CERASTES_ENSURES(cerastes_owns(g))
{
  g = 0;
  bb();
}

#include <cerastes.h>
int g;
void aa(void) CERASTES_REQUIRES(cerastes_owns(g) && g > 0) CERASTES_ENSURES(cerastes_owns(g));
void caller(void) CERASTES_REQUIRES(cerastes_owns(g)) CERASTES_ENSURES(cerastes_owns(g))
{
  g = 0;
  for (CERASTES_REQUIRES(cerastes_owns(g) && g > 0) CERASTES_ENSURES(cerastes_owns(g)) void aa(void), bb(void) CERASTES_ENSURES(1); ; ) { bb(); break; }
}

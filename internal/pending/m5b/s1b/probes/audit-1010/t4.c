#include <cerastes.h>
int g;
static void aa(void) CERASTES_REQUIRES(cerastes_owns(g) && g > 0) CERASTES_ENSURES(cerastes_owns(g));
CERASTES_REQUIRES(cerastes_owns(g) && g > 0) CERASTES_ENSURES(cerastes_owns(g)) static void aa(void), bb(void) CERASTES_ENSURES(1);
static void aa(void) { }
static void bb(void) { g = 0; }
void caller(void) CERASTES_REQUIRES(cerastes_owns(g) && g > 0) CERASTES_ENSURES(cerastes_owns(g))
{
  aa();
  bb();
}

#include <cerastes.h>
int g;
void caller(void) CERASTES_REQUIRES(cerastes_owns(g)) CERASTES_ENSURES(cerastes_owns(g))
{
  CERASTES_ENSURES(1) void bb(void);
  g = 0;
  bb();
}

#include <cerastes.h>
void aa(void) CERASTES_DECREASES(1);
CERASTES_DECREASES(1) void aa(void), bb(void) CERASTES_ENSURES(0 == 0);
void caller(void)
{
  bb();
}

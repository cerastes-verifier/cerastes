#include <cerastes.h>
static int g = 1;
void tick(void)
    CERASTES_ENSURES(1 == 1);
[[cerastes::pure]] int bump(void) { int *p = &g; ++*p; return *p; }
int main(void)
{
  g = 1;
  tick();
  CERASTES_CHECK(g == 1);
  return g == 1 ? 0 : 1;
}

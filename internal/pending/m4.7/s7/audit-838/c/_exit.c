#include <cerastes.h>
static int g = 0;
void _exit(int x)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g) && g == 1)
{
  (void)x;
  g = 1;
}
int main(void)
{
  g = 0;
  _exit(3);
  CERASTES_CHECK(g == 1);
  return g == 1 ? 0 : 1;
}

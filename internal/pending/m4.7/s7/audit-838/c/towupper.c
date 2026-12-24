#include <cerastes.h>
static int g = 0;
unsigned towupper(unsigned x)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g) && g == 1)
{
  g = 1;
  return 1U;
}
int main(void)
{
  g = 0;
  (void)towupper(65U);
  CERASTES_CHECK(g == 1);
  return g == 1 ? 0 : 1;
}

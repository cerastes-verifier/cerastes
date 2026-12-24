#include <cerastes.h>
static int g = 0;
extern "C" int strcasecmp(const char* a, const char* b)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g) && g == 1)
{
  g = 1;
  return 1;
}
int main(void)
{
  g = 0;
  (void)strcasecmp("a", "a");
  CERASTES_CHECK(g == 1);
  return g == 1 ? 0 : 1;
}

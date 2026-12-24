#include <cerastes.h>
static int g = 0;
int strncasecmp(const char* a, const char* b, unsigned long n)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g) && g == 1)
{
  g = 1;
  return 1;
}
int main(void)
{
  g = 0;
  (void)strncasecmp("a", "a", 1UL);
  CERASTES_CHECK(g == 1);
  return g == 1 ? 0 : 1;
}

#include <cerastes.h>
static int g = 0;
extern "C" unsigned long strlcpy(char* a, const char* b, unsigned long n)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g) && g == 1)
{
  g = 1;
  return 1UL;
}
int main(void)
{
  g = 0;
  (void)strlcpy((char*)0, "b", 0UL);
  CERASTES_CHECK(g == 1);
  return g == 1 ? 0 : 1;
}

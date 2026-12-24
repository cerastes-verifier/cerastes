#include <cerastes.h>
static int g = 0;
extern "C" char* index(const char* a, int b)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g) && g == 1)
{
  g = 1;
  return (char*)0;
}
int main(void)
{
  g = 0;
  (void)index("a", 97);
  CERASTES_CHECK(g == 1);
  return g == 1 ? 0 : 1;
}

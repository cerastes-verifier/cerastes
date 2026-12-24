#include <cerastes.h>
static int g = 0;
char* gettext(const char* a)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g) && g == 1)
{
  g = 1;
  return (char*)0;
}
int main(void)
{
  g = 0;
  (void)gettext("a");
  CERASTES_CHECK(g == 1);
  return g == 1 ? 0 : 1;
}

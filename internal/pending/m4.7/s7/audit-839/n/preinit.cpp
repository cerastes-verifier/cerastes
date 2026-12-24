#include <cerastes.h>
static int g = 0;
extern "C" int _dl_audit_preinit(int x)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(r, cerastes_owns(g) && r == 0)
{
  g = 1;
  (void)x;
  return 0;
}
int main()
{
  int v = g;
  CERASTES_CHECK(v == 0);
  return v == 0 ? 0 : 1;
}

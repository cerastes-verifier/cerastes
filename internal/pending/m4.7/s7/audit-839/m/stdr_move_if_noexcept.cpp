#include <cerastes.h>
static int g = 0;
namespace std
{
int& move_if_noexcept(int& p)
    CERASTES_REQUIRES(cerastes_owns(g) && cerastes_owns(p))
    CERASTES_ENSURES(cerastes_owns(g) && cerastes_owns(p) && g == 1)
{
  g = 1;
  return p;
}
}
int main()
{
  int a = 1;
  g = 0;
  std::move_if_noexcept(a);
  CERASTES_CHECK(g == 1);
  return g == 1 ? 0 : 1;
}

#include <string_view>
#include <cerastes.h>
struct S { bool x; int y; };
int k()
    CERASTES_ENSURES(r, r == 0)
{
  return S{noexcept(std::string_view("a").find('a')), 2}.x;
}

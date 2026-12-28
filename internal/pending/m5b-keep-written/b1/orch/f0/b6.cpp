#include <string_view>
#include <cerastes.h>
struct S { int x; int y; };
int k()
    CERASTES_ENSURES(r, r == 1)
{
  return S{std::string_view("c").compare("a"), 2}.x;
}

#include <cerastes.h>
#include <type_traits>
int code(int x) CERASTES_ENSURES(r, r == x)
{
  static_assert(std::is_integral_v<int>);
  return x;
}

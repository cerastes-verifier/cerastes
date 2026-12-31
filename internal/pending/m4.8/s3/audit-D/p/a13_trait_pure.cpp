#include <cerastes.h>
#include <type_traits>
CERASTES_PURE int twice(int x) CERASTES_REQUIRES(0 <= x && x < 100)
{
  static_assert(std::is_integral_v<int>);
  return 2 * x;
}

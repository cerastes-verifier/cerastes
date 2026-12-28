#include <algorithm>
#include <type_traits>
#include <iterator>
#include <utility>
#include <array>
#include <cerastes.h>
template <int N> struct Tag { int d; };
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  int a[4] = {};
  static_assert(std::max(sizeof(a), sizeof(n)) == 16);
  static_assert(std::is_same_v<decltype(n), int>);
  static_assert((sizeof(n), true));
  static_assert(noexcept(n));
  static_assert(__is_same(decltype(n), int));
  static_assert(sizeof(n) == 4 && 3.5 > 2.0);
  Tag<(int)sizeof(n) + 1> t1 {}; (void)t1;
  Tag<std::is_same_v<decltype(n), int> ? 1 : 2> t2 {}; (void)t2;
  Tag<noexcept(n) ? 1 : 2> t3 {}; (void)t3;
  Tag<std::max((int)sizeof(n), 2)> t4 {}; (void)t4;
  Tag<__is_same(decltype(n), int) ? 1 : 2> t5 {}; (void)t5;
  Tag<(sizeof(n), 3)> t6 {}; (void)t6;
  constexpr int k = std::is_same_v<decltype(n), int> ? 3 : 2; (void)k;
  const int k2 = noexcept(n) ? 3 : 2; (void)k2;
  static const int k3 = noexcept(n) ? 3 : 2; (void)k3;
  int z = std::integral_constant<int, sizeof(n)>::value; (void)z;
  if constexpr (std::is_same_v<decltype(n), int>) { z = 1; }
  if constexpr (requires { n + 1; }) { z = 2; }
  alignas(noexcept(n) ? 8 : 4) int al = 0; (void)al;
  int bb[sizeof(n) + 1] = {}; (void)bb;
  return n;
}
int main() { return f(1); }

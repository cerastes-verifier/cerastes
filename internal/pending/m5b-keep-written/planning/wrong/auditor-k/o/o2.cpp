#include <climits>
#include <cstdint>
#include <cstddef>
#include <algorithm>
#include <iterator>
#include <limits>
#include <type_traits>
#include <array>
#include <string_view>
#include <utility>
#include <cerastes.h>
struct Cfg { static constexpr int N = 3; int m; int k; };
enum class Mode { A, B, Last };
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  int a[4] = {};
  Cfg c {};
  int b1[(int)3.5] = {};
  int b2[offsetof(Cfg, k)] = {};
  int b3[std::numeric_limits<int>::digits] = {};
  int b4[std::numeric_limits<unsigned char>::max()] = {};
  int b5[std::size(a)] = {};
  int b6[std::extent_v<int[3]>] = {};
  int b7[std::max(3, 4)] = {};
  int b8[c.N] = {};
  int b9[std::is_same_v<int, int> ? 2 : 3] = {};
  int b10[3] = {};
  int b11[std::tuple_size_v<std::array<int, 3>>] = {};
  int b12[std::tuple_size<std::array<int, 3>>::value] = {};
  int b13[noexcept(3) ? 2 : 3] = {};
  int b14[sizeof(int[3])] = {};
  int b15[std::integral_constant<int, 3>::value] = {};
  int b16[std::integral_constant<int, 3>{}] = {};
  int b17[__cplusplus > 201103L ? 2 : 3] = {};
  int b18[nullptr == nullptr ? 2 : 3] = {};
  int b19[(0, 3)] = {};
  int b20[sizeof(std::size_t) * 2] = {};
  int b21[sizeof(decltype(n))] = {};
  int b22[sizeof(c.m) + sizeof(n + 1)] = {};
  int b23[sizeof(a) / sizeof(decltype(a[0]))] = {};
  int b24["abc"[0] - 'a' + 1] = {};
  int b25[sizeof(static_cast<Cfg*>(nullptr)->k)] = {};
  int b26[static_cast<std::size_t>(3)] = {};
  int b27[3.0 > 2.0 ? 3 : 4] = {};
  int b28[std::is_same<int, int>::value + 1] = {};
  int b29[sizeof(f(1))] = {};
  int b30[sizeof(Cfg{})] = {};
  return n;
}
int main() { return f(1); }

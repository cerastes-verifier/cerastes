#include <type_traits>
#include <string_view>
#include <algorithm>
#include <numeric>
#include <array>
#include <cstddef>
#include <cerastes.h>
constexpr char big[300000] {};
constexpr int kTab[3] = {2, 3, 4};
constexpr int gt[2] = {std::max(3, 4), 1};
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  // constexpr int gt[2] = {std::max(3, 4), 1}; (void)sizeof(((int (*)[gt[0]])0)[0][0]);
  (void)sizeof(((int (*)[gt[0]])0)[0][0]);
  return n;
}
int main() { return f(1); }

#include <type_traits>
#include <string_view>
#include <algorithm>
#include <numeric>
#include <array>
#include <cstddef>
#include <cerastes.h>
constexpr char big[300000] {};
constexpr int kTab[3] = {2, 3, 4};

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  // int a[3 + (int)std::string_view("").find('a') * 0] = {}; a[0] = 1;
  int a[3 + (int)std::string_view("").find('a') * 0] = {}; a[0] = 1;
  return n;
}
int main() { return f(1); }

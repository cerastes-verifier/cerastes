#include <string_view>
#include <algorithm>
#include <numeric>
#include <cerastes.h>
constexpr char big[300000] {};

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  static const int k = (int)std::string_view("").find('a') * 0 + 3; (void)k;
  return n;
}
int main() { return f(1); }

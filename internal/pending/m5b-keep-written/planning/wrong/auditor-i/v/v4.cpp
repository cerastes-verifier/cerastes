#include <numeric>
#include <type_traits>
#include <cerastes.h>
constexpr char big[300000] {};
const int X = std::integral_constant<int, std::is_constant_evaluated() ? 1 : 2>::value;
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  return X;
}
int main() { return f(1); }

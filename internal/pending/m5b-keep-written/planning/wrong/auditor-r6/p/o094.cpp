#include <cerastes.h>
namespace n1 { inline constexpr int k = 0; constexpr bool b = false; }
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  return n1::k + n1::b;
}
int main() { return f(1); }

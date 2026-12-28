#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  constexpr bool b = false; constexpr bool c = 1; constexpr bool d{}; return b + c + d;
}
int main() { return f(1); }

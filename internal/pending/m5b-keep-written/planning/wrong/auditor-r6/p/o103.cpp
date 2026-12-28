#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  const auto x = 5; constexpr auto y = 7L; auto z = 0; auto b = true; return x + (int)y + z + b;
}
int main() { return f(1); }

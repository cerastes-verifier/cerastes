#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  constexpr int x = 5; constexpr int y = 0; static constexpr int z = 7; return x + y + z;
}
int main(void) { return f(1); }
